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
	dev_writes++;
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

	engine_enable(rdev, RPP_ENGINE_WRITE, true);
	engine_enable(rdev, RPP_ENGINE_READ, true);

	dev_info(rdev->dev, "eDMA: %u write / %u read channels\n",
		 rdev->num_wr_chans, rdev->num_rd_chans);
	return 0;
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
 * MSI handler. Transfers complete by polling INT_STATUS (see top comment), so
 * the ISR only accounts the interrupt; it must not clear INT_STATUS or the
 * poller would miss the completion. Returning IRQ_HANDLED for every MSI is
 * correct because MSI is never shared.
 */
irqreturn_t rpp_edma_irq(int irq, void *data)
{
	struct rpp_dev *rdev = data;

	rdev->irq_count++;
	return IRQ_HANDLED;
}

/*
 * One single-block transfer on (engine, ch). Mirrors FUN_140008200/80c0:
 * bounds checks, enable engine, CONTROL1 = 0x04000018, CONTROL1_HI = 0,
 * SIZE, SAR, DAR, weight 0, doorbell. Caller holds xfer_lock[engine].
 *
 * timeout: Windows poll-iteration count (10 us each), as passed to
 * rpp_mpu_xfer. The done-bit wait is additionally bounded by 5 s, the
 * Windows event wait.
 */
int rpp_edma_xfer(struct rpp_dev *rdev, int engine, int ch, u64 sar, u64 dar,
		  u32 len, u32 timeout, bool *safe)
{
	u32 stat_reg = eng_reg(engine, DW_EDMA_WRITE_INT_STATUS, DW_EDMA_READ_INT_STATUS);
	u32 clr_reg = eng_reg(engine, DW_EDMA_WRITE_INT_CLEAR, DW_EDMA_READ_INT_CLEAR);
	u32 db_reg = eng_reg(engine, DW_EDMA_WRITE_DOORBELL, DW_EDMA_READ_DOORBELL);
	u32 done = BIT(ch), abort = BIT(16 + ch), st, v;
	int ret;

	/*
	 * *safe tells the caller whether its buffer/pages may be released. It
	 * is true only after we observe a valid, readable CONTROL1 showing the
	 * channel left running/halted, OR when nothing was ever submitted to the
	 * hardware (sim, early argument errors, poisoned engine). It is false
	 * whenever the device may still be touching the buffer; the caller then
	 * quarantines instead of freeing. An all-ones read never sets it true.
	 */
	if (safe)
		*safe = true;

	if (ch >= (engine == RPP_ENGINE_WRITE ? rdev->num_wr_chans : rdev->num_rd_chans))
		return -EINVAL;
	if (len == 0 || len > DW_EDMA_MAX_XFER)
		return -EINVAL;

	/* Device gone: nothing was submitted, buffer stays safe to release. */
	if (rpp_dev_is_dead(rdev))
		return -ENODEV;

	/*
	 * A poisoned engine has an un-stopped transfer behind it; refuse new
	 * work before touching any register (P1, no clear path exists).
	 */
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

	/* FUN_14000f3a0: wait for the channel to leave running/halted (99999 x 10 us) */
	ret = readx_poll_timeout(ioread32, rdev->edma + ch_reg(engine, ch, DW_EDMA_CH_CONTROL1),
				 v, !ch_busy((v >> 5) & 3), 10, 1000000);
	if (ret) {
		dev_err(rdev->dev, "eDMA %s ch%d stuck busy (CONTROL1 %#x)\n",
			engine ? "rd" : "wr", ch, v);
		return -EBUSY;	/* nothing submitted this call; buffer still safe */
	}

	ew(rdev, clr_reg, done | abort);
	engine_enable(rdev, engine, true);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1), DW_EDMA_CTRL1_SINGLE);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1_HI), 0);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SIZE), len);
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SAR_LO), lower_32_bits(sar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_SAR_HI), upper_32_bits(sar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_DAR_LO), lower_32_bits(dar));
	ew(rdev, ch_reg(engine, ch, DW_EDMA_CH_DAR_HI), upper_32_bits(dar));
	/* FUN_14000622c: arbitration weight for this channel = 0 */
	{
		u32 arb = eng_reg(engine, ch < 4 ? DW_EDMA_WRITE_ARB_LO : DW_EDMA_WRITE_ARB_HI,
				  ch < 4 ? DW_EDMA_READ_ARB_LO : DW_EDMA_READ_ARB_HI);
		u32 shift = (ch & 3) * 5;

		ew(rdev, arb, er(rdev, arb) & ~(0x1fu << shift));
	}
	wmb();
	ew(rdev, db_reg, ch & 7);	/* FUN_140005ec0, abort bit clear */

	/* From here the engine owns the buffer until we prove otherwise. */
	ret = readx_poll_timeout(ioread32, rdev->edma + stat_reg, v,
				 (v & (done | abort)) || v == 0xffffffff, 10, 5000000);
	if (ret || v == 0xffffffff || (v & abort)) {
		bool gone = (v == 0xffffffff);

		dev_err(rdev->dev, "eDMA %s ch%d %s (INT_STATUS %#x, CONTROL1 %#x, %#x B %#llx->%#llx)\n",
			engine ? "rd" : "wr", ch,
			ret ? "timeout" : gone ? "device gone" : "abort",
			v, gone ? 0xffffffff : er(rdev, ch_reg(engine, ch, DW_EDMA_CH_CONTROL1)),
			len, sar, dar);
		if (!gone) {
			/* FUN_140005ec0 with abort=1: request stop, then confirm */
			ew(rdev, db_reg, BIT(31) | (ch & 7));
			ew(rdev, clr_reg, done | abort);
		}
		rpp_edma_mark_unstopped(rdev, engine, gone ? RPP_STOP_BOTH : RPP_STOP_ENGINE,
					safe, ch);
		return ret ? -ETIMEDOUT : -EIO;
	}
	ew(rdev, clr_reg, done | abort);

	/* FUN_14000f3a0 tail: channel must report idle within timeout x 10 us */
	ret = readx_poll_timeout(ioread32, rdev->edma + ch_reg(engine, ch, DW_EDMA_CH_CONTROL1),
				 v, !ch_busy((v >> 5) & 3), 10, (u64)max(timeout, 1u) * 10);
	if (ret) {
		st = (v >> 5) & 3;
		dev_err(rdev->dev, "eDMA %s ch%d done but status %u\n",
			engine ? "rd" : "wr", ch, st);
		if (v == 0xffffffff) {
			rpp_edma_mark_unstopped(rdev, engine, RPP_STOP_BOTH, safe, ch);
			return -EIO;
		}
		/* done-but-busy: request abort, then poison without claiming stop */
		ew(rdev, db_reg, BIT(31) | (ch & 7));
		ew(rdev, clr_reg, done | abort);
		rpp_edma_mark_unstopped(rdev, engine, RPP_STOP_ENGINE, safe, ch);
		return -ETIMEDOUT;
	}
	/* valid, readable CONTROL1 observed not-busy: buffer release is safe */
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
