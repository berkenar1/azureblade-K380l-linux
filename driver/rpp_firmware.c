// SPDX-License-Identifier: GPL-2.0-only
/*
 * Firmware loading and handshake protocol for RPP / AzureBlade
 */

#include "rpp_drv.h"
#include <linux/firmware.h>
#include <linux/delay.h>

#define FW_NAME_CODE		"rpp/firmware.bin"
#define FW_NAME_CONFIG		"rpp/config.bin"

int rpp_load_firmware(struct rpp_dev *rdev)
{
	const struct firmware *fw_code = NULL;
	const struct firmware *fw_cfg = NULL;
	const struct rpp_blob_hdr *hdr_code;
	const struct rpp_blob_hdr *hdr_cfg;
	u32 status = 0;
	u32 trigger = RPP_FW_TRIGGER_BOOT;
	int ret;
	int iter;

	/* 1. Check if firmware is already loaded and running */
	ret = rpp_mpu_xfer(rdev, RPP_DEV_MAILBOX_STATUS, &status, sizeof(status), 0 /* read */, 1000);
	if (ret == 0 && status == RPP_FW_STATUS_READY) {
		dev_info(rdev->dev, "Firmware already loaded and running on MPU (status=0x%08x)\n", status);
		rdev->fw_loaded = true;
		rdev->ready_flags |= 1;
		/* Read MPU version / status block (64 bytes) */
		rpp_mpu_xfer(rdev, 0x101004fe00ULL, rdev->mpu_info, 64, 0, 1000);
		return 0;
	}

	dev_info(rdev->dev, "Loading MPU firmware and configuration blobs...\n");

	/* 2. Request firmware blobs from userspace/filesystem */
	ret = request_firmware(&fw_cfg, FW_NAME_CONFIG, rdev->dev);
	if (ret) {
		dev_err(rdev->dev, "Failed to load %s (error %d)\n", FW_NAME_CONFIG, ret);
		return ret;
	}

	ret = request_firmware(&fw_code, FW_NAME_CODE, rdev->dev);
	if (ret) {
		dev_err(rdev->dev, "Failed to load %s (error %d)\n", FW_NAME_CODE, ret);
		release_firmware(fw_cfg);
		return ret;
	}

	/* Validate headers */
	if (fw_cfg->size < sizeof(struct rpp_blob_hdr) ||
	    fw_code->size < sizeof(struct rpp_blob_hdr)) {
		dev_err(rdev->dev, "Firmware blobs too small\n");
		ret = -EINVAL;
		goto out_release;
	}

	hdr_cfg = (const struct rpp_blob_hdr *)fw_cfg->data;
	hdr_code = (const struct rpp_blob_hdr *)fw_code->data;

	if (le32_to_cpu(hdr_cfg->magic) != RPP_MAGIC_HEADER ||
	    le32_to_cpu(hdr_code->magic) != RPP_MAGIC_HEADER) {
		dev_err(rdev->dev, "Invalid firmware magic (cfg=0x%x, code=0x%x)\n",
			le32_to_cpu(hdr_cfg->magic), le32_to_cpu(hdr_code->magic));
		ret = -EINVAL;
		goto out_release;
	}

	dev_info(rdev->dev, "Config blob size %zu B, Firmware blob size %zu B\n",
		 fw_cfg->size, fw_code->size);

	/* 3. Stream config.bin payload to RPP_DEV_CONFIG_ADDR (0x101004fd00) */
	{
		size_t cfg_payload_sz = fw_cfg->size - sizeof(struct rpp_blob_hdr);
		if (cfg_payload_sz > 0x100)
			cfg_payload_sz = 0x100;

		ret = rpp_mpu_xfer(rdev, RPP_DEV_CONFIG_ADDR,
				   (void *)(fw_cfg->data + sizeof(struct rpp_blob_hdr)),
				   cfg_payload_sz, 1 /* write */, 2000);
		if (ret) {
			dev_err(rdev->dev, "Failed to write config blob to device (error %d)\n", ret);
			goto out_release;
		}
	}

	/* 4. Stream firmware.bin payload to RPP_DEV_FW_LOAD_ADDR (0x1010100000) */
	{
		size_t code_payload_sz = fw_code->size - sizeof(struct rpp_blob_hdr);

		ret = rpp_mpu_xfer(rdev, RPP_DEV_FW_LOAD_ADDR,
				   (void *)(fw_code->data + sizeof(struct rpp_blob_hdr)),
				   code_payload_sz, 1 /* write */, 10000);
		if (ret) {
			dev_err(rdev->dev, "Failed to write firmware code to ICCM (error %d)\n", ret);
			goto out_release;
		}
	}

	/* 5. Trigger boot by writing 0x0000BEEF to RPP_DEV_MAILBOX_STATUS */
	dev_info(rdev->dev, "Triggering MPU boot (writing 0x%04x)...\n", trigger);
	ret = rpp_mpu_xfer(rdev, RPP_DEV_MAILBOX_STATUS, &trigger, sizeof(trigger), 1 /* write */, 1000);
	if (ret) {
		dev_err(rdev->dev, "Failed to write boot trigger to mailbox (error %d)\n", ret);
		goto out_release;
	}

	/* 6. Poll for ready status 0x0000ABCD */
	for (iter = 0; iter < 100; iter++) {
		msleep(10);
		status = 0;
		ret = rpp_mpu_xfer(rdev, RPP_DEV_MAILBOX_STATUS, &status, sizeof(status), 0 /* read */, 1000);
		if (ret == 0 && status == RPP_FW_STATUS_READY) {
			dev_info(rdev->dev, "MPU firmware booted successfully! (status=0x%04x after %d ms)\n",
				 status, (iter + 1) * 10);
			rdev->fw_loaded = true;
			rdev->ready_flags |= 1;

			/* Read MPU version/status block */
			rpp_mpu_xfer(rdev, 0x101004fe00ULL, rdev->mpu_info, 64, 0, 1000);
			ret = 0;
			goto out_release;
		}
	}

	/* Boot failed or timed out: diagnostic readout */
	dev_err(rdev->dev, "MPU boot timed out! Mailbox status=0x%08x\n", status);
	{
		u32 mpu_pc = 0, mpu_err = 0;
		rpp_mpu_xfer(rdev, RPP_DEV_MPU_PC, &mpu_pc, sizeof(mpu_pc), 0, 1000);
		rpp_mpu_xfer(rdev, RPP_DEV_MPU_ERR, &mpu_err, sizeof(mpu_err), 0, 1000);
		dev_err(rdev->dev, "MPU Diagnostics: PC=0x%08x, Fault=0x%08x\n", mpu_pc, mpu_err);
	}
	ret = -ETIMEDOUT;

out_release:
	release_firmware(fw_code);
	release_firmware(fw_cfg);
	return ret;
}
