// SPDX-License-Identifier: GPL-2.0-only
/*
 * PCI glue for the AzureBlade / RPP NPU.
 *
 * Bring-up order follows the Windows driver:
 *   PrepareHardware   FUN_140022d60  map BARs, small-bar detect
 *   D0Entry           FUN_14000499c  link check, iATU, RppInitializeDMA,
 *                                    MSI mirror, HalDmaInit
 *   D0EntryPostIntr   FUN_1400050d8  firmware load, int clear
 */
#include "rpp_drv.h"
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/idr.h>

static DEFINE_IDA(rpp_ida);

/*
 * Crash bisection. 0 = map BARs + read-only probe, 1 = + iATU/eDMA init,
 * 2 = + firmware load (full bring-up). Each stage logs with KERN_EMERG and a
 * short delay so the line reaches the console before a possible bus hang.
 */
static uint stage = 2;
module_param(stage, uint, 0444);
MODULE_PARM_DESC(stage, "bring-up depth: 0 map only, 1 +eDMA init, 2 +firmware (default)");

/*
 * MPU runtime commands are OFF by default: a frequency/voltage or power-state
 * change that the chip does not accept can drop it off the PCIe bus, and the
 * next CPU MMIO read then raises a fatal machine check on the HOST (seen on
 * this laptop, even with the card passed through to a VM).
 *   bit 0: power-state mailbox (0xabcd4405), post-boot "active" + ioctl
 *   bit 1: frequency mailbox (0xabcd4406), post-boot default + ioctl
 *   bit 2: MPU interrupt enable (0xabcd4000 @ cmd_base+0x64, FUN_14000f004)
 */
uint mpu_cmds;
module_param(mpu_cmds, uint, 0444);
MODULE_PARM_DESC(mpu_cmds, "enable MPU mailbox commands: bit0 power, bit1 freq, bit2 isr_en (default 0 = off)");

static uint msi_vecs = 1;
module_param(msi_vecs, uint, 0444);
MODULE_PARM_DESC(msi_vecs, "MSI vectors to request (1 = eDMA only, 16 = also MPU msg/notify like Windows)");

/*
 * MSI: Windows asks for up to 16 messages and uses 0 (eDMA), 1 (MPU message,
 * FUN_14000b1c0) and 10 (MPU notification, FUN_14000ae90). With fewer vectors
 * only the eDMA one exists and the MPU message queue stays empty.
 */
static int rpp_setup_irqs(struct rpp_dev *rdev)
{
	struct pci_dev *pdev = rdev->pdev;
	int n, ret;

	rdev->irq = rdev->irq_msg = rdev->irq_note = -1;
	n = pci_alloc_irq_vectors(pdev, 1, clamp(msi_vecs, 1u, 16u), PCI_IRQ_MSI);
	if (n <= 0)
		return n ? n : -ENOSPC;
	rdev->nvec = n;

	ret = request_irq(pci_irq_vector(pdev, 0), rpp_edma_irq, 0, rdev->name, rdev);
	if (ret)
		goto free;
	rdev->irq = pci_irq_vector(pdev, 0);
	if (n > 1 && !request_irq(pci_irq_vector(pdev, 1), rpp_msg_irq, 0, rdev->name, rdev))
		rdev->irq_msg = pci_irq_vector(pdev, 1);
	if (n > 10 && !request_irq(pci_irq_vector(pdev, 10), rpp_note_irq, 0, rdev->name, rdev))
		rdev->irq_note = pci_irq_vector(pdev, 10);
	dev_info(rdev->dev, "MSI: %d vectors (eDMA%s%s)\n", n,
		 rdev->irq_msg > 0 ? ", MPU msg" : "", rdev->irq_note > 0 ? ", MPU notify" : "");
	return 0;
free:
	pci_free_irq_vectors(pdev);
	rdev->nvec = 0;
	return ret;
}

static void rpp_free_irqs(struct rpp_dev *rdev)
{
	if (rdev->irq_note > 0)
		free_irq(rdev->irq_note, rdev);
	if (rdev->irq_msg > 0)
		free_irq(rdev->irq_msg, rdev);
	if (rdev->irq > 0)
		free_irq(rdev->irq, rdev);
	if (rdev->nvec)
		pci_free_irq_vectors(rdev->pdev);
	rdev->irq = rdev->irq_msg = rdev->irq_note = -1;
	rdev->nvec = 0;
}

#define rpp_step(rdev, fmt, ...) do {					\
	dev_emerg((rdev)->dev, "step: " fmt "\n", ##__VA_ARGS__);	\
	mdelay(50);							\
} while (0)

/* Read-only sanity check of the DBI window before any write. */
static int rpp_probe_dbi(struct rpp_dev *rdev)
{
	u32 id, ctrl;

	rpp_step(rdev, "reading DBI vendor id");
	id = rpp_dbi_read(rdev, 0);
	rpp_step(rdev, "DBI id %#x, reading eDMA CTRL", id);
	ctrl = ioread32(rdev->edma + DW_EDMA_CTRL);
	rpp_step(rdev, "eDMA CTRL %#x", ctrl);
	if (id == 0xffffffff || ctrl == 0xffffffff) {
		dev_err(rdev->dev, "DBI window not responding, refusing to touch hardware\n");
		rpp_mark_dead(rdev, "probe-dbi");
		return -ENODEV;
	}
	return 0;
}

/* Read the PCI command register and require MEM|MASTER, not all-ones
 * (FUN_14000499c / FUN_1400050d8: cfg 0x04 "& 6" check). */
static bool rpp_link_ok(struct rpp_dev *rdev)
{
	u32 v = 0;

	pci_read_config_dword(rdev->pdev, PCI_COMMAND, &v);
	return v != 0xffffffff && (v & (PCI_COMMAND_MEMORY | PCI_COMMAND_MASTER));
}

/*
 * D0 entry (FUN_14000499c), minus the parts Linux core already does
 * (power state, config restore). Windows retrains the link to the
 * advertised max speed via LnkCtl2 + GEN2_CTRL (FUN_14000e0d4); this is left
 * to the PCI core / firmware on Linux and only reported.
 */
static int rpp_hw_init(struct rpp_dev *rdev)
{
	u16 msi_ctl = 0;
	u32 lo = 0, hi = 0, data = 0;
	int msi = rdev->pdev->msi_cap;

	if (!rpp_link_ok(rdev)) {
		dev_err(rdev->dev, "PCIe link / command register not ready\n");
		rdev->ready_flags &= ~RPP_READY_LINK;
		return -EIO;
	}
	rdev->ready_flags |= RPP_READY_LINK;

	/* iATU inbound region 0: BAR0 -> device address 0 (BAR match mode) */
	rpp_dbi_write(rdev, RPP_IATU_IB0_LTAR_LO, 0);
	rpp_dbi_write(rdev, RPP_IATU_IB0_LTAR_HI, 0);
	rpp_dbi_write(rdev, RPP_IATU_IB0_CTRL1, 0);
	rpp_dbi_write(rdev, RPP_IATU_IB0_CTRL2, RPP_IATU_CTRL2_EN_BAR0);

	/*
	 * MSI address/data -> eDMA IMWR target (FUN_140004858 + HalDmaInit).
	 * Windows also copies them into the DBI MSI registers (+0x54..0x5c),
	 * which are the same registers the host config writes already hit, and
	 * forces MSI ctl = 0x1db / mask = 0. Linux owns MSI programming, so we
	 * only read back what the PCI core configured.
	 */
	if (msi && rdev->irq > 0) {
		pci_read_config_word(rdev->pdev, msi + PCI_MSI_FLAGS, &msi_ctl);
		pci_read_config_dword(rdev->pdev, msi + PCI_MSI_ADDRESS_LO, &lo);
		if (msi_ctl & PCI_MSI_FLAGS_64BIT) {
			pci_read_config_dword(rdev->pdev, msi + PCI_MSI_ADDRESS_HI, &hi);
			pci_read_config_dword(rdev->pdev, msi + PCI_MSI_DATA_64, &data);
		} else {
			pci_read_config_dword(rdev->pdev, msi + PCI_MSI_DATA_32, &data);
		}
	}
	rdev->imwr_addr = (u64)hi << 32 | lo;
	rdev->imwr_data = data & 0xffff;

	if (!rdev->small_bar) {
		/* normal-bar only (FUN_14000499c tail) */
		u32 v = ioread32(rdev->bar[RPP_BAR_CTRL] + RPP_CTRL_REG_21018);

		if ((v & 0xf0000) != 0x70000)
			iowrite32(RPP_CTRL_21018_VAL, rdev->bar[RPP_BAR_CTRL] + RPP_CTRL_REG_21018);
	}

	return rpp_edma_init(rdev);
}

static void rpp_report_link(struct rpp_dev *rdev)
{
	u16 sta = 0;
	u32 cap = 0;

	pcie_capability_read_dword(rdev->pdev, PCI_EXP_LNKCAP, &cap);
	pcie_capability_read_word(rdev->pdev, PCI_EXP_LNKSTA, &sta);
	if ((sta & PCI_EXP_LNKSTA_CLS) != (cap & PCI_EXP_LNKCAP_SLS))
		dev_warn(rdev->dev, "link at gen%u, device supports gen%u (Windows retrains, Linux does not)\n",
			 sta & PCI_EXP_LNKSTA_CLS, cap & PCI_EXP_LNKCAP_SLS);
}

static int rpp_bring_up(struct rpp_dev *rdev)
{
	int ret = rpp_probe_dbi(rdev);

	if (ret || stage < 1)
		return ret;

	rpp_step(rdev, "iATU + eDMA init");
	ret = rpp_hw_init(rdev);
	if (ret)
		return ret;
	if (stage < 2)
		return 0;

	rpp_step(rdev, "firmware load");
	ret = rpp_load_firmware(rdev);
	rpp_step(rdev, "firmware load returned %d", ret);
	if (ret)
		dev_warn(rdev->dev, "firmware load failed: %d (BAR mmap still available to root)\n", ret);
	else
		rdev->ready_flags |= RPP_READY_FW;
	if (!ret && rdev->fw_loaded)
		rpp_mpu_post_boot(rdev);

	/* FUN_1400050d8 tail: clear all eDMA done/abort status (skip if gone) */
	if (!rpp_dev_is_dead(rdev)) {
		iowrite32(DW_EDMA_INT_CLEAR_ALL, rdev->edma + DW_EDMA_WRITE_INT_CLEAR);
		iowrite32(DW_EDMA_INT_CLEAR_ALL, rdev->edma + DW_EDMA_READ_INT_CLEAR);
	}
	return 0;
}

static int rpp_map_bars(struct rpp_dev *rdev)
{
	static const int bars[] = { RPP_BAR_MEM, RPP_BAR_EDMA, RPP_BAR_CTRL };
	struct pci_dev *pdev = rdev->pdev;
	int i;

	for (i = 0; i < ARRAY_SIZE(bars); i++) {
		int b = bars[i];

		if (!(pci_resource_flags(pdev, b) & IORESOURCE_MEM) || !pci_resource_len(pdev, b)) {
			dev_err(rdev->dev, "BAR%d missing\n", b);
			return -ENODEV;
		}
		rdev->bar_phys[b] = pci_resource_start(pdev, b);
		rdev->bar_len[b] = pci_resource_len(pdev, b);
		rdev->bar[b] = pcim_iomap(pdev, b, 0);
		if (!rdev->bar[b])
			return -ENOMEM;
	}

	rdev->small_bar = rdev->bar_len[RPP_BAR_EDMA] == RPP_SMALL_BAR_LEN;
	if (rdev->small_bar) {
		rdev->dbi = rdev->bar[RPP_BAR_CTRL];
		if (rdev->bar_len[RPP_BAR_CTRL] < RPP_DBI_EDMA + 0x1000)
			return -ENODEV;
	} else {
		if (rdev->bar_len[RPP_BAR_EDMA] < RPP_DBI_DEV_ADDR + RPP_DBI_EDMA + 0x1000) {
			dev_err(rdev->dev, "normal-bar BAR2 too small (%pa)\n",
				&rdev->bar_len[RPP_BAR_EDMA]);
			return -ENODEV;
		}
		rdev->dbi = rdev->bar[RPP_BAR_EDMA] + RPP_DBI_DEV_ADDR;
	}
	rdev->edma = rdev->dbi + RPP_DBI_EDMA;

	dev_info(rdev->dev, "BAR0 %lluM BAR2 %lluK BAR4 %lluK, %s bar\n",
		 (u64)rdev->bar_len[0] >> 20, (u64)rdev->bar_len[2] >> 10,
		 (u64)rdev->bar_len[4] >> 10, rdev->small_bar ? "small" : "normal");
	return 0;
}

static int rpp_probe(struct pci_dev *pdev, const struct pci_device_id *ent)
{
	struct rpp_dev *rdev;
	int ret;

	rdev = kzalloc(sizeof(*rdev), GFP_KERNEL);
	if (!rdev)
		return -ENOMEM;
	kref_init(&rdev->ref);
	init_rwsem(&rdev->lifetime);
	mutex_init(&rdev->open_lock);
	mutex_init(&rdev->xfer_lock[0]);
	mutex_init(&rdev->xfer_lock[1]);
	mutex_init(&rdev->mpu_lock);
	spin_lock_init(&rdev->msg_lock);
	spin_lock_init(&rdev->ev_lock);
	spin_lock_init(&rdev->quarantine_lock);
	INIT_LIST_HEAD(&rdev->quarantine);
	INIT_KFIFO(rdev->msgs);
	INIT_LIST_HEAD(&rdev->ev_files);
	{
		int e, c;

		for (e = 0; e < 2; e++)
			for (c = 0; c < DW_EDMA_MAX_CH; c++)
				init_completion(&rdev->xfer_done[e][c]);
	}
	rdev->pdev = pci_dev_get(pdev);
	rdev->dev = &pdev->dev;
	rdev->irq = -1;
	pci_set_drvdata(pdev, rdev);

	rdev->id = ida_alloc(&rpp_ida, GFP_KERNEL);
	if (rdev->id < 0) {
		ret = rdev->id;
		goto err_put;
	}
	snprintf(rdev->name, sizeof(rdev->name), "rpp%d", rdev->id);

	ret = pcim_enable_device(pdev);
	if (ret)
		goto err_put;
	ret = pcim_request_all_regions(pdev, RPP_DRV_NAME);
	if (ret)
		goto err_put;
	pci_set_master(pdev);

	ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret)
		ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(32));
	if (ret)
		goto err_put;

	rpp_step(rdev, "probe start, stage=%u", stage);
	ret = rpp_map_bars(rdev);
	if (ret)
		goto err_put;
	rpp_step(rdev, "BARs mapped");

	/* MSI vectors 0 (eDMA), 1 (MPU message), 10 (MPU notify) */
	if (rpp_setup_irqs(rdev))
		dev_warn(rdev->dev, "no MSI, eDMA IMWR disabled (completion is polled)\n");

	rpp_report_link(rdev);
	ret = rpp_bring_up(rdev);
	if (ret)
		goto err_irq;

	ret = rpp_cdev_register(rdev);
	if (ret)
		goto err_quiesce;

	dev_info(rdev->dev, "/dev/%s ready (firmware %s)\n", rdev->name,
		 rdev->fw_loaded ? "running" : "NOT running");
	return 0;

err_quiesce:
	rpp_edma_quiesce(rdev);
err_irq:
	rpp_free_irqs(rdev);
err_put:
	pci_set_drvdata(pdev, NULL);
	rpp_dev_put(rdev);
	return ret;
}

static void rpp_remove(struct pci_dev *pdev)
{
	struct rpp_dev *rdev = pci_get_drvdata(pdev);

	/* blocks new opens, waits for in-flight ioctls, revokes mmaps */
	rpp_cdev_unregister(rdev);
	rpp_edma_quiesce(rdev);
	rpp_free_irqs(rdev);
	pci_set_drvdata(pdev, NULL);
	rpp_dev_put(rdev);	/* open files may still hold references */
}

void rpp_dev_free(struct kref *ref);
void rpp_dev_free(struct kref *ref)
{
	struct rpp_dev *rdev = container_of(ref, struct rpp_dev, ref);

	/*
	 * Quarantined transfers each hold a kref, so a non-empty list means a
	 * refcount is still outstanding and we cannot be here. If that invariant
	 * ever breaks, warn and still refuse to free the pinned pages / coherent
	 * buffers / mappings they own (leak) rather than risk freeing memory a
	 * live DMA may touch. P3 adds the reset-gated drain.
	 */
	WARN_ON(!list_empty(&rdev->quarantine));
	rpp_edma_free_ll(rdev);
	if (rdev->id >= 0)
		ida_free(&rpp_ida, rdev->id);
	if (rdev->pdev)
		pci_dev_put(rdev->pdev);
	kfree(rdev);
}

/*
 * Power management. The device advertises D3cold (INF D3ColdSupported), which
 * wipes ICCM, so resume redoes the full D0-entry + firmware sequence. The
 * firmware loader skips the upload if the MPU still reports 0xABCD.
 */
static int rpp_suspend(struct device *dev)
{
	struct rpp_dev *rdev = dev_get_drvdata(dev);

	down_write(&rdev->lifetime);	/* no ioctl may run across suspend */
	rpp_edma_quiesce(rdev);
	rdev->fw_loaded = false;
	rdev->ready_flags = 0;
	return 0;
}

static int rpp_resume(struct device *dev)
{
	struct rpp_dev *rdev = dev_get_drvdata(dev);
	int ret;

	ret = rpp_bring_up(rdev);
	up_write(&rdev->lifetime);
	if (ret)
		dev_err(dev, "resume bring-up failed: %d\n", ret);
	return 0;	/* keep the device bound so the user can retry/unbind */
}

static DEFINE_SIMPLE_DEV_PM_OPS(rpp_pm_ops, rpp_suspend, rpp_resume);

static const struct pci_device_id rpp_pci_tbl[] = {
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_A) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_B) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_K) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP_ALT, PCI_DEVICE_ID_RPP_ALT) },
	{ }
};
MODULE_DEVICE_TABLE(pci, rpp_pci_tbl);

static struct pci_driver rpp_pci_driver = {
	.name      = RPP_DRV_NAME,
	.id_table  = rpp_pci_tbl,
	.probe     = rpp_probe,
	.remove    = rpp_remove,
	.driver.pm = pm_sleep_ptr(&rpp_pm_ops),
};

/* sim=1: register a software card instead of binding PCI (rpp_sim.c) */
static bool sim;
module_param(sim, bool, 0444);
MODULE_PARM_DESC(sim, "test only: expose a simulated card, do not touch hardware");

/*
 * Gate for the sim-only loss-race self-test in rpp_edma.c. True only when the
 * module was loaded with sim=1, so the test hook can never be triggered on a
 * hardware build.
 */
bool rpp_selftest_enabled(void);
bool rpp_selftest_enabled(void)
{
	return sim;
}

static int __init rpp_init(void)
{
	return sim ? rpp_sim_init() : pci_register_driver(&rpp_pci_driver);
}

static void __exit rpp_exit(void)
{
	if (sim)
		rpp_sim_exit();
	else
		pci_unregister_driver(&rpp_pci_driver);
}
module_init(rpp_init);
module_exit(rpp_exit);

MODULE_AUTHOR("AzureBlade Driver Reverse Engineering Project");
MODULE_DESCRIPTION("AzurEngine AzureBlade K-series NPU (RPP)");
MODULE_LICENSE("GPL");
MODULE_VERSION(RPP_DRV_VERSION);
MODULE_FIRMWARE("rpp/firmware.bin");
MODULE_FIRMWARE("rpp/config.bin");
