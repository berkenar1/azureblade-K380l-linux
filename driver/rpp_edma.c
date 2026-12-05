// SPDX-License-Identifier: GPL-2.0-only
/*
 * DesignWare eDMA (unrolled map) for RPP. Port of the Windows HAL
 * (rpp_hal_dma.c / rpp_hal_pcie.c):
 *
 *   HalDmaInit            FUN_140006ca8  -> rpp_edma_init
 *   submit single block   FUN_140008200 + FUN_1400080c0 -> rpp_edma_xfer
 *   rpp_mpu_xfer          FUN_14000f3a0 -> rpp_mpu_xfer
 *
 * Completion: Windows waits on a per-direction event (devext+0xe68 read /
 * +0xe38 write, 5 s) signalled from the MSI DPC, then polls the channel status
 * every 10 us for `timeout` iterations. Linux polls the engine INT_STATUS
 * done/abort bit for the channel (these latch independently of the IMWR /
 * MSI path), acknowledges it, and then performs the same channel-status poll.
 * This avoids the race where CONTROL1[6:5] still shows "stopped" from the
 * previous transfer immediately after the doorbell.
 */
#include "rpp_drv.h"
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/interrupt.h>
#include <linux/iopoll.h>
#include <linux/slab.h>
#include <linux/mm.h>
#include <linux/moduleparam.h>
#include <linux/kthread.h>
#include <linux/completion.h>

/*
 * Test-only fault injection (sim builds). Arm via
 * /sys/module/rpp/parameters/sim_fault before a transfer:
 *   1 = next sim transfer reports an engine-level unprovable stop
 *   2 = next sim transfer reports device-gone (all-ones, both engines)
 * One-shot: cleared to 0 when it fires. Ignored on real hardware.
 */
static uint sim_fault;
module_param(sim_fault, uint, 0644);
MODULE_PARM_DESC(sim_fault, "test only: 1=engine stall, 2=device gone on next sim DMA");

/* Observable: number of entries ever added to any rdev quarantine list. */
static unsigned int quar_count;
module_param(quar_count, uint, 0444);
MODULE_PARM_DESC(quar_count, "read-only: quarantined DMA buffers (DMA stop unproven)");

/*
 * Observable: number of device MMIO writes actually issued. P2 must drive this
 * to a standstill once the device-dead latch is set; the sim test samples it
 * before and after a device-gone fault, and across remove/unload.
 */
static unsigned int dev_writes;
module_param(dev_writes, uint, 0444);
MODULE_PARM_DESC(dev_writes, "read-only: device MMIO writes issued (frozen after device-dead)");

/* Observable: 1 once any rdev has latched device-dead (one-way). */
static unsigned int dead_events;
module_param(dead_events, uint, 0444);
MODULE_PARM_DESC(dead_events, "read-only: device-dead latches observed");

/*
 * ---- Test-only MMIO interleaving hook (isolated from production) ----
 *
 * The device-loss contract is: ew()/er() check rpp_dev_is_dead() ONCE and, if
 * the device was live at that check, proceed to the MMIO. There is no barrier
 * pairing the check with the store, so an access already admitted past the
 * check completes even if another CPU latches device-dead in between. This
 * block lets a self-test observe that decision through the real ew() without
 * touching hardware:
 *
 *   - ew_mock_sink, when non-NULL, replaces the iowrite32() in ew() with a
 *     store into test RAM. It is NULL in every normal path (production and
 *     ordinary sim), so this adds no behaviour unless the self-test arms it.
 *   - ew_gate_armed, when true, makes ew() wait on ew_reached/ew_release
 *     EXACTLY ONCE, after the liveness check and before the (mocked) store,
 *     so the test can inject a concurrent rpp_mark_dead() into that window
 *     using explicit completions, not sleeps.
 *
 * Everything here is driven only by rpp_edma_selftest_lossrace(), which runs
 * only under sim=1 when explicitly invoked. None of it is reachable on real
 * hardware paths.
 */
static u32 *ew_mock_sink;		/* test RAM backing the mocked register */
static bool ew_gate_armed;		/* gate the next ew() exactly once */
static bool ew_gate_used;		/* one-shot guard */
static DECLARE_COMPLETION(ew_reached);	/* ew() has passed the live check */
static DECLARE_COMPLETION(ew_release);	/* test says: now do the store */

/*
 * P2 device-dead latch. Set when a register reads all-ones: the endpoint has
 * dropped off the bus. Idempotent and one-way (no in-tree clear). It does NOT
 * touch engine_poisoned[] or the quarantine list; those persist independently.
 */
void rpp_mark_dead(struct rpp_dev *rdev, const char *who)
{
	if (READ_ONCE(rdev->device_dead))
		return;
	WRITE_ONCE(rdev->device_dead, true);
	dead_events++;
	dev_err(rdev->dev, "device dead (all-ones via %s); suppressing all MMIO\n", who);
}

/*
 * ---- Loss-race self-test (sim only; off by default) ----
 *
 * Observes the real ew() decision when device-dead is latched *after* ew()'s
 * liveness check but *before* its store. Result is published read-only:
 *   selftest_lossrace_result:
 *     0 = not run
 *     1 = the admitted write reached the mock backend AFTER loss was latched
 *         (contract: already-admitted access completes)
 *     2 = the admitted write was suppressed (would mean a barrier/recheck)
 *     3 = harness error (kthread or ordering failure)
 *
 * This runs only via `sim=1` + writing 1 to selftest_lossrace, and uses the
 * gate/mock hook above. It never maps real MMIO and is never invoked on a
 * hardware path.
 */
static unsigned int selftest_lossrace_result;
module_param(selftest_lossrace_result, uint, 0444);
MODULE_PARM_DESC(selftest_lossrace_result,
		 "read-only: 0=not run 1=write-after-loss 2=suppressed 3=harness-error");

struct ew_race_ctx {
	struct rpp_dev *rdev;
	u32 sink;
};

static inline void ew(struct rpp_dev *rdev, u32 reg, u32 v);	/* defined below */

static int ew_race_writer(void *data)
{
	struct ew_race_ctx *ctx = data;

	/* Drive one real ew(); it will block in the armed gate after the check. */
	ew(ctx->rdev, 0x1234, 0xa5a5a5a5);
	return 0;
}

extern bool rpp_selftest_enabled(void);	/* defined in rpp_main.c, sim gate */

static int selftest_lossrace_set(const char *val, const struct kernel_param *kp)
{
	struct ew_race_ctx ctx;
	struct task_struct *t;
	unsigned int trigger;
	int ret;

	ret = kstrtouint(val, 0, &trigger);
	if (ret)
		return ret;
	if (trigger != 1)
		return -EINVAL;
	if (!rpp_selftest_enabled()) {
		/* not sim: refuse, never touch the hook on a hardware build */
		return -EPERM;
	}

	/* Fresh state for a single, one-shot run. */
	reinit_completion(&ew_reached);
	reinit_completion(&ew_release);
	ew_gate_used = false;
	ctx.rdev = kzalloc(sizeof(*ctx.rdev), GFP_KERNEL);
	if (!ctx.rdev)
		return -ENOMEM;
	ctx.rdev->dev = NULL;		/* dev_err(NULL, ...) is safe */
	ctx.rdev->sim = true;
	ctx.rdev->device_dead = false;	/* start live */
	ctx.sink = 0;

	ew_mock_sink = &ctx.sink;	/* route this ew() to test RAM */
	WRITE_ONCE(ew_gate_armed, true);

	t = kthread_run(ew_race_writer, &ctx, "rpp-ewrace");
	if (IS_ERR(t)) {
		selftest_lossrace_result = 3;
		goto out;
	}

	/* Wait until ew() is past the liveness check, inside the gate. */
	if (!wait_for_completion_timeout(&ew_reached, msecs_to_jiffies(2000))) {
		selftest_lossrace_result = 3;
		WRITE_ONCE(ew_gate_armed, false);
		complete(&ew_release);
		kthread_stop(t);
		goto out;
	}

	/* Thread B: latch device loss while A is parked after its check. */
	rpp_mark_dead(ctx.rdev, "selftest-lossrace");

	/* Release A and let it finish its (mocked) store. */
	complete(&ew_release);
	kthread_stop(t);		/* writer has returned; this just reaps */

	/*
	 * ctx.sink != 0 means the admitted write landed AFTER loss was latched.
	 * That is the real, current contract: ew() checks liveness once and
	 * has no barrier re-checking it before the store.
	 */
	selftest_lossrace_result = (ctx.sink == 0xa5a5a5a5) ? 1 : 2;
out:
	WRITE_ONCE(ew_gate_armed, false);
	ew_mock_sink = NULL;
	kfree(ctx.rdev);	/* sole owner; never registered anywhere */
	return strlen(val);
}

static const struct kernel_param_ops selftest_lossrace_ops = {
	.set = selftest_lossrace_set,
};
module_param_cb(selftest_lossrace, &selftest_lossrace_ops, NULL, 0200);
MODULE_PARM_DESC(selftest_lossrace, "test only: write 1 (sim) to run the check->loss->write race");

/*
 * P1 DMA recovery. When a transfer cannot be proven to have stopped, the
 * caller's buffer/pages must not be returned to any allocator (the engine may
 * still DMA into them). Instead the resources are moved here and the owning
 * rdev is pinned (kref) so nothing underneath is freed. Nothing in-tree ever
 * drains this list or clears engine_poisoned[]: that requires a reset with
 * proven hardware-stop semantics, which does not exist yet.
 */
enum rpp_quar_kind { RPP_QUAR_COHERENT, RPP_QUAR_PAGES };

struct rpp_quar {
	struct list_head node;
	enum rpp_quar_kind kind;
	/* COHERENT */
	void *cpu;
	dma_addr_t bus;
	size_t len;
	/* PAGES */
	struct page **pages;
	unsigned int npages;
	struct sg_table sgt;
	enum dma_data_direction dir;
};

static void rpp_quar_add(struct rpp_dev *rdev, struct rpp_quar *q)
{
	kref_get(&rdev->ref);		/* keep rdev + everything under it alive */
	spin_lock(&rdev->quarantine_lock);
	list_add_tail(&q->node, &rdev->quarantine);
	quar_count++;
	spin_unlock(&rdev->quarantine_lock);
}

void rpp_quarantine_coherent(struct rpp_dev *rdev, void *cpu, dma_addr_t bus, size_t len)
{
	struct rpp_quar *q = kzalloc(sizeof(*q), GFP_KERNEL);

	if (!q) {
		/* last resort: leak the buffer rather than free it under live DMA */
		dev_err(rdev->dev, "quarantine alloc failed; leaking %zu B coherent buffer\n", len);
		return;
	}
	q->kind = RPP_QUAR_COHERENT;
	q->cpu = cpu;
	q->bus = bus;
	q->len = len;
	rpp_quar_add(rdev, q);
	dev_warn(rdev->dev, "quarantined %zu B coherent buffer (DMA stop unproven)\n", len);
}

void rpp_quarantine_pages(struct rpp_dev *rdev, struct page **pages, unsigned int npages,
			  struct sg_table *sgt, enum dma_data_direction dir)
{
	struct rpp_quar *q = kzalloc(sizeof(*q), GFP_KERNEL);

	if (!q) {
		/* leak pages pinned + mapping intact rather than risk a UAF DMA */
		dev_err(rdev->dev, "quarantine alloc failed; leaking %u pinned pages\n", npages);
		return;
	}
	q->kind = RPP_QUAR_PAGES;
	q->pages = pages;
	q->npages = npages;
	q->sgt = *sgt;			/* scatterlist memory retained, not freed */
	q->dir = dir;
	rpp_quar_add(rdev, q);
	dev_warn(rdev->dev, "quarantined %u pinned pages + mapping (DMA stop unproven)\n", npages);
}

/*
 * A transfer could not be proven stopped. Record *safe=false so the caller
 * quarantines instead of freeing, and poison the affected engine(s). An
 * all-ones read (RPP_STOP_BOTH) means the device is unreachable: poison both
 * engines, since the shared ch0 mailbox and the other engine cannot be trusted
 * either. This does not assert the transfer stopped; it records that it cannot
 * be shown to have stopped.
 */
static void rpp_edma_mark_unstopped(struct rpp_dev *rdev, int engine,
				    enum rpp_stop how, bool *safe, int ch)
{
	if (safe)
		*safe = false;
	if (how == RPP_STOP_BOTH) {
		rdev->engine_poisoned[RPP_ENGINE_WRITE] = true;
		rdev->engine_poisoned[RPP_ENGINE_READ] = true;
		dev_err(rdev->dev, "eDMA ch%d: device unreachable, both engines poisoned\n", ch);
		/*
		 * All-ones means the endpoint is gone. Latch device-dead so no
		 * further MMIO is issued. This does not clear the poison just set
		 * nor any quarantine entry; both persist independently.
		 */
		rpp_mark_dead(rdev, "edma-xfer");
	} else if (engine >= 0 && engine < 2) {
		rdev->engine_poisoned[engine] = true;
		dev_err(rdev->dev, "eDMA %s ch%d poisoned (stop unproven)\n",
			engine ? "rd" : "wr", ch);
	}
}

static inline void ew(struct rpp_dev *rdev, u32 reg, u32 v)
{
	if (rpp_dev_is_dead(rdev))
		return;
	/*
	 * Test-only window between the liveness check and the store. Off by
	 * default (ew_gate_armed == false), so production/sim behaviour is
	 * unchanged. When armed, block exactly once so the self-test can latch
	 * device-dead concurrently and observe whether this admitted access
	 * still completes.
	 */
	if (unlikely(ew_gate_armed) && !ew_gate_used) {
		ew_gate_used = true;
		complete(&ew_reached);
		wait_for_completion(&ew_release);
	}
	dev_writes++;
	if (unlikely(ew_mock_sink)) {
		WRITE_ONCE(*ew_mock_sink, v);	/* mocked register, not real MMIO */
		return;
	}
	iowrite32(v, rdev->edma + reg);
}

static inline u32 er(struct rpp_dev *rdev, u32 reg)
{
	u32 v;

	if (rpp_dev_is_dead(rdev))
		return RPP_REG_DEAD;
	v = ioread32(rdev->edma + reg);
	if (v == 0xffffffff)
		rpp_mark_dead(rdev, "edma");
	return v;
}

static inline u32 ch_reg(int engine, int ch, u32 off)
{
	return (engine == RPP_ENGINE_WRITE ? DW_EDMA_WR_CH_BASE : DW_EDMA_RD_CH_BASE) +
	       ch * DW_EDMA_CH_STRIDE + off;
}

static inline u32 eng_reg(int engine, u32 wr, u32 rd)
{
	return engine == RPP_ENGINE_WRITE ? wr : rd;
}

/* FUN_140005a98: CONTROL1[6:5]; 1 = running, 2 = halted, 0/3 = idle/stopped */
static bool ch_busy(u32 st)
{
	return st == DW_EDMA_CS_RUNNING || st == DW_EDMA_CS_HALTED;
}

/* FUN_1400060a8 (DmaSetOp): enable/disable an engine; on disable spin up to
 * 200 reads for the bit to clear. */
static void engine_enable(struct rpp_dev *rdev, int engine, bool on)
{
	u32 reg = eng_reg(engine, DW_EDMA_WRITE_ENGINE_EN, DW_EDMA_READ_ENGINE_EN);
	int i;

	ew(rdev, reg, on);
	if (on)
		return;
	for (i = 0; i < 200 && (er(rdev, reg) & 1); i++)
		cpu_relax();
}

/*
 * HalDmaInit (FUN_140006ca8), called from D0 entry after RppInitializeDMA:
 * disable both engines, read channel counts, program done/abort IMWR address
 * and per-channel IMWR data (the endpoint's own MSI address/data, read from
 * config space), re-enable both engines.
 */
int rpp_edma_init(struct rpp_dev *rdev)
{
	u32 ctrl;
	int i;

	engine_enable(rdev, RPP_ENGINE_WRITE, false);
	engine_enable(rdev, RPP_ENGINE_READ, false);

	ctrl = er(rdev, DW_EDMA_CTRL);
	if (ctrl == 0xffffffff) {
		dev_err(rdev->dev, "eDMA registers read all-ones (device not responding)\n");
		return -ENODEV;
	}
	rdev->num_wr_chans = min_t(u32, ctrl & 0xf, DW_EDMA_MAX_CH);
	rdev->num_rd_chans = min_t(u32, (ctrl >> 16) & 0xf, DW_EDMA_MAX_CH);
	if (!rdev->num_wr_chans || !rdev->num_rd_chans) {
		/* Windows fails only if both are 0; the MPU path needs ch 0 of both */
		dev_err(rdev->dev, "eDMA reports %u wr / %u rd channels\n",
			rdev->num_wr_chans, rdev->num_rd_chans);
		return -ENODEV;
	}

	ew(rdev, DW_EDMA_WRITE_DONE_IMWR_LO, lower_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_WRITE_DONE_IMWR_HI, upper_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_WRITE_ABORT_IMWR_LO, lower_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_WRITE_ABORT_IMWR_HI, upper_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_READ_DONE_IMWR_LO, lower_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_READ_DONE_IMWR_HI, upper_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_READ_ABORT_IMWR_LO, lower_32_bits(rdev->imwr_addr));
	ew(rdev, DW_EDMA_READ_ABORT_IMWR_HI, upper_32_bits(rdev->imwr_addr));
	for (i = 0; i < rdev->num_wr_chans; i++)
		if (!rpp_dev_is_dead(rdev)) {
			dev_writes++;
			iowrite16(rdev->imwr_data, rdev->edma + DW_EDMA_WRITE_CH_IMWR_DATA + i * 2);
		}
	for (i = 0; i < rdev->num_rd_chans; i++)
		if (!rpp_dev_is_dead(rdev)) {
			dev_writes++;
			iowrite16(rdev->imwr_data, rdev->edma + DW_EDMA_READ_CH_IMWR_DATA + i * 2);
		}

	ew(rdev, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_INT_CLEAR_ALL);
	ew(rdev, DW_EDMA_READ_INT_CLEAR, DW_EDMA_INT_CLEAR_ALL);

	/* Pre-allocate coherent Linked-List descriptor rings (idempotent across resume) */
	for (i = 0; i < 2; i++) {
		if (!rdev->ll_cpu[i]) {
			rdev->ll_cpu[i] = dma_alloc_coherent(rdev->dev, RPP_EDMA_LL_BYTES,
							     &rdev->ll_bus[i], GFP_KERNEL);
			if (!rdev->ll_cpu[i]) {
				dev_warn(rdev->dev,
					 "eDMA LL ring alloc failed for engine %d (falling back to single-block)\n",
					 i);
			}
		}
	}

	engine_enable(rdev, RPP_ENGINE_WRITE, true);
	engine_enable(rdev, RPP_ENGINE_READ, true);

	dev_info(rdev->dev, "eDMA: %u write / %u read channels (LL ring %s)\n",
		 rdev->num_wr_chans, rdev->num_rd_chans,
		 (rdev->ll_cpu[0] && rdev->ll_cpu[1]) ? "ready" : "disabled");
	return 0;
}

void rpp_edma_free_ll(struct rpp_dev *rdev)
{
	int i;

	for (i = 0; i < 2; i++) {
		if (rdev->ll_cpu[i]) {
			dma_free_coherent(rdev->dev, RPP_EDMA_LL_BYTES,
					  rdev->ll_cpu[i], rdev->ll_bus[i]);
			rdev->ll_cpu[i] = NULL;
			rdev->ll_bus[i] = 0;
		}
	}
}

/* Stop both engines and drop pending interrupt status (suspend / remove). */
void rpp_edma_quiesce(struct rpp_dev *rdev)
{
	if (!rdev->edma)
		return;
	if (rpp_dev_is_dead(rdev))
		return;	/* device gone: no MMIO, engines are moot */
	engine_enable(rdev, RPP_ENGINE_WRITE, false);
	engine_enable(rdev, RPP_ENGINE_READ, false);
	ew(rdev, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_INT_CLEAR_ALL);
	ew(rdev, DW_EDMA_READ_INT_CLEAR, DW_EDMA_INT_CLEAR_ALL);
}

/*
 * MSI vector 0 handler. Reads and clears both eDMA INT_STATUS registers,
 * latches the observed bits into edma_int_seen[], and wakes any channel
 * sleeping in rpp_edma_wait().
 */
irqreturn_t rpp_edma_irq(int irq, void *data)
{
	struct rpp_dev *rdev = data;
	int eng, ch;

	rdev->irq_count++;
	if (rdev->sim || rpp_dev_is_dead(rdev) || !rdev->edma)
		return IRQ_HANDLED;

	for (eng = 0; eng < 2; eng++) {
		u32 stat_reg = eng_reg(eng, DW_EDMA_WRITE_INT_STATUS, DW_EDMA_READ_INT_STATUS);
		u32 clr_reg = eng_reg(eng, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_READ_INT_CLEAR);
		u32 st = er(rdev, stat_reg);

		if (!st || st == 0xffffffff)
			continue;
		ew(rdev, clr_reg, st);
		atomic_or(st, &rdev->edma_int_seen[eng]);
		WRITE_ONCE(rdev->edma_irq_works, true);
		for (ch = 0; ch < DW_EDMA_MAX_CH; ch++)
			if (st & (BIT(ch) | BIT(16 + ch)))
				complete(&rdev->xfer_done[eng][ch]);
	}
	return IRQ_HANDLED;
}

/*
 * Wait for a submitted eDMA transfer (single-block or Linked-List) on
 * (engine, ch) to complete. Uses IRQ-driven completion once MSI vector 0 is
 * proven to deliver eDMA interrupts (bare metal), and falls back to low-latency
 * INT_STATUS polling when IRQ delivery is unavailable (e.g. under VFIO where
 * guest PCI config MSI address differs from the host IOMMU IRTE address).
 */
static int rpp_edma_wait(struct rpp_dev *rdev, int engine, int ch,
			 u32 timeout, bool *safe, const char *tag)
{
	u32 stat_reg = eng_reg(engine, DW_EDMA_WRITE_INT_STATUS, DW_EDMA_READ_INT_STATUS);
	u32 clr_reg = eng_reg(engine, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_READ_INT_CLEAR);
	u32 db_reg = eng_reg(engine, DW_EDMA_WRITE_DOORBELL, DW_EDMA_READ_DOORBELL);
	u32 done = BIT(ch), abort = BIT(16 + ch), mask = done | abort;
	u32 st, v = 0;
	int ret = 0;

	if (rdev->irq > 0 && READ_ONCE(rdev->edma_irq_works)) {
		wait_for_completion_timeout(&rdev->xfer_done[engine][ch],
					    msecs_to_jiffies(5000));
		v = atomic_fetch_andnot(mask, &rdev->edma_int_seen[engine]) & mask;
		if (!v && !rpp_dev_is_dead(rdev)) {
			v = ioread32(rdev->edma + stat_reg);
			if (v != 0xffffffff && (v & mask))
				ew(rdev, clr_reg, v & mask);
		}
		if (v != 0xffffffff && !(v & mask))
			ret = -ETIMEDOUT;
	} else {
		/* Fast-path brief spin for sub-10us segments before sleeping poll */
		int spin;

		for (spin = 0; spin < 200; spin++) {
			v = ioread32(rdev->edma + stat_reg);
			if ((v & mask) || v == 0xffffffff ||
			    (atomic_read(&rdev->edma_int_seen[engine]) & mask))
				break;
			cpu_relax();
		}
		if (!((v & mask) || v == 0xffffffff ||
		      (atomic_read(&rdev->edma_int_seen[engine]) & mask))) {
			ret = readx_poll_timeout(ioread32, rdev->edma + stat_reg, v,
						 (v & mask) || v == 0xffffffff ||
						 (atomic_read(&rdev->edma_int_seen[engine]) & mask),
						 10, 5000000);
		}
		if (!ret) {
			u32 seen = atomic_fetch_andnot(mask, &rdev->edma_int_seen[engine]) & mask;

			if (seen)
				v = seen;
			else if (v != 0xffffffff)
				ew(rdev, clr_reg, v & mask);
		}
	}

	if (ret || v == 0xffffffff || (v & abort)) {
		bool gone = (v == 0xffffffff) || rpp_dev_is_dead(rdev);

		dev_err(rdev->dev, "eDMA %s ch%d %s %s (INT_STATUS %#x, CONTROL1 %#x)\n",
			engine ? "rd" : "wr", ch, tag,
			ret ? "timeout" : gone ? "device gone" : "abort",
			v, gone ? 0xffffffff : er(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1)));
		if (!gone) {
			/* FUN_140005ec0 with abort=1: request stop, then confirm */
			ew(rdev, db_reg, BIT(31) | (ch & 7));
			ew(rdev, clr_reg, mask);
		}
		rpp_edma_mark_unstopped(rdev, engine, gone ? RPP_STOP_BOTH : RPP_STOP_ENGINE,
					safe, ch);
		return ret ? -ETIMEDOUT : -EIO;
	}

	/* FUN_14000f3a0 tail: channel must report idle within timeout x 10 us */
	ret = readx_poll_timeout(ioread32, rdev->edma + ch_reg(engine, ch, DW_EDMA_CH_CONTROL1),
				 v, v == 0xffffffff || !ch_busy((v >> 5) & 3), 10,
				 (u64)max(timeout, 1u) * 10);
	if (v == 0xffffffff) {
		dev_err(rdev->dev, "eDMA %s ch%d %s: device gone during tail poll\n",
			engine ? "rd" : "wr", ch, tag);
		rpp_edma_mark_unstopped(rdev, engine, RPP_STOP_BOTH, safe, ch);
		return -EIO;
	}
	if (ret) {
		st = (v >> 5) & 3;
		dev_err(rdev->dev, "eDMA %s ch%d %s done but status %u\n",
			engine ? "rd" : "wr", ch, tag, st);
		/* done-but-busy: request abort, then poison without claiming stop */
		ew(rdev, db_reg, BIT(31) | (ch & 7));
		ew(rdev, clr_reg, mask);
		rpp_edma_mark_unstopped(rdev, engine, RPP_STOP_ENGINE, safe, ch);
		return -ETIMEDOUT;
	}
	/* valid, readable CONTROL1 observed not-busy: buffer release is safe */
	return 0;
}

static int rpp_edma_prep_ch(struct rpp_dev *rdev, int engine, int ch)
{
	u32 clr_reg = eng_reg(engine, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_READ_INT_CLEAR);
	u32 mask = BIT(ch) | BIT(16 + ch);
	u32 v;
	int ret;

	/* FUN_14000f3a0: wait for the channel to leave running/halted (99999 x 10 us) */
	ret = readx_poll_timeout(ioread32, rdev->edma + ch_reg(engine, ch, DW_EDMA_CH_CONTROL1),
				 v, v == 0xffffffff || !ch_busy((v >> 5) & 3), 10, 1000000);
	if (v == 0xffffffff) {
		dev_err(rdev->dev, "eDMA %s ch%d: device gone before submit (CONTROL1 %#x)\n",
			engine ? "rd" : "wr", ch, v);
		rpp_mark_dead(rdev, "edma-pre");
		return -ENODEV;	/* nothing submitted this call; buffer still safe */
	}
	if (ret) {
		dev_err(rdev->dev, "eDMA %s ch%d stuck busy (CONTROL1 %#x)\n",
			engine ? "rd" : "wr", ch, v);
		return -EBUSY;	/* nothing submitted this call; buffer still safe */
	}
	atomic_andnot(mask, &rdev->edma_int_seen[engine]);
	reinit_completion(&rdev->xfer_done[engine][ch]);
	ew(rdev, clr_reg, mask);
	engine_enable(rdev, engine, true);
	return 0;
}

static void rpp_edma_set_arb_zero(struct rpp_dev *rdev, int engine, int ch)
{
	/* FUN_14000622c: arbitration weight for this channel = 0 */
	u32 arb = eng_reg(engine, ch < 4 ? DW_EDMA_WRITE_ARB_LO : DW_EDMA_WRITE_ARB_HI,
			  ch < 4 ? DW_EDMA_READ_ARB_LO : DW_EDMA_READ_ARB_HI);
	u32 shift = (ch & 3) * 5;

	ew(rdev, arb, er(rdev, arb) & ~(0x1fu << shift));
}

/*
 * One single-block transfer on (engine, ch). Mirrors FUN_140008200/80c0:
 * bounds checks, enable engine, CONTROL1 = 0x04000018, CONTROL1_HI = 0,
 * SIZE, SAR, DAR, weight 0, doorbell. Caller holds xfer_lock[engine].
 */
int rpp_edma_xfer(struct rpp_dev *rdev, int engine, int ch, u64 sar, u64 dar,
		  u32 len, u32 timeout, bool *safe)
{
	u32 db_reg = eng_reg(engine, DW_EDMA_WRITE_DOORBELL, DW_EDMA_READ_DOORBELL);
	int ret;

	if (safe)
		*safe = true;

	if (ch >= (engine == RPP_ENGINE_WRITE ? rdev->num_wr_chans : rdev->num_rd_chans))
		return -EINVAL;
	if (len == 0 || len > DW_EDMA_MAX_XFER)
		return -EINVAL;
	if (rpp_dev_is_dead(rdev))
		return -ENODEV;
	if (engine >= 0 && engine < 2 && rdev->engine_poisoned[engine]) {
		dev_err(rdev->dev, "eDMA %s engine poisoned, refusing submit\n",
			engine ? "rd" : "wr");
		return -EIO;
	}
	if (rdev->sim) {
		if (sim_fault) {
			enum rpp_stop how = sim_fault == 2 ? RPP_STOP_BOTH : RPP_STOP_ENGINE;

			sim_fault = 0;	/* one-shot */
			rpp_edma_mark_unstopped(rdev, engine, how, safe, ch);
			return how == RPP_STOP_BOTH ? -EIO : -ETIMEDOUT;
		}
		return rpp_sim_xfer(rdev, engine, sar, dar, len);
	}

	ret = rpp_edma_prep_ch(rdev, engine, ch);
	if (ret)
		return ret;

	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1), DW_EDMA_CTRL1_SINGLE);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1_HI), 0);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SIZE), len);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SAR_LO), lower_32_bits(sar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SAR_HI), upper_32_bits(sar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_DAR_LO), lower_32_bits(dar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_DAR_HI), upper_32_bits(dar));
	rpp_edma_set_arb_zero(rdev, engine, ch);
	wmb();
	ew(rdev, db_reg, ch & 7);	/* FUN_140005ec0, abort bit clear */

	return rpp_edma_wait(rdev, engine, ch, timeout, safe, "single");
}

/*
 * Scatter-gather Linked-List transfer on (engine, ch). Mirrors Windows
 * FUN_140005f80 (LL_ERR_EN), FUN_140005dec(mode=1, 0x04000300),
 * FUN_140005f34 (LLP), FUN_140005e4c (data elements), FUN_140005ff4 (link
 * terminator with CB=0). Chunks across the pre-allocated 64 KiB LL ring
 * (2,729 data descriptors per doorbell). Caller holds xfer_lock[engine].
 */
int rpp_edma_xfer_sg(struct rpp_dev *rdev, int engine, int ch,
		     struct sg_table *sgt, u64 dev_addr, int dir,
		     u32 timeout, bool *safe)
{
	u32 db_reg = eng_reg(engine, DW_EDMA_WRITE_DOORBELL, DW_EDMA_READ_DOORBELL);
	u32 err_reg = eng_reg(engine, DW_EDMA_WRITE_LL_ERR_EN, DW_EDMA_READ_LL_ERR_EN);
	struct rpp_edma_ll_desc *ring = rdev->ll_cpu[engine];
	struct scatterlist *sg;
	unsigned int i, n = 0;
	u64 dev = dev_addr;
	int ret = 0;

	if (safe)
		*safe = true;
	if (!ring) {
		/* Fallback if LL ring allocation failed at init */
		for_each_sgtable_dma_sg(sgt, sg, i) {
			dma_addr_t h = sg_dma_address(sg);
			u32 len = sg_dma_len(sg);
			bool seg_safe;

			ret = dir == RPP_XFER_WRITE ?
			      rpp_edma_xfer(rdev, engine, ch, h, dev, len, timeout, &seg_safe) :
			      rpp_edma_xfer(rdev, engine, ch, dev, h, len, timeout, &seg_safe);
			if (!seg_safe && safe)
				*safe = false;
			if (ret)
				return ret;
			dev += len;
		}
		return 0;
	}

	if (ch >= (engine == RPP_ENGINE_WRITE ? rdev->num_wr_chans : rdev->num_rd_chans))
		return -EINVAL;
	if (rpp_dev_is_dead(rdev))
		return -ENODEV;
	if (engine >= 0 && engine < 2 && rdev->engine_poisoned[engine]) {
		dev_err(rdev->dev, "eDMA %s engine poisoned, refusing LL submit\n",
			engine ? "rd" : "wr");
		return -EIO;
	}

	for_each_sgtable_dma_sg(sgt, sg, i) {
		dma_addr_t h = sg_dma_address(sg);
		u32 len = sg_dma_len(sg);
		u64 sar = dir == RPP_XFER_WRITE ? (u64)h : dev;
		u64 dar = dir == RPP_XFER_WRITE ? dev : (u64)h;
		bool last_sg = (i + 1 == sgt->nents);
		bool flush;

		ring[n].size = cpu_to_le32(len);
		ring[n].sar_lo = cpu_to_le32(lower_32_bits(sar));
		ring[n].sar_hi = cpu_to_le32(upper_32_bits(sar));
		ring[n].dar_lo = cpu_to_le32(lower_32_bits(dar));
		ring[n].dar_hi = cpu_to_le32(upper_32_bits(dar));
		flush = last_sg || (n + 1 == RPP_EDMA_LL_MAX_DATA);
		ring[n].ctrl = cpu_to_le32(DW_EDMA_LL_CB |
					   (flush ? (DW_EDMA_LL_LIE | DW_EDMA_LL_RIE) : 0));
		n++;
		dev += len;

		if (flush) {
			/* Terminator link element: LLP=1, CB=0 (mismatches CCS=1) */
			memset(&ring[n], 0, sizeof(ring[n]));
			ring[n].ctrl = cpu_to_le32(DW_EDMA_LL_LLP);

			ret = rpp_edma_prep_ch(rdev, engine, ch);
			if (ret)
				return ret;

			ew(rdev, err_reg, er(rdev, err_reg) | BIT(ch) | BIT(16 + ch));
			ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1), DW_EDMA_CTRL1_LL);
			ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1_HI), 0);
			ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_LLP_LO),
			   lower_32_bits(rdev->ll_bus[engine]));
			ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_LLP_HI),
			   upper_32_bits(rdev->ll_bus[engine]));
			rpp_edma_set_arb_zero(rdev, engine, ch);
			wmb();
			ew(rdev, db_reg, ch & 7);

			ret = rpp_edma_wait(rdev, engine, ch, timeout, safe, "ll");
			if (ret)
				return ret;
			n = 0;
		}
	}
	return 0;
}

/*
 * rpp_mpu_xfer (FUN_14000f3a0): copy len bytes between a kernel buffer and a
 * 40-bit MPU device address over eDMA channel 0.
 *   dir RPP_XFER_READ  (0): device -> host, DW write engine, SAR = dev, DAR = host
 *   dir RPP_XFER_WRITE (1): host -> device, DW read engine,  SAR = host, DAR = dev
 * Windows refuses when devext+0xf78 bit0 (link ready) is clear.
 */
static int mpu_xfer(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len,
		    int dir, u32 timeout, bool lock)
{
	int engine = dir == RPP_XFER_WRITE ? RPP_ENGINE_READ : RPP_ENGINE_WRITE;
	dma_addr_t bus;
	void *bounce;
	bool safe;
	int ret;

	if (!buf || !len || len > DW_EDMA_MAX_XFER)
		return -EINVAL;
	if (!(rdev->ready_flags & RPP_READY_LINK))
		return -ENODEV;

	bounce = dma_alloc_coherent(rdev->dev, len, &bus, GFP_KERNEL);
	if (!bounce)
		return -ENOMEM;

	if (lock)
		mutex_lock(&rdev->xfer_lock[engine]);
	else
		lockdep_assert_held(&rdev->xfer_lock[engine]);
	if (dir == RPP_XFER_WRITE) {
		memcpy(bounce, buf, len);
		ret = rpp_edma_xfer(rdev, engine, 0, bus, dev_addr, len, timeout, &safe);
	} else {
		ret = rpp_edma_xfer(rdev, engine, 0, dev_addr, bus, len, timeout, &safe);
		if (!ret)
			memcpy(buf, bounce, len);
	}
	if (lock)
		mutex_unlock(&rdev->xfer_lock[engine]);

	if (safe)
		dma_free_coherent(rdev->dev, len, bounce, bus);
	else
		rpp_quarantine_coherent(rdev, bounce, bus, len);
	return ret;
}

int rpp_mpu_xfer(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len,
		 int dir, u32 timeout)
{
	return mpu_xfer(rdev, dev_addr, buf, len, dir, timeout, true);
}

/* Same, for callers that already hold both xfer locks (rpp_xfer_lock_all) */
int rpp_mpu_xfer_locked(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len,
			int dir, u32 timeout)
{
	return mpu_xfer(rdev, dev_addr, buf, len, dir, timeout, false);
}

/*
 * FUN_14000fb18 / FUN_140010720 take both per-direction transfer mutexes
 * (devext+0xe20 then +0xe50) so no user DMA runs during an MPU power or
 * frequency change.
 */
void rpp_xfer_lock_all(struct rpp_dev *rdev)
{
	mutex_lock(&rdev->xfer_lock[RPP_ENGINE_READ]);
	mutex_lock_nested(&rdev->xfer_lock[RPP_ENGINE_WRITE], SINGLE_DEPTH_NESTING);
}

void rpp_xfer_unlock_all(struct rpp_dev *rdev)
{
	mutex_unlock(&rdev->xfer_lock[RPP_ENGINE_WRITE]);
	mutex_unlock(&rdev->xfer_lock[RPP_ENGINE_READ]);
}
