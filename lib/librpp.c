/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * librpp - Linux Userspace Runtime Library for AzurEngine / AzureBlade NPU
 */
#define _GNU_SOURCE
#include "rpp.h"
#include "../driver/rpp_uapi.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/eventfd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#define RPP_SMALL_BAR_LEN	(2U * 1024U * 1024U)
#define RPP_SCHED_SMALL_OFF	0x00080000U
#define RPP_SCHED_NORM_OFF	0x02080000U
#define RPP_SCHED_DEV_BASE	0x02080000U
#define RPP_SUBQ_EMPTY_STRIDE	0x00001000U

#define Q_HEAD_BASE(q)		(0x000U + (q) * 4U)
#define Q_CUR_HEAD(q)		(0x030U + (q) * 4U)
#define Q_TAIL(q)		(0x060U + (q) * 4U)
#define Q_START(q)		(0x090U + (q) * 4U)
#define Q_UPDATE(q)		(0x0c0U + (q) * 4U)
#define Q_CFG(q)		(0x320U + (q) * 4U)

#define SCHED_CTRL		0x0f0U
#define SCHED_IDLE_MASK		0x0f4U
#define SCHED_IRQ_STAT(i)	(0x0f8U + (i) * 4U)
#define SCHED_CORE_BIND		0x0fcU
#define SCHED_IRQ_CFG_A		0x104U
#define SCHED_IRQ_CFG0		0x108U
#define SCHED_IRQ_CFG1		0x10cU
#define SCHED_Q_CREDIT(i)	(0x110U + (i) * 4U)
#define SCHED_EVENT_RESET	0x158U
#define COMP_ACK		0x168U
#define COMP_STATUS		0x16cU
#define COMP_PAYLOAD_OFF	0x170U
#define COMP_CTRL		0x174U
#define SCHED_ARB_CFG		0x180U
#define SCHED_MODE		0x190U
#define SCHED_SOFT_RESET	0x194U

/* 40-bit SoC CDMA & NPU Core control registers (HARDWARE_INTERFACE.md §23) */
#define RPP_SOC_CDMA_CTRL	0x1003000000ULL
#define RPP_SOC_CDMA_CFG0	0x1003000040ULL
#define RPP_SOC_CDMA_CFG1	0x1003000044ULL
#define RPP_SOC_CDMA_CFG2	0x1003000048ULL
#define RPP_SOC_CDMA_AUX	0x1003000150ULL
#define RPP_SOC_CORE_ENABLE	0x100300401cULL
#define RPP_SOC_ICACHE_TRIG	0x1003004080ULL
#define RPP_SOC_ICACHE_START	0x1003004084ULL
#define RPP_SOC_ICACHE_END	0x1003004088ULL
#define SCHED_CFG0		0x300U
#define SCHED_CFG1		0x310U

#define SCHED_CTRL_RING_EN	(1U << 29)
#define SCHED_CTRL_RING_MASK	0x001fffffU
#define SCHED_EVENT_RESET_BIT	(1U << 12)

_Static_assert(sizeof(struct rpp_subq_cmd) == 0x20, "rpp_subq_cmd size");
_Static_assert(sizeof(struct rpp_sche_desc) == RPP_SCHE_DESC_SIZE, "rpp_sche_desc size");
_Static_assert(sizeof(struct rpp_tensor_desc) == RPP_TENSOR_DESC_SIZE, "rpp_tensor_desc size");

struct rpp_ctx {
	int fd;
	int efd;
	bool ev_registered;
	struct rpp_bar_map bar2;
	void *bar2_map;
	volatile uint8_t *sched;
	uint32_t sched_off;
	bool small_bar;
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

struct rpp_ctx *rpp_open(const char *dev_path)
{
	const char *path = dev_path ? dev_path : "/dev/rpp0";
	struct rpp_ctx *ctx = calloc(1, sizeof(*ctx));
	if (!ctx)
		return NULL;

	ctx->fd = open(path, O_RDWR | O_CLOEXEC);
	ctx->efd = -1;
	if (ctx->fd < 0)
		goto fail;

	if (ioctl(ctx->fd, RPP_IOCTL_PING) < 0)
		goto fail;

	(void)ioctl(ctx->fd, RPP_IOCTL_ACQUIRE);

	ctx->bar2.bar_index = 1;
	if (ioctl(ctx->fd, RPP_IOCTL_MAP_BAR, &ctx->bar2) < 0)
		goto fail_rel;

	if (ctx->bar2.length == RPP_SMALL_BAR_LEN) {
		ctx->small_bar = true;
		ctx->sched_off = RPP_SCHED_SMALL_OFF;
	} else if (ctx->bar2.length >= RPP_SCHED_NORM_OFF + 0x400U) {
		ctx->small_bar = false;
		ctx->sched_off = RPP_SCHED_NORM_OFF;
	} else {
		errno = EINVAL;
		goto fail_unmap_ioctl;
	}

	ctx->bar2_map = mmap(NULL, ctx->bar2.length, PROT_READ | PROT_WRITE,
			     MAP_SHARED, ctx->fd, (off_t)1ULL << RPP_MMAP_SLOT_SHIFT);
	if (ctx->bar2_map == MAP_FAILED) {
		ctx->bar2_map = NULL;
		goto fail_unmap_ioctl;
	}

	ctx->sched = (volatile uint8_t *)ctx->bar2_map + ctx->sched_off;
	if (rd32(ctx->sched, SCHED_IDLE_MASK) == 0xffffffffU) {
		errno = ENODEV;
		goto fail_munmap;
	}

	ctx->efd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
	if (ctx->efd >= 0) {
		struct rpp_event_reg ev = {
			.eventfd = ctx->efd,
			.index = RPP_EVENT_MPU_MSG,
		};
		if (ioctl(ctx->fd, RPP_IOCTL_REG_EVENT, &ev) == 0)
			ctx->ev_registered = true;
	}
	return ctx;

fail_munmap:
	munmap(ctx->bar2_map, ctx->bar2.length);
fail_unmap_ioctl:
	(void)ioctl(ctx->fd, RPP_IOCTL_UNMAP_BAR, &ctx->bar2);
fail_rel:
	(void)ioctl(ctx->fd, RPP_IOCTL_RELEASE);
fail:
	{
		int saved = errno;
		if (ctx->efd >= 0)
			close(ctx->efd);
		if (ctx->fd >= 0)
			close(ctx->fd);
		free(ctx);
		errno = saved;
	}
	return NULL;
}

void rpp_close(struct rpp_ctx *ctx)
{
	if (!ctx)
		return;
	if (ctx->ev_registered) {
		struct rpp_event_reg ev = { .index = RPP_EVENT_MPU_MSG };
		(void)ioctl(ctx->fd, RPP_IOCTL_UNREG_EVENT, &ev);
	}
	if (ctx->efd >= 0)
		close(ctx->efd);
	if (ctx->bar2_map)
		munmap(ctx->bar2_map, ctx->bar2.length);
	(void)ioctl(ctx->fd, RPP_IOCTL_UNMAP_BAR, &ctx->bar2);
	(void)ioctl(ctx->fd, RPP_IOCTL_RELEASE);
	if (ctx->fd >= 0)
		close(ctx->fd);
	free(ctx);
}

int rpp_get_info(struct rpp_ctx *ctx, struct rpp_dev_info *out)
{
	struct rpp_hw_params p;

	if (!ctx || !out) {
		errno = EINVAL;
		return -1;
	}
	memset(out, 0, sizeof(*out));
	out->bar2_phys = ctx->bar2.phys_addr;
	out->bar2_size = ctx->bar2.length;
	out->small_bar = ctx->small_bar;

	memset(&p, 0, sizeof(p));
	p.subcmd = 1;
	if (ioctl(ctx->fd, RPP_IOCTL_GET_HW_PARAM, &p) == 0)
		snprintf(out->bdf, sizeof(out->bdf), "%s", p.data.bdf);

	memset(&p, 0, sizeof(p));
	p.subcmd = 4;
	if (ioctl(ctx->fd, RPP_IOCTL_GET_HW_PARAM, &p) == 0) {
		out->bar0_size = p.data.bar_sizes[0];
		if (p.data.bar_sizes[2])
			out->bar2_size = p.data.bar_sizes[2];
		out->bar4_size = p.data.bar_sizes[4];
	}

	memset(&p, 0, sizeof(p));
	p.subcmd = 8;
	if (ioctl(ctx->fd, RPP_IOCTL_GET_HW_PARAM, &p) == 0) {
		out->ready_flags = (uint32_t)p.data.caps.ready_flags;
		out->wr_chans = (uint8_t)(p.data.caps.dma_info & 0xffU);
		out->rd_chans = (uint8_t)((p.data.caps.dma_info >> 16) & 0xffU);
	}

	memset(&p, 0, sizeof(p));
	p.subcmd = 6;
	if (ioctl(ctx->fd, RPP_IOCTL_GET_HW_PARAM, &p) == 0)
		out->power_state = (uint32_t)p.data.raw[0];

	memset(&p, 0, sizeof(p));
	p.subcmd = 7;
	if (ioctl(ctx->fd, RPP_IOCTL_GET_HW_PARAM, &p) == 0)
		out->freq_param = (uint32_t)p.data.raw[0];

	return 0;
}

int rpp_set_power(struct rpp_ctx *ctx, uint32_t state)
{
	struct rpp_set_param sp;

	if (!ctx) {
		errno = EINVAL;
		return -1;
	}
	memset(&sp, 0, sizeof(sp));
	sp.selector = RPP_PARAM_POWER;
	sp.arg[0] = state;
	return ioctl(ctx->fd, RPP_IOCTL_SET_PARAM, &sp);
}

int rpp_set_freq(struct rpp_ctx *ctx, uint32_t freq_param)
{
	struct rpp_set_param sp;

	if (!ctx) {
		errno = EINVAL;
		return -1;
	}
	memset(&sp, 0, sizeof(sp));
	sp.selector = RPP_PARAM_FREQ;
	sp.arg[0] = freq_param;
	return ioctl(ctx->fd, RPP_IOCTL_SET_PARAM, &sp);
}

static int rpp_dma_zc(struct rpp_ctx *ctx, void *host_buf, size_t len,
		      uint64_t dev_addr, bool is_write)
{
	struct rpp_dma_xfer x = RPP_DMA_XFER_INIT;

	if (!ctx || !host_buf || len == 0) {
		errno = EINVAL;
		return -1;
	}

	/* Kernel zero-copy ioctl pins arbitrary user pages directly via pin_user_pages_fast */
	x.size = (uint32_t)len;
	x.host_addr = (uintptr_t)host_buf;
	x.mem_size = len;
	x.dev_addr = dev_addr;

	return ioctl(ctx->fd, is_write ? RPP_IOCTL_DMA_WRITE_ZC : RPP_IOCTL_DMA_READ_ZC, &x);
}

int rpp_dma_write(struct rpp_ctx *ctx, const void *host_buf, size_t len, uint64_t dev_addr)
{
	return rpp_dma_zc(ctx, (void *)host_buf, len, dev_addr, true);
}

int rpp_dma_read(struct rpp_ctx *ctx, void *host_buf, size_t len, uint64_t dev_addr)
{
	return rpp_dma_zc(ctx, host_buf, len, dev_addr, false);
}

int rpp_soc_read32(struct rpp_ctx *ctx, uint64_t dev_addr, uint32_t *out)
{
	uint32_t val = 0;
	if (!out) {
		errno = EINVAL;
		return -1;
	}
	if (rpp_dma_read(ctx, &val, sizeof(val), dev_addr) < 0)
		return -1;
	*out = val;
	return 0;
}

int rpp_soc_write32(struct rpp_ctx *ctx, uint64_t dev_addr, uint32_t val)
{
	return rpp_dma_write(ctx, &val, sizeof(val), dev_addr);
}

int rpp_sched_init(struct rpp_ctx *ctx, uint32_t empty_ring_base)
{
	uint32_t ctrl, ring_sz;

	if (!ctx) {
		errno = EINVAL;
		return -1;
	}
	if (rd32(ctx->sched, SCHED_IDLE_MASK) == 0xffffffffU) {
		errno = ENODEV;
		return -1;
	}

	/* Matches dNPULibrary.dll 0x18022a415..0x18022a65d (HARDWARE_INTERFACE.md §23.1) */
	(void)rpp_soc_write32(ctx, RPP_SOC_CDMA_CFG0, 0x00020000U);
	(void)rpp_soc_write32(ctx, RPP_SOC_CDMA_CFG1, 0x00020000U);
	(void)rpp_soc_write32(ctx, RPP_SOC_CDMA_CFG2, 0x00021000U);
	(void)rpp_soc_write32(ctx, RPP_SOC_CDMA_AUX, 0U);
	(void)rpp_soc_write32(ctx, RPP_SOC_CDMA_CTRL, 0x0a001010U);

	wr32(ctx->sched, SCHED_SOFT_RESET, 1);
	usleep(1000);
	wr32(ctx->sched, SCHED_SOFT_RESET, 0);

	wr32(ctx->sched, SCHED_ARB_CFG, 0x11);
	wr32(ctx->sched, SCHED_IRQ_STAT(0), 0x10);
	wr32(ctx->sched, SCHED_CORE_BIND, 0x03004000U);
	wr32(ctx->sched, SCHED_IRQ_CFG_A, 0);
	wr32(ctx->sched, SCHED_IRQ_CFG0, 0);
	wr32(ctx->sched, SCHED_IRQ_CFG1, 0);
	(void)rpp_soc_write32(ctx, RPP_SOC_CORE_ENABLE, 0x3U);

	wr32(ctx->sched, SCHED_MODE, 6);
	for (unsigned i = 0; i < 11; i++)
		wr32(ctx->sched, SCHED_Q_CREDIT(i), 0x10);

	ctrl = rd32(ctx->sched, SCHED_CTRL);
	ring_sz = ctrl & SCHED_CTRL_RING_MASK;
	if (!ring_sz)
		ring_sz = 0x00100000U;
	wr32(ctx->sched, SCHED_CTRL, ring_sz | SCHED_CTRL_RING_EN);

	for (unsigned q = 0; q < RPP_NUM_QUEUES; q++) {
		uint32_t qaddr = empty_ring_base + q * RPP_SUBQ_EMPTY_STRIDE;
		wr32(ctx->sched, Q_HEAD_BASE(q), qaddr);
		wr32(ctx->sched, Q_TAIL(q), qaddr);
		wr32(ctx->sched, Q_START(q), 1);
	}
	return 0;
}

int rpp_sched_reset_event(struct rpp_ctx *ctx, uint16_t event_id)
{
	if (!ctx) {
		errno = EINVAL;
		return -1;
	}
	wr32(ctx->sched, SCHED_EVENT_RESET, SCHED_EVENT_RESET_BIT | (event_id & 0xfffU));
	return 0;
}

int rpp_sched_status(struct rpp_ctx *ctx, struct rpp_sched_snapshot *out)
{
	uint32_t idle_mask;

	if (!ctx || !out) {
		errno = EINVAL;
		return -1;
	}
	memset(out, 0, sizeof(*out));
	idle_mask = rd32(ctx->sched, SCHED_IDLE_MASK);
	if (idle_mask == 0xffffffffU) {
		errno = ENODEV;
		return -1;
	}

	out->ctrl = rd32(ctx->sched, SCHED_CTRL);
	out->idle_mask = idle_mask;
	out->sync = rd32(ctx->sched, SCHED_EVENT_RESET);
	out->cfg0 = rd32(ctx->sched, SCHED_CFG0);
	out->cfg1 = rd32(ctx->sched, SCHED_CFG1);
	for (unsigned i = 0; i < 4; i++)
		out->irq_stat[i] = rd32(ctx->sched, SCHED_IRQ_STAT(i));
	out->comp_ack = rd32(ctx->sched, COMP_ACK);
	out->comp_status = rd32(ctx->sched, COMP_STATUS);
	out->comp_payload_off = rd32(ctx->sched, COMP_PAYLOAD_OFF);
	out->comp_ctrl = rd32(ctx->sched, COMP_CTRL);

	for (unsigned q = 0; q < RPP_NUM_QUEUES; q++) {
		out->q[q].head_base = rd32(ctx->sched, Q_HEAD_BASE(q));
		out->q[q].cur_head = rd32(ctx->sched, Q_CUR_HEAD(q));
		out->q[q].tail = rd32(ctx->sched, Q_TAIL(q));
		out->q[q].status = rd32(ctx->sched, Q_UPDATE(q));
		out->q[q].cfg = rd32(ctx->sched, Q_CFG(q));
		out->q[q].idle = ((idle_mask >> q) & 1U) != 0;
	}

	uint32_t core = 0, cdma = 0;
	if (rpp_soc_read32(ctx, RPP_SOC_CORE_BUSY_REG, &core) == 0 &&
	    rpp_soc_read32(ctx, RPP_SOC_CDMA_IDLE_REG, &cdma) == 0) {
		out->core_busy = core & 0x3U;
		out->cdma_idle = cdma & 0xffU;
		out->soc_valid = true;
	}
	return 0;
}

void rpp_sche_desc_build(struct rpp_sche_desc *desc, uint16_t graph_id,
			 const struct rpp_subq_entry subq[4], bool want_irq)
{
	memset(desc, 0, sizeof(*desc));
	desc->start_word = ((uint32_t)(graph_id & 0xfffU) << 8) | 0x01U;
	desc->end_word = ((uint32_t)(graph_id & 0xfffU) << 8) | (want_irq ? 0x22U : 0x02U);

	for (unsigned k = 0; k < 4; k++) {
		unsigned q = subq[k].queue;
		desc->subq[k].opcode = RPP_SCHE_CMD_MAGIC;
		desc->subq[k].head_addr = subq[k].head_addr;
		desc->subq[k].head_reg = RPP_SCHED_DEV_BASE + Q_HEAD_BASE(q);
		desc->subq[k].tail_addr = subq[k].tail_addr;
		desc->subq[k].tail_reg = RPP_SCHED_DEV_BASE + Q_TAIL(q);
		desc->subq[k].kick_val = 1;
		desc->subq[k].kick_reg = RPP_SCHED_DEV_BASE + Q_START(q);
	}
}

int rpp_sched_exec(struct rpp_ctx *ctx, const struct rpp_sche_desc *desc,
		   uint32_t ddr_addr, int timeout_ms, struct rpp_exec_result *res)
{
	struct rpp_msg msg;
	uint32_t desc_end = ddr_addr + RPP_SCHE_DESC_SIZE;
	uint32_t expect_comp_off = ddr_addr + 0xA0U;
	uint16_t end_id = (uint16_t)((desc->end_word >> 8) & 0xfffU);
	bool want_irq = (desc->end_word & 0x20U) != 0;

	if (!ctx || !desc) {
		errno = EINVAL;
		return -1;
	}
	if (rpp_dma_write(ctx, desc, sizeof(*desc), ddr_addr) < 0)
		return -1;
	if (rd32(ctx->sched, SCHED_IDLE_MASK) == 0xffffffffU) {
		errno = ENODEV;
		return -1;
	}

	while (ioctl(ctx->fd, RPP_IOCTL_GET_MSG, &msg) == 0)
		;

	rpp_sched_reset_event(ctx, end_id);

	uint64_t t0 = now_us();

	/* Step A: arm Queue 1 at ddr_addr */
	wr32(ctx->sched, Q_HEAD_BASE(1), ddr_addr);
	wr32(ctx->sched, Q_TAIL(1), ddr_addr);
	wr32(ctx->sched, Q_START(1), 1);

	/* Step B: advance tail to desc_end & kick */
	uint32_t cur_before = rd32(ctx->sched, Q_CUR_HEAD(1));
	wr32(ctx->sched, Q_TAIL(1), desc_end);
	wr32(ctx->sched, Q_UPDATE(1), 1);

	uint64_t deadline = t0 + (uint64_t)(timeout_ms > 0 ? timeout_ms : 2000) * 1000ULL;
	bool got_irq = false, cur_done = false, comp_latched = false;

	while (now_us() < deadline) {
		uint32_t cur = rd32(ctx->sched, Q_CUR_HEAD(1));
		uint32_t idle = rd32(ctx->sched, SCHED_IDLE_MASK);
		uint32_t comp_st = rd32(ctx->sched, COMP_STATUS);
		uint32_t comp_off = rd32(ctx->sched, COMP_PAYLOAD_OFF);

		if (cur == desc_end && ((idle >> 1) & 1U))
			cur_done = true;
		if (comp_st != 0 && comp_off == expect_comp_off)
			comp_latched = true;

		if (ctx->ev_registered) {
			struct pollfd pfd = { .fd = ctx->efd, .events = POLLIN };
			if (poll(&pfd, 1, (cur_done || comp_latched) ? 1 : 0) > 0) {
				uint64_t cnt;
				if (read(ctx->efd, &cnt, sizeof(cnt)) == sizeof(cnt))
					got_irq = true;
			}
		}

		if (got_irq || (cur_done && (!want_irq || comp_latched)))
			break;
		usleep(50);
	}

	uint64_t dt_us = now_us() - t0;
	uint32_t cur_after = rd32(ctx->sched, Q_CUR_HEAD(1));
	uint32_t idle_after = rd32(ctx->sched, SCHED_IDLE_MASK);
	uint32_t comp_st_after = rd32(ctx->sched, COMP_STATUS);
	uint32_t comp_off_after = rd32(ctx->sched, COMP_PAYLOAD_OFF);

	if (comp_latched && !got_irq)
		wr32(ctx->sched, COMP_ACK, 1);

	if (res) {
		res->elapsed_us = dt_us;
		res->cur_head_before = cur_before;
		res->cur_head_after = cur_after;
		res->idle_mask = idle_after & 0x3ffU;
		res->comp_status = comp_st_after;
		res->comp_payload_off = comp_off_after;
		res->got_irq = got_irq;
		res->completed = cur_done || got_irq;
	}
	return (cur_done || got_irq) ? 0 : -1;
}

int rpp_graph_load(struct rpp_ctx *ctx, const void *blob, size_t blob_len,
		   struct rpp_graph *out)
{
	const uint8_t *p = (const uint8_t *)blob;
	size_t off = 0;

	if (!ctx || !blob || !out || blob_len < sizeof(struct rpp_graph_section_hdr)) {
		errno = EINVAL;
		return -1;
	}
	memset(out, 0, sizeof(*out));
	out->start_event_id = 1;
	out->end_event_id = 1;

	while (off + sizeof(struct rpp_graph_section_hdr) <= blob_len) {
		struct rpp_graph_section_hdr hdr;
		memcpy(&hdr, p + off, sizeof(hdr));
		size_t payload_off = off + sizeof(hdr);

		if (hdr.length > blob_len - payload_off) {
			errno = EINVAL;
			return -1;
		}
		const uint8_t *payload = p + payload_off;
		uint32_t type = hdr.content_type & RPP_SEC_TYPE_MASK;

		switch (type) {
		case RPP_SEC_QUEUE_MAP:
			if (hdr.length == 12 && out->num_subq < 4) {
				uint32_t qid, qsize, qbase;
				memcpy(&qid, payload + 0, 4);
				memcpy(&qsize, payload + 4, 4);
				memcpy(&qbase, payload + 8, 4);
				if (qid < RPP_NUM_QUEUES) {
					out->subq[out->num_subq].queue = (uint8_t)qid;
					out->subq[out->num_subq].head_addr = qbase;
					out->subq[out->num_subq].tail_addr = qbase + qsize;
					out->num_subq++;
				}
			}
			break;
		case RPP_SEC_CDMA_DATA:
		case RPP_SEC_CDMA_DESC:
		case RPP_SEC_KERN_PARA:
		case RPP_SEC_KERN_FUNC:
		case RPP_SEC_SCHE_DESC:
			if (hdr.length > 0) {
				if (hdr.dev_addr + hdr.length > 0x200000000ULL) {
					errno = ERANGE;
					return -1;
				}
				if (type == RPP_SEC_KERN_FUNC) {
					/* Invalidate NPU core I-cache range (0x180229c4b) */
					(void)rpp_soc_write32(ctx, RPP_SOC_ICACHE_START,
							      (uint32_t)hdr.dev_addr);
					(void)rpp_soc_write32(ctx, RPP_SOC_ICACHE_END,
							      (uint32_t)(hdr.dev_addr + hdr.length));
					(void)rpp_soc_write32(ctx, RPP_SOC_ICACHE_TRIG, 1U);
				}
				if (rpp_dma_write(ctx, payload, hdr.length, hdr.dev_addr) < 0)
					return -1;
				out->sections_loaded++;
				out->total_dma_bytes += hdr.length;
			}
			/* Extract start/end event IDs from 32-byte 0x02 commands if present */
			if (type == RPP_SEC_SCHE_DESC && hdr.length >= 32) {
				for (size_t cmd_off = 0; cmd_off + 32 <= hdr.length; cmd_off += 32) {
					uint32_t w0;
					memcpy(&w0, payload + cmd_off, 4);
					if ((w0 & 0x1fU) == 0x02U) {
						uint16_t ev = (uint16_t)((w0 >> 8) & 0xfffU);
						if (cmd_off == 0)
							out->start_event_id = ev;
						out->end_event_id = ev;
					}
				}
			}
			break;
		case RPP_SEC_IO_INPUT:
		case RPP_SEC_IO_OUTPUT: {
			unsigned n = hdr.length / RPP_TENSOR_DESC_SIZE;
			struct rpp_tensor_desc *dst = (type == RPP_SEC_IO_INPUT) ?
						      out->inputs : out->outputs;
			unsigned *cnt = (type == RPP_SEC_IO_INPUT) ?
					&out->num_inputs : &out->num_outputs;

			for (unsigned i = 0; i < n && *cnt < RPP_MAX_TENSORS; i++) {
				struct rpp_tensor_desc td;
				memcpy(&td, payload + (size_t)i * RPP_TENSOR_DESC_SIZE, sizeof(td));
				td.name[sizeof(td.name) - 1] = '\0';
				if (td.dev_addr + td.byte_size > 0x200000000ULL) {
					errno = ERANGE;
					return -1;
				}
				dst[(*cnt)++] = td;
			}
			break;
		}
		case RPP_SEC_META:
		case 0x00010080U:
		case 0x00020080U:
			break;
		default:
			errno = EPROTO;
			return -1;
		}
		off = payload_off + hdr.length;
	}
	return 0;
}

int rpp_graph_exec(struct rpp_ctx *ctx, const struct rpp_graph *g,
		   uint32_t desc_ddr_addr, uint32_t empty_ring_base,
		   bool want_irq, int timeout_ms, struct rpp_exec_result *res)
{
	struct rpp_subq_entry subq[4];
	struct rpp_sche_desc desc;

	if (!ctx || !g) {
		errno = EINVAL;
		return -1;
	}
	for (unsigned k = 0; k < 4; k++) {
		if (k < g->num_subq) {
			subq[k] = g->subq[k];
		} else {
			unsigned q = k + 2;
			uint32_t addr = empty_ring_base + q * RPP_SUBQ_EMPTY_STRIDE;
			subq[k].queue = (uint8_t)q;
			subq[k].head_addr = addr;
			subq[k].tail_addr = addr;
		}
	}
	rpp_sche_desc_build(&desc, g->end_event_id, subq, want_irq);
	desc.start_word = ((uint32_t)(g->start_event_id & 0xfffU) << 8) | 0x01U;
	return rpp_sched_exec(ctx, &desc, desc_ddr_addr, timeout_ms, res);
}

static const struct rpp_tensor_desc *find_tensor(const struct rpp_tensor_desc *arr,
						 unsigned n, const char *name)
{
	if (!arr || !name)
		return NULL;
	for (unsigned i = 0; i < n; i++)
		if (strcmp(arr[i].name, name) == 0)
			return &arr[i];
	return NULL;
}

const struct rpp_tensor_desc *rpp_graph_find_input(const struct rpp_graph *g, const char *name)
{
	return g ? find_tensor(g->inputs, g->num_inputs, name) : NULL;
}

const struct rpp_tensor_desc *rpp_graph_find_output(const struct rpp_graph *g, const char *name)
{
	return g ? find_tensor(g->outputs, g->num_outputs, name) : NULL;
}

int rpp_graph_set_input(struct rpp_ctx *ctx, const struct rpp_graph *g,
			const char *name, const void *data, size_t len)
{
	const struct rpp_tensor_desc *t = rpp_graph_find_input(g, name);
	if (!t || !data || len == 0 || len > t->byte_size) {
		errno = t ? EINVAL : ENOENT;
		return -1;
	}
	return rpp_dma_write(ctx, data, len, t->dev_addr);
}

int rpp_graph_get_output(struct rpp_ctx *ctx, const struct rpp_graph *g,
			 const char *name, void *out, size_t len)
{
	const struct rpp_tensor_desc *t = rpp_graph_find_output(g, name);
	if (!t || !out || len == 0 || len > t->byte_size) {
		errno = t ? EINVAL : ENOENT;
		return -1;
	}
	return rpp_dma_read(ctx, out, len, t->dev_addr);
}

void rpp_arena_init(struct rpp_arena *a, uint64_t base, uint64_t size)
{
	if (!a)
		return;
	a->base = base;
	a->size = size;
	a->cursor = 0;
}

uint64_t rpp_arena_alloc(struct rpp_arena *a, size_t len, size_t align)
{
	uint64_t mask, aligned, end;

	if (!a || len == 0)
		return 0;
	if (align == 0 || (align & (align - 1)) != 0)
		align = 64;
	mask = (uint64_t)align - 1ULL;
	aligned = (a->base + a->cursor + mask) & ~mask;
	end = aligned + (uint64_t)len;
	if (end < aligned || end > a->base + a->size)
		return 0;
	a->cursor = end - a->base;
	return aligned;
}

void rpp_arena_reset(struct rpp_arena *a)
{
	if (a)
		a->cursor = 0;
}

int rpp_ring_init(struct rpp_ctx *ctx, struct rpp_ring *ring,
		  uint32_t base_ddr, uint32_t capacity, uint32_t empty_ring_base)
{
	if (!ctx || !ring || capacity == 0) {
		errno = EINVAL;
		return -1;
	}
	if (rpp_sched_init(ctx, empty_ring_base) < 0)
		return -1;
	ring->base_ddr = base_ddr;
	ring->capacity = capacity;
	ring->next_tid = 0;
	ring->armed = false;
	return 0;
}

int rpp_ring_submit(struct rpp_ctx *ctx, struct rpp_ring *ring,
		    const struct rpp_sche_desc *desc, int timeout_ms,
		    struct rpp_exec_result *res)
{
	uint32_t tid, desc_start, desc_end, expect_comp_off;
	uint16_t end_id;
	bool want_irq;

	if (!ctx || !ring || !desc) {
		errno = EINVAL;
		return -1;
	}
	if (ring->next_tid >= ring->capacity) {
		ring->next_tid = 0;
		ring->armed = false;
	}
	tid = ring->next_tid;
	desc_start = ring->base_ddr + tid * RPP_SCHE_DESC_SIZE;
	desc_end = desc_start + RPP_SCHE_DESC_SIZE;
	expect_comp_off = desc_start + 0xA0U;
	end_id = (uint16_t)((desc->end_word >> 8) & 0xfffU);
	want_irq = (desc->end_word & 0x20U) != 0;

	if (rpp_dma_write(ctx, desc, sizeof(*desc), desc_start) < 0)
		return -1;
	if (rd32(ctx->sched, SCHED_IDLE_MASK) == 0xffffffffU) {
		errno = ENODEV;
		return -1;
	}

	rpp_sched_reset_event(ctx, end_id);

	uint64_t t0 = now_us();
	if (!ring->armed) {
		wr32(ctx->sched, Q_HEAD_BASE(1), desc_start);
		wr32(ctx->sched, Q_TAIL(1), desc_start);
		wr32(ctx->sched, Q_START(1), 1);
		ring->armed = true;
	}

	uint32_t cur_before = rd32(ctx->sched, Q_CUR_HEAD(1));
	wr32(ctx->sched, Q_TAIL(1), desc_end);
	wr32(ctx->sched, Q_UPDATE(1), 1);

	uint64_t deadline = t0 + (uint64_t)(timeout_ms > 0 ? timeout_ms : 2000) * 1000ULL;
	bool cur_done = false, comp_latched = false;

	/* Tight spin first (sub-100us hardware completion), then sleep */
	for (unsigned spin = 0; spin < 2000; spin++) {
		uint32_t cur = rd32(ctx->sched, Q_CUR_HEAD(1));
		uint32_t idle = rd32(ctx->sched, SCHED_IDLE_MASK);
		uint32_t comp_st = rd32(ctx->sched, COMP_STATUS);
		uint32_t comp_off = rd32(ctx->sched, COMP_PAYLOAD_OFF);

		if (cur == desc_end && ((idle >> 1) & 1U))
			cur_done = true;
		if (comp_st != 0 && comp_off == expect_comp_off)
			comp_latched = true;
		if (cur_done && (!want_irq || comp_latched))
			break;
	}
	while (!(cur_done && (!want_irq || comp_latched)) && now_us() < deadline) {
		uint32_t cur = rd32(ctx->sched, Q_CUR_HEAD(1));
		uint32_t idle = rd32(ctx->sched, SCHED_IDLE_MASK);
		uint32_t comp_st = rd32(ctx->sched, COMP_STATUS);
		uint32_t comp_off = rd32(ctx->sched, COMP_PAYLOAD_OFF);

		if (cur == desc_end && ((idle >> 1) & 1U))
			cur_done = true;
		if (comp_st != 0 && comp_off == expect_comp_off)
			comp_latched = true;
		if (cur_done && (!want_irq || comp_latched))
			break;
		usleep(20);
	}

	uint64_t dt_us = now_us() - t0;
	uint32_t cur_after = rd32(ctx->sched, Q_CUR_HEAD(1));
	uint32_t idle_after = rd32(ctx->sched, SCHED_IDLE_MASK);
	uint32_t comp_st_after = rd32(ctx->sched, COMP_STATUS);
	uint32_t comp_off_after = rd32(ctx->sched, COMP_PAYLOAD_OFF);

	if (comp_latched)
		wr32(ctx->sched, COMP_ACK, 1);

	ring->next_tid++;
	if (res) {
		res->elapsed_us = dt_us;
		res->cur_head_before = cur_before;
		res->cur_head_after = cur_after;
		res->idle_mask = idle_after & 0x3ffU;
		res->comp_status = comp_st_after;
		res->comp_payload_off = comp_off_after;
		res->got_irq = false;
		res->completed = cur_done;
	}
	return cur_done ? 0 : -1;
}
