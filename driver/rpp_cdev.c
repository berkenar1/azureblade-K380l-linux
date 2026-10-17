// SPDX-License-Identifier: GPL-2.0-only
/*
 * Character device interface (/dev/rpp0) for RPP / AzureBlade
 */

#include "rpp_drv.h"
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/vmalloc.h>

static int rpp_fops_open(struct inode *inode, struct file *filp)
{
	struct rpp_dev *rdev = container_of(inode->i_cdev, struct rpp_dev, cdev);
	filp->private_data = rdev;
	return 0;
}

static int rpp_fops_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static int rpp_fops_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct rpp_dev *rdev = filp->private_data;
	unsigned long psize, pfn;
	unsigned long offset = vma->vm_pgoff << PAGE_SHIFT;

	/* Determine which BAR is being mapped based on offset */
	if (offset < rdev->bar0_len) {
		psize = rdev->bar0_len;
		pfn = rdev->bar0_phys >> PAGE_SHIFT;
	} else if (offset >= 0x20000000 && (offset - 0x20000000) < rdev->bar2_len) {
		psize = rdev->bar2_len;
		pfn = rdev->bar2_phys >> PAGE_SHIFT;
	} else if (offset >= 0x40000000 && (offset - 0x40000000) < rdev->bar4_len) {
		psize = rdev->bar4_len;
		pfn = rdev->bar4_phys >> PAGE_SHIFT;
	} else {
		return -EINVAL;
	}

	if ((vma->vm_end - vma->vm_start) > psize)
		return -EINVAL;

	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
	if (remap_pfn_range(vma, vma->vm_start, pfn,
			   vma->vm_end - vma->vm_start, vma->vm_page_prot))
		return -EAGAIN;

	return 0;
}

static long rpp_fops_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	struct rpp_dev *rdev = filp->private_data;
	void __user *uarg = (void __user *)arg;

	switch (cmd) {
	case RPP_IOCTL_PING:
		return 0;

	case RPP_IOCTL_MAP_BAR: {
		struct rpp_bar_map map;
		if (copy_from_user(&map, uarg, sizeof(map)))
			return -EFAULT;

		if (map.bar_index == 0) {
			map.phys_addr = rdev->bar0_phys;
			map.length = rdev->bar0_len;
			map.status = 1;
		} else if (map.bar_index == 1 || map.bar_index == 2) {
			map.phys_addr = rdev->bar2_phys;
			map.length = rdev->bar2_len;
			map.status = 1;
		} else {
			return -EINVAL;
		}

		if (copy_to_user(uarg, &map, sizeof(map)))
			return -EFAULT;
		return 0;
	}

	case RPP_IOCTL_UNMAP_BAR: {
		struct rpp_bar_map map;
		if (copy_from_user(&map, uarg, sizeof(map)))
			return -EFAULT;
		map.status = 0;
		if (copy_to_user(uarg, &map, sizeof(map)))
			return -EFAULT;
		return 0;
	}

	case RPP_IOCTL_GET_HW_PARAM: {
		struct rpp_hw_params params;
		if (copy_from_user(&params, uarg, sizeof(params)))
			return -EFAULT;

		switch (params.subcmd) {
		case 1: /* BDF */
			snprintf(params.data.bdf, sizeof(params.data.bdf), "%02x:%02x.%x",
				 rdev->pdev->bus->number,
				 PCI_SLOT(rdev->pdev->devfn),
				 PCI_FUNC(rdev->pdev->devfn));
			break;
		case 2: /* Small BAR flag: set when the eDMA window is 2 MB
			 * (Windows FUN_140022d60: slot-1 len == 0x200000). */
			params.data.raw[0] = (rdev->bar2_len == 0x200000) ? 1 : 0;
			break;
		case 4: /* BAR sizes */
			params.data.bar_sizes[0] = rdev->bar0_len;
			params.data.bar_sizes[1] = 0;
			params.data.bar_sizes[2] = rdev->bar2_len;
			params.data.bar_sizes[3] = 0;
			params.data.bar_sizes[4] = rdev->bar4_len;
			params.data.bar_sizes[5] = 0;
			break;
		case 5: /* MPU version / status block */
			memcpy(params.data.mpu_version_block, rdev->mpu_info, 64);
			break;
		case 8: /* Capabilities */
			params.data.caps.pcie_link_status = 1;
			params.data.caps.ready_flags = rdev->ready_flags;
			params.data.caps.dma_info = ((u64)rdev->num_rd_chans << 16) | rdev->num_wr_chans;
			break;
		default:
			return -EINVAL;
		}

		if (copy_to_user(uarg, &params, sizeof(params)))
			return -EFAULT;
		return 0;
	}

	case RPP_IOCTL_DMA_WRITE: {
		struct rpp_dma_xfer xfer;
		void *kbuf;
		int ret;

		if (copy_from_user(&xfer, uarg, sizeof(xfer)))
			return -EFAULT;

		if (xfer.size == 0 || xfer.size > 0x4000000)
			return -EINVAL;

		kbuf = vmalloc(xfer.size);
		if (!kbuf)
			return -ENOMEM;

		if (copy_from_user(kbuf, (void __user *)xfer.host_addr, xfer.size)) {
			vfree(kbuf);
			return -EFAULT;
		}

		ret = rpp_mpu_xfer(rdev, xfer.dev_addr, kbuf, xfer.size, 1 /* write */, 5000);
		vfree(kbuf);
		return ret;
	}

	case RPP_IOCTL_DMA_READ: {
		struct rpp_dma_xfer xfer;
		void *kbuf;
		int ret;

		if (copy_from_user(&xfer, uarg, sizeof(xfer)))
			return -EFAULT;

		if (xfer.size == 0 || xfer.size > 0x4000000)
			return -EINVAL;

		kbuf = vmalloc(xfer.size);
		if (!kbuf)
			return -ENOMEM;

		ret = rpp_mpu_xfer(rdev, xfer.dev_addr, kbuf, xfer.size, 0 /* read */, 5000);
		if (ret == 0) {
			if (copy_to_user((void __user *)xfer.host_addr, kbuf, xfer.size))
				ret = -EFAULT;
		}
		vfree(kbuf);
		return ret;
	}

	default:
		return -ENOTTY;
	}
}

static const struct file_operations rpp_fops = {
	.owner          = THIS_MODULE,
	.open           = rpp_fops_open,
	.release        = rpp_fops_release,
	.mmap           = rpp_fops_mmap,
	.unlocked_ioctl = rpp_fops_ioctl,
};

int rpp_cdev_init(struct rpp_dev *rdev)
{
	int ret;

	ret = alloc_chrdev_region(&rdev->devt, 0, 1, RPP_DRV_NAME);
	if (ret) {
		dev_err(rdev->dev, "Failed to allocate chrdev region\n");
		return ret;
	}

	cdev_init(&rdev->cdev, &rpp_fops);
	rdev->cdev.owner = THIS_MODULE;

	ret = cdev_add(&rdev->cdev, rdev->devt, 1);
	if (ret) {
		dev_err(rdev->dev, "Failed to add cdev\n");
		unregister_chrdev_region(rdev->devt, 1);
		return ret;
	}

	rdev->class = class_create("rpp");
	if (IS_ERR(rdev->class)) {
		cdev_del(&rdev->cdev);
		unregister_chrdev_region(rdev->devt, 1);
		return PTR_ERR(rdev->class);
	}

	device_create(rdev->class, rdev->dev, rdev->devt, NULL, "rpp0");
	dev_info(rdev->dev, "Created character device /dev/rpp0\n");

	return 0;
}

void rpp_cdev_cleanup(struct rpp_dev *rdev)
{
	if (rdev->class) {
		device_destroy(rdev->class, rdev->devt);
		class_destroy(rdev->class);
	}
	cdev_del(&rdev->cdev);
	unregister_chrdev_region(rdev->devt, 1);
}
