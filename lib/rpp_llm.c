/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_llm.c - Multi-Stage LLM Graph Orchestrator for AzurEngine / AzureBlade NPU
 */
#define _GNU_SOURCE
#include "rpp_llm.h"

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int load_stage_file(struct rpp_llm *llm, const char *stage_name,
			   const char *path, enum rpp_load_mode mode)
{
	struct stat st;
	int fd = open(path, O_RDONLY);
	if (fd < 0)
		return -1;
	if (fstat(fd, &st) < 0 || st.st_size <= 0) {
		close(fd);
		errno = EINVAL;
		return -1;
	}
	size_t len = (size_t)st.st_size;
	void *buf = malloc(len);
	if (!buf || read(fd, buf, len) != (ssize_t)len) {
		int saved = errno;
		free(buf);
		close(fd);
		errno = saved ? saved : EIO;
		return -1;
	}
	close(fd);

	int rc = rpp_rt_register_graph(&llm->rt, stage_name, buf, len, mode);
	free(buf);
	if (rc < 0)
		return -1;

	if (llm->num_stages < RPP_LLM_MAX_STAGES) {
		snprintf(llm->stage_names[llm->num_stages], RPP_RT_NAME_LEN, "%s", stage_name);
		llm->num_stages++;
	}
	return 0;
}

int rpp_llm_load_dir(struct rpp_llm *llm, struct rpp_ctx *ctx,
		     const char *model_dir, enum rpp_load_mode mode)
{
	char path[512], name[RPP_RT_NAME_LEN];

	if (!llm || !ctx || !model_dir) {
		errno = EINVAL;
		return -1;
	}
	memset(llm, 0, sizeof(*llm));

	if (rpp_rt_init(&llm->rt, ctx, 0x00100000U, 64, 0x00120000U,
			mode == RPP_LOAD_UNIQ) < 0)
		return -1;

	/* Discover top0..N */
	for (unsigned i = 0; i < 8 && llm->num_stages < RPP_LLM_MAX_STAGES; i++) {
		snprintf(path, sizeof(path), "%s/top%u/graph_param_0", model_dir, i);
		if (access(path, R_OK) != 0)
			break;
		snprintf(name, sizeof(name), "top%u", i);
		if (load_stage_file(llm, name, path, mode) < 0)
			goto fail;
	}

	/* Discover mid0..N */
	for (unsigned i = 0; i < 32 && llm->num_stages < RPP_LLM_MAX_STAGES; i++) {
		snprintf(path, sizeof(path), "%s/mid%u/graph_param_0", model_dir, i);
		if (access(path, R_OK) != 0)
			break;
		snprintf(name, sizeof(name), "mid%u", i);
		if (load_stage_file(llm, name, path, mode) < 0)
			goto fail;
	}

	/* Discover bot0..N */
	for (unsigned i = 0; i < 8 && llm->num_stages < RPP_LLM_MAX_STAGES; i++) {
		snprintf(path, sizeof(path), "%s/bot%u/graph_param_0", model_dir, i);
		if (access(path, R_OK) != 0)
			break;
		snprintf(name, sizeof(name), "bot%u", i);
		if (load_stage_file(llm, name, path, mode) < 0)
			goto fail;
	}

	/* Fallback: flat graph_param_0..N */
	if (llm->num_stages == 0) {
		for (unsigned i = 0; i < RPP_LLM_MAX_STAGES; i++) {
			snprintf(path, sizeof(path), "%s/graph_param_%u", model_dir, i);
			if (access(path, R_OK) != 0)
				break;
			snprintf(name, sizeof(name), "stage%u", i);
			if (load_stage_file(llm, name, path, mode) < 0)
				goto fail;
		}
	}

	if (llm->num_stages == 0) {
		errno = ENOENT;
		goto fail;
	}

	/* Auto-select default input/output tensor names */
	struct rpp_rt_graph *first = rpp_rt_find(&llm->rt, llm->stage_names[0]);
	struct rpp_rt_graph *last = rpp_rt_find(&llm->rt, llm->stage_names[llm->num_stages - 1]);

	if (first && first->graph.num_inputs > 0) {
		if (rpp_graph_find_input(&first->graph, "hidden_states.1"))
			snprintf(llm->input_tensor, sizeof(llm->input_tensor), "hidden_states.1");
		else
			snprintf(llm->input_tensor, sizeof(llm->input_tensor), "%s",
				 first->graph.inputs[0].name);
	}
	if (last && last->graph.num_outputs > 0) {
		snprintf(llm->output_tensor, sizeof(llm->output_tensor), "%s",
			 last->graph.outputs[0].name);
	}
	return 0;

fail:
	rpp_llm_destroy(llm);
	return -1;
}

void rpp_llm_destroy(struct rpp_llm *llm)
{
	if (!llm)
		return;
	rpp_rt_destroy(&llm->rt);
	llm->num_stages = 0;
}

int rpp_llm_step(struct rpp_llm *llm,
		 const void *input_data, size_t input_len,
		 void *output_data, size_t output_len,
		 int timeout_ms, uint64_t *step_us_out)
{
	if (!llm || llm->num_stages == 0) {
		errno = EINVAL;
		return -1;
	}

	struct rpp_rt_graph *first = rpp_rt_find(&llm->rt, llm->stage_names[0]);
	struct rpp_rt_graph *last = rpp_rt_find(&llm->rt, llm->stage_names[llm->num_stages - 1]);

	if (input_data && input_len > 0 && first && llm->input_tensor[0]) {
		if (rpp_graph_set_input(llm->rt.ctx, &first->graph,
					llm->input_tensor, input_data, input_len) < 0)
			return -1;
	}

	const char *names[RPP_LLM_MAX_STAGES];
	for (unsigned i = 0; i < llm->num_stages; i++)
		names[i] = llm->stage_names[i];

	if (rpp_rt_exec_pipeline(&llm->rt, names, llm->num_stages, true,
				 timeout_ms, step_us_out) < 0)
		return -1;

	if (output_data && output_len > 0 && last && llm->output_tensor[0]) {
		if (rpp_graph_get_output(llm->rt.ctx, &last->graph,
					 llm->output_tensor, output_data, output_len) < 0)
			return -1;
	}
	return 0;
}
