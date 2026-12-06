/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_runtime.c - High-level Multi-Graph Runtime & Pipeline Manager for librpp
 */
#define _GNU_SOURCE
#include "rpp_runtime.h"

#include <errno.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define RPP_SOC_CORE_PC0	0x1003004050ULL
#define RPP_SOC_CORE_PC1	0x1003004054ULL
#define RPP_SOC_CORE_CYC_HI	0x1003004070ULL
#define RPP_SOC_CORE_CYC_LO	0x1003004074ULL
#define RPP_SUBQ_EMPTY_STRIDE	0x00001000U

static uint64_t now_us(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000ULL + (uint64_t)ts.tv_nsec / 1000ULL;
}

static void scan_blob_ddr_bounds(const void *blob, size_t blob_len,
				 uint64_t *min_out, uint64_t *max_out)
{
	const uint8_t *p = (const uint8_t *)blob;
	size_t off = 0;
	uint64_t lo = UINT64_MAX, hi = 0;

	while (off + sizeof(struct rpp_graph_section_hdr) <= blob_len) {
		struct rpp_graph_section_hdr hdr;
		memcpy(&hdr, p + off, sizeof(hdr));
		size_t payload_off = off + sizeof(hdr);
		if (hdr.length > blob_len - payload_off)
			break;
		uint32_t type = hdr.content_type & RPP_SEC_TYPE_MASK;
		if ((type == RPP_SEC_CDMA_DATA || type == RPP_SEC_CDMA_DESC ||
		     type == RPP_SEC_KERN_PARA || type == RPP_SEC_KERN_FUNC ||
		     type == RPP_SEC_SCHE_DESC) && hdr.length > 0) {
			if (hdr.dev_addr < lo)
				lo = hdr.dev_addr;
			if (hdr.dev_addr + hdr.length > hi)
				hi = hdr.dev_addr + hdr.length;
		}
		off = payload_off + hdr.length;
	}
	*min_out = (lo == UINT64_MAX) ? 0 : lo;
	*max_out = hi;
}

int rpp_rt_init(struct rpp_runtime *rt, struct rpp_ctx *ctx,
		uint32_t ring_base_ddr, uint32_t ring_capacity,
		uint32_t empty_ring_base, bool check_overlap)
{
	if (!rt || !ctx) {
		errno = EINVAL;
		return -1;
	}
	memset(rt, 0, sizeof(*rt));
	rt->ctx = ctx;
	rt->empty_ring_base = empty_ring_base;
	rt->check_overlap = check_overlap;
	rt->last_shared_idx = -1;
	return rpp_ring_init(ctx, &rt->ring, ring_base_ddr, ring_capacity, empty_ring_base);
}

void rpp_rt_destroy(struct rpp_runtime *rt)
{
	if (!rt)
		return;
	for (unsigned i = 0; i < rt->num_graphs; i++) {
		free(rt->graphs[i].blob_copy);
		rt->graphs[i].blob_copy = NULL;
	}
	rt->num_graphs = 0;
}

struct rpp_rt_graph *rpp_rt_find(struct rpp_runtime *rt, const char *name)
{
	if (!rt || !name)
		return NULL;
	for (unsigned i = 0; i < rt->num_graphs; i++)
		if (strcmp(rt->graphs[i].name, name) == 0)
			return &rt->graphs[i];
	return NULL;
}

int rpp_rt_register_graph(struct rpp_runtime *rt, const char *name,
			  const void *blob, size_t blob_len,
			  enum rpp_load_mode mode)
{
	if (!rt || !name || !blob || blob_len == 0) {
		errno = EINVAL;
		return -1;
	}
	if (rt->num_graphs >= RPP_RT_MAX_GRAPHS) {
		errno = ENOSPC;
		return -1;
	}
	if (rpp_rt_find(rt, name)) {
		errno = EEXIST;
		return -1;
	}

	uint64_t lo = 0, hi = 0;
	scan_blob_ddr_bounds(blob, blob_len, &lo, &hi);

	/* Check DDR overlap against existing LOAD_UNIQ graphs if enabled */
	if (rt->check_overlap && mode == RPP_LOAD_UNIQ && hi > lo) {
		for (unsigned i = 0; i < rt->num_graphs; i++) {
			const struct rpp_rt_graph *o = &rt->graphs[i];
			if (o->mode == RPP_LOAD_UNIQ && o->ddr_max > o->ddr_min) {
				if (lo < o->ddr_max && o->ddr_min < hi) {
					errno = EADDRINUSE;
					return -1;
				}
			}
		}
	}

	struct rpp_rt_graph *slot = &rt->graphs[rt->num_graphs];
	memset(slot, 0, sizeof(*slot));
	snprintf(slot->name, sizeof(slot->name), "%s", name);
	slot->mode = mode;
	slot->status = RPP_GSTATUS_READ;
	slot->ddr_min = lo;
	slot->ddr_max = hi;

	if (mode == RPP_LOAD_SHAR) {
		slot->blob_copy = malloc(blob_len);
		if (!slot->blob_copy) {
			errno = ENOMEM;
			return -1;
		}
		memcpy(slot->blob_copy, blob, blob_len);
		slot->blob_len = blob_len;
	}

	if (rpp_graph_load(rt->ctx, blob, blob_len, &slot->graph) < 0) {
		free(slot->blob_copy);
		slot->blob_copy = NULL;
		return -1;
	}
	slot->status = RPP_GSTATUS_LOAD;
	if (mode == RPP_LOAD_SHAR)
		rt->last_shared_idx = (int)rt->num_graphs;
	rt->num_graphs++;
	return 0;
}

int rpp_rt_exec_graph(struct rpp_runtime *rt, const char *name,
		      bool want_irq, int timeout_ms, struct rpp_exec_result *res)
{
	struct rpp_rt_graph *slot = rpp_rt_find(rt, name);
	if (!slot) {
		errno = ENOENT;
		return -1;
	}
	int idx = (int)(slot - rt->graphs);

	/* LOAD_SHAR: reload into shared DDR arena if another shared graph ran */
	if (slot->mode == RPP_LOAD_SHAR && rt->last_shared_idx != idx) {
		if (!slot->blob_copy ||
		    rpp_graph_load(rt->ctx, slot->blob_copy, slot->blob_len, &slot->graph) < 0)
			return -1;
		slot->status = RPP_GSTATUS_LOAD;
		rt->last_shared_idx = idx;
	}

	struct rpp_subq_entry subq[4];
	for (unsigned k = 0; k < 4; k++) {
		if (k < slot->graph.num_subq) {
			subq[k] = slot->graph.subq[k];
		} else {
			unsigned q = k + 2;
			uint32_t addr = rt->empty_ring_base + q * RPP_SUBQ_EMPTY_STRIDE;
			subq[k].queue = (uint8_t)q;
			subq[k].head_addr = addr;
			subq[k].tail_addr = addr;
		}
	}

	struct rpp_sche_desc desc;
	rpp_sche_desc_build(&desc, slot->graph.end_event_id, subq, want_irq);
	desc.start_word = ((uint32_t)(slot->graph.start_event_id & 0xfffU) << 8) | 0x01U;

	slot->status = RPP_GSTATUS_EXEC;
	struct rpp_exec_result local_res;
	int rc = rpp_ring_submit(rt->ctx, &rt->ring, &desc, timeout_ms, &local_res);
	if (rc == 0) {
		slot->status = RPP_GSTATUS_POLL;
		slot->exec_count++;
		slot->total_exec_us += local_res.elapsed_us;
	}
	if (res)
		*res = local_res;
	return rc;
}

int rpp_rt_exec_pipeline(struct rpp_runtime *rt, const char *const *names,
			 unsigned count, bool want_irq, int timeout_ms,
			 uint64_t *total_us_out)
{
	uint64_t t0 = now_us();

	if (!rt || !names || count == 0) {
		errno = EINVAL;
		return -1;
	}
	for (unsigned i = 0; i < count; i++) {
		if (rpp_rt_exec_graph(rt, names[i], want_irq, timeout_ms, NULL) < 0)
			return -1;
	}
	if (total_us_out)
		*total_us_out = now_us() - t0;
	return 0;
}

int rpp_rt_wait_all_idle(struct rpp_ctx *ctx, int timeout_ms)
{
	uint64_t deadline = now_us() + (uint64_t)(timeout_ms > 0 ? timeout_ms : 2000) * 1000ULL;

	if (!ctx) {
		errno = EINVAL;
		return -1;
	}
	while (now_us() < deadline) {
		struct rpp_sched_snapshot st;
		if (rpp_sched_status(ctx, &st) < 0)
			return -1;
		bool sched_idle = (st.idle_mask & 0x3ffU) == 0x3ffU;
		bool soc_idle = !st.soc_valid || (st.core_busy == 0 && st.cdma_idle == 0xffU);
		if (sched_idle && soc_idle)
			return 0;
		usleep(100);
	}
	errno = ETIMEDOUT;
	return -1;
}

int rpp_rt_read_core_cycles(struct rpp_ctx *ctx, uint64_t *cycles_out)
{
	uint32_t hi = 0, lo = 0;

	if (!ctx || !cycles_out) {
		errno = EINVAL;
		return -1;
	}
	if (rpp_soc_read32(ctx, RPP_SOC_CORE_CYC_LO, &lo) < 0 ||
	    rpp_soc_read32(ctx, RPP_SOC_CORE_CYC_HI, &hi) < 0)
		return -1;
	*cycles_out = ((uint64_t)hi << 32) | (uint64_t)lo;
	return 0;
}

void rpp_rt_dump_diag(struct rpp_ctx *ctx, FILE *fp)
{
	struct rpp_sched_snapshot st;
	uint32_t pc0 = 0, pc1 = 0;
	uint64_t cycles = 0;

	if (!ctx)
		return;
	if (!fp)
		fp = stderr;
	if (rpp_sched_status(ctx, &st) < 0) {
		fprintf(fp, "[rpp_diag] rpp_sched_status failed\n");
		return;
	}
	fprintf(fp, "[rpp_diag] CTRL=0x%08x IDLE=0x%08x COMP_ST=0x%08x COMP_OFF=0x%08x\n",
		st.ctrl, st.idle_mask, st.comp_status, st.comp_payload_off);
	if (st.soc_valid)
		fprintf(fp, "[rpp_diag] CORE_BUSY=0x%x CDMA_IDLE=0x%02x", st.core_busy, st.cdma_idle);
	if (rpp_soc_read32(ctx, RPP_SOC_CORE_PC0, &pc0) == 0 &&
	    rpp_soc_read32(ctx, RPP_SOC_CORE_PC1, &pc1) == 0)
		fprintf(fp, " PC0=0x%08x PC1=0x%08x", pc0, pc1);
	if (rpp_rt_read_core_cycles(ctx, &cycles) == 0)
		fprintf(fp, " CYCLES=%" PRIu64, cycles);
	fprintf(fp, "\n");
}
