/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
/*
 * Userspace ABI for /dev/rppN. Layouts mirror the Windows IOCTL buffers
 * (HARDWARE_INTERFACE.md §7 and §10.4). Usable from kernel and userspace.
 */
#ifndef _RPP_UAPI_H_
#define _RPP_UAPI_H_

#include <linux/types.h>
#include <linux/ioctl.h>

#define RPP_IOCTL_MAGIC		0x22

/* mmap offsets: one window per BAR slot */
#define RPP_MMAP_SLOT_SHIFT	29	/* slot n at n * 0x20000000 */

struct rpp_bar_map {
	__u8  status;		/* bit 0 = mapped */
	__u8  bar_index;	/* slot 0, 1 or 2 (Linux BAR 0/2/4) */
	__u16 reserved;
	__u32 length;
	__u64 phys_addr;
	__u64 kern_va;
	__u64 user_va;
	__u64 handle;
};

struct rpp_hw_params {
	__u64 subcmd;
	union {
		char bdf[64];
		__u64 bar_sizes[6];
		__u64 mpu_version_block[8];
		struct {
			__u64 pcie_link_status;
			__u64 ready_flags;
			__u64 dma_info;
		} caps;
		__u64 raw[16];
	} data;
};

struct rpp_dma_xfer {
	__u32 flags;
	__u32 size;
	__u32 host_offset;
	__u32 reserved1;
	__u64 host_addr;
	__u64 dev_addr;
	__u32 reserved2;
	__u32 mem_size;
	__u64 reserved3;
	__u8  mode;
	__u8  channel;
	__u8  pad[6];
};

#define RPP_IOCTL_PING		_IO(RPP_IOCTL_MAGIC, 0x00)
#define RPP_IOCTL_MAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x01, struct rpp_bar_map)
#define RPP_IOCTL_GET_HW_PARAM	_IOWR(RPP_IOCTL_MAGIC, 0x02, struct rpp_hw_params)
#define RPP_IOCTL_UNMAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x03, struct rpp_bar_map)
#define RPP_IOCTL_DMA_WRITE	_IOW(RPP_IOCTL_MAGIC, 0x17, struct rpp_dma_xfer)
#define RPP_IOCTL_DMA_READ	_IOWR(RPP_IOCTL_MAGIC, 0x18, struct rpp_dma_xfer)

#endif /* _RPP_UAPI_H_ */
