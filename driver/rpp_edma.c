// SPDX-License-Identifier: GPL-2.0-only
/*
 * Synopsys DesignWare eDMA engine handling for RPP / AzureBlade
 */

#include "rpp_drv.h"
#include <linux/delay.h>

static void edma_write32(struct rpp_dev *rdev, u32 reg, u32 val)
{
	iowrite32(val, rdev->edma + reg);
}

static u32 edma_read32(struct rpp_dev *rdev, u32 reg)
{
	return ioread32(rdev->edma + reg);
}

static void __iomem *edma_ch_base(struct rpp_dev *rdev, int dir, int ch)
{
	u32 offset = (dir == 0 ? DW_EDMA_WR_CH_BASE : DW_EDMA_RD_CH_BASE) +
		     (ch * DW_EDMA_CH_STRIDE);
	return rdev->edma + offset;
}

int rpp_edma_init(struct rpp_dev *rdev)
{
	u32 ctrl;
	int i;

	/* 1. Disable both engines */
	edma_write32(rdev, DW_EDMA_WRITE_ENGINE_EN, 0);
	edma_write32(rdev, DW_EDMA_READ_ENGINE_EN, 0);

	/* 2. Read channel counts */
	ctrl = edma_read32(rdev, DW_EDMA_CTRL);
	rdev->num_wr_chans = ctrl & 0xf;
	rdev->num_rd_chans = (ctrl >> 16) & 0xf;

	if (rdev->num_wr_chans > 8)
		rdev->num_wr_chans = 8;
	if (rdev->num_rd_chans > 8)
		rdev->num_rd_chans = 8;

	dev_info(rdev->dev, "eDMA discovered: %u write channels, %u read channels\n",
		 rdev->num_wr_chans, rdev->num_rd_chans);

	if (rdev->num_wr_chans == 0 && rdev->num_rd_chans == 0) {
		dev_err(rdev->dev, "eDMA reports 0 channels! Aborting.\n");
		return -ENODEV;
	}

	/* 3. Allocate descriptor memory for each channel */
	for (i = 0; i < rdev->num_wr_chans; i++) {
		struct rpp_edma_chan *ch = &rdev->wr_chans[i];
		ch->id = i;
		ch->dir = 0; /* Write / H2D */
		mutex_init(&ch->lock);
		init_waitqueue_head(&ch->wq);

		ch->desc_ring = dma_alloc_coherent(rdev->dev,
						   sizeof(struct rpp_edma_desc) * 4,
						   &ch->desc_phys,
						   GFP_KERNEL);
		if (!ch->desc_ring) {
			dev_err(rdev->dev, "Failed to allocate write channel %d descriptors\n", i);
			return -ENOMEM;
		}
	}

	for (i = 0; i < rdev->num_rd_chans; i++) {
		struct rpp_edma_chan *ch = &rdev->rd_chans[i];
		ch->id = i;
		ch->dir = 1; /* Read / D2H */
		mutex_init(&ch->lock);
		init_waitqueue_head(&ch->wq);

		ch->desc_ring = dma_alloc_coherent(rdev->dev,
						   sizeof(struct rpp_edma_desc) * 4,
						   &ch->desc_phys,
						   GFP_KERNEL);
		if (!ch->desc_ring) {
			dev_err(rdev->dev, "Failed to allocate read channel %d descriptors\n", i);
			return -ENOMEM;
		}
	}

	/* 4. Enable both engines */
	edma_write32(rdev, DW_EDMA_WRITE_ENGINE_EN, 1);
	edma_write32(rdev, DW_EDMA_READ_ENGINE_EN, 1);

	return 0;
}

void rpp_edma_cleanup(struct rpp_dev *rdev)
{
	int i;

	/* Disable engines */
	edma_write32(rdev, DW_EDMA_WRITE_ENGINE_EN, 0);
	edma_write32(rdev, DW_EDMA_READ_ENGINE_EN, 0);

	for (i = 0; i < rdev->num_wr_chans; i++) {
		struct rpp_edma_chan *ch = &rdev->wr_chans[i];
		if (ch->desc_ring) {
			dma_free_coherent(rdev->dev,
					  sizeof(struct rpp_edma_desc) * 4,
					  ch->desc_ring,
					  ch->desc_phys);
			ch->desc_ring = NULL;
		}
	}

	for (i = 0; i < rdev->num_rd_chans; i++) {
		struct rpp_edma_chan *ch = &rdev->rd_chans[i];
		if (ch->desc_ring) {
			dma_free_coherent(rdev->dev,
					  sizeof(struct rpp_edma_desc) * 4,
					  ch->desc_ring,
					  ch->desc_phys);
			ch->desc_ring = NULL;
		}
	}
}

/*
 * Low-level single DMA transfer submit and poll completion
 */
static int rpp_edma_transfer_sync(struct rpp_dev *rdev, int dir, int ch_idx,
				  dma_addr_t src_phys, dma_addr_t dst_phys,
				  size_t len, int timeout_ms)
{
	struct rpp_edma_chan *chan;
	void __iomem *ch_base;
	u32 doorbell_reg;
	int timeout_us = timeout_ms * 1000;
	u32 status;

	if (dir == 0) {
		if (ch_idx >= rdev->num_wr_chans)
			return -EINVAL;
		chan = &rdev->wr_chans[ch_idx];
		doorbell_reg = DW_EDMA_WRITE_DOORBELL;
	} else {
		if (ch_idx >= rdev->num_rd_chans)
			return -EINVAL;
		chan = &rdev->rd_chans[ch_idx];
		doorbell_reg = DW_EDMA_READ_DOORBELL;
	}

	mutex_lock(&chan->lock);

	ch_base = edma_ch_base(rdev, dir, ch_idx);

	/*
	 * Single-block transfer, matching the Windows mailbox path
	 * (FUN_1400080c0): CONTROL1 + SIZE + SAR + DAR, then doorbell. SAR/DAR
	 * go straight into the channel registers; no linked-list descriptor
	 * (that is the separate bulk scatter/gather path, not this one).
	 */
	iowrite32(DW_EDMA_CH_CTRL_SINGLE, ch_base + DW_EDMA_CH_CONTROL1);
	iowrite32(0, ch_base + DW_EDMA_CH_CONTROL1_HIGH);
	iowrite32(len, ch_base + DW_EDMA_CH_SIZE);
	iowrite32(lower_32_bits(src_phys), ch_base + DW_EDMA_CH_SAR_LOW);
	iowrite32(upper_32_bits(src_phys), ch_base + DW_EDMA_CH_SAR_HIGH);
	iowrite32(lower_32_bits(dst_phys), ch_base + DW_EDMA_CH_DAR_LOW);
	iowrite32(upper_32_bits(dst_phys), ch_base + DW_EDMA_CH_DAR_HIGH);

	/* Ring doorbell */
	edma_write32(rdev, doorbell_reg, ch_idx & 0x7);

	/* Poll for completion: status = (val >> 5) & 3; 0 or 3 means idle/done */
	while (timeout_us > 0) {
		status = (ioread32(ch_base + DW_EDMA_CH_CONTROL1) >> 5) & 0x3;
		if (status == 0 || status == 3) {
			mutex_unlock(&chan->lock);
			return 0;
		}
		udelay(10);
		timeout_us -= 10;
	}

	mutex_unlock(&chan->lock);
	dev_warn(rdev->dev, "eDMA transfer timed out (dir=%d ch=%d status=%d)\n",
		 dir, ch_idx, status);
	return -ETIMEDOUT;
}

/*
 * MPU Mailbox Transfer (rpp_mpu_xfer)
 * dir: 0 = read from MPU/device (D2H), 1 = write to MPU/device (H2D)
 */
int rpp_mpu_xfer(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len, int dir, int timeout_ms)
{
	void *bounce_buf;
	dma_addr_t bounce_phys;
	int ret;

	if (!buf || len == 0)
		return -EINVAL;

	/* Allocate coherent buffer for host side of DMA */
	bounce_buf = dma_alloc_coherent(rdev->dev, len, &bounce_phys, GFP_KERNEL);
	if (!bounce_buf)
		return -ENOMEM;

	/*
	 * The eDMA lives on the endpoint, so engine names are from the
	 * device's point of view (matches the Windows driver):
	 *   "read"  engine: PCIe (host) -> local, SAR = host,   DAR = device
	 *   "write" engine: local -> PCIe (host), SAR = device, DAR = host
	 * The wrong engine makes the device DMA to arbitrary host physical
	 * addresses (dev_addr is not a host address) and hangs the machine.
	 */
	if (dir == 1) { /* Write to device: host -> device => rd engine */
		mutex_lock(&rdev->mpu_wr_lock);
		memcpy(bounce_buf, buf, len);
		ret = rpp_edma_transfer_sync(rdev, 1 /* rd engine */, 0 /* ch 0 */,
					    bounce_phys, (dma_addr_t)dev_addr,
					    len, timeout_ms);
		mutex_unlock(&rdev->mpu_wr_lock);
	} else { /* Read from device: device -> host => wr engine */
		mutex_lock(&rdev->mpu_rd_lock);
		ret = rpp_edma_transfer_sync(rdev, 0 /* wr engine */, 0 /* ch 0 */,
					    (dma_addr_t)dev_addr, bounce_phys,
					    len, timeout_ms);
		if (ret == 0)
			memcpy(buf, bounce_buf, len);
		mutex_unlock(&rdev->mpu_rd_lock);
	}

	dma_free_coherent(rdev->dev, len, bounce_buf, bounce_phys);
	return ret;
}
