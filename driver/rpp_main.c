// SPDX-License-Identifier: GPL-2.0-only
/*
 * PCI Driver Entry for AzurEngine / AzureBlade K-series NPU (RPP)
 */

#include "rpp_drv.h"
#include <linux/module.h>

static int rpp_probe(struct pci_dev *pdev, const struct pci_device_id *ent)
{
	struct rpp_dev *rdev;
	int ret;

	dev_info(&pdev->dev, "Probing AzureBlade Accelerator (VID:DID = %04x:%04x)\n",
		 pdev->vendor, pdev->device);

	rdev = devm_kzalloc(&pdev->dev, sizeof(*rdev), GFP_KERNEL);
	if (!rdev)
		return -ENOMEM;

	rdev->pdev = pdev;
	rdev->dev = &pdev->dev;
	pci_set_drvdata(pdev, rdev);

	mutex_init(&rdev->mpu_wr_lock);
	mutex_init(&rdev->mpu_rd_lock);

	ret = pci_enable_device(pdev);
	if (ret) {
		dev_err(&pdev->dev, "Cannot enable PCI device: %d\n", ret);
		return ret;
	}

	pci_set_master(pdev);

	ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret) {
		ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(32));
		if (ret) {
			dev_err(&pdev->dev, "No suitable DMA available\n");
			goto err_disable_pci;
		}
	}

	ret = pci_request_regions(pdev, RPP_DRV_NAME);
	if (ret) {
		dev_err(&pdev->dev, "Cannot reserve PCI regions: %d\n", ret);
		goto err_disable_pci;
	}

	/* Map BAR 0 (Device Memory / SRAM) */
	rdev->bar0_phys = pci_resource_start(pdev, RPP_BAR_MEM);
	rdev->bar0_len = pci_resource_len(pdev, RPP_BAR_MEM);
	rdev->bar0 = pci_iomap(pdev, RPP_BAR_MEM, 0);
	if (!rdev->bar0) {
		dev_err(&pdev->dev, "Cannot map BAR 0 (len=%llu)\n", (u64)rdev->bar0_len);
		ret = -EIO;
		goto err_release_regions;
	}

	/* Map BAR 2 (DesignWare eDMA registers) */
	rdev->bar2_phys = pci_resource_start(pdev, RPP_BAR_EDMA);
	rdev->bar2_len = pci_resource_len(pdev, RPP_BAR_EDMA);
	rdev->bar2 = pci_iomap(pdev, RPP_BAR_EDMA, 0);
	if (!rdev->bar2) {
		dev_err(&pdev->dev, "Cannot map BAR 2 (len=%llu)\n", (u64)rdev->bar2_len);
		ret = -EIO;
		goto err_unmap_bar0;
	}

	/* Map BAR 4 (MPU / Mailbox) */
	rdev->bar4_phys = pci_resource_start(pdev, RPP_BAR_CTRL);
	rdev->bar4_len = pci_resource_len(pdev, RPP_BAR_CTRL);
	rdev->bar4 = pci_iomap(pdev, RPP_BAR_CTRL, 0);
	if (!rdev->bar4) {
		dev_err(&pdev->dev, "Cannot map BAR 4 (len=%llu)\n", (u64)rdev->bar4_len);
		ret = -EIO;
		goto err_unmap_bar2;
	}

	dev_info(&pdev->dev, "BARs mapped: BAR0(Mem)=%llu MB, BAR2(eDMA)=%llu KB, BAR4(Ctrl)=%llu KB\n",
		 (u64)rdev->bar0_len >> 20, (u64)rdev->bar2_len >> 10, (u64)rdev->bar4_len >> 10);

	/*
	 * Locate the eDMA register block (HARDWARE_INTERFACE.md §15). BAR2 == 2 MB
	 * selects the device's "small-bar" layout, where the eDMA regs live in BAR4
	 * at +0x380000; otherwise it is the "normal-bar" layout at BAR2+0x7380000.
	 */
	if (rdev->bar2_len == 0x200000) {
		rdev->edma = rdev->bar4 + RPP_EDMA_OFF_SMALL;
		dev_info(&pdev->dev, "small-bar: eDMA regs at BAR4+0x%x\n", RPP_EDMA_OFF_SMALL);
	} else {
		rdev->edma = rdev->bar2 + RPP_EDMA_OFF_NORMAL;
		dev_info(&pdev->dev, "normal-bar: eDMA regs at BAR2+0x%x\n", RPP_EDMA_OFF_NORMAL);
	}

	/* Initialize eDMA engine */
	ret = rpp_edma_init(rdev);
	if (ret) {
		dev_err(&pdev->dev, "eDMA init failed: %d\n", ret);
		goto err_unmap_bar4;
	}

	/* Attempt firmware load and MPU handshake */
	ret = rpp_load_firmware(rdev);
	if (ret) {
		dev_warn(&pdev->dev, "Firmware load deferred or failed: %d (device still accessible via chardev)\n", ret);
	}

	/* Initialize chardev /dev/rpp0 */
	ret = rpp_cdev_init(rdev);
	if (ret) {
		dev_err(&pdev->dev, "Failed to create character device: %d\n", ret);
		goto err_cleanup_edma;
	}

	dev_info(&pdev->dev, "AzureBlade device probe complete successfully\n");
	return 0;

err_cleanup_edma:
	rpp_edma_cleanup(rdev);
err_unmap_bar4:
	pci_iounmap(pdev, rdev->bar4);
err_unmap_bar2:
	pci_iounmap(pdev, rdev->bar2);
err_unmap_bar0:
	pci_iounmap(pdev, rdev->bar0);
err_release_regions:
	pci_release_regions(pdev);
err_disable_pci:
	pci_disable_device(pdev);
	return ret;
}

static void rpp_remove(struct pci_dev *pdev)
{
	struct rpp_dev *rdev = pci_get_drvdata(pdev);

	dev_info(&pdev->dev, "Removing AzureBlade device\n");

	rpp_cdev_cleanup(rdev);
	rpp_edma_cleanup(rdev);

	pci_iounmap(pdev, rdev->bar4);
	pci_iounmap(pdev, rdev->bar2);
	pci_iounmap(pdev, rdev->bar0);
	pci_release_regions(pdev);
	pci_disable_device(pdev);
}

static const struct pci_device_id rpp_pci_tbl[] = {
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_A) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_B) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP, PCI_DEVICE_ID_RPP_K) },
	{ PCI_DEVICE(PCI_VENDOR_ID_RPP_ALT, PCI_DEVICE_ID_RPP_ALT) },
	{ 0, }
};
MODULE_DEVICE_TABLE(pci, rpp_pci_tbl);

/*
 * Power management. The INF advertises D3cold + S0 idle, which can drop device
 * power and wipe ICCM, so resume quiesces the eDMA on the way down and re-inits
 * + reloads firmware on the way up (the "already loaded" check makes reload a
 * no-op if power was in fact retained).
 */
static int __maybe_unused rpp_suspend(struct device *dev)
{
	struct rpp_dev *rdev = dev_get_drvdata(dev);

	rpp_edma_cleanup(rdev);		/* disables both engines, frees desc rings */
	rdev->fw_loaded = false;
	return 0;
}

static int __maybe_unused rpp_resume(struct device *dev)
{
	struct rpp_dev *rdev = dev_get_drvdata(dev);
	int ret;

	ret = rpp_edma_init(rdev);
	if (ret)
		return ret;
	rpp_load_firmware(rdev);	/* best-effort; cdev stays usable either way */
	return 0;
}

static SIMPLE_DEV_PM_OPS(rpp_pm_ops, rpp_suspend, rpp_resume);

static struct pci_driver rpp_pci_driver = {
	.name     = RPP_DRV_NAME,
	.id_table = rpp_pci_tbl,
	.probe    = rpp_probe,
	.remove   = rpp_remove,
	.driver.pm = &rpp_pm_ops,
};

module_pci_driver(rpp_pci_driver);

MODULE_AUTHOR("AzureBlade Driver Reverse Engineering Project");
MODULE_DESCRIPTION("Linux Driver for AzurEngine AzureBlade K-series NPU");
MODULE_LICENSE("GPL");
MODULE_VERSION(RPP_DRV_VERSION);
MODULE_FIRMWARE("rpp/firmware.bin");
MODULE_FIRMWARE("rpp/config.bin");
