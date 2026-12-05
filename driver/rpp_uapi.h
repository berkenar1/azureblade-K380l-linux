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

/*
 * 0x90f/0x910 (zero-copy) and 0x917/0x918 (bounce) descriptor. Field names
 * and offsets from the Windows debug string "mode size host_offset host_addr
 * dev_offset dev_addr chan mem_size" and the loads in FUN_140021938/21188.
 *
 *   host buffer   host_addr + host_offset, size bytes; it must lie inside
 *                 [host_addr, host_addr + mem_size). mem_size 0 = just enough.
 *   device range  zero-copy: dev_addr + dev_offset; bounce: dev_addr
 *                 (Windows ignores dev_offset on 0x917/0x918).
 *
 * ABI identification. An earlier in-development layout (git 157f8da and before)
 * had the SAME 0x40 size and the SAME ioctl numbers but placed dev_addr at
 * +0x18 and mem_size at +0x24. Because _IOW() encodes only the struct size,
 * the command value is identical across the two layouts, so the kernel cannot
 * tell them apart from the ioctl number. A stale caller's dev_addr would be
 * read as this layout's mem_size (and vice-versa), misdirecting DMA.
 *
 * The `abi` field is a positive, required self-identifier placed where the old
 * layout had a reserved (must-be-zero) word. A caller that does not set it to
 * RPP_DMA_ABI is rejected by rpp_xfer_check() BEFORE any DMA is programmed.
 * This is an explicit ABI handshake, not field-value sniffing: the kernel does
 * not guess whether a request "looks old"; it requires each request to declare
 * this layout. Callers compiled against this header set `abi` via the
 * RPP_DMA_XFER_INIT initializer (or assign it directly).
 */
#define RPP_DMA_ABI		0x52504132u	/* 'RPA2' little-endian sentinel */
struct rpp_dma_xfer {
	__u8  mode;		/* +0x00 logged only */
	__u8  pad0[3];
	__u32 size;		/* +0x04 <= 0x04000000 */
	__u32 host_offset;	/* +0x08 */
	__u32 abi;		/* +0x0c must equal RPP_DMA_ABI (old layout: reserved0) */
	__u64 host_addr;	/* +0x10 user virtual address */
	__u64 mem_size;		/* +0x18 <= 0x20000000 (Windows MDL length) */
	__u64 reserved;		/* +0x20 Windows stores its MDL here; ignored */
	__u32 dev_offset;	/* +0x28 */
	__u32 pad2;
	__u64 dev_addr;		/* +0x30 */
	__u8  chan;		/* +0x38 0x917/0x918: must be 2 or 3 */
	__u8  pad3[7];
};
#define RPP_XFER_MAX_MEM	0x20000000u	/* mem_size limit */
#define RPP_XFER_CHAN_A		2
#define RPP_XFER_CHAN_B		3
/* Zero-inits every field and stamps the ABI; use for all new callers. */
#define RPP_DMA_XFER_INIT	((struct rpp_dma_xfer){ .abi = RPP_DMA_ABI })

/*
 * 0x90a / 0x90b: completion events. Windows takes an event HANDLE; Linux takes
 * an eventfd. index 0 fires on every eDMA completion, index 1 on every MPU
 * message (see RPP_IOCTL_GET_MSG). Indices 2..15 are accepted, never fired.
 */
struct rpp_event_reg {
	__s32 eventfd;		/* ignored for UNREGISTER */
	__u8  index;		/* 0..15 */
	__u8  pad[3];
	__u64 reserved;
};
#define RPP_EVENT_DMA_DONE	0
#define RPP_EVENT_MPU_MSG	1
#define RPP_EVENT_MAX		16

/* 0x90e: one MPU message, built in the vector-1 ISR (FUN_14000b1c0) */
struct rpp_msg {
	__u32 zero;
	__u32 status;		/* BAR2 + 0x8016c ("0x208016c") */
	__u32 payload_off;	/* BAR2 + 0x80170: BAR0 offset of payload */
	__u32 pad0;
	__u32 payload[8];	/* 32 bytes from BAR0 + payload_off */
	__u64 timestamp_ns;	/* CLOCK_REALTIME (Windows: 100 ns FILETIME) */
	__u64 pad1;
};

/* 0x914: settings (FUN_14001fd1c), 0x88 bytes */
#define RPP_PARAM_POWER		0x10000	/* arg[0]: 0 = active/wake, 1 = low power/sleep */
#define RPP_PARAM_FREQ		0x20000	/* arg[0]: work mode / freq selector */
#define RPP_PARAM_IDLE		0x30000	/* arg[0]: 0 = forbid idle, 1 = allow */
#define RPP_PARAM_NOP		0x7fff0000
struct rpp_set_param {
	__u64 selector;
	__u32 arg[2];
	__u8  pad[0x78];
};

/* hw_param subcmds 6 / 7 report the RPP_PARAM_POWER / RPP_PARAM_FREQ state */

#define RPP_IOCTL_PING		_IO(RPP_IOCTL_MAGIC, 0x00)
#define RPP_IOCTL_REG_EVENT	_IOW(RPP_IOCTL_MAGIC, 0x0a, struct rpp_event_reg)
#define RPP_IOCTL_UNREG_EVENT	_IOW(RPP_IOCTL_MAGIC, 0x0b, struct rpp_event_reg)
#define RPP_IOCTL_GET_MSG	_IOR(RPP_IOCTL_MAGIC, 0x0e, struct rpp_msg)
#define RPP_IOCTL_DMA_WRITE_ZC	_IOW(RPP_IOCTL_MAGIC, 0x0f, struct rpp_dma_xfer)
#define RPP_IOCTL_DMA_READ_ZC	_IOW(RPP_IOCTL_MAGIC, 0x10, struct rpp_dma_xfer)
#define RPP_IOCTL_SET_PARAM	_IOW(RPP_IOCTL_MAGIC, 0x14, struct rpp_set_param)
#define RPP_IOCTL_RELEASE	_IO(RPP_IOCTL_MAGIC, 0x15)
#define RPP_IOCTL_ACQUIRE	_IO(RPP_IOCTL_MAGIC, 0x16)

/*
 * Buffer sizes are the Windows minimums (HARDWARE_INTERFACE.md §7).
 * _Static_assert works in the kernel (gnu11) and in gcc/clang C99 too;
 * C++ uses static_assert.
 */
#ifdef __cplusplus
#define RPP_STATIC_ASSERT(c, m) static_assert(c, m)
#else
#define RPP_STATIC_ASSERT(c, m) _Static_assert(c, m)
#endif
#define RPP_ABI_ASSERT(t, n) RPP_STATIC_ASSERT(sizeof(struct t) == (n), #t)
RPP_ABI_ASSERT(rpp_bar_map, 0x28);
RPP_ABI_ASSERT(rpp_hw_params, 0x88);
RPP_ABI_ASSERT(rpp_dma_xfer, 0x40);
#define RPP_ABI_OFF(t, f, n) \
	RPP_STATIC_ASSERT(__builtin_offsetof(struct t, f) == (n), #t "." #f)
RPP_ABI_OFF(rpp_dma_xfer, size, 0x04);
RPP_ABI_OFF(rpp_dma_xfer, host_offset, 0x08);
RPP_ABI_OFF(rpp_dma_xfer, abi, 0x0c);
RPP_ABI_OFF(rpp_dma_xfer, host_addr, 0x10);
RPP_ABI_OFF(rpp_dma_xfer, mem_size, 0x18);
RPP_ABI_OFF(rpp_dma_xfer, dev_offset, 0x28);
RPP_ABI_OFF(rpp_dma_xfer, dev_addr, 0x30);
RPP_ABI_OFF(rpp_dma_xfer, chan, 0x38);
RPP_ABI_ASSERT(rpp_msg, 0x40);
RPP_ABI_ASSERT(rpp_set_param, 0x88);
RPP_ABI_ASSERT(rpp_event_reg, 0x10);
#define RPP_IOCTL_MAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x01, struct rpp_bar_map)
#define RPP_IOCTL_GET_HW_PARAM	_IOWR(RPP_IOCTL_MAGIC, 0x02, struct rpp_hw_params)
#define RPP_IOCTL_UNMAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x03, struct rpp_bar_map)
#define RPP_IOCTL_DMA_WRITE	_IOW(RPP_IOCTL_MAGIC, 0x17, struct rpp_dma_xfer)
#define RPP_IOCTL_DMA_READ	_IOWR(RPP_IOCTL_MAGIC, 0x18, struct rpp_dma_xfer)

#endif /* _RPP_UAPI_H_ */
