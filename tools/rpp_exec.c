/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_exec - Minimal Linux userspace NPU Queue 1 sche_desc submitter
 *
 * Implements the exact 192-byte (0xC0) master sche_desc format and two-step
 * Queue 1 doorbell sequence reverse-engineered from dNPULibrary.dll
 * (HARDWARE_INTERFACE.md §20):
 *   1. Build 0xC0-byte sche_desc (header + 4 x 0xfff1c105 sub-queue blocks + end)
 *   2. Upload sche_desc (and optional sub-queue binaries) via RPP_IOCTL_DMA_WRITE_ZC
 *   3. Arm Queue 1: Q_HEAD_BASE[1]=addr, Q_TAIL[1]=addr, Q_START[1]=1
 *   4. Kick Queue 1: Q_TAIL[1]=addr+0xC0, Q_UPDATE[1]=1
 *   5. Wait for Vector-1 completion (eventfd + RPP_IOCTL_GET_MSG) / Q_CUR_HEAD[1]
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <poll.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/eventfd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "../driver/rpp_uapi.h"

#define RPP_SMALL_BAR_LEN	(2U * 1024U * 1024U)
#define RPP_SCHED_SMALL_OFF	0x00080000U
#define RPP_SCHED_NORM_OFF	0x02080000U
#define RPP_SCHED_DEV_BASE	0x02080000U

#define Q_HEAD_BASE(q)		(0x000U + (q) * 4U)
#define Q_CUR_HEAD(q)		(0x030U + (q) * 4U)
#define Q_TAIL(q)		(0x060U + (q) * 4U)
#define Q_START(q)		(0x090U + (q) * 4U)
#define Q_UPDATE(q)		(0x0c0U + (q) * 4U)
#define SCHED_CTRL		0x0f0U
#define SCHED_IDLE_MASK		0x0f4U
#define SCHED_IRQ_CFG0		0x108U
#define SCHED_IRQ_CFG1		0x10cU
#define SCHED_Q_CREDIT(i)	(0x110U + (i) * 4U)	/* i = 0..10 (11 regs = 0x10) */
#define SCHED_EVENT_RESET	0x158U
#define COMP_ACK		0x168U
#define COMP_STATUS		0x16cU
#define COMP_PAYLOAD_OFF	0x170U
#define SCHED_MODE		0x190U			/* 0x6 in dNPULibrary.dll */

#define SCHED_CTRL_RING_EN	(1U << 29)
#define SCHED_CTRL_RING_MASK	0x001fffffU
#define SCHED_EVENT_RESET_BIT	(1U << 12)

#define RPP_SCHE_DESC_SIZE	0xC0U
#define RPP_SCHE_CMD_MAGIC	0xfff1c105U
#define RPP_DEFAULT_DDR_BASE	0x00100000U	/* 1 MiB into device LPDDR */
#define RPP_SUBQ_EMPTY_STRIDE	0x00001000U

struct rpp_subq_cmd {
	uint32_t opcode;	/* 0xfff1c105 */
	uint32_t zero;		/* 0 */
	uint32_t head_addr;	/* DDR start of sub-queue desc */
	uint32_t head_reg;	/* 0x02080000 + q*4 */
	uint32_t tail_addr;	/* DDR end of sub-queue desc */
	uint32_t tail_reg;	/* 0x02080060 + q*4 */
	uint32_t kick_val;	/* 1 */
	uint32_t kick_reg;	/* 0x02080090 + q*4 */
};

struct rpp_sche_desc {
	uint32_t start_word;		/* +0x00: (graph_id << 8) | 0x01 */
	uint32_t pad0[7];		/* +0x04..+0x1F */
	struct rpp_subq_cmd subq[4];	/* +0x20..+0x9F */
	uint32_t end_word;		/* +0xA0: (end_id << 8) | (irq ? 0x22 : 0x02) */
	uint32_t pad1[7];		/* +0xA4..+0xBF */
};

_Static_assert(sizeof(struct rpp_subq_cmd) == 0x20, "rpp_subq_cmd size");
_Static_assert(sizeof(struct rpp_sche_desc) == RPP_SCHE_DESC_SIZE, "rpp_sche_desc size");

struct subq_spec {
	unsigned q;
	const char *path;
	uint32_t head_addr;
	uint32_t tail_addr;
};

static inline uint32_t rd32(const volatile uint8_t *base, uint32_t off)
{
	return *(const volatile uint32_t *)(base + off);
}

static inline void wr32(volatile uint8_t *base, uint32_t off, uint32_t val)
{
	*(volatile uint32_t *)(base + off) = val;
}

static uint64_t now_us(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000ULL + (uint64_t)ts.tv_nsec / 1000ULL;
}

static void dump_desc(const struct rpp_sche_desc *d)
{
	const uint32_t *w = (const uint32_t *)d;
	printf("sche_desc (192 bytes / 0xC0):\n");
	for (unsigned i = 0; i < RPP_SCHE_DESC_SIZE / 4; i += 4) {
		printf("  +0x%02x: %08x %08x %08x %08x\n",
		       i * 4, w[i], w[i + 1], w[i + 2], w[i + 3]);
	}
}

static int dma_write_buf(int fd, const void *buf, size_t len, uint64_t dev_addr)
{
	void *aligned = NULL;
	size_t alloc_len = (len + 4095U) & ~4095U;
	struct rpp_dma_xfer x = RPP_DMA_XFER_INIT;

	if (posix_memalign(&aligned, 4096, alloc_len) != 0) {
		fprintf(stderr, "posix_memalign(%zu) failed\n", alloc_len);
		return -1;
	}
	memset(aligned, 0, alloc_len);
	memcpy(aligned, buf, len);

	x.size = (uint32_t)len;
	x.host_addr = (uintptr_t)aligned;
	x.mem_size = alloc_len;
	x.dev_addr = dev_addr;

	int rc = ioctl(fd, RPP_IOCTL_DMA_WRITE_ZC, &x);
	if (rc < 0)
		perror("RPP_IOCTL_DMA_WRITE_ZC");
	free(aligned);
	return rc;
}

static int load_subq_file(int fd, struct subq_spec *s, uint32_t *cursor)
{
	struct stat st;
	int f = open(s->path, O_RDONLY);
	if (f < 0) {
		perror(s->path);
		return -1;
	}
	if (fstat(f, &st) < 0 || st.st_size <= 0) {
		fprintf(stderr, "%s: invalid file size\n", s->path);
		close(f);
		return -1;
	}
	size_t len = (size_t)st.st_size;
	void *buf = malloc(len);
	if (!buf) {
		close(f);
		return -1;
	}
	if (read(f, buf, len) != (ssize_t)len) {
		perror("read");
		free(buf);
		close(f);
		return -1;
	}
	close(f);

	s->head_addr = *cursor;
	s->tail_addr = *cursor + (uint32_t)len;
	*cursor = (*cursor + (uint32_t)len + 0xFFFU) & ~0xFFFU;

	printf("DMA upload sub-queue q=%u (%s, %zu bytes) -> DDR 0x%08x..0x%08x\n",
	       s->q, s->path, len, s->head_addr, s->tail_addr);
	int rc = dma_write_buf(fd, buf, len, s->head_addr);
	free(buf);
	return rc;
}

static void usage(const char *prog)
{
	fprintf(stderr,
		"Usage: %s [options]\n"
		"  -d <dev>        Device path (default: /dev/rpp0)\n"
		"  --ddr <hex>     DDR base address for sche_desc (default: 0x00100000)\n"
		"  --id <n>        Graph/end ID in sche_desc header/end (default: 1)\n"
		"  --no-irq        Use end_word 0x02 instead of 0x22 (no completion IRQ)\n"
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
	uint32_t graph_id = 1;
	bool want_irq = true;
	bool dry_run = false;
	bool subq_test = false;
	int timeout_ms = 2000;
	struct subq_spec specs[4];
	unsigned nspecs = 0;

	memset(specs, 0, sizeof(specs));

	for (int i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-d") && i + 1 < argc) {
			dev = argv[++i];
		} else if (!strcmp(argv[i], "--ddr") && i + 1 < argc) {
			ddr_base = (uint32_t)strtoul(argv[++i], NULL, 0);
		} else if (!strcmp(argv[i], "--id") && i + 1 < argc) {
			graph_id = (uint32_t)strtoul(argv[++i], NULL, 0);
		} else if (!strcmp(argv[i], "--no-irq")) {
			want_irq = false;
		} else if (!strcmp(argv[i], "--dry-run")) {
			dry_run = true;
		} else if (!strcmp(argv[i], "--subq-test")) {
			subq_test = true;
		} else if (!strcmp(argv[i], "--timeout") && i + 1 < argc) {
			timeout_ms = atoi(argv[++i]);
		} else if (!strcmp(argv[i], "--subq") && i + 1 < argc) {
			if (nspecs >= 4) {
				fprintf(stderr, "At most 4 --subq entries supported\n");
				return 1;
			}
			char *arg = argv[++i];
			char *colon = strchr(arg, ':');
			if (!colon) {
				fprintf(stderr, "Invalid --subq '%s' (expected q:file)\n", arg);
				return 1;
			}
			*colon = '\0';
			specs[nspecs].q = (unsigned)strtoul(arg, NULL, 0);
			specs[nspecs].path = colon + 1;
			if (specs[nspecs].q >= 10) {
				fprintf(stderr, "Queue index must be 0..9\n");
				return 1;
			}
			nspecs++;
		} else {
			usage(argv[0]);
			return 1;
		}
	}

	/* Build default empty sub-queue addresses (head == tail) */
	uint32_t ddr_cursor = (ddr_base + 0x1000U) & ~0xFFFU;
	struct rpp_sche_desc desc;
	memset(&desc, 0, sizeof(desc));
	desc.start_word = (graph_id << 8) | 0x01U;
	desc.end_word = (graph_id << 8) | (want_irq ? 0x22U : 0x02U);

	if (dry_run) {
		for (unsigned k = 0; k < 4; k++) {
			unsigned q = (k < nspecs) ? specs[k].q : (k + 2);
			uint32_t empty_addr = ddr_cursor + q * RPP_SUBQ_EMPTY_STRIDE;
			desc.subq[k].opcode = RPP_SCHE_CMD_MAGIC;
			desc.subq[k].head_addr = empty_addr;
			desc.subq[k].head_reg = RPP_SCHED_DEV_BASE + Q_HEAD_BASE(q);
			desc.subq[k].tail_addr = empty_addr;
			desc.subq[k].tail_reg = RPP_SCHED_DEV_BASE + Q_TAIL(q);
			desc.subq[k].kick_val = 1;
			desc.subq[k].kick_reg = RPP_SCHED_DEV_BASE + Q_START(q);
		}
		printf("[dry-run] DDR desc_start=0x%08x desc_end=0x%08x\n",
		       ddr_base, ddr_base + RPP_SCHE_DESC_SIZE);
		dump_desc(&desc);
		printf("[dry-run] Queue 1 MMIO sequence:\n"
		       "  1. Q_HEAD_BASE[1] (0x02080004) <- 0x%08x\n"
		       "  2. Q_TAIL[1]      (0x02080064) <- 0x%08x\n"
		       "  3. Q_START[1]     (0x02080094) <- 0x00000001\n"
		       "  4. Q_TAIL[1]      (0x02080064) <- 0x%08x\n"
		       "  5. Q_UPDATE[1]    (0x020800c4) <- 0x00000001\n",
		       ddr_base, ddr_base, ddr_base + RPP_SCHE_DESC_SIZE);
		return 0;
	}

	int fd = open(dev, O_RDWR);
	if (fd < 0) {
		perror(dev);
		return 1;
	}

	if (ioctl(fd, RPP_IOCTL_PING) < 0) {
		perror("RPP_IOCTL_PING");
		close(fd);
		return 1;
	}
	(void)ioctl(fd, RPP_IOCTL_ACQUIRE);

	/* Upload any provided sub-queue files (or built-in Q2 self-test) */
	if (subq_test && nspecs == 0) {
		uint32_t q2_desc[16];
		memset(q2_desc, 0, sizeof(q2_desc));
		q2_desc[0] = (2U << 8) | 0x01U;		/* +0x00: START event 2 */
		q2_desc[8] = (2U << 8) | 0x02U;		/* +0x20: END event 2 (no IRQ) */
		specs[0].q = 2;
		specs[0].head_addr = ddr_cursor;
		specs[0].tail_addr = ddr_cursor + sizeof(q2_desc);
		ddr_cursor += 0x1000U;
		nspecs = 1;
		printf("DMA upload built-in Q2 sub-queue (64 B) -> DDR 0x%08x..0x%08x\n",
		       specs[0].head_addr, specs[0].tail_addr);
		if (dma_write_buf(fd, q2_desc, sizeof(q2_desc), specs[0].head_addr) < 0) {
			ioctl(fd, RPP_IOCTL_RELEASE);
			close(fd);
			return 1;
		}
	} else {
		for (unsigned k = 0; k < nspecs; k++) {
			if (load_subq_file(fd, &specs[k], &ddr_cursor) < 0) {
				ioctl(fd, RPP_IOCTL_RELEASE);
				close(fd);
				return 1;
			}
		}
	}

	/* Populate 4 x 0xfff1c105 sub-queue kick blocks */
	for (unsigned k = 0; k < 4; k++) {
		unsigned q;
		uint32_t h, t;
		if (k < nspecs) {
			q = specs[k].q;
			h = specs[k].head_addr;
			t = specs[k].tail_addr;
		} else {
			q = k + 2;
			h = ddr_cursor + q * RPP_SUBQ_EMPTY_STRIDE;
			t = h;
		}
		desc.subq[k].opcode = RPP_SCHE_CMD_MAGIC;
		desc.subq[k].head_addr = h;
		desc.subq[k].head_reg = RPP_SCHED_DEV_BASE + Q_HEAD_BASE(q);
		desc.subq[k].tail_addr = t;
		desc.subq[k].tail_reg = RPP_SCHED_DEV_BASE + Q_TAIL(q);
		desc.subq[k].kick_val = 1;
		desc.subq[k].kick_reg = RPP_SCHED_DEV_BASE + Q_START(q);
	}

	dump_desc(&desc);

	/* Upload 192-byte master sche_desc to device DDR */
	if (dma_write_buf(fd, &desc, sizeof(desc), ddr_base) < 0) {
		ioctl(fd, RPP_IOCTL_RELEASE);
		close(fd);
		return 1;
	}

	/* Map BAR2 (slot 1) */
	struct rpp_bar_map bar = { .bar_index = 1 };
	if (ioctl(fd, RPP_IOCTL_MAP_BAR, &bar) < 0) {
		perror("RPP_IOCTL_MAP_BAR(BAR2)");
		ioctl(fd, RPP_IOCTL_RELEASE);
		close(fd);
		return 1;
	}
	uint32_t sched_off = (bar.length == RPP_SMALL_BAR_LEN) ?
			     RPP_SCHED_SMALL_OFF : RPP_SCHED_NORM_OFF;
	void *map = mmap(NULL, bar.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd,
			 (off_t)1ULL << RPP_MMAP_SLOT_SHIFT);
	if (map == MAP_FAILED) {
		perror("mmap(BAR2)");
		ioctl(fd, RPP_IOCTL_RELEASE);
		close(fd);
		return 1;
	}
	volatile uint8_t *sched = (volatile uint8_t *)map + sched_off;
	if (rd32(sched, SCHED_IDLE_MASK) == 0xffffffffU) {
		fprintf(stderr, "%s: BAR2+0x%x returned 0xffffffff (device/AXI unreachable), aborting\n",
			dev, sched_off + SCHED_IDLE_MASK);
		munmap(map, bar.length);
		(void)ioctl(fd, RPP_IOCTL_UNMAP_BAR, &bar);
		(void)ioctl(fd, RPP_IOCTL_RELEASE);
		close(fd);
		return 1;
	}

	/* Register eventfd for Vector-1 completion message */
	int efd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
	struct rpp_event_reg ev = { .eventfd = efd, .index = RPP_EVENT_MPU_MSG };
	bool ev_ok = (efd >= 0 && ioctl(fd, RPP_IOCTL_REG_EVENT, &ev) == 0);

	/* Drain any stale messages */
	struct rpp_msg msg;
	while (ioctl(fd, RPP_IOCTL_GET_MSG, &msg) == 0)
		;

	uint32_t desc_end = ddr_base + RPP_SCHE_DESC_SIZE;

	/* Full scheduler init from dNPULibrary.dll (0x18022a526..0x18022a65d) */
	wr32(sched, SCHED_IRQ_CFG0, 0);
	wr32(sched, SCHED_IRQ_CFG1, 0);
	wr32(sched, SCHED_MODE, 6);
	for (unsigned i = 0; i < 11; i++)
		wr32(sched, SCHED_Q_CREDIT(i), 0x10);

	uint32_t ctrl = rd32(sched, SCHED_CTRL);
	uint32_t ring_sz = ctrl & SCHED_CTRL_RING_MASK;
	if (!ring_sz)
		ring_sz = 0x00100000U;
	wr32(sched, SCHED_CTRL, ring_sz | SCHED_CTRL_RING_EN);

	/* Pre-arm queues 0..9 at empty addresses */
	for (unsigned q = 0; q < 10; q++) {
		uint32_t qaddr = ddr_cursor + q * RPP_SUBQ_EMPTY_STRIDE;
		wr32(sched, Q_HEAD_BASE(q), qaddr);
		wr32(sched, Q_TAIL(q), qaddr);
		wr32(sched, Q_START(q), 1);
	}

	/* Reset hardware event latches (0x180227240: 0x02080158) */
	wr32(sched, SCHED_EVENT_RESET, SCHED_EVENT_RESET_BIT | (graph_id & 0xfffU));
	if (subq_test)
		wr32(sched, SCHED_EVENT_RESET, SCHED_EVENT_RESET_BIT | 2U);

	uint64_t t0 = now_us();

	/* Step A: Arm Queue 1 at desc_start */
	wr32(sched, Q_HEAD_BASE(1), ddr_base);
	wr32(sched, Q_TAIL(1), ddr_base);
	wr32(sched, Q_START(1), 1);

	/* Step B: Advance Queue 1 tail to desc_end & kick */
	uint32_t cur_before = rd32(sched, Q_CUR_HEAD(1));
	wr32(sched, Q_TAIL(1), desc_end);
	wr32(sched, Q_UPDATE(1), 1);

	printf("Kicked Queue 1: head=0x%08x -> tail=0x%08x (cur_before=0x%08x)\n",
	       ddr_base, desc_end, cur_before);

	/* Wait for completion via eventfd + poll Q_CUR_HEAD[1] / COMP_PAYLOAD_OFF */
	uint64_t deadline = t0 + (uint64_t)timeout_ms * 1000ULL;
	uint32_t expect_comp_off = ddr_base + 0xA0U;
	bool got_irq = false;
	bool cur_done = false;
	bool comp_latched = false;

	while (now_us() < deadline) {
		uint32_t cur = rd32(sched, Q_CUR_HEAD(1));
		uint32_t idle = rd32(sched, SCHED_IDLE_MASK);
		uint32_t comp_st = rd32(sched, COMP_STATUS);
		uint32_t comp_off = rd32(sched, COMP_PAYLOAD_OFF);

		if (cur == desc_end && ((idle >> 1) & 1U))
			cur_done = true;
		if (comp_st != 0 && comp_off == expect_comp_off)
			comp_latched = true;

		if (ev_ok) {
			struct pollfd pfd = { .fd = efd, .events = POLLIN };
			if (poll(&pfd, 1, (cur_done || comp_latched) ? 1 : 0) > 0) {
				uint64_t cnt;
				if (read(efd, &cnt, sizeof(cnt)) == sizeof(cnt))
					got_irq = true;
			}
		}

		if (got_irq || (cur_done && (!want_irq || comp_latched)))
			break;
		usleep(50);
	}

	uint64_t dt_us = now_us() - t0;
	uint32_t cur_after = rd32(sched, Q_CUR_HEAD(1));
	uint32_t idle_after = rd32(sched, SCHED_IDLE_MASK);
	uint32_t comp_st_after = rd32(sched, COMP_STATUS);
	uint32_t comp_off_after = rd32(sched, COMP_PAYLOAD_OFF);

	printf("Result after %" PRIu64 " us: cur_head=0x%08x (expect 0x%08x) idle_mask=0x%03x "
	       "comp_status=0x%08x comp_off=0x%08x irq=%d\n",
	       dt_us, cur_after, desc_end, idle_after & 0x3ffU,
	       comp_st_after, comp_off_after, got_irq ? 1 : 0);

	if (comp_latched && !got_irq)
		wr32(sched, COMP_ACK, 1);

	while (ioctl(fd, RPP_IOCTL_GET_MSG, &msg) == 0) {
		printf("  MPU/Comp MSG: status=0x%08x payload_off=0x%08x payload[0..3]=%08x %08x %08x %08x\n",
		       msg.status, msg.payload_off,
		       msg.payload[0], msg.payload[1], msg.payload[2], msg.payload[3]);
	}

	if (ev_ok)
		(void)ioctl(fd, RPP_IOCTL_UNREG_EVENT, &ev);
	if (efd >= 0)
		close(efd);
	munmap(map, bar.length);
	(void)ioctl(fd, RPP_IOCTL_UNMAP_BAR, &bar);
	(void)ioctl(fd, RPP_IOCTL_RELEASE);
	close(fd);

	return (cur_done || got_irq) ? 0 : 1;
}
