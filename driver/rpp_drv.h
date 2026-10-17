/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Linux driver for AzurEngine / AzureBlade K-series AI Acceleration Module (RPP)
 * PCI ID: 1F2E:00C1 (Subsystem: 17AA:3801 Lenovo)
 *
 * Reverse-engineered from Windows driver (rpp_drv_win.sys).
 */

#ifndef _RPP_DRV_H_
#define _RPP_DRV_H_

#include <linux/types.h>
#include <linux/pci.h>
#include <linux/cdev.h>
#include <linux/dma-mapping.h>
#include <linux/interrupt.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/io.h>

#define RPP_DRV_NAME		"rpp"
#define RPP_DRV_VERSION		"1.0.0"

/* Probe accepts a family (verified from rpp_dev.c / FUN_14002266c). See
 * HARDWARE_INTERFACE.md §2. 00C1 = K-series; 00A1 = likely A-series. */
#define PCI_VENDOR_ID_RPP	0x1F2E
#define PCI_DEVICE_ID_RPP_A	0x00A1
#define PCI_DEVICE_ID_RPP_B	0x00B1
#define PCI_DEVICE_ID_RPP_K	0x00C1	/* this package's firmware/config */
#define PCI_VENDOR_ID_RPP_ALT	0x16C3	/* prototype board */
#define PCI_DEVICE_ID_RPP_ALT	0xABCD

/* BAR indices */
#define RPP_BAR_MEM		0	/* 128 MB prefetchable (device SRAM / ICCM) */
#define RPP_BAR_EDMA		2	/* 2 MB non-prefetchable (DesignWare eDMA) */
#define RPP_BAR_CTRL		4	/* 4 MB non-prefetchable (MPU / mailbox) */

/* Device 40-bit Address Space */
#define RPP_DEV_ADDR_BASE	0x10000000000ULL
#define RPP_DEV_ICCM_BASE	0x10100000000ULL
#define RPP_DEV_FW_LOAD_ADDR	0x1010100000ULL
#define RPP_DEV_CONFIG_ADDR	0x101004fd00ULL
#define RPP_DEV_MAILBOX_STATUS	0x101004fffcULL
#define RPP_DEV_MPU_PC		0x1010026000ULL
#define RPP_DEV_MPU_ERR		0x101004ffd4ULL

/* Firmware / Handshake Constants */
#define RPP_MAGIC_HEADER	0x0000CACC
#define RPP_FW_STATUS_READY	0x0000ABCD
#define RPP_FW_TRIGGER_BOOT	0x0000BEEF

/* Synopsys DesignWare eDMA v0 Unrolled Register Offsets (BAR 2) */
#define DW_EDMA_CTRL			0x008	/* [3:0] wr channels, [19:16] rd channels */
#define DW_EDMA_WRITE_ENGINE_EN		0x00C	/* 1=enable, 0=disable */
#define DW_EDMA_WRITE_DOORBELL		0x010	/* [2:0] channel, [31] abort */
#define DW_EDMA_READ_ENGINE_EN		0x02C	/* 1=enable, 0=disable */
#define DW_EDMA_READ_DOORBELL		0x030	/* [2:0] channel, [31] abort */
#define DW_EDMA_WRITE_INT_STATUS	0x04C
#define DW_EDMA_WRITE_DONE_IMWR_LOW	0x060
#define DW_EDMA_WRITE_DONE_IMWR_HIGH	0x064
#define DW_EDMA_WRITE_ABORT_IMWR_LOW	0x068
#define DW_EDMA_WRITE_ABORT_IMWR_HIGH	0x06C
#define DW_EDMA_WRITE_CH0_IMWR_DATA	0x070	/* 16-bit per channel: + ch*2 */
#define DW_EDMA_READ_INT_STATUS		0x0A0
#define DW_EDMA_READ_DONE_IMWR_LOW	0x0CC
#define DW_EDMA_READ_DONE_IMWR_HIGH	0x0D0
#define DW_EDMA_READ_ABORT_IMWR_LOW	0x0D4
#define DW_EDMA_READ_ABORT_IMWR_HIGH	0x0D8
#define DW_EDMA_READ_CH0_IMWR_DATA	0x0DC	/* 16-bit per channel: + ch*2 */

/* eDMA register-block base within the BAR (RppInitializeDMA, §15) */
#define RPP_EDMA_OFF_SMALL		0x380000	/* small-bar: inside BAR4 */
#define RPP_EDMA_OFF_NORMAL		0x7380000	/* normal-bar: inside BAR2 */

/* Interrupt status/clear (engine-level, relative to eDMA base; clear value
 * 0xf000f = done bits[3:0] + abort bits[19:16] for up to 4 channels) */
#define DW_EDMA_WRITE_INT_CLEAR		0x058
#define DW_EDMA_READ_INT_CLEAR		0x0ac
#define DW_EDMA_INT_CLEAR_ALL		0x000f000f

/* Channel Register Spacing */
#define DW_EDMA_CH_STRIDE		0x200
#define DW_EDMA_WR_CH_BASE		0x200
#define DW_EDMA_RD_CH_BASE		0x300

/* Register offsets within channel block — standard DW eDMA unrolled layout,
 * verified from FUN_140005dec/62a8/61e0/5ee8 (HARDWARE_INTERFACE.md §11).
 * CONTROL1 at +0x00 also carries the done status in bits[6:5] (FUN_140005a98). */
#define DW_EDMA_CH_CONTROL1		0x000
#define DW_EDMA_CH_CONTROL1_HIGH	0x004
#define DW_EDMA_CH_SIZE			0x008
#define DW_EDMA_CH_SAR_LOW		0x00C
#define DW_EDMA_CH_SAR_HIGH		0x010
#define DW_EDMA_CH_DAR_LOW		0x014
#define DW_EDMA_CH_DAR_HIGH		0x018
#define DW_EDMA_CH_LLP_LOW		0x01C	/* unused in single-block mode */
#define DW_EDMA_CH_LLP_HIGH		0x020

#define DW_EDMA_CH_CTRL_SINGLE		0x04000018 /* CONTROL1 for a single-block xfer (FUN_140005dec, param=0) */

/* DW eDMA Linked-List Descriptor Element (24 bytes / 6 dwords) */
struct rpp_edma_desc {
	__le32 ctrl;		/* bit 0: Cycle bit, bit 2: Link element, bits 3..4: TC/Int */
	__le32 size;		/* byte count */
	__le32 sar_low;		/* source address low */
	__le32 sar_high;	/* source address high */
	__le32 dar_low;		/* destination address low */
	__le32 dar_high;	/* destination address high */
} __packed;

#define RPP_DESC_CTRL_CB	BIT(0)
#define RPP_DESC_CTRL_LINK	BIT(2)
#define RPP_DESC_CTRL_LIE	BIT(3)
#define RPP_DESC_CTRL_RIE	BIT(4)

/* Blob Header Format (firmware.bin and config.bin) */
struct rpp_blob_hdr {
	__le32 magic;		/* 0x0000CACC */
	__le32 crc;
	__le32 version;
	__le32 hdr_size;	/* 0x40 */
	__le32 target_addr;
	__le32 flags;
	__u8 reserved[40];
} __packed;

/* IOCTL Definitions */
#define RPP_IOCTL_MAGIC		0x22

#define RPP_IOCTL_PING		_IO(RPP_IOCTL_MAGIC, 0x00)
#define RPP_IOCTL_MAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x01, struct rpp_bar_map)
#define RPP_IOCTL_GET_HW_PARAM	_IOWR(RPP_IOCTL_MAGIC, 0x02, struct rpp_hw_params)
#define RPP_IOCTL_UNMAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x03, struct rpp_bar_map)
#define RPP_IOCTL_DMA_WRITE	_IOW(RPP_IOCTL_MAGIC, 0x17, struct rpp_dma_xfer)
#define RPP_IOCTL_DMA_READ	_IOWR(RPP_IOCTL_MAGIC, 0x18, struct rpp_dma_xfer)

struct rpp_bar_map {
	__u8  status;		/* bit 0 = mapped */
	__u8  bar_index;	/* 0, 1, or 2 */
	__u16 reserved;
	__u32 length;		/* BAR size */
	__u64 phys_addr;	/* Physical address */
	__u64 kern_va;		/* Kernel address */
	__u64 user_va;		/* User virtual address */
	__u64 handle;
};

struct rpp_hw_params {
	__u64 subcmd;		/* 1=BDF, 2=SmallBAR, 4=Sizes, 5=MPU status, 8=caps */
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
	__u32 size;		/* bytes */
	__u32 host_offset;
	__u32 reserved1;
	__u64 host_addr;	/* user virtual address */
	__u64 dev_addr;		/* device offset */
	__u32 reserved2;
	__u32 mem_size;
	__u64 reserved3;
	__u8  mode;		/* 2 or 3 */
	__u8  channel;		/* 0..7 */
	__u8  pad[6];
};

/* Driver internal structures */
struct rpp_edma_chan {
	int id;
	int dir;		/* 0 = write (H2D), 1 = read (D2H) */
	struct rpp_edma_desc *desc_ring;
	dma_addr_t desc_phys;
	struct mutex lock;
	wait_queue_head_t wq;
	bool completed;
	int status;
};

struct rpp_dev {
	struct pci_dev *pdev;
	struct device *dev;
	struct cdev cdev;
	dev_t devt;
	struct class *class;

	/* BARs */
	void __iomem *bar0;	/* Device memory / SRAM */
	resource_size_t bar0_phys;
	resource_size_t bar0_len;

	void __iomem *bar2;	/* eDMA registers */
	resource_size_t bar2_phys;
	resource_size_t bar2_len;

	void __iomem *bar4;	/* MPU / control */
	resource_size_t bar4_phys;
	resource_size_t bar4_len;

	/* eDMA register block. NOT at a BAR base: RppInitializeDMA (FUN_140023508)
	 * places it at BAR4+0x380000 on a small-bar board (BAR2==2MB, this card) or
	 * BAR2+0x7380000 on a normal-bar board. All DW_EDMA_* offsets are relative
	 * to this. See HARDWARE_INTERFACE.md §15. */
	void __iomem *edma;

	/* eDMA state */
	u8 num_wr_chans;
	u8 num_rd_chans;
	struct rpp_edma_chan wr_chans[8];
	struct rpp_edma_chan rd_chans[8];

	/* Mutexes for MPU mailbox */
	struct mutex mpu_wr_lock;
	struct mutex mpu_rd_lock;

	/* Flags */
	u32 ready_flags;
	bool fw_loaded;

	/* Buffer for MPU version info */
	u8 mpu_info[64];
};

/* Function prototypes */
int rpp_edma_init(struct rpp_dev *rdev);
void rpp_edma_cleanup(struct rpp_dev *rdev);
int rpp_mpu_xfer(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len, int dir, int timeout_ms);
int rpp_load_firmware(struct rpp_dev *rdev);
int rpp_cdev_init(struct rpp_dev *rdev);
void rpp_cdev_cleanup(struct rpp_dev *rdev);

#endif /* _RPP_DRV_H_ */
