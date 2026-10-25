// SPDX-License-Identifier: GPL-2.0-only
/*
 * Software stand-in for the card (module param sim=1), for testing the ioctl
 * layer without hardware. Only the lowest layer is replaced:
 *
 *   rpp_edma_xfer()  -> memcpy between host DMA memory and simulated device
 *                       memory (64 MiB at dev 0, 1 MiB MPU window at
 *                       0x1010000000), after the real argument checks
 *   MPU mailbox      -> a write of {magic, arg, 0x89abcdef} to cmd_base+0x90
 *                       is acknowledged the way the firmware does (+0x34 /
 *                       +0x38 = arg)
 *
 * Everything above (ioctl decode, page pinning, SG mapping, eventfd, kfifo,
 * lifetime, mailbox protocol) is the production code. Never binds hardware.
 * Requires a guest without an IOMMU (dma_addr == phys).
 */
#include "rpp_drv.h"
#include <linux/device/faux.h>
#include <linux/dma-mapping.h>
#include <linux/vmalloc.h>
#include <linux/io.h>
#include <linux/delay.h>

#define SIM_DDR_SIZE	SZ_64M	/* 0x04000000 */
#define SIM_MPU_SIZE	SZ_1M	/* 0x00100000 */

static struct faux_device *sim_fdev;
static struct rpp_dev *sim_rdev;
static u8 *sim_ddr, *sim_mpu;
static atomic_t sim_busy[2];

static void *sim_dev_ptr(u64 addr, u32 len)
{
	if (addr < SIM_DDR_SIZE && len <= SIM_DDR_SIZE - addr)
		return sim_ddr + addr;
	if (addr >= RPP_DEV_MPU_BASE && addr - RPP_DEV_MPU_BASE < SIM_MPU_SIZE &&
	    len <= SIM_MPU_SIZE - (addr - RPP_DEV_MPU_BASE))
		return sim_mpu + (addr - RPP_DEV_MPU_BASE);
	return NULL;
}

/* firmware side of FUN_14000fd68 / FUN_1400102d0 */
static void sim_mailbox(struct rpp_dev *rdev)
{
	u32 *mb = (u32 *)(sim_mpu + rdev->cmd_base + 0x90);

	if (mb[2] != 0x89abcdef)
		return;
	if (mb[0] == 0xabcd4405)
		*(u32 *)(sim_mpu + rdev->cmd_base + 0x34) = mb[1];
	else if (mb[0] == 0xabcd4406)
		*(u32 *)(sim_mpu + rdev->cmd_base + 0x38) = mb[1];
	mb[2] = 0;
}

int rpp_sim_xfer(struct rpp_dev *rdev, int engine, u64 sar, u64 dar, u32 len)
{
	u64 dev = engine == RPP_ENGINE_WRITE ? sar : dar;
	dma_addr_t host = engine == RPP_ENGINE_WRITE ? dar : sar;
	void *d = sim_dev_ptr(dev, len), *h = phys_to_virt(host);

	if (!d) {
		dev_err(rdev->dev, "sim: device address %#llx+%#x unmapped\n", dev, len);
		return -EIO;	/* like an eDMA abort */
	}
	/*
	 * Real hardware: one eDMA channel per engine, programmed via shared
	 * registers, so every caller must hold xfer_lock[engine]. Without
	 * lockdep, check it here and fail loudly so the test suite sees it.
	 */
	if (!mutex_is_locked(&rdev->xfer_lock[engine])) {
		dev_err(rdev->dev, "sim: %s engine used without xfer_lock\n",
			engine == RPP_ENGINE_WRITE ? "write" : "read");
		WARN_ON_ONCE(1);
		return -EIO;
	}
	/* hold the "channel" for a moment so unlocked callers really overlap */
	if (atomic_inc_return(&sim_busy[engine]) != 1) {
		atomic_dec(&sim_busy[engine]);
		dev_err(rdev->dev, "sim: concurrent use of one eDMA channel\n");
		return -EIO;
	}
	udelay(2);
	if (engine == RPP_ENGINE_WRITE)
		memcpy(h, d, len);
	else
		memcpy(d, h, len);
	atomic_dec(&sim_busy[engine]);
	if (engine == RPP_ENGINE_READ && dev >= RPP_DEV_MPU_BASE)
		sim_mailbox(rdev);
	return 0;
}

int rpp_sim_init(void)
{
	struct rpp_dev *rdev;
	int ret, i;

	sim_ddr = vzalloc(SIM_DDR_SIZE);
	sim_mpu = vzalloc(SIM_MPU_SIZE);
	sim_fdev = faux_device_create("rpp-sim", NULL, NULL);
	rdev = kzalloc(sizeof(*rdev), GFP_KERNEL);
	if (!sim_ddr || !sim_mpu || !sim_fdev || !rdev) {
		ret = -ENOMEM;
		goto err;
	}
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
	rdev->sim = true;
	rdev->dev = &sim_fdev->dev;
	rdev->id = -1;
	rdev->irq = rdev->irq_msg = rdev->irq_note = -1;
	strscpy(rdev->name, "rpp0", sizeof(rdev->name));
	ret = dma_coerce_mask_and_coherent(rdev->dev, DMA_BIT_MASK(64));
	if (ret)
		goto err;

	/* state of a real card after a successful firmware load (VM log) */
	rdev->ready_flags = RPP_READY_LINK | RPP_READY_FW;
	rdev->fw_loaded = true;
	rdev->num_wr_chans = rdev->num_rd_chans = 4;
	rdev->chip_id = 7;
	rdev->cfg_version = 4;
	rdev->cmd_base = 0x40000;
	rdev->max_freq = 1840;
	memcpy(rdev->mpu_info, "\xfd\xca\x38\x00\x04\x00\x07\x00\x84\x30\x14\x11", 12);
	/* version block above the encode threshold so the freq encoder runs */
	*(u32 *)(sim_mpu + rdev->cmd_base + 4) = 0x134da7b;

	rpp_mpu_post_boot(rdev);

	/* three MPU messages, delivered through the real ISR */
	for (i = 0; i < 3; i++)
		rpp_msg_irq(0, rdev);

	ret = rpp_cdev_register(rdev);
	if (ret)
		goto err;
	sim_rdev = rdev;
	dev_info(rdev->dev, "sim: /dev/%s ready (SIMULATED card)\n", rdev->name);
	return 0;
err:
	kfree(rdev);
	if (sim_fdev)
		faux_device_destroy(sim_fdev);
	vfree(sim_mpu);
	vfree(sim_ddr);
	return ret;
}

void rpp_sim_exit(void)
{
	if (!sim_rdev)
		return;
	rpp_cdev_unregister(sim_rdev);
	rpp_dev_put(sim_rdev);
	faux_device_destroy(sim_fdev);
	vfree(sim_mpu);
	vfree(sim_ddr);
}
