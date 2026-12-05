/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Linux driver for AzurEngine / AzureBlade K-series AI Acceleration Module (RPP)
 * PCI ID 1F2E:00C1, Lenovo subsystem 17AA:3801.
 *
 * Reverse-engineered from the Windows KMDF driver rpp_drv_win.sys (v16.41.56.4).
 * Every constant cites the Windows function it was read from (FUN_<addr>);
 * HARDWARE_INTERFACE.md has the full derivation and a verification matrix.
 */
#ifndef _RPP_DRV_H_
#define _RPP_DRV_H_

#include <linux/types.h>
#include <linux/sizes.h>
#include <linux/pci.h>
#include <linux/miscdevice.h>
#include <linux/mutex.h>
#include <linux/rwsem.h>
#include <linux/kref.h>
#include <linux/io.h>
#include <linux/kfifo.h>
#include <linux/spinlock.h>
#include <linux/list.h>
#include <linux/scatterlist.h>
#include <linux/dma-direction.h>
#include <linux/completion.h>
#include "rpp_uapi.h"

#define RPP_DRV_NAME		"rpp"
#define RPP_DRV_VERSION		"2.0.0"

/* ---- PCI identity (FUN_14002266c: accept set; 0x00D1 explicitly rejected) */
#define PCI_VENDOR_ID_RPP	0x1F2E
#define PCI_DEVICE_ID_RPP_A	0x00A1
#define PCI_DEVICE_ID_RPP_B	0x00B1
#define PCI_DEVICE_ID_RPP_K	0x00C1	/* the only ID in the shipped INF */
#define PCI_VENDOR_ID_RPP_ALT	0x16C3
#define PCI_DEVICE_ID_RPP_ALT	0xABCD

/*
 * ---- BARs. Windows stores memory resources in enumeration order into slots
 * 0/1/2 (FUN_140022d60). All three are 64-bit, so Linux BAR 0/2/4 == slot 0/1/2.
 * slot-1 length == 2 MiB selects the "small bar" layout (devext+0x98).
 */
#define RPP_BAR_MEM		0	/* slot 0: 128 MiB pref, device memory @ dev addr 0 */
#define RPP_BAR_EDMA		2	/* slot 1: 2 MiB (small) or >=128 MiB (normal) */
#define RPP_BAR_CTRL		4	/* slot 2: 4 MiB, DBI window (small bar) */
#define RPP_SMALL_BAR_LEN	SZ_2M	/* 0x200000; layout identification only */

/*
 * ---- DesignWare PCIe controller (DBI) space. Device address 0x7000000.
 *   small bar: BAR4 + off   (BAR4 maps dev 0x7000000..0x73FFFFF)
 *   normal bar: BAR2 + 0x7000000 + off
 * Sub-blocks (offsets inside DBI):
 *   0x000000  endpoint's own PCI config space (MSI cap at 0x50)
 *   0x300000  iATU, unrolled (D0 entry FUN_14000499c)
 *   0x380000  eDMA, unrolled (RppInitializeDMA FUN_140023508)
 */
#define RPP_DBI_DEV_ADDR	0x7000000
#define RPP_DBI_IATU		0x300000
#define RPP_DBI_EDMA		0x380000

/* iATU inbound region 0 (FUN_14000499c): BAR0 -> device address 0 */
#define RPP_IATU_IB0_CTRL1	(RPP_DBI_IATU + 0x100)
#define RPP_IATU_IB0_CTRL2	(RPP_DBI_IATU + 0x104)
#define RPP_IATU_IB0_LTAR_LO	(RPP_DBI_IATU + 0x114)
#define RPP_IATU_IB0_LTAR_HI	(RPP_DBI_IATU + 0x118)
#define RPP_IATU_CTRL2_EN_BAR0	0xC0000000	/* REGION_EN | BAR_MATCH_MODE, BAR 0 */

/* DBI mirror of the endpoint MSI capability (FUN_14000499c) */
#define RPP_DBI_MSI_ADDR_LO	0x54
#define RPP_DBI_MSI_ADDR_HI	0x58
#define RPP_DBI_MSI_DATA	0x5c

/* Normal-bar only (FUN_14000499c tail, BAR4 + 0x21018). Meaning unknown. */
#define RPP_CTRL_REG_21018	0x21018
#define RPP_CTRL_21018_VAL	0x0707071F

/* PCIe config offsets used by Windows (cap list: 0x50 MSI, 0x70 PCIe) */
#define RPP_CFG_LNKCAP		0x7c
#define RPP_CFG_LNKSTA		0x80	/* dword: LnkCtl | LnkSta << 16 */
#define RPP_CFG_LNKCTL2		0xa0
#define RPP_CFG_GEN2_CTRL	0x80c	/* DW port logic; bit 17 = directed speed change */
#define RPP_GEN2_DIRECT_SPEED	BIT(17)

/* ---- eDMA (DW "unrolled" map; offsets relative to DBI+0x380000) */
#define DW_EDMA_CTRL			0x008	/* [3:0] wr chans, [19:16] rd chans (FUN_140005a84) */
#define DW_EDMA_WRITE_ENGINE_EN		0x00C	/* FUN_1400060a8 */
#define DW_EDMA_WRITE_DOORBELL		0x010	/* [2:0] ch, [31] abort (FUN_140005ec0) */
#define DW_EDMA_WRITE_ARB_LO		0x018	/* 5-bit weight / ch 0-3 (FUN_14000622c) */
#define DW_EDMA_WRITE_ARB_HI		0x01C	/* ch 4-7 */
#define DW_EDMA_READ_ENGINE_EN		0x02C
#define DW_EDMA_READ_DOORBELL		0x030
#define DW_EDMA_READ_ARB_LO		0x038
#define DW_EDMA_READ_ARB_HI		0x03C
#define DW_EDMA_WRITE_INT_STATUS	0x04C	/* done [7:0], abort [23:16] */
#define DW_EDMA_WRITE_INT_CLEAR		0x058
#define DW_EDMA_WRITE_DONE_IMWR_LO	0x060	/* FUN_140006038 */
#define DW_EDMA_WRITE_DONE_IMWR_HI	0x064
#define DW_EDMA_WRITE_ABORT_IMWR_LO	0x068
#define DW_EDMA_WRITE_ABORT_IMWR_HI	0x06C
#define DW_EDMA_WRITE_CH_IMWR_DATA	0x070	/* u16 per channel (FUN_140006088) */
#define DW_EDMA_WRITE_LL_ERR_EN		0x090	/* FUN_140005f80: [7:0] LLEIE, [23:16] RLEIE */
#define DW_EDMA_READ_INT_STATUS		0x0A0
#define DW_EDMA_READ_INT_CLEAR		0x0AC
#define DW_EDMA_READ_LL_ERR_EN		0x0C4	/* FUN_140005f80 */
#define DW_EDMA_READ_DONE_IMWR_LO	0x0CC
#define DW_EDMA_READ_DONE_IMWR_HI	0x0D0
#define DW_EDMA_READ_ABORT_IMWR_LO	0x0D4
#define DW_EDMA_READ_ABORT_IMWR_HI	0x0D8
#define DW_EDMA_READ_CH_IMWR_DATA	0x0DC
#define DW_EDMA_INT_CLEAR_ALL		0x000F000F	/* FUN_1400050d8 tail */

/* Per-channel block: write ch n @ 0x200 + n*0x200, read ch n @ 0x300 + n*0x200 */
#define DW_EDMA_WR_CH_BASE		0x200
#define DW_EDMA_RD_CH_BASE		0x300
#define DW_EDMA_CH_STRIDE		0x200
#define DW_EDMA_CH_CONTROL1		0x00	/* status in [6:5] (FUN_140005a98) */
#define DW_EDMA_CH_CONTROL1_HI		0x04
#define DW_EDMA_CH_SIZE			0x08	/* FUN_1400062a8 */
#define DW_EDMA_CH_SAR_LO		0x0C	/* FUN_1400061e0 */
#define DW_EDMA_CH_SAR_HI		0x10
#define DW_EDMA_CH_DAR_LO		0x14	/* FUN_140005ee8 */
#define DW_EDMA_CH_DAR_HI		0x18
#define DW_EDMA_CH_LLP_LO		0x1C	/* FUN_140005b58 (read back only) */
#define DW_EDMA_CH_LLP_HI		0x20
#define DW_EDMA_CTRL1_SINGLE		0x04000018 /* FUN_140005dec(mode 0) */
#define DW_EDMA_CTRL1_LL		0x04000300 /* FUN_140005dec(mode 1), LL path */
#define DW_EDMA_CS_RUNNING		1
#define DW_EDMA_CS_HALTED		2
#define DW_EDMA_MAX_XFER		SZ_64M	/* 0x04000000 B = 64 MiB; FUN_140008200: size-1 <= 0x3FFFFFF */
#define DW_EDMA_MAX_CH			8

/*
 * 24-byte DW eDMA Linked-List descriptor (FUN_140005e4c / FUN_140005ff4).
 *   Data element:  ctrl = CB(bit0) | (last ? LIE(bit3)|RIE(bit4) : 0)
 *   Link element:  ctrl = LLP(bit2) | CB(0 to terminate when CCS=1)
 */
struct rpp_edma_ll_desc {
	__le32 ctrl;
	__le32 size;
	__le32 sar_lo;
	__le32 sar_hi;
	__le32 dar_lo;
	__le32 dar_hi;
} __packed;
#define DW_EDMA_LL_CB			BIT(0)
#define DW_EDMA_LL_TCB			BIT(1)
#define DW_EDMA_LL_LLP			BIT(2)
#define DW_EDMA_LL_LIE			BIT(3)
#define DW_EDMA_LL_RIE			BIT(4)
#define RPP_EDMA_LL_BYTES		SZ_64K
#define RPP_EDMA_LL_MAX_DATA		((RPP_EDMA_LL_BYTES / sizeof(struct rpp_edma_ll_desc)) - 1)

/* engine selector (Windows "dirc"): engines are named from the device side */
#define RPP_ENGINE_WRITE	0	/* device -> host */
#define RPP_ENGINE_READ		1	/* host -> device */

/* rpp_mpu_xfer direction (FUN_14000f3a0 param 5) */
#define RPP_XFER_READ		0	/* device -> host */
#define RPP_XFER_WRITE		1	/* host -> device */

/* ---- MPU (on-chip RISC-V) device addresses, 40-bit */
#define RPP_DEV_MPU_BASE	0x1010000000ULL	/* + cmd_base: MPU command block */
#define RPP_DEV_MPU_PROGRESS	0x1010026000ULL	/* crt0 progress markers 0xFF/FE/FD */
#define RPP_DEV_CONFIG_ADDR	0x101004FD00ULL	/* active config record (0x40 B) */
#define RPP_DEV_BL_INFO		0x101004FE00ULL	/* bootloader info (0x40 B) */
#define RPP_DEV_VERSION_INFO	0x101004FF80ULL	/* version block (FUN_14000e45c) */
#define RPP_DEV_MPU_ERR		0x101004FFD4ULL
#define RPP_DEV_MAILBOX_STATUS	0x101004FFFCULL	/* firmware_status */

#define RPP_MPU_INFO_SIZE	0x40
#define RPP_BL_INFO_MAGIC	0xCAFD		/* u16 @ bl_info+0 */
#define RPP_FW_STATUS_BUSY	0xFEEA
#define RPP_FW_STATUS_WAIT_FW	0xFEEB
#define RPP_FW_STATUS_READY	0xABCD
#define RPP_FW_TRIGGER_BOOT	0xBEEF

/*
 * Bulk DMA descriptor checks (FUN_14001ffac/20898/21938/21188). Windows
 * checks size <= 0x04000000 and mem_size (+0x18) <= 0x20000000; it has no
 * device-address limit. See rpp_xfer_check().
 */
struct rpp_dma_xfer;
int rpp_xfer_check(const struct rpp_dma_xfer *x, bool zc, u64 *dev, u64 *host);

/* ---- devext+0xf78 flags */
#define RPP_READY_LINK		BIT(0)	/* PCIe link/command register sane */
#define RPP_READY_FW		BIT(1)	/* firmware load succeeded */

struct rpp_dev {
	struct kref ref;
	struct pci_dev *pdev;
	struct device *dev;
	int id;
	char name[16];
	struct miscdevice misc;

	/* teardown: ioctl/mmap take this for read, remove for write */
	struct rw_semaphore lifetime;
	bool dead;

	/* mmap revocation: all opens share one address_space (see rpp_cdev.c) */
	struct mutex open_lock;
	unsigned int open_count;
	struct inode *map_inode;

	void __iomem *bar[6];
	resource_size_t bar_phys[6];
	resource_size_t bar_len[6];
	bool small_bar;
	bool sim;			/* rpp_sim.c software card: no BARs */
	void __iomem *dbi;	/* DesignWare DBI base (see above) */
	void __iomem *edma;	/* dbi + RPP_DBI_EDMA */

	/* eDMA */
	u8 num_wr_chans, num_rd_chans;
	struct mutex xfer_lock[2];	/* per direction, devext+0xe50 (rd) / +0xe20 (wr) */
	struct completion xfer_done[2][DW_EDMA_MAX_CH];
	atomic_t edma_int_seen[2];	/* INT_STATUS bits latched by rpp_edma_irq */
	bool edma_irq_works;		/* set once MSI vector 0 delivers an eDMA IRQ */
	struct rpp_edma_ll_desc *ll_cpu[2];	/* pre-allocated coherent LL ring per engine */
	dma_addr_t ll_bus[2];
	u64 imwr_addr;			/* devext+0x8b0 */
	u16 imwr_data;			/* devext+0x8b8 */
	int irq;
	unsigned long irq_count;

	/*
	 * DMA recovery (P1). An engine is poisoned when a transfer on it could
	 * not be proven to have stopped (no valid non-busy CONTROL1 observed,
	 * or an all-ones read). A poisoned engine rejects new submissions
	 * before touching registers. The resources of such a transfer are not
	 * released; they are moved to the quarantine list, which pins the whole
	 * rdev (kref) so nothing underneath can be freed. Nothing in-tree clears
	 * poison or drains the quarantine: that needs a reset with proven
	 * hardware-stop semantics (rpp_reset_known_clear(), not yet defined).
	 */
	bool engine_poisoned[2];
	spinlock_t quarantine_lock;
	struct list_head quarantine;

	/*
	 * Device-dead latch (P2). Set the first time a register reads all-ones
	 * (the endpoint has dropped off the bus). Independent of engine_poisoned
	 * and the quarantine list: it never clears either. Once set, every MMIO
	 * helper is a no-op (writes) or returns an explicit non-all-ones sentinel
	 * (reads), and every hardware-touching ioctl returns -ENODEV. Nothing
	 * in-tree clears it; that needs a reset path that does not exist yet.
	 */
	bool device_dead;

	/* MPU / firmware */
	u32 ready_flags;		/* devext+0xf78 */
	bool fw_loaded;
	u16 chip_id;			/* devext+0xee */
	u32 cfg_version;		/* devext+0xfc0 */
	u32 cmd_base;			/* devext+0xfc4 */
	u32 max_freq;			/* devext+0xfd4 */
	u8 mpu_info[RPP_MPU_INFO_SIZE];	/* devext+0xe8, bl info block */
	u8 version_info[RPP_MPU_INFO_SIZE]; /* devext+0xa8 */

	/* MPU mailbox / power (rpp_mpu.c) */
	struct mutex mpu_lock;		/* Windows takes both xfer mutexes */
	u32 power_state;		/* devext+0xfc8: 0 low, 1 active */
	u32 power_req;			/* devext+0xfd8: last RPP_PARAM_POWER */
	u32 freq_param;			/* devext+0xfd0: last RPP_PARAM_FREQ */
	u32 freq_val;			/* devext+0xfcc: encoded value sent */
	bool acquired;			/* devext+0x10d4 path, IOCTL 0x916 */

	/* extra MSI vectors: 1 = MPU message, 10 = MPU notify (FUN_14000acb0) */
	int nvec;
	int irq_msg, irq_note;
	unsigned long note_count;	/* devext+0x1088 */

	/* MPU message queue (devext+0xf98, 0x10000 B = 64 KiB ring of 0x40 B records) */
	spinlock_t msg_lock;
	DECLARE_KFIFO(msgs, struct rpp_msg, 1024);

	/* user completion events (devext+0xf40 list), one entry per open file */
	spinlock_t ev_lock;
	struct list_head ev_files;
	unsigned int ev_users;		/* devext+0xf58 */
};

/* per open file */
struct rpp_file {
	struct rpp_dev *rdev;
	struct list_head node;		/* on rdev->ev_files while any event set */
	struct eventfd_ctx *ev[RPP_EVENT_MAX];
	bool on_list;
};

/* rpp_edma.c */
int rpp_edma_init(struct rpp_dev *rdev);
void rpp_edma_free_ll(struct rpp_dev *rdev);
void rpp_edma_quiesce(struct rpp_dev *rdev);
irqreturn_t rpp_edma_irq(int irq, void *data);
/*
 * Evidence that a transfer's hardware is no longer touching the buffer.
 * PROVEN  = a valid (readable, non-all-ones) CONTROL1 was seen leaving
 *           running/halted, so the caller may release its buffer/pages.
 * ENGINE  = stop could not be proven on this engine; poison it and retain.
 * BOTH    = an all-ones read: device unreachable, poison both engines and
 *           retain. An all-ones read is NOT treated as proof of stop.
 */
enum rpp_stop { RPP_STOP_PROVEN, RPP_STOP_ENGINE, RPP_STOP_BOTH };
int rpp_edma_xfer(struct rpp_dev *rdev, int engine, int ch, u64 sar, u64 dar,
		  u32 len, u32 timeout, bool *safe);
int rpp_edma_xfer_sg(struct rpp_dev *rdev, int engine, int ch,
		     struct sg_table *sgt, u64 dev_addr, int dir,
		     u32 timeout, bool *safe);
/* P1 quarantine: take ownership of resources whose DMA cannot be proven idle */
void rpp_quarantine_coherent(struct rpp_dev *rdev, void *cpu, dma_addr_t bus, size_t len);
void rpp_quarantine_pages(struct rpp_dev *rdev, struct page **pages, unsigned int npages,
			  struct sg_table *sgt, enum dma_data_direction dir);
int rpp_mpu_xfer(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len,
		 int dir, u32 timeout);
int rpp_mpu_xfer_locked(struct rpp_dev *rdev, u64 dev_addr, void *buf, size_t len,
			int dir, u32 timeout);
void rpp_xfer_lock_all(struct rpp_dev *rdev);
void rpp_xfer_unlock_all(struct rpp_dev *rdev);

/* rpp_firmware.c */
int rpp_load_firmware(struct rpp_dev *rdev);

/* rpp_mpu.c */
u32 rpp_reg_read(struct rpp_dev *rdev, u32 addr);
void rpp_reg_write(struct rpp_dev *rdev, u32 addr, u32 val);
int rpp_mpu_set_power(struct rpp_dev *rdev, u32 state);
int rpp_mpu_set_freq(struct rpp_dev *rdev, u32 param);
void rpp_mpu_post_boot(struct rpp_dev *rdev);
irqreturn_t rpp_msg_irq(int irq, void *data);
irqreturn_t rpp_note_irq(int irq, void *data);
void rpp_events_fire(struct rpp_dev *rdev, int index);
int rpp_event_register(struct rpp_file *rf, int fd, unsigned int index);
int rpp_event_unregister(struct rpp_file *rf, unsigned int index);
void rpp_events_release(struct rpp_file *rf);
long rpp_ioctl_set_param(struct rpp_dev *rdev, void __user *uarg);
long rpp_ioctl_release(struct rpp_dev *rdev);
long rpp_ioctl_acquire(struct rpp_dev *rdev);
long rpp_ioctl_get_msg(struct rpp_dev *rdev, void __user *uarg);
long rpp_ioctl_dma_zc(struct rpp_dev *rdev, void __user *uarg, int dir);

/* rpp_sim.c */
int rpp_sim_xfer(struct rpp_dev *rdev, int engine, u64 sar, u64 dar, u32 len);
int rpp_sim_init(void);
void rpp_sim_exit(void);

/* rpp_cdev.c */
int rpp_cdev_register(struct rpp_dev *rdev);
void rpp_cdev_unregister(struct rpp_dev *rdev);
void rpp_dev_put(struct rpp_dev *rdev);

/*
 * P2 device-dead latch. RPP_REG_DEAD is the explicit sentinel the read helpers
 * return once the device is gone: it is 0, never 0xffffffff, so a caller can
 * never mistake it for a live all-ones register value. rpp_mark_dead() sets the
 * latch (idempotent); rpp_dev_is_dead() tests it.
 */
#define RPP_REG_DEAD	0u
void rpp_mark_dead(struct rpp_dev *rdev, const char *who);

static inline bool rpp_dev_is_dead(struct rpp_dev *rdev)
{
	return READ_ONCE(rdev->device_dead);
}

static inline u32 rpp_dbi_read(struct rpp_dev *rdev, u32 off)
{
	u32 v;

	if (rpp_dev_is_dead(rdev))
		return RPP_REG_DEAD;
	v = ioread32(rdev->dbi + off);
	if (v == 0xffffffff)
		rpp_mark_dead(rdev, "dbi");
	return v;
}

static inline void rpp_dbi_write(struct rpp_dev *rdev, u32 off, u32 val)
{
	if (rpp_dev_is_dead(rdev))
		return;
	iowrite32(val, rdev->dbi + off);
}

#endif /* _RPP_DRV_H_ */
