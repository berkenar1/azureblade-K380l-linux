/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_exec - Linux userspace NPU Queue 1 sche_desc submitter (built on librpp)
 */
#include <fcntl.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../lib/rpp.h"

#define RPP_DEFAULT_DDR_BASE	0x00100000U
#define RPP_SUBQ_EMPTY_STRIDE	0x00001000U

struct subq_file_arg {
	unsigned q;
	const char *path;
};

static void dump_desc(const struct rpp_sche_desc *d)
{
	const uint32_t *w = (const uint32_t *)d;
	printf("sche_desc (192 bytes / 0xC0):\n");
	for (unsigned i = 0; i < RPP_SCHE_DESC_SIZE / 4; i += 4)
		printf("  +0x%02x: %08x %08x %08x %08x\n",
		       i * 4, w[i], w[i + 1], w[i + 2], w[i + 3]);
}

static int upload_file(struct rpp_ctx *ctx, const char *path, uint32_t *cursor,
		       struct rpp_subq_entry *out, unsigned q)
{
	struct stat st;
	int f = open(path, O_RDONLY);
	if (f < 0) {
		perror(path);
		return -1;
	}
	if (fstat(f, &st) < 0 || st.st_size <= 0) {
		fprintf(stderr, "%s: invalid size\n", path);
		close(f);
		return -1;
	}
	size_t len = (size_t)st.st_size;
	void *buf = malloc(len);
	if (!buf || read(f, buf, len) != (ssize_t)len) {
		perror("read");
		free(buf);
		close(f);
		return -1;
	}
	close(f);

	out->queue = (uint8_t)q;
	out->head_addr = *cursor;
	out->tail_addr = *cursor + (uint32_t)len;
	*cursor = (*cursor + (uint32_t)len + 0xFFFU) & ~0xFFFU;

	printf("DMA upload sub-queue q=%u (%s, %zu B) -> DDR 0x%08x..0x%08x\n",
	       q, path, len, out->head_addr, out->tail_addr);
	int rc = rpp_dma_write(ctx, buf, len, out->head_addr);
	free(buf);
	return rc;
}

static void usage(const char *prog)
{
	fprintf(stderr,
		"Usage: %s [options]\n"
		"  -d <dev>        Device path (default: /dev/rpp0)\n"
		"  --ddr <hex>     DDR base address for sche_desc (default: 0x00100000)\n"
		"  --id <n>        Graph/end ID (default: 1)\n"
		"  --no-irq        Use end_word 0x02 instead of 0x22\n"
		"  --timeout <ms>  Completion timeout in ms (default: 2000)\n"
		"  --subq <q:file> Load sub-queue binary into slot (up to 4, q=2..9)\n"
		"  --subq-test     Run built-in Q1 -> Q2 hardware dispatch self-test\n"
		"  --dry-run       Build & dump sche_desc without opening /dev/rpp0\n",
		prog);
}

int main(int argc, char **argv)
{
	const char *dev = "/dev/rpp0";
	uint32_t ddr_base = RPP_DEFAULT_DDR_BASE;
	uint16_t graph_id = 1;
	bool want_irq = true, dry_run = false, subq_test = false;
	int timeout_ms = 2000;
	struct subq_file_arg fargs[4];
	unsigned nfargs = 0;

	for (int i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-d") && i + 1 < argc) {
			dev = argv[++i];
		} else if (!strcmp(argv[i], "--ddr") && i + 1 < argc) {
			ddr_base = (uint32_t)strtoul(argv[++i], NULL, 0);
		} else if (!strcmp(argv[i], "--id") && i + 1 < argc) {
			graph_id = (uint16_t)strtoul(argv[++i], NULL, 0);
		} else if (!strcmp(argv[i], "--no-irq")) {
			want_irq = false;
		} else if (!strcmp(argv[i], "--dry-run")) {
			dry_run = true;
		} else if (!strcmp(argv[i], "--subq-test")) {
			subq_test = true;
		} else if (!strcmp(argv[i], "--timeout") && i + 1 < argc) {
			timeout_ms = atoi(argv[++i]);
		} else if (!strcmp(argv[i], "--subq") && i + 1 < argc) {
			if (nfargs >= 4) {
				fprintf(stderr, "At most 4 --subq entries supported\n");
				return 1;
			}
			char *arg = argv[++i], *colon = strchr(arg, ':');
			if (!colon) {
				fprintf(stderr, "Invalid --subq '%s' (expected q:file)\n", arg);
				return 1;
			}
			*colon = '\0';
			fargs[nfargs].q = (unsigned)strtoul(arg, NULL, 0);
			fargs[nfargs].path = colon + 1;
			if (fargs[nfargs].q >= RPP_NUM_QUEUES) {
				fprintf(stderr, "Queue index must be 0..9\n");
				return 1;
			}
			nfargs++;
		} else {
			usage(argv[0]);
			return 1;
		}
	}

	uint32_t cursor = (ddr_base + 0x1000U) & ~0xFFFU;
	struct rpp_subq_entry subq[4];
	struct rpp_sche_desc desc;

	if (dry_run) {
		for (unsigned k = 0; k < 4; k++) {
			unsigned q = (k < nfargs) ? fargs[k].q : (k + 2);
			uint32_t addr = cursor + q * RPP_SUBQ_EMPTY_STRIDE;
			subq[k].queue = (uint8_t)q;
			subq[k].head_addr = addr;
			subq[k].tail_addr = addr;
		}
		rpp_sche_desc_build(&desc, graph_id, subq, want_irq);
		printf("[dry-run] DDR desc=0x%08x..0x%08x\n",
		       ddr_base, ddr_base + RPP_SCHE_DESC_SIZE);
		dump_desc(&desc);
		return 0;
	}

	struct rpp_ctx *ctx = rpp_open(dev);
	if (!ctx) {
		perror(dev);
		return 1;
	}

	unsigned filled = 0;
	if (subq_test && nfargs == 0) {
		uint32_t q2_desc[16];
		memset(q2_desc, 0, sizeof(q2_desc));
		q2_desc[0] = (2U << 8) | 0x01U;
		q2_desc[8] = (2U << 8) | 0x02U;
		subq[0].queue = 2;
		subq[0].head_addr = cursor;
		subq[0].tail_addr = cursor + sizeof(q2_desc);
		cursor += 0x1000U;
		filled = 1;
		printf("DMA upload built-in Q2 sub-queue (64 B) -> DDR 0x%08x..0x%08x\n",
		       subq[0].head_addr, subq[0].tail_addr);
		if (rpp_dma_write(ctx, q2_desc, sizeof(q2_desc), subq[0].head_addr) < 0) {
			perror("rpp_dma_write(Q2)");
			rpp_close(ctx);
			return 1;
		}
	} else {
		for (unsigned k = 0; k < nfargs; k++) {
			if (upload_file(ctx, fargs[k].path, &cursor, &subq[k], fargs[k].q) < 0) {
				rpp_close(ctx);
				return 1;
			}
			filled++;
		}
	}

	for (unsigned k = filled; k < 4; k++) {
		unsigned q = k + 2;
		uint32_t addr = cursor + q * RPP_SUBQ_EMPTY_STRIDE;
		subq[k].queue = (uint8_t)q;
		subq[k].head_addr = addr;
		subq[k].tail_addr = addr;
	}

	rpp_sche_desc_build(&desc, graph_id, subq, want_irq);
	dump_desc(&desc);

	if (rpp_sched_init(ctx, cursor) < 0) {
		perror("rpp_sched_init");
		rpp_close(ctx);
		return 1;
	}
	if (subq_test)
		rpp_sched_reset_event(ctx, 2);

	struct rpp_exec_result res;
	int rc = rpp_sched_exec(ctx, &desc, ddr_base, timeout_ms, &res);
	printf("Kicked Queue 1: head=0x%08x -> tail=0x%08x (cur_before=0x%08x)\n",
	       ddr_base, ddr_base + RPP_SCHE_DESC_SIZE, res.cur_head_before);
	printf("Result after %" PRIu64 " us: cur_head=0x%08x (expect 0x%08x) idle_mask=0x%03x "
	       "comp_status=0x%08x comp_off=0x%08x irq=%d\n",
	       res.elapsed_us, res.cur_head_after, ddr_base + RPP_SCHE_DESC_SIZE,
	       res.idle_mask, res.comp_status, res.comp_payload_off,
	       res.got_irq ? 1 : 0);

	rpp_close(ctx);
	return rc == 0 ? 0 : 1;
}
