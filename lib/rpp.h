/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * librpp - Linux Userspace Runtime Library for AzurEngine / AzureBlade NPU
 *
 * Wraps /dev/rppN ioctls (driver/rpp_uapi.h) and the BAR2 hardware scheduler
 * ABI (HARDWARE_INTERFACE.md §20-§21) into a clean C API.
 */
#ifndef _LIBRPP_H_
#define _LIBRPP_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RPP_NUM_QUEUES		10
#define RPP_SCHE_DESC_SIZE	0xC0U
#define RPP_SCHE_CMD_MAGIC	0xfff1c105U

/* Opcode 5 power states (firmware.bin 0x109dfc / 0x109cba) */
#define RPP_POWER_ACTIVE	0U	/* awake, clocks ON */
#define RPP_POWER_SLEEP		1U	/* low-power, clocks OFF */

/* 40-bit SoC status register addresses */
#define RPP_SOC_CDMA_IDLE_REG	0x1003000004ULL	/* [7:0] 1=idle, 0=busy */
#define RPP_SOC_CORE_BUSY_REG	0x1003004000ULL	/* [1:0] 1=busy, 0=idle */

struct rpp_ctx;

struct rpp_dev_info {
	char bdf[64];
	uint64_t bar0_size;
	uint64_t bar2_size;
	uint64_t bar4_size;
	uint64_t bar2_phys;
	uint32_t ready_flags;
	uint8_t wr_chans;
	uint8_t rd_chans;
	bool small_bar;
	uint32_t power_state;
	uint32_t freq_param;
};

struct rpp_queue_state {
	uint32_t head_base;
	uint32_t cur_head;
	uint32_t tail;
	uint32_t status;
	uint32_t cfg;
	bool idle;
};

struct rpp_sched_snapshot {
	uint32_t ctrl;
	uint32_t idle_mask;
	uint32_t sync;
	uint32_t cfg0;
	uint32_t cfg1;
	uint32_t irq_stat[4];
	uint32_t comp_ack;
	uint32_t comp_status;
	uint32_t comp_payload_off;
	uint32_t comp_ctrl;
	uint32_t core_busy;	/* [1:0] 0=idle */
	uint32_t cdma_idle;	/* [7:0] 0xff=all idle */
	bool soc_valid;
	struct rpp_queue_state q[RPP_NUM_QUEUES];
};

struct rpp_subq_cmd {
	uint32_t opcode;	/* RPP_SCHE_CMD_MAGIC (0xfff1c105) */
	uint32_t zero;
	uint32_t head_addr;
	uint32_t head_reg;	/* 0x02080000 + q*4 */
	uint32_t tail_addr;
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

struct rpp_subq_entry {
	uint8_t queue;		/* 0..9 */
	uint32_t head_addr;	/* DDR start address */
	uint32_t tail_addr;	/* DDR exclusive end address */
};

struct rpp_exec_result {
	uint64_t elapsed_us;
	uint32_t cur_head_before;
	uint32_t cur_head_after;
	uint32_t idle_mask;
	uint32_t comp_status;
	uint32_t comp_payload_off;
	bool got_irq;
	bool completed;
};

/* Lifecycle */
struct rpp_ctx *rpp_open(const char *dev_path);
void rpp_close(struct rpp_ctx *ctx);
int rpp_get_info(struct rpp_ctx *ctx, struct rpp_dev_info *out);

/* Power & frequency */
int rpp_set_power(struct rpp_ctx *ctx, uint32_t state);
int rpp_set_freq(struct rpp_ctx *ctx, uint32_t freq_param);

/* Zero-copy eDMA & 40-bit SoC register access */
int rpp_dma_write(struct rpp_ctx *ctx, const void *host_buf, size_t len, uint64_t dev_addr);
int rpp_dma_read(struct rpp_ctx *ctx, void *host_buf, size_t len, uint64_t dev_addr);
int rpp_soc_read32(struct rpp_ctx *ctx, uint64_t dev_addr, uint32_t *out);
int rpp_soc_write32(struct rpp_ctx *ctx, uint64_t dev_addr, uint32_t val);

/* Hardware scheduler & Queue 1 submission */
int rpp_sched_init(struct rpp_ctx *ctx, uint32_t empty_ring_base);
int rpp_sched_reset_event(struct rpp_ctx *ctx, uint16_t event_id);
int rpp_sched_status(struct rpp_ctx *ctx, struct rpp_sched_snapshot *out);
void rpp_sche_desc_build(struct rpp_sche_desc *desc, uint16_t graph_id,
			 const struct rpp_subq_entry subq[4], bool want_irq);
int rpp_sched_exec(struct rpp_ctx *ctx, const struct rpp_sche_desc *desc,
		   uint32_t ddr_addr, int timeout_ms, struct rpp_exec_result *res);

/* Compiled RPP graph TLV container (HARDWARE_INTERFACE.md §22) */
#define RPP_SEC_TYPE_MASK	0xff7ffff0U
#define RPP_SEC_META		0x00000800U
#define RPP_SEC_IO_INPUT	0x00001000U
#define RPP_SEC_IO_OUTPUT	0x00002000U
#define RPP_SEC_QUEUE_MAP	0x00004000U
#define RPP_SEC_CDMA_DATA	0x00010000U
#define RPP_SEC_CDMA_DESC	0x00040000U
#define RPP_SEC_KERN_PARA	0x00080000U
#define RPP_SEC_KERN_FUNC	0x00100000U
#define RPP_SEC_SCHE_DESC	0x00200000U

#define RPP_MAX_TENSORS		32
#define RPP_TENSOR_DESC_SIZE	0x120U	/* 288 bytes (dNPULibrary.dll 0x180229050) */

struct rpp_graph_section_hdr {
	uint32_t content_type;
	uint32_t length;
	uint64_t dev_addr;
};

struct rpp_tensor_desc {
	char name[256];		/* +0x000: NUL-terminated tensor name */
	uint32_t meta[4];	/* +0x100: shape / dtype metadata */
	uint64_t dev_addr;	/* +0x110: device LPDDR address (< 8 GiB) */
	uint32_t byte_size;	/* +0x118: tensor byte size */
	uint32_t flags;		/* +0x11C: flags / reserved */
};

struct rpp_graph {
	struct rpp_subq_entry subq[4];
	unsigned num_subq;
	uint16_t start_event_id;
	uint16_t end_event_id;
	unsigned sections_loaded;
	uint64_t total_dma_bytes;
	struct rpp_tensor_desc inputs[RPP_MAX_TENSORS];
	unsigned num_inputs;
	struct rpp_tensor_desc outputs[RPP_MAX_TENSORS];
	unsigned num_outputs;
};

/* Pipelined Queue 1 ring (matches dNPULibrary.dll graphExecWithHead/Tail) */
struct rpp_ring {
	uint32_t base_ddr;	/* DDR start of 0xC0-byte sche_desc slots */
	uint32_t capacity;	/* number of 0xC0 slots */
	uint32_t next_tid;	/* next slot index */
	bool armed;
};

int rpp_ring_init(struct rpp_ctx *ctx, struct rpp_ring *ring,
		  uint32_t base_ddr, uint32_t capacity, uint32_t empty_ring_base);
int rpp_ring_submit(struct rpp_ctx *ctx, struct rpp_ring *ring,
		    const struct rpp_sche_desc *desc, int timeout_ms,
		    struct rpp_exec_result *res);

/* Simple aligned device LPDDR arena allocator */
struct rpp_arena {
	uint64_t base;
	uint64_t size;
	uint64_t cursor;
};

void rpp_arena_init(struct rpp_arena *a, uint64_t base, uint64_t size);
uint64_t rpp_arena_alloc(struct rpp_arena *a, size_t len, size_t align);
void rpp_arena_reset(struct rpp_arena *a);

/* Compiled graph TLV loader, tensor I/O & executor */
int rpp_graph_load(struct rpp_ctx *ctx, const void *blob, size_t blob_len,
		   struct rpp_graph *out);
const struct rpp_tensor_desc *rpp_graph_find_input(const struct rpp_graph *g, const char *name);
const struct rpp_tensor_desc *rpp_graph_find_output(const struct rpp_graph *g, const char *name);
int rpp_graph_set_input(struct rpp_ctx *ctx, const struct rpp_graph *g,
			const char *name, const void *data, size_t len);
int rpp_graph_get_output(struct rpp_ctx *ctx, const struct rpp_graph *g,
			 const char *name, void *out, size_t len);
int rpp_graph_exec(struct rpp_ctx *ctx, const struct rpp_graph *g,
		   uint32_t desc_ddr_addr, uint32_t empty_ring_base,
		   bool want_irq, int timeout_ms, struct rpp_exec_result *res);

#ifdef __cplusplus
}
#endif

#endif /* _LIBRPP_H_ */
