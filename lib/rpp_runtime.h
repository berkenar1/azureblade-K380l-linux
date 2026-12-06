/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_runtime.h - High-level Multi-Graph Runtime & Pipeline Manager for librpp
 *
 * Linux port of the graph_loader / graph_run.c / graphContext runtime layer
 * from dNPULibrary.dll (HARDWARE_INTERFACE.md §21-§23):
 *   - Named multi-graph registry with LOAD_UNIQ vs LOAD_SHAR residency
 *   - DDR overlap / bounds verification (8 GiB LPDDR)
 *   - Pipelined multi-graph execution (top -> mid0..N -> bot) over rpp_ring
 *   - Hardware idle drain (graphPollWithMS: SCHED + CORE + CDMA)
 *   - Full diagnostic dump (graphDumpQueues + Core PC / 64-bit cycle counter)
 */
#ifndef _LIBRPP_RUNTIME_H_
#define _LIBRPP_RUNTIME_H_

#include "rpp.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RPP_RT_MAX_GRAPHS	64
#define RPP_RT_NAME_LEN		64

/* Graph lifecycle states (matches graph_run.c, HARDWARE_INTERFACE.md §21.3) */
enum rpp_graph_status {
	RPP_GSTATUS_NULL = 0,
	RPP_GSTATUS_READ = 1,
	RPP_GSTATUS_LOAD = 2,
	RPP_GSTATUS_EXEC = 3,
	RPP_GSTATUS_POLL = 4,
};

/* DDR residency policy (matches graph_run.c LOAD_UNIQ / LOAD_SHAR) */
enum rpp_load_mode {
	RPP_LOAD_UNIQ = 0,	/* dedicated DDR range; skip reload on re-exec */
	RPP_LOAD_SHAR = 1,	/* shared DDR arena; reload if another graph ran */
};

struct rpp_rt_graph {
	char name[RPP_RT_NAME_LEN];
	enum rpp_graph_status status;
	enum rpp_load_mode mode;
	uint64_t ddr_min;
	uint64_t ddr_max;
	uint8_t *blob_copy;	/* retained only for RPP_LOAD_SHAR reload */
	size_t blob_len;
	struct rpp_graph graph;
	uint64_t exec_count;
	uint64_t total_exec_us;
};

struct rpp_runtime {
	struct rpp_ctx *ctx;
	struct rpp_ring ring;
	uint32_t empty_ring_base;
	bool check_overlap;
	int last_shared_idx;
	struct rpp_rt_graph graphs[RPP_RT_MAX_GRAPHS];
	unsigned num_graphs;
};

/* Lifecycle */
int rpp_rt_init(struct rpp_runtime *rt, struct rpp_ctx *ctx,
		uint32_t ring_base_ddr, uint32_t ring_capacity,
		uint32_t empty_ring_base, bool check_overlap);
void rpp_rt_destroy(struct rpp_runtime *rt);

/* Multi-graph management */
int rpp_rt_register_graph(struct rpp_runtime *rt, const char *name,
			  const void *blob, size_t blob_len,
			  enum rpp_load_mode mode);
struct rpp_rt_graph *rpp_rt_find(struct rpp_runtime *rt, const char *name);
int rpp_rt_exec_graph(struct rpp_runtime *rt, const char *name,
		      bool want_irq, int timeout_ms, struct rpp_exec_result *res);
int rpp_rt_exec_pipeline(struct rpp_runtime *rt, const char *const *names,
			 unsigned count, bool want_irq, int timeout_ms,
			 uint64_t *total_us_out);

/* Hardware idle drain (graphPollWithMS) & diagnostic dump (graphDumpQueues) */
int rpp_rt_wait_all_idle(struct rpp_ctx *ctx, int timeout_ms);
int rpp_rt_read_core_cycles(struct rpp_ctx *ctx, uint64_t *cycles_out);
void rpp_rt_dump_diag(struct rpp_ctx *ctx, FILE *fp);

#ifdef __cplusplus
}
#endif

#endif /* _LIBRPP_RUNTIME_H_ */
