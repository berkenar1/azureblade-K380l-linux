/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_cli - Unified Linux CLI for AzurEngine / AzureBlade NPU (built on librpp)
 *
 * Subcommands:
 *   info                     Device, power/freq, SoC core/CDMA, and 10-queue status
 *   power <active|sleep>     Set MPU power state (0=active, 1=sleep)
 *   freq <hex>               Set MPU DVFS frequency parameter (e.g. 0x1d)
 *   memtest                  Probe physical LPDDR capacity (up to 8 GiB) + eDMA MB/s
 *   run <graph.bin>          Load and execute a compiled RPP TLV graph
 */
#include <fcntl.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "../lib/rpp.h"
#include "../lib/rpp_runtime.h"
#include "../lib/rpp_llm.h"
#include <errno.h>

static uint64_t now_us(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000ULL + (uint64_t)ts.tv_nsec / 1000ULL;
}

static int cmd_info(struct rpp_ctx *ctx, const char *dev)
{
	struct rpp_dev_info info;
	struct rpp_sched_snapshot st;

	if (rpp_get_info(ctx, &info) < 0 || rpp_sched_status(ctx, &st) < 0) {
		perror("rpp_get_info/status");
		return 1;
	}

	printf("AzurEngine / AzureBlade NPU (%s)\n", dev);
	printf("  PCIe BDF   : %s (%s BAR)\n", info.bdf, info.small_bar ? "Small" : "Normal");
	printf("  BARs       : BAR0=%" PRIu64 " MiB  BAR2=%" PRIu64 " KiB (@ 0x%" PRIx64 ")  BAR4=%" PRIu64 " KiB\n",
	       info.bar0_size >> 20, info.bar2_size >> 10, info.bar2_phys, info.bar4_size >> 10);
	printf("  eDMA       : %u wr / %u rd channels   ready_flags=0x%x\n",
	       info.wr_chans, info.rd_chans, info.ready_flags);
	printf("  Power/Freq : power=%u (%s)  freq_param=0x%x\n",
	       info.power_state, info.power_state ? "SLEEP" : "ACTIVE", info.freq_param);
	if (st.soc_valid)
		printf("  SoC Status : CORE_BUSY=0x%x (%s)  CDMA_IDLE=0x%02x (%s)\n",
		       st.core_busy, st.core_busy ? "BUSY" : "idle",
		       st.cdma_idle, st.cdma_idle == 0xff ? "all idle" : "busy");
	printf("  Scheduler  : CTRL=0x%08x IDLE_MASK=0x%08x COMP_STATUS=0x%08x COMP_OFF=0x%08x\n",
	       st.ctrl, st.idle_mask, st.comp_status, st.comp_payload_off);
	return 0;
}

static int cmd_memtest(struct rpp_ctx *ctx)
{
	/*
	 * Probe physical LPDDR capacity at power-of-two boundaries using a 4 KiB
	 * pattern + alias check against offset 0x00100000 (detects address wrap).
	 */
	static const uint64_t probes[] = {
		128ULL << 20,
		512ULL << 20,
		1ULL << 30,
		2ULL << 30,
		4ULL << 30,
		6ULL << 30,
		(8ULL << 30) - 0x100000ULL,
	};
	const uint64_t base_ref = 0x00100000ULL;
	uint32_t ref_pat[1024], probe_pat[1024], rb[1024], ref_rb[1024];
	uint64_t max_ok = 0;

	for (unsigned i = 0; i < 1024; i++)
		ref_pat[i] = 0xcafe0000U | i;
	if (rpp_dma_write(ctx, ref_pat, sizeof(ref_pat), base_ref) < 0) {
		perror("rpp_dma_write(ref)");
		return 1;
	}

	printf("LPDDR Capacity Probe:\n");
	for (unsigned k = 0; k < sizeof(probes) / sizeof(probes[0]); k++) {
		uint64_t addr = probes[k] - 0x1000ULL;
		for (unsigned i = 0; i < 1024; i++)
			probe_pat[i] = (0x5a000000U | (k << 16) | i);
		memset(rb, 0, sizeof(rb));
		memset(ref_rb, 0, sizeof(ref_rb));

		if (rpp_dma_write(ctx, probe_pat, sizeof(probe_pat), addr) < 0 ||
		    rpp_dma_read(ctx, rb, sizeof(rb), addr) < 0 ||
		    rpp_dma_read(ctx, ref_rb, sizeof(ref_rb), base_ref) < 0) {
			printf("  @ %4" PRIu64 " MiB (0x%09" PRIx64 "): DMA ERROR\n",
			       probes[k] >> 20, addr);
			break;
		}
		bool data_ok = (memcmp(rb, probe_pat, sizeof(rb)) == 0);
		bool no_alias = (memcmp(ref_rb, ref_pat, sizeof(ref_rb)) == 0);
		printf("  @ %4" PRIu64 " MiB (0x%09" PRIx64 "): %s%s\n",
		       probes[k] >> 20, addr,
		       data_ok ? "OK" : "MISMATCH",
		       no_alias ? "" : " (ALIAS/WRAP!)");
		if (data_ok && no_alias)
			max_ok = probes[k];
		else
			break;
	}
	printf("Detected usable LPDDR: >= %" PRIu64 " MiB (%.1f GiB)\n",
	       max_ok >> 20, (double)max_ok / (1024.0 * 1024.0 * 1024.0));

	/* 4 MiB H2D / D2H eDMA throughput benchmark (2 MiB aligned for THP coalescing) */
	const size_t bench_sz = 4U * 1024U * 1024U;
	uint8_t *tx = NULL, *rx = NULL;
	if (posix_memalign((void **)&tx, 2U << 20, bench_sz) != 0 ||
	    posix_memalign((void **)&rx, 2U << 20, bench_sz) != 0) {
		free(tx);
		free(rx);
		return 1;
	}
	for (size_t i = 0; i < bench_sz; i++)
		tx[i] = (uint8_t)((i * 31U) ^ 0x5aU);

	uint64_t t0 = now_us();
	int rc1 = rpp_dma_write(ctx, tx, bench_sz, 0x00200000ULL);
	uint64_t t1 = now_us();
	int rc2 = rpp_dma_read(ctx, rx, bench_sz, 0x00200000ULL);
	uint64_t t2 = now_us();

	if (rc1 == 0 && rc2 == 0 && memcmp(tx, rx, bench_sz) == 0) {
		double h2d_mbs = (double)bench_sz / ((double)(t1 - t0 ? t1 - t0 : 1));
		double d2h_mbs = (double)bench_sz / ((double)(t2 - t1 ? t2 - t1 : 1));
		printf("eDMA 4 MiB Benchmark : H2D %.1f MB/s (%" PRIu64 " us)  D2H %.1f MB/s (%" PRIu64 " us) [OK]\n",
		       h2d_mbs, t1 - t0, d2h_mbs, t2 - t1);
	} else {
		fprintf(stderr, "eDMA 4 MiB Benchmark FAILED\n");
		free(tx);
		free(rx);
		return 1;
	}
	free(tx);
	free(rx);
	return 0;
}

static int cmd_run(struct rpp_ctx *ctx, const char *path)
{
	struct stat st;
	int f = open(path, O_RDONLY);
	if (f < 0) {
		perror(path);
		return 1;
	}
	if (fstat(f, &st) < 0 || st.st_size <= 0) {
		close(f);
		return 1;
	}
	size_t len = (size_t)st.st_size;
	void *buf = malloc(len);
	if (!buf || read(f, buf, len) != (ssize_t)len) {
		perror("read");
		free(buf);
		close(f);
		return 1;
	}
	close(f);

	struct rpp_graph g;
	int rc = rpp_graph_load(ctx, buf, len, &g);
	free(buf);
	if (rc < 0) {
		perror("rpp_graph_load");
		return 1;
	}
	printf("Loaded %s: %u sections (%" PRIu64 " B), %u subq, %u in / %u out tensors\n",
	       path, g.sections_loaded, g.total_dma_bytes, g.num_subq, g.num_inputs, g.num_outputs);

	if (rpp_sched_init(ctx, 0x00104000U) < 0) {
		perror("rpp_sched_init");
		return 1;
	}
	struct rpp_exec_result res;
	rc = rpp_graph_exec(ctx, &g, 0x00100000U, 0x00104000U, true, 2000, &res);
	printf("Exec %" PRIu64 " us: cur_head=0x%08x idle=0x%03x comp=0x%08x\n",
	       res.elapsed_us, res.cur_head_after, res.idle_mask, res.comp_status);
	return rc == 0 ? 0 : 1;
}

static int cmd_bench(struct rpp_ctx *ctx, unsigned iters)
{
	const uint32_t ring_base = 0x00100000U;
	const uint32_t q2_ddr = 0x00110000U;
	const uint32_t empty_ring = 0x00120000U;
	struct rpp_ring ring;
	uint32_t q2_desc[16];

	if (iters == 0 || iters > 64)
		iters = 16;

	memset(q2_desc, 0, sizeof(q2_desc));
	q2_desc[0] = (2U << 8) | 0x01U;
	q2_desc[8] = (2U << 8) | 0x02U;
	if (rpp_dma_write(ctx, q2_desc, sizeof(q2_desc), q2_ddr) < 0) {
		perror("rpp_dma_write(Q2)");
		return 1;
	}
	if (rpp_ring_init(ctx, &ring, ring_base, iters, empty_ring) < 0) {
		perror("rpp_ring_init");
		return 1;
	}

	struct rpp_subq_entry subq[4];
	subq[0].queue = 2;
	subq[0].head_addr = q2_ddr;
	subq[0].tail_addr = q2_ddr + sizeof(q2_desc);
	for (unsigned k = 1; k < 4; k++) {
		unsigned q = k + 2;
		uint32_t addr = empty_ring + q * 0x1000U;
		subq[k].queue = (uint8_t)q;
		subq[k].head_addr = addr;
		subq[k].tail_addr = addr;
	}

	struct rpp_sche_desc desc;
	rpp_sche_desc_build(&desc, 1, subq, true);

	uint64_t total_us = 0, min_us = UINT64_MAX, max_us = 0;
	for (unsigned i = 0; i < iters; i++) {
		struct rpp_exec_result res;
		rpp_sched_reset_event(ctx, 2);
		if (rpp_ring_submit(ctx, &ring, &desc, 1000, &res) < 0) {
			fprintf(stderr, "bench iter %u failed (cur=0x%08x)\n", i, res.cur_head_after);
			return 1;
		}
		total_us += res.elapsed_us;
		if (res.elapsed_us < min_us)
			min_us = res.elapsed_us;
		if (res.elapsed_us > max_us)
			max_us = res.elapsed_us;
	}
	double avg_us = (double)total_us / (double)iters;
	double ops_s = avg_us > 0.0 ? 1000000.0 / avg_us : 0.0;
	printf("Queue 1->2 Pipelined Bench (%u ops): avg %.1f us (min %" PRIu64 " us, max %" PRIu64 " us) -> %.0f ops/s [OK]\n",
	       iters, avg_us, min_us, max_us, ops_s);
	return 0;
}

static size_t build_stage_blob(uint8_t *out, uint32_t q2_ddr, uint16_t ev_id)
{
	size_t pos = 0;
	uint32_t qmap[3] = { 2U, 64U, q2_ddr };
	struct rpp_graph_section_hdr h1 = {
		.content_type = RPP_SEC_QUEUE_MAP,
		.length = sizeof(qmap),
		.dev_addr = 0,
	};
	memcpy(out + pos, &h1, sizeof(h1)); pos += sizeof(h1);
	memcpy(out + pos, qmap, sizeof(qmap)); pos += sizeof(qmap);

	uint32_t q2_desc[16];
	memset(q2_desc, 0, sizeof(q2_desc));
	q2_desc[0] = ((uint32_t)ev_id << 8) | 0x01U;
	q2_desc[8] = ((uint32_t)ev_id << 8) | 0x02U;
	struct rpp_graph_section_hdr h2 = {
		.content_type = RPP_SEC_SCHE_DESC,
		.length = sizeof(q2_desc),
		.dev_addr = q2_ddr,
	};
	memcpy(out + pos, &h2, sizeof(h2)); pos += sizeof(h2);
	memcpy(out + pos, q2_desc, sizeof(q2_desc)); pos += sizeof(q2_desc);
	return pos;
}

static int cmd_pipeline_test(struct rpp_ctx *ctx)
{
	struct rpp_runtime rt;
	uint8_t b_top[256], b_mid[256], b_bot[256];
	size_t l_top = build_stage_blob(b_top, 0x00130000U, 10);
	size_t l_mid = build_stage_blob(b_mid, 0x00131000U, 11);
	size_t l_bot = build_stage_blob(b_bot, 0x00132000U, 12);

	if (rpp_rt_init(&rt, ctx, 0x00100000U, 16, 0x00120000U, true) < 0) {
		perror("rpp_rt_init");
		return 1;
	}
	if (rpp_rt_register_graph(&rt, "top", b_top, l_top, RPP_LOAD_UNIQ) < 0 ||
	    rpp_rt_register_graph(&rt, "mid0", b_mid, l_mid, RPP_LOAD_UNIQ) < 0 ||
	    rpp_rt_register_graph(&rt, "bot", b_bot, l_bot, RPP_LOAD_UNIQ) < 0) {
		perror("rpp_rt_register_graph");
		rpp_rt_destroy(&rt);
		return 1;
	}
	/* Verify DDR overlap protection rejects duplicate DDR range */
	if (rpp_rt_register_graph(&rt, "dup", b_mid, l_mid, RPP_LOAD_UNIQ) == 0 ||
	    errno != EADDRINUSE) {
		fprintf(stderr, "pipeline-test: overlap check failed!\n");
		rpp_rt_destroy(&rt);
		return 1;
	}

	const char *stages[] = { "top", "mid0", "bot" };
	uint64_t total_us = 0;
	if (rpp_rt_exec_pipeline(&rt, stages, 3, true, 1000, &total_us) < 0) {
		perror("rpp_rt_exec_pipeline");
		rpp_rt_dump_diag(ctx, stderr);
		rpp_rt_destroy(&rt);
		return 1;
	}
	if (rpp_rt_wait_all_idle(ctx, 1000) < 0) {
		perror("rpp_rt_wait_all_idle");
		rpp_rt_destroy(&rt);
		return 1;
	}
	printf("Multi-Graph Pipeline (top->mid0->bot, overlap guard OK): %" PRIu64 " us [OK]\n",
	       total_us);
	rpp_rt_dump_diag(ctx, stdout);
	rpp_rt_destroy(&rt);
	return 0;
}

static int write_file_all(const char *path, const void *buf, size_t len)
{
	int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return -1;
	ssize_t n = write(fd, buf, len);
	close(fd);
	return (n == (ssize_t)len) ? 0 : -1;
}

static size_t build_llm_stage_blob(uint8_t *out, uint32_t q2_ddr, uint16_t ev_id,
				   const char *in_name, uint32_t in_ddr,
				   const char *out_name, uint32_t out_ddr)
{
	size_t pos = build_stage_blob(out, q2_ddr, ev_id);
	if (in_name) {
		struct rpp_tensor_desc td;
		memset(&td, 0, sizeof(td));
		snprintf(td.name, sizeof(td.name), "%s", in_name);
		td.dev_addr = in_ddr;
		td.byte_size = 64;
		struct rpp_graph_section_hdr h = {
			.content_type = RPP_SEC_IO_INPUT | 0x8U,
			.length = sizeof(td),
			.dev_addr = 0,
		};
		memcpy(out + pos, &h, sizeof(h)); pos += sizeof(h);
		memcpy(out + pos, &td, sizeof(td)); pos += sizeof(td);
	}
	if (out_name) {
		struct rpp_tensor_desc td;
		memset(&td, 0, sizeof(td));
		snprintf(td.name, sizeof(td.name), "%s", out_name);
		td.dev_addr = out_ddr;
		td.byte_size = 64;
		struct rpp_graph_section_hdr h = {
			.content_type = RPP_SEC_IO_OUTPUT | 0x8U,
			.length = sizeof(td),
			.dev_addr = 0,
		};
		memcpy(out + pos, &h, sizeof(h)); pos += sizeof(h);
		memcpy(out + pos, &td, sizeof(td)); pos += sizeof(td);
	}
	return pos;
}

static int cmd_llm_test(struct rpp_ctx *ctx)
{
	const char *root = "/tmp/rpp_llm_test";
	const uint32_t io_ddr = 0x00140000U;
	uint8_t b0[512], b1[512], b2[512];

	mkdir("/tmp", 0755);
	mkdir(root, 0755);
	mkdir("/tmp/rpp_llm_test/top0", 0755);
	mkdir("/tmp/rpp_llm_test/mid0", 0755);
	mkdir("/tmp/rpp_llm_test/bot0", 0755);

	size_t l0 = build_llm_stage_blob(b0, 0x00134000U, 20, "hidden_states.1", io_ddr, NULL, 0);
	size_t l1 = build_llm_stage_blob(b1, 0x00135000U, 21, NULL, 0, NULL, 0);
	size_t l2 = build_llm_stage_blob(b2, 0x00136000U, 22, NULL, 0, "logits", io_ddr);

	if (write_file_all("/tmp/rpp_llm_test/top0/graph_param_0", b0, l0) < 0 ||
	    write_file_all("/tmp/rpp_llm_test/mid0/graph_param_0", b1, l1) < 0 ||
	    write_file_all("/tmp/rpp_llm_test/bot0/graph_param_0", b2, l2) < 0) {
		perror("write synthetic llm model");
		return 1;
	}

	struct rpp_llm llm;
	if (rpp_llm_load_dir(&llm, ctx, root, RPP_LOAD_UNIQ) < 0) {
		perror("rpp_llm_load_dir");
		return 1;
	}

	uint32_t tx[16], rx[16];
	for (unsigned i = 0; i < 16; i++)
		tx[i] = 0x70ce0000U | i;
	memset(rx, 0, sizeof(rx));

	uint64_t step_us = 0;
	if (rpp_llm_step(&llm, tx, sizeof(tx), rx, sizeof(rx), 1000, &step_us) < 0 ||
	    memcmp(tx, rx, sizeof(tx)) != 0) {
		fprintf(stderr, "llm-test failed!\n");
		rpp_llm_destroy(&llm);
		return 1;
	}

	printf("LLM Orchestrator (%u stages, in='%s' out='%s'): step %" PRIu64 " us [OK]\n",
	       llm.num_stages, llm.input_tensor, llm.output_tensor, step_us);
	rpp_llm_destroy(&llm);
	return 0;
}

static void usage(const char *prog)
{
	fprintf(stderr,
		"Usage: %s [-d /dev/rpp0] <command> [args]\n"
		"Commands:\n"
		"  info                 Show device, power/freq, SoC, and scheduler status\n"
		"  power <active|sleep> Set MPU power state\n"
		"  freq <hex>           Set MPU frequency param (e.g. 0x1d)\n"
		"  memtest              Probe LPDDR size (up to 8 GiB) and eDMA bandwidth\n"
		"  bench [N]            Run N pipelined Q1->Q2 hardware dispatches (default 16)\n"
		"  pipeline-test        Run 3-stage multi-graph runtime test + diag dump\n"
		"  llm-test             Run synthetic 3-stage LLM dir load + step test\n"
		"  run <graph.bin>      Load and execute a compiled RPP TLV graph\n",
		prog);
}

int main(int argc, char **argv)
{
	const char *dev = "/dev/rpp0";
	int argi = 1;

	if (argi + 1 < argc && !strcmp(argv[argi], "-d")) {
		dev = argv[argi + 1];
		argi += 2;
	}
	if (argi >= argc) {
		usage(argv[0]);
		return 1;
	}

	const char *cmd = argv[argi++];
	struct rpp_ctx *ctx = rpp_open(dev);
	if (!ctx) {
		perror(dev);
		return 1;
	}

	int rc = 0;
	if (!strcmp(cmd, "info")) {
		rc = cmd_info(ctx, dev);
	} else if (!strcmp(cmd, "power") && argi < argc) {
		uint32_t st = (!strcmp(argv[argi], "sleep") || !strcmp(argv[argi], "1"))
			      ? RPP_POWER_SLEEP : RPP_POWER_ACTIVE;
		if (rpp_set_power(ctx, st) < 0) {
			perror("rpp_set_power");
			rc = 1;
		} else {
			printf("power set to %s (%u)\n", st ? "SLEEP" : "ACTIVE", st);
		}
	} else if (!strcmp(cmd, "freq") && argi < argc) {
		uint32_t f = (uint32_t)strtoul(argv[argi], NULL, 0);
		if (rpp_set_freq(ctx, f) < 0) {
			perror("rpp_set_freq");
			rc = 1;
		} else {
			printf("freq_param set to 0x%x\n", f);
		}
	} else if (!strcmp(cmd, "memtest")) {
		rc = cmd_memtest(ctx);
	} else if (!strcmp(cmd, "bench")) {
		unsigned n = (argi < argc) ? (unsigned)strtoul(argv[argi], NULL, 0) : 16U;
		rc = cmd_bench(ctx, n);
	} else if (!strcmp(cmd, "pipeline-test")) {
		rc = cmd_pipeline_test(ctx);
	} else if (!strcmp(cmd, "llm-test")) {
		rc = cmd_llm_test(ctx);
	} else if (!strcmp(cmd, "run") && argi < argc) {
		rc = cmd_run(ctx, argv[argi]);
	} else {
		usage(argv[0]);
		rc = 1;
	}

	rpp_close(ctx);
	return rc;
}
