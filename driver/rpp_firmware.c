// SPDX-License-Identifier: GPL-2.0-only
/*
 * MPU firmware load + boot handshake. Line-for-line port of Windows
 * rpp_firmware_load (FUN_14000c348); see HARDWARE_INTERFACE.md §5 for the
 * decoded protocol. Blob parsing (CRC, element chains, config record
 * selection) lives in rpp_blob.c and is unit-tested on the host.
 *
 * Protocol (all accesses are eDMA transfers via rpp_mpu_xfer):
 *   1. read 0x40 bootloader-info block @0x101004fe00. u16 magic must be 0xCAFD,
 *      otherwise "old version mpu code ... not support load firmware" and the
 *      driver continues WITHOUT loading (returns success).
 *      chip id = u16 @+6, initial max_freq = ((u32@+0xc >> 12) & 0xfff) * 2.
 *   2. poll status @0x101004fffc every 10 ms while it reads 0xFEEA (max 50x).
 *      0xFEEB = bootloader waiting for firmware -> load (3..6)
 *      0xABCD = firmware already running -> read 0x40 config record back from
 *               0x101004fd00, parse it, done
 *      other  = "unknown firmware status" -> fail
 *   3. config: signed element + 0x100-byte signature element (chip-matched)
 *   4. firmware: 0x40 header (hdr+0x14 = sel & 0xf) -> 0x10100410c0, then
 *      payload/signature element pairs
 *   5. write 0xBEEF to 0x101004fffc
 *   6. poll 0x101004fffc every 10 ms for 0xABCD (max 100x); on timeout read
 *      MPU progress marker @0x1010026000 and error code @0x101004ffd4
 */

#include "rpp_drv.h"
#include "rpp_blob.h"
#include <linux/firmware.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/module.h>

#define FW_NAME_CODE		"rpp/firmware.bin"
#define FW_NAME_CONFIG		"rpp/config.bin"

/* Windows: HKLM\...\Rpp\Parameters\WorkingModeConfig (FUN_140002398).
 * < 4 overrides the low nibble of the config record's mode selector. */
static uint workmode = 0xffffffff;
module_param(workmode, uint, 0444);
MODULE_PARM_DESC(workmode, "WorkingModeConfig override (0-3), default: from config.bin");

static int mpu_read32(struct rpp_dev *rdev, u64 addr, u32 *val)
{
	__le32 v = 0;
	int ret = rpp_mpu_xfer(rdev, addr, &v, 4, RPP_XFER_READ, 1000);

	*val = le32_to_cpu(v);
	return ret;
}

static int mpu_write32(struct rpp_dev *rdev, u64 addr, u32 val)
{
	__le32 v = cpu_to_le32(val);

	return rpp_mpu_xfer(rdev, addr, &v, 4, RPP_XFER_WRITE, 1000);
}

static void apply_cfg_info(struct rpp_dev *rdev, const struct rpp_cfg_info *ci)
{
	rdev->cfg_version = ci->version;
	if (ci->has_info) {
		rdev->cmd_base = ci->cmd_base;
		rdev->max_freq = ci->max_freq;
	}
}

static int run_plan(struct rpp_dev *rdev, const u8 *blob,
		    const struct rpp_blob_plan *plan, const char *what)
{
	unsigned int i;
	int ret;

	for (i = 0; i < plan->n; i++) {
		const struct rpp_blob_xfer *x = &plan->x[i];

		ret = rpp_mpu_xfer(rdev, x->dev_addr, (void *)(blob + x->off),
				   x->len, RPP_XFER_WRITE, x->timeout);
		if (ret) {
			dev_err(rdev->dev, "xfer %s element %u (%#x B -> %#llx) failed: %d\n",
				what, i, x->len, x->dev_addr, ret);
			return ret;
		}
	}
	return 0;
}

static int load_config(struct rpp_dev *rdev, u32 *fw_sel)
{
	const struct firmware *fw;
	struct rpp_blob_plan *plan;
	struct rpp_cfg_info ci;
	u8 *copy;
	int ret;

	ret = request_firmware(&fw, FW_NAME_CONFIG, rdev->dev);
	if (ret) {
		dev_err(rdev->dev, "request_firmware(%s) failed: %d\n", FW_NAME_CONFIG, ret);
		return ret;
	}
	plan = kzalloc(sizeof(*plan), GFP_KERNEL);
	/* raw v4 configs are patched in place before upload, so work on a copy */
	copy = kmemdup(fw->data, fw->size, GFP_KERNEL);
	if (!plan || !copy) {
		ret = -ENOMEM;
		goto out;
	}

	ret = rpp_blob_plan_config(copy, fw->size, rdev->chip_id, workmode, plan, &ci);
	if (ret) {
		dev_err(rdev->dev, "config.bin rejected (%d)%s\n", ret,
			ret == -EBADMSG ? ": damaged (CRC)" : "");
		goto out;
	}
	if (le32_to_cpup((__le32 *)copy) != RPP_BLOB_MAGIC && ci.version > 3 && workmode < 4) {
		__le32 *sel = (__le32 *)(copy + plan->x[0].off + 0x28);

		*sel = cpu_to_le32(ci.sel);
	}
	dev_info(rdev->dev, "config: version %u chip %#x cmd_base %#x max_freq %u\n",
		 ci.version, ci.chip, ci.cmd_base, ci.max_freq);
	ret = run_plan(rdev, copy, plan, "config");
	if (!ret) {
		apply_cfg_info(rdev, &ci);
		*fw_sel = ci.fw_sel;
	}
out:
	kfree(copy);
	kfree(plan);
	release_firmware(fw);
	return ret;
}

static int load_code(struct rpp_dev *rdev, u32 fw_sel)
{
	const struct firmware *fw;
	struct rpp_blob_plan *plan;
	u32 poff, pval;
	u8 *copy;
	int ret;

	ret = request_firmware(&fw, FW_NAME_CODE, rdev->dev);
	if (ret) {
		dev_err(rdev->dev, "request_firmware(%s) failed: %d\n", FW_NAME_CODE, ret);
		return ret;
	}
	plan = kzalloc(sizeof(*plan), GFP_KERNEL);
	copy = kmemdup(fw->data, fw->size, GFP_KERNEL);
	if (!plan || !copy) {
		ret = -ENOMEM;
		goto out;
	}
	ret = rpp_blob_plan_firmware(copy, fw->size, fw_sel, plan, &poff, &pval);
	if (ret) {
		dev_err(rdev->dev, "firmware.bin rejected (%d)%s\n", ret,
			ret == -EBADMSG ? ": damaged (CRC)" :
			ret == -EFBIG ? ": exceeds ICCM space" : "");
		goto out;
	}
	if (poff)	/* patched after the CRC check, exactly like Windows */
		*(__le32 *)(copy + poff) = cpu_to_le32(pval);
	ret = run_plan(rdev, copy, plan, "firmware");
out:
	kfree(copy);
	kfree(plan);
	release_firmware(fw);
	return ret;
}

int rpp_load_firmware(struct rpp_dev *rdev)
{
	u8 *info;
	u32 status = 0, fw_sel = 0;
	int ret, i;

	rdev->fw_loaded = false;

	/* 1. bootloader info block */
	info = kzalloc(RPP_MPU_INFO_SIZE, GFP_KERNEL);
	if (!info)
		return -ENOMEM;
	ret = rpp_mpu_xfer(rdev, RPP_DEV_BL_INFO, info, RPP_MPU_INFO_SIZE,
			   RPP_XFER_READ, 10000);
	if (ret) {
		dev_err(rdev->dev, "xfer bl config info from mpu failed: %d\n", ret);
		goto out;
	}
	memcpy(rdev->mpu_info, info, RPP_MPU_INFO_SIZE);
	if (le16_to_cpup((__le16 *)info) != RPP_BL_INFO_MAGIC) {
		/* Windows logs and returns SUCCESS here without loading. */
		dev_warn(rdev->dev, "old version mpu code %#x, not support load firmware\n",
			 le32_to_cpup((__le32 *)info));
		ret = 0;
		goto out;
	}
	rdev->chip_id = le16_to_cpup((__le16 *)(info + 6));
	rdev->max_freq = ((le32_to_cpup((__le32 *)(info + 0xc)) >> 12) & 0xfff) * 2;
	dev_info(rdev->dev, "bootloader: chip id %#x\n", rdev->chip_id);

	/* 2. wait out 0xFEEA (bootloader busy) */
	for (i = 0; i < 50; i++) {
		ret = mpu_read32(rdev, RPP_DEV_MAILBOX_STATUS, &status);
		if (ret) {
			dev_err(rdev->dev, "xfer firmware status from mpu failed: %d\n", ret);
			goto out;
		}
		if (status != RPP_FW_STATUS_BUSY)
			break;
		msleep(10);
	}
	dev_info(rdev->dev, "firmware status: %#x\n", status);

	if (status == RPP_FW_STATUS_READY) {
		u8 *rec = kzalloc(0x40, GFP_KERNEL);
		struct rpp_cfg_info ci;

		if (!rec) {
			ret = -ENOMEM;
			goto out;
		}
		ret = rpp_mpu_xfer(rdev, RPP_DEV_CONFIG_ADDR, rec, 0x40, RPP_XFER_READ, 1000);
		if (!ret) {
			rpp_blob_parse_record(rec, &ci);
			apply_cfg_info(rdev, &ci);
			rdev->fw_loaded = true;
			dev_info(rdev->dev, "firmware already loaded (config version %u)\n",
				 ci.version);
		}
		kfree(rec);
		goto out;
	}
	if (status != RPP_FW_STATUS_WAIT_FW) {
		dev_err(rdev->dev, "unknown firmware status %#x\n", status);
		ret = -EIO;
		goto out;
	}

	/* 3 + 4. config then firmware */
	ret = load_config(rdev, &fw_sel);
	if (ret)
		goto out;
	ret = load_code(rdev, fw_sel);
	if (ret)
		goto out;

	/* 5. boot */
	ret = mpu_write32(rdev, RPP_DEV_MAILBOX_STATUS, RPP_FW_TRIGGER_BOOT);
	if (ret) {
		dev_err(rdev->dev, "write firmware_status failed: %d\n", ret);
		goto out;
	}

	/* 6. wait for ready */
	for (i = 0; i < 100; i++) {
		msleep(10);
		ret = mpu_read32(rdev, RPP_DEV_MAILBOX_STATUS, &status);
		if (ret) {
			dev_err(rdev->dev, "xfer firmware_status failed: %d\n", ret);
			goto out;
		}
		if (status == RPP_FW_STATUS_READY) {
			rdev->fw_loaded = true;
			dev_info(rdev->dev, "MPU firmware booted (%d ms)\n", (i + 1) * 10);
			goto out;
		}
	}
	{
		u32 pc = 0, err = 0;

		mpu_read32(rdev, RPP_DEV_MPU_PROGRESS, &pc);
		mpu_read32(rdev, RPP_DEV_MPU_ERR, &err);
		dev_err(rdev->dev, "read firmware_status: %#x (timeout); mpu 0x26000: %#x, 0x4ffd4: %#x\n",
			status, pc, err);
	}
	ret = -ETIMEDOUT;
out:
	kfree(info);
	return ret;
}
