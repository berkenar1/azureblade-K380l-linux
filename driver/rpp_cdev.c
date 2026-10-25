// SPDX-License-Identifier: GPL-2.0-only
/*
 * Character device interface (/dev/rppN) for RPP / AzureBlade.
 *
 * Lifetime: each open file holds a kref on rpp_dev. ioctl/mmap run under
 * rdev->lifetime (read) and fail with -ENODEV once rdev->dead is set by
 * rpp_cdev_unregister(), which also zaps every user mapping of the BARs so
 * no process keeps MMIO access after the device is gone. All opens of one
 * device share the inode's address_space, so one unmap_mapping_range()
 * revokes them all.
 */

#include "rpp_drv.h"
#include "rpp_uapi.h"
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/vmalloc.h>
#include <linux/slab.h>
#include <linux/overflow.h>

void rpp_dev_free(struct kref *ref);	/* rpp_main.c */

/* Linux BAR index for Windows slot 0/1/2 */
static const int rpp_slot_bar[3] = { RPP_BAR_MEM, RPP_BAR_EDMA, RPP_BAR_CTRL };

void rpp_dev_put(struct rpp_dev *rdev)
{
	kref_put(&rdev->ref, rpp_dev_free);
}

static void rpp_fops_release_dev(struct rpp_dev *rdev)
{
	mutex_lock(&rdev->open_lock);
	if (!--rdev->open_count)
		rdev->map_inode = NULL;
	mutex_unlock(&rdev->open_lock);
	rpp_dev_put(rdev);
}

static int rpp_fops_open(struct inode *inode, struct file *filp)
{
	/* misc_open holds misc_mtx, so misc_deregister cannot race this */
	struct miscdevice *misc = filp->private_data;
	struct rpp_dev *rdev = container_of(misc, struct rpp_dev, misc);
	struct rpp_file *rf;

	down_read(&rdev->lifetime);
	if (rdev->dead) {
		up_read(&rdev->lifetime);
		return -ENODEV;
	}
	kref_get(&rdev->ref);
	up_read(&rdev->lifetime);

	mutex_lock(&rdev->open_lock);
	if (!rdev->open_count++)
		rdev->map_inode = inode;
	filp->f_mapping = rdev->map_inode->i_mapping;
	mutex_unlock(&rdev->open_lock);

	rf = kzalloc(sizeof(*rf), GFP_KERNEL);
	if (!rf) {
		rpp_fops_release_dev(rdev);
		return -ENOMEM;
	}
	rf->rdev = rdev;
	filp->private_data = rf;
	return 0;
}

static int rpp_fops_release(struct inode *inode, struct file *filp)
{
	struct rpp_file *rf = filp->private_data;
	struct rpp_dev *rdev = rf->rdev;

	rpp_events_release(rf);
	kfree(rf);
	rpp_fops_release_dev(rdev);
	return 0;
}

static int rpp_fops_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct rpp_dev *rdev = ((struct rpp_file *)filp->private_data)->rdev;
	unsigned long off = vma->vm_pgoff << PAGE_SHIFT;
	unsigned long slot = off >> RPP_MMAP_SLOT_SHIFT;
	unsigned long inner = off & ((1UL << RPP_MMAP_SLOT_SHIFT) - 1);
	unsigned long size = vma->vm_end - vma->vm_start;
	resource_size_t len;
	int bar, ret;

	if (slot >= ARRAY_SIZE(rpp_slot_bar))
		return -EINVAL;
	bar = rpp_slot_bar[slot];

	down_read(&rdev->lifetime);
	if (rdev->dead) {
		ret = -ENODEV;
		goto out;
	}
	len = rdev->bar_len[bar];
	if (!len || inner >= len || size > len - inner) {
		ret = -EINVAL;
		goto out;
	}

	vm_flags_set(vma, VM_IO | VM_DONTEXPAND | VM_DONTDUMP);
	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
	ret = io_remap_pfn_range(vma, vma->vm_start,
				 (rdev->bar_phys[bar] + inner) >> PAGE_SHIFT,
				 size, vma->vm_page_prot) ? -EAGAIN : 0;
out:
	up_read(&rdev->lifetime);
	return ret;
}

/*
 * Shared descriptor validation. Returns the device address and the user
 * address of the first byte. Windows limits: size <= 0x04000000, mem_size
 * <= 0x20000000, the host span must fall inside the locked [host_addr,
 * host_addr + mem_size) (FUN_140003220 fails otherwise). mem_size 0 means
 * "exactly the span" (Linux convenience). The bounce ioctls also require
 * chan 2 or 3 and, like Windows, ignore dev_offset.
 */
int rpp_xfer_check(const struct rpp_dma_xfer *x, bool zc, u64 *dev, u64 *host)
{
	u64 span = (u64)x->host_offset + x->size;
	u64 d = x->dev_addr;

	/*
	 * ABI gate (finding #3). The historical layout had the same 0x40 size
	 * and the same ioctl numbers but a different field order; its word at
	 * +0x0c was a zero reserved field. Requiring a positive self-identifier
	 * here rejects any stale or unstamped request before a single page is
	 * pinned, mapped, or an eDMA descriptor is written. This runs first so
	 * no DMA side effect can precede the check.
	 */
	if (x->abi != RPP_DMA_ABI)
		return -EINVAL;

	if (!x->size || x->size > DW_EDMA_MAX_XFER)
		return -EINVAL;
	if (x->mem_size > RPP_XFER_MAX_MEM || (x->mem_size && span > x->mem_size))
		return -EINVAL;
	if (!zc && x->chan != RPP_XFER_CHAN_A && x->chan != RPP_XFER_CHAN_B)
		return -EINVAL;
	if (zc && check_add_overflow(d, (u64)x->dev_offset, &d))
		return -EINVAL;
	if (d + x->size < d || x->host_addr + span < x->host_addr)
		return -EINVAL;
	*dev = d;
	*host = x->host_addr + x->host_offset;
	return 0;
}

static long rpp_ioctl_dma(struct rpp_dev *rdev, void __user *uarg, int dir)
{
	struct rpp_dma_xfer xfer;
	void __user *ubuf;
	void *kbuf;
	u64 dev, host;
	int ret;

	if (copy_from_user(&xfer, uarg, sizeof(xfer)))
		return -EFAULT;
	ret = rpp_xfer_check(&xfer, false, &dev, &host);
	if (ret)
		return ret;
	ubuf = u64_to_user_ptr(host);

	kbuf = kvmalloc(xfer.size, GFP_KERNEL);
	if (!kbuf)
		return -ENOMEM;

	if (dir == RPP_XFER_WRITE) {
		ret = copy_from_user(kbuf, ubuf, xfer.size) ? -EFAULT :
		      rpp_mpu_xfer(rdev, dev, kbuf, xfer.size,
				   RPP_XFER_WRITE, 5000);
	} else {
		ret = rpp_mpu_xfer(rdev, dev, kbuf, xfer.size,
				   RPP_XFER_READ, 5000);
		if (!ret && copy_to_user(ubuf, kbuf, xfer.size))
			ret = -EFAULT;
	}
	kvfree(kbuf);
	if (!ret)
		rpp_events_fire(rdev, RPP_EVENT_DMA_DONE);
	return ret;
}

static long rpp_ioctl_hw_param(struct rpp_dev *rdev, void __user *uarg)
{
	struct rpp_hw_params p;
	int i;

	if (copy_from_user(&p, uarg, sizeof(p)))
		return -EFAULT;
	memset(&p.data, 0, sizeof(p.data));

	switch (p.subcmd) {
	case 1:	/* BDF */
		snprintf(p.data.bdf, sizeof(p.data.bdf), "%s",
			 rdev->pdev ? pci_name(rdev->pdev) : "sim");
		break;
	case 2:	/* small-bar flag (FUN_140022d60) */
		p.data.raw[0] = rdev->small_bar;
		break;
	case 4:	/* BAR sizes, Linux BAR numbering */
		for (i = 0; i < 6; i++)
			p.data.bar_sizes[i] = rdev->bar_len[i];
		break;
	case 5:	/* MPU bootloader info block */
		memcpy(p.data.mpu_version_block, rdev->mpu_info,
		       sizeof(p.data.mpu_version_block));
		break;
	case 6:	/* power state (devext+0xfc8) */
		p.data.raw[0] = rdev->power_state;
		break;
	case 7:	/* frequency / work-mode parameter (devext+0xfd0) */
		p.data.raw[0] = rdev->freq_param;
		break;
	case 8:	/* capabilities */
		p.data.caps.pcie_link_status = !!(rdev->ready_flags & RPP_READY_LINK);
		p.data.caps.ready_flags = rdev->ready_flags;
		p.data.caps.dma_info = ((u64)rdev->num_rd_chans << 16) |
				       rdev->num_wr_chans;
		break;
	default:
		return -EINVAL;
	}

	return copy_to_user(uarg, &p, sizeof(p)) ? -EFAULT : 0;
}

static long rpp_ioctl_bar_map(struct rpp_dev *rdev, void __user *uarg, bool map)
{
	struct rpp_bar_map m;
	int bar;

	if (copy_from_user(&m, uarg, sizeof(m)))
		return -EFAULT;
	if (m.bar_index >= ARRAY_SIZE(rpp_slot_bar))
		return -EINVAL;
	bar = rpp_slot_bar[m.bar_index];

	if (map) {
		/* userspace maps via mmap(offset = slot << RPP_MMAP_SLOT_SHIFT) */
		m.phys_addr = rdev->bar_phys[bar];
		m.length = min_t(u64, rdev->bar_len[bar], U32_MAX);
		m.kern_va = 0;
		m.user_va = (u64)m.bar_index << RPP_MMAP_SLOT_SHIFT;
		m.status = 1;
	} else {
		m.status = 0;
	}
	return copy_to_user(uarg, &m, sizeof(m)) ? -EFAULT : 0;
}

static long rpp_fops_ioctl(struct file *filp, unsigned int cmd,
			   unsigned long arg)
{
	struct rpp_file *rf = filp->private_data;
	struct rpp_dev *rdev = rf->rdev;
	void __user *uarg = (void __user *)arg;
	struct rpp_event_reg ev;
	long ret;

	down_read(&rdev->lifetime);
	if (rdev->dead) {
		up_read(&rdev->lifetime);
		return -ENODEV;
	}

	/*
	 * P2: once the device is dead, any ioctl that would reach hardware
	 * returns -ENODEV. PING, BAR map/unmap (cached info), hw_param and the
	 * message queue drain do not touch live registers and still work.
	 */
	if (rpp_dev_is_dead(rdev)) {
		switch (cmd) {
		case RPP_IOCTL_DMA_WRITE:
		case RPP_IOCTL_DMA_READ:
		case RPP_IOCTL_DMA_WRITE_ZC:
		case RPP_IOCTL_DMA_READ_ZC:
		case RPP_IOCTL_SET_PARAM:
		case RPP_IOCTL_RELEASE:
		case RPP_IOCTL_ACQUIRE:
			up_read(&rdev->lifetime);
			return -ENODEV;
		default:
			break;
		}
	}

	switch (cmd) {
	case RPP_IOCTL_PING:
		ret = 0;
		break;
	case RPP_IOCTL_MAP_BAR:
		ret = rpp_ioctl_bar_map(rdev, uarg, true);
		break;
	case RPP_IOCTL_UNMAP_BAR:
		ret = rpp_ioctl_bar_map(rdev, uarg, false);
		break;
	case RPP_IOCTL_GET_HW_PARAM:
		ret = rpp_ioctl_hw_param(rdev, uarg);
		break;
	case RPP_IOCTL_DMA_WRITE:
		ret = rpp_ioctl_dma(rdev, uarg, RPP_XFER_WRITE);
		break;
	case RPP_IOCTL_DMA_READ:
		ret = rpp_ioctl_dma(rdev, uarg, RPP_XFER_READ);
		break;
	case RPP_IOCTL_DMA_WRITE_ZC:
		ret = rpp_ioctl_dma_zc(rdev, uarg, RPP_XFER_WRITE);
		break;
	case RPP_IOCTL_DMA_READ_ZC:
		ret = rpp_ioctl_dma_zc(rdev, uarg, RPP_XFER_READ);
		break;
	case RPP_IOCTL_REG_EVENT:
	case RPP_IOCTL_UNREG_EVENT:
		if (copy_from_user(&ev, uarg, sizeof(ev))) {
			ret = -EFAULT;
			break;
		}
		ret = cmd == RPP_IOCTL_REG_EVENT ?
		      rpp_event_register(rf, ev.eventfd, ev.index) :
		      rpp_event_unregister(rf, ev.index);
		break;
	case RPP_IOCTL_GET_MSG:
		ret = rpp_ioctl_get_msg(rdev, uarg);
		break;
	case RPP_IOCTL_SET_PARAM:
		ret = rpp_ioctl_set_param(rdev, uarg);
		break;
	case RPP_IOCTL_RELEASE:
		ret = rpp_ioctl_release(rdev);
		break;
	case RPP_IOCTL_ACQUIRE:
		ret = rpp_ioctl_acquire(rdev);
		break;
	default:
		ret = -ENOTTY;
	}

	up_read(&rdev->lifetime);
	return ret;
}

static const struct file_operations rpp_fops = {
	.owner		= THIS_MODULE,
	.open		= rpp_fops_open,
	.release	= rpp_fops_release,
	.mmap		= rpp_fops_mmap,
	.unlocked_ioctl	= rpp_fops_ioctl,
	.compat_ioctl	= compat_ptr_ioctl,
};

int rpp_cdev_register(struct rpp_dev *rdev)
{
	rdev->misc.minor = MISC_DYNAMIC_MINOR;
	rdev->misc.name = rdev->name;
	rdev->misc.fops = &rpp_fops;
	rdev->misc.parent = rdev->dev;
	rdev->misc.mode = 0600;
	return misc_register(&rdev->misc);
}

void rpp_cdev_unregister(struct rpp_dev *rdev)
{
	misc_deregister(&rdev->misc);	/* no new opens after this */

	down_write(&rdev->lifetime);	/* waits for in-flight ioctl/mmap */
	rdev->dead = true;
	up_write(&rdev->lifetime);

	mutex_lock(&rdev->open_lock);
	if (rdev->map_inode)
		unmap_mapping_range(rdev->map_inode->i_mapping, 0, 0, 1);
	mutex_unlock(&rdev->open_lock);
}
