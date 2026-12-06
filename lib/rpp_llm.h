/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_llm.h - Multi-Stage LLM Graph Orchestrator for AzurEngine / AzureBlade NPU
 *
 * Mirrors aellm_base_graph / aellm_qwen2_graph / aellm_llama3_graph from
 * dNPULibrary.dll: discovers and loads staged compiled RPP graphs from a model
 * directory (%s/top%d/graph_param_%d, %s/mid%d/graph_param_%d, %s/bot%d/graph_param_%d)
 * and executes token steps (input tensor -> top -> mid0..N -> bot -> output tensor).
 */
#ifndef _LIBRPP_LLM_H_
#define _LIBRPP_LLM_H_

#include "rpp_runtime.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RPP_LLM_MAX_STAGES	48

struct rpp_llm {
	struct rpp_runtime rt;
	char stage_names[RPP_LLM_MAX_STAGES][RPP_RT_NAME_LEN];
	unsigned num_stages;
	char input_tensor[256];		/* default: "hidden_states.1" or first input of stage 0 */
	char output_tensor[256];	/* default: first output of last stage */
};

/*
 * Load staged TLV graphs from model_dir:
 *   <dir>/top0/graph_param_0, <dir>/mid0..N/graph_param_0, <dir>/bot0/graph_param_0
 * (also accepts flat <dir>/graph_param_0..N if top0/ is absent).
 */
int rpp_llm_load_dir(struct rpp_llm *llm, struct rpp_ctx *ctx,
		     const char *model_dir, enum rpp_load_mode mode);
void rpp_llm_destroy(struct rpp_llm *llm);

/*
 * Execute one forward step:
 *   1. DMA input_data -> stage[0] input_tensor (if non-NULL)
 *   2. Run stage[0] -> ... -> stage[num_stages - 1] via rpp_rt_exec_pipeline()
 *   3. DMA stage[last] output_tensor -> output_data (if non-NULL)
 */
int rpp_llm_step(struct rpp_llm *llm,
		 const void *input_data, size_t input_len,
		 void *output_data, size_t output_len,
		 int timeout_ms, uint64_t *step_us_out);

#ifdef __cplusplus
}
#endif

#endif /* _LIBRPP_LLM_H_ */
