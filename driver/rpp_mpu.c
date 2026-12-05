// SPDX-License-Identifier: GPL-2.0-only
/*
 * MPU runtime interface: command mailbox (power state, frequency), the MPU
 * message queue, user completion events and zero-copy DMA. Ports of:
 *
 *   FUN_14000fd68  set power state  (mailbox 0xabcd4405, ack @ +0x34)
 *   FUN_1400102d0  send freq value  (mailbox 0xabcd4406, ack @ +0x38 bar path)
 *   FUN_140010720  freq param -> encoded value (tables @0x140016cc0/d00/d40)
 *   FUN_14000e45c  read version block from MPU cmd_base
 *   FUN_1400054xx  post-boot defaults (D0EntryPostInterruptsEnabled tail)
 *   FUN_14000b1c0  MSI vector 1 ISR: build 0x40 B message, signal index 1
 *   FUN_14000ae90  MSI vector 10 ISR: MPU notification counter
 *   FUN_140004018 / FUN_1400043ac  register / unregister user event
 *   FUN_14001fd1c  IOCTL 0x914, FUN_14001f59c 0x915, FUN_14001f778 0x916
 *   FUN_14001fbe0  IOCTL 0x90e
 *   FUN_140021938 / FUN_140021188  IOCTL 0x90f / 0x910 (MDL direct DMA)
 *
 * Mailbox layout (MPU address cmd_base + 0x1010000000 + off):
 *   +0x90  u32 magic (0xabcd4405 power, 0xabcd4406 freq)
 *   +0x94  u32 argument
 *   +0x98  u32 0x89abcdef
 *   +0x34  u32 power ack (0 / 1)
 *   +0x38  u32 freq ack (echoes argument)
 * When cmd_base == 0xfffffffe the same block is reached through BAR0 MMIO.
 */
#include "rpp_drv.h"
#include <linux/delay.h>
#include <linux/eventfd.h>
#include <linux/file.h>
#include <linux/mm.h>
#include <linux/scatterlist.h>
#include <linux/dma-mapping.h>
#include <linux/slab.h>
#include <linux/timekeeping.h>
#include <linux/uaccess.h>
#include <linux/interrupt.h>

#define MBOX_POWER		0xabcd4405
#define MBOX_FREQ		0xabcd4406
#define MBOX_ISR_EN_MAGIC	0xabcd4000
#define MBOX_ISR_EN_MASK	0x00003fff
#define MBOX_ISR_EN_OFF		0x64
#define MBOX_TAIL		0x89abcdef
#define MBOX_OFF		0x90
#define MBOX_ACK_POWER		0x34
#define MBOX_ACK_FREQ		0x38
#define CMD_BASE_BAR		0xfffffffe
#define MBOX_TRIES		30
#define MBOX_DELAY_MS		30	/* Windows: -300000 x 100 ns */

/* version_info u32 @4 (devext+0xac) >= this: frequency param is encoded */
#define FREQ_ENCODE_MIN_VER	0x134da7b

extern uint mpu_cmds;	/* rpp_main.c */
#define CMD_POWER	BIT(0)
#define CMD_FREQ	BIT(1)
#define CMD_ISR_EN	BIT(2)

/* (vdd byte, MHz) per selector, read from rpp_drv_win.sys .rdata */
static const struct { u8 b; u16 mhz; } freq_tab_chip7[16] = {
	{85, 1000}, {85, 1000}, {85, 960}, {78, 920}, {78, 880}, {78, 820},
	{78, 780}, {78, 735}, {78, 700}, {78, 600}, {78, 500}, {78, 400},
	{78, 400}, {78, 400}, {78, 400}, {78, 400},
}, freq_tab_other[16] = {
	{80, 800}, {80, 800}, {80, 800}, {80, 800}, {80, 750}, {80, 700},
	{80, 650}, {80, 600}, {80, 550}, {80, 500}, {80, 450}, {80, 400},
	{80, 400}, {80, 400}, {80, 400}, {80, 400},
};

/* FUN_14000b7cc / FUN_14000b8d4: 32-bit "device register" address -> BAR */
static void __iomem *reg_addr(struct rpp_dev *rdev, u32 addr)
{
	if (rdev->sim)
		return NULL;
	if (!rdev->small_bar)
		return addr < rdev->bar_len[RPP_BAR_EDMA] ? rdev->bar[RPP_BAR_EDMA] + addr : NULL;
	if (addr >= RPP_DBI_DEV_ADDR)
		return addr - RPP_DBI_DEV_ADDR < rdev->bar_len[RPP_BAR_CTRL] ?
		       rdev->bar[RPP_BAR_CTRL] + addr - RPP_DBI_DEV_ADDR : NULL;
	if (addr >= 0x2000000)
		return addr - 0x2000000 < rdev->bar_len[RPP_BAR_EDMA] ?
		       rdev->bar[RPP_BAR_EDMA] + addr - 0x2000000 : NULL;
	return NULL;
}

u32 rpp_reg_read(struct rpp_dev *rdev, u32 addr)
{
	void __iomem *p;

	if (rpp_dev_is_dead(rdev))
		return RPP_REG_DEAD;
	p = reg_addr(rdev, addr);
	if (!p)
		return 0;
	{
		u32 v = ioread32(p);

		if (v == 0xffffffff)
			rpp_mark_dead(rdev, "reg");
		return v;
	}
}

void rpp_reg_write(struct rpp_dev *rdev, u32 addr, u32 val)
{
	void __iomem *p;

	if (rpp_dev_is_dead(rdev))
		return;
	p = reg_addr(rdev, addr);
	if (p)
		iowrite32(val, p);
}

static u64 mbox_dev(struct rpp_dev *rdev, u32 off)
{
	return RPP_DEV_MPU_BASE + rdev->cmd_base + off;
}

static int mbox_send(struct rpp_dev *rdev, u32 magic, u32 arg)
{
	__le32 m[3] = { cpu_to_le32(magic), cpu_to_le32(arg), cpu_to_le32(MBOX_TAIL) };

	if (rpp_dev_is_dead(rdev))
		return -ENODEV;
	if (rdev->cmd_base == CMD_BASE_BAR) {
		iowrite32(magic, rdev->bar[RPP_BAR_MEM] + MBOX_OFF);
		iowrite32(arg, rdev->bar[RPP_BAR_MEM] + MBOX_OFF + 4);
		iowrite32(MBOX_TAIL, rdev->bar[RPP_BAR_MEM] + MBOX_OFF + 8);
		return 0;
	}
	return rpp_mpu_xfer_locked(rdev, mbox_dev(rdev, MBOX_OFF), m, sizeof(m),
				   RPP_XFER_WRITE, 1000);
}

static int mbox_ack(struct rpp_dev *rdev, u32 off, u32 *val)
{
	__le32 v = cpu_to_le32(~0u);
	int ret = 0;

	if (rpp_dev_is_dead(rdev)) {
		*val = RPP_REG_DEAD;
		return -ENODEV;
	}
	if (rdev->cmd_base == CMD_BASE_BAR)
		*val = ioread32(rdev->bar[RPP_BAR_MEM] + off);
	else {
		ret = rpp_mpu_xfer_locked(rdev, mbox_dev(rdev, off), &v, 4, RPP_XFER_READ, 1000);
		*val = le32_to_cpu(v);
	}
	return ret;
}

/* FUN_14000fd68. Caller holds mpu_lock and both xfer locks (FUN_14000fb18). */
static int set_power_locked(struct rpp_dev *rdev, u32 state)
{
	u32 ack = ~0u;
	int i, ret;

	if (rdev->cfg_version < 3)
		return -EOPNOTSUPP;
	if (rdev->power_state == state)
		return 0;
	if (!(mpu_cmds & CMD_POWER))
		return -EPERM;
	ret = mbox_send(rdev, MBOX_POWER, state);
	if (ret)
		return ret;
	for (i = 0; i < MBOX_TRIES; i++) {
		ret = mbox_ack(rdev, MBOX_ACK_POWER, &ack);
		if (ret)
			return ret;
		if ((ack == 0 || ack == 1) && ack == state) {
			rdev->power_state = state;
			return 0;
		}
		msleep(MBOX_DELAY_MS);
	}
	dev_err(rdev->dev, "MPU power %u: no ack (last %#x)\n", state, ack);
	return -ETIMEDOUT;
}

int rpp_mpu_set_power(struct rpp_dev *rdev, u32 state)
{
	int ret;

	if (state > 1)
		return -EINVAL;
	mutex_lock(&rdev->mpu_lock);
	rpp_xfer_lock_all(rdev);
	ret = set_power_locked(rdev, state);
	rpp_xfer_unlock_all(rdev);
	mutex_unlock(&rdev->mpu_lock);
	return ret;
}

/* FUN_1400102d0 */
static int send_freq(struct rpp_dev *rdev, u32 val)
{
	u32 ack = 0;
	int i, ret;

	if (rdev->cfg_version < 3)
		return -EOPNOTSUPP;
	if (!(mpu_cmds & CMD_FREQ))
		return -EPERM;
	ret = mbox_send(rdev, MBOX_FREQ, val);
	if (ret || rdev->cmd_base != CMD_BASE_BAR)
		return ret;	/* DMA path: Windows does not wait for an ack */
	for (i = 0; i < MBOX_TRIES; i++) {
		mbox_ack(rdev, MBOX_ACK_FREQ, &ack);
		if (ack == val)
			return 0;
		msleep(MBOX_DELAY_MS);
	}
	return -ETIMEDOUT;
}

static bool big_chip(struct rpp_dev *rdev)
{
	u32 v = le32_to_cpup((__le32 *)(rdev->mpu_info + 8));	/* devext+0xf0 */

	return v >= 0x10000000 || rdev->chip_id == 7;
}

static u32 freq_encode(struct rpp_dev *rdev, unsigned int idx, u32 param)
{
	const typeof(freq_tab_chip7[0]) *t =
		rdev->chip_id == 7 ? &freq_tab_chip7[idx] : &freq_tab_other[idx];

	return (u32)t->mhz << 17 | (u32)t->b << 8 | (param & 3) | 0x18;
}

/* FUN_140010720 */
int rpp_mpu_set_freq(struct rpp_dev *rdev, u32 param)
{
	u32 ver = le32_to_cpup((__le32 *)(rdev->version_info + 4));
	u32 val = param, saved;
	int ret;

	if (rdev->cfg_version < 3)
		return -EOPNOTSUPP;
	if (!(mpu_cmds & CMD_FREQ))
		return -EPERM;

	if (ver >= FREQ_ENCODE_MIN_VER) {
		unsigned int idx = (param >> 3) & 0xf;

		if (idx) {
			if (!big_chip(rdev))
				return -EINVAL;
			val = freq_encode(rdev, idx, param);
		} else if ((param & 4) && big_chip(rdev)) {
			idx = (rdev->freq_param >> 3) & 0xf;
			val = freq_encode(rdev, idx ? idx : 3, param);
		}
	}

	mutex_lock(&rdev->mpu_lock);
	rpp_xfer_lock_all(rdev);
	saved = rdev->power_state;
	if (ver >= FREQ_ENCODE_MIN_VER && saved) {
		/*
		 * firmware.bin 0x10d018 drops opcode 6 while mpu_ctx+0x210 == 1
		 * (low-power/sleep). Wake to active (0) around the change, then
		 * restore saved low-power state (1).
		 */
		ret = set_power_locked(rdev, 0);
		if (!ret) {
			usleep_range(10, 20);
			ret = send_freq(rdev, val);
			set_power_locked(rdev, saved);
			usleep_range(10, 20);
		}
	} else {
		ret = send_freq(rdev, val);
	}
	if (!ret)
		rdev->freq_val = val;
	rpp_xfer_unlock_all(rdev);
	mutex_unlock(&rdev->mpu_lock);
	if (ret)
		dev_err(rdev->dev, "MPU freq %#x (encoded %#x) failed: %d\n", param, val, ret);
	return ret;
}

/*
 * FUN_14000f004 (rpp_mpu_isr_enable): arm MPU-to-host interrupts by setting
 * bits[31:14] of cmd_base+0x64 (or BAR0+0x64 on legacy/BAR-mapped configs)
 * to 0xabcd4000 while preserving bits[13:0]. Called in Windows D0EntryPost
 * right after firmware load, before reading version_info or sending power/freq.
 */
static int rpp_mpu_isr_enable(struct rpp_dev *rdev)
{
	__le32 v = 0;
	u32 val;
	int ret;

	if (rpp_dev_is_dead(rdev))
		return -ENODEV;
	if (rdev->cfg_version < 3 || rdev->cmd_base == CMD_BASE_BAR) {
		if (rdev->sim || !rdev->bar[RPP_BAR_MEM])
			return 0;
		val = ioread32(rdev->bar[RPP_BAR_MEM] + MBOX_ISR_EN_OFF);
		if (val == 0xffffffff) {
			rpp_mark_dead(rdev, "mpu-isr-en");
			return -ENODEV;
		}
		val = (val & MBOX_ISR_EN_MASK) | MBOX_ISR_EN_MAGIC;
		iowrite32(val, rdev->bar[RPP_BAR_MEM] + MBOX_ISR_EN_OFF);
		return 0;
	}
	ret = rpp_mpu_xfer(rdev, mbox_dev(rdev, MBOX_ISR_EN_OFF), &v, 4,
			   RPP_XFER_READ, 1000);
	if (ret)
		return ret;
	val = (le32_to_cpu(v) & MBOX_ISR_EN_MASK) | MBOX_ISR_EN_MAGIC;
	v = cpu_to_le32(val);
	return rpp_mpu_xfer(rdev, mbox_dev(rdev, MBOX_ISR_EN_OFF), &v, 4,
			    RPP_XFER_WRITE, 1000);
}

/*
 * After the firmware is running: optionally enable MPU interrupts, read the
 * version block, then apply D0EntryPost defaults (first time) or restore the
 * user's settings (resume).
 */
void rpp_mpu_post_boot(struct rpp_dev *rdev)
{
	bool first = !rdev->freq_val;
	u32 def;
	int ret = 0;

	if (!mpu_cmds) {
		/*
		 * Default: touch nothing beyond what the firmware loader already
		 * proved safe. The version block lives at a device address never
		 * read before (cmd_base), and only the frequency encoder needs it.
		 */
		dev_info(rdev->dev, "MPU mailbox commands disabled (mpu_cmds=0)\n");
		return;
	}
	if (rpp_dev_is_dead(rdev))
		return;

	if (mpu_cmds & CMD_ISR_EN) {
		ret = rpp_mpu_isr_enable(rdev);
		if (ret)
			dev_warn(rdev->dev, "MPU interrupt enable failed: %d\n", ret);
		else
			dev_info(rdev->dev, "MPU interrupts enabled\n");
	}

	if (!(mpu_cmds & (CMD_POWER | CMD_FREQ)))
		return;

	if (rdev->cfg_version < 3 || rdev->cmd_base == CMD_BASE_BAR)
		memcpy_fromio(rdev->version_info, rdev->bar[RPP_BAR_MEM], RPP_MPU_INFO_SIZE);
	else if (rpp_mpu_xfer(rdev, RPP_DEV_MPU_BASE + rdev->cmd_base, rdev->version_info,
			      RPP_MPU_INFO_SIZE, RPP_XFER_READ, 100000))
		dev_warn(rdev->dev, "version block read failed\n");
	dev_info(rdev->dev, "MPU version block: %*ph\n", 16, rdev->version_info);

	if (first) {
		/*
		 * Firmware boots awake (mpu_ctx+0x210 == 0, clocks ON).
		 * Note: opcode 5 arg 0 = active/wake (0x109dfc), arg 1 = sleep (0x109cba).
		 */
		rdev->power_state = 0;
		rdev->power_req = 0;
		rdev->freq_val = 0x1e;
		def = big_chip(rdev) ? 0x1d : 5;
		rdev->freq_param = def;
		ret = rpp_mpu_set_freq(rdev, def);
		if (!ret)
			rdev->freq_param = 0x1d;
	} else {
		u32 want = rdev->power_state;

		rdev->power_state = 0;
		ret = rpp_mpu_set_freq(rdev, rdev->freq_param);
		if (!ret && want)
			ret = rpp_mpu_set_power(rdev, want);
	}
	dev_info(rdev->dev, "MPU runtime: power %u freq param %#x value %#x (%d)\n",
		 rdev->power_state, rdev->freq_param, rdev->freq_val, ret);
}

/* ---- user events ---------------------------------------------------- */

void rpp_events_fire(struct rpp_dev *rdev, int index)
{
	struct rpp_file *rf;
	unsigned long flags;

	spin_lock_irqsave(&rdev->ev_lock, flags);
	list_for_each_entry(rf, &rdev->ev_files, node)
		if (rf->ev[index])
			eventfd_signal(rf->ev[index]);
	spin_unlock_irqrestore(&rdev->ev_lock, flags);
}

int rpp_event_register(struct rpp_file *rf, int fd, unsigned int index)
{
	struct rpp_dev *rdev = rf->rdev;
	struct eventfd_ctx *ctx, *old;
	unsigned long flags;
	bool pending;

	if (index >= RPP_EVENT_MAX)
		return -EOVERFLOW;
	ctx = eventfd_ctx_fdget(fd);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	spin_lock_irqsave(&rdev->ev_lock, flags);
	old = rf->ev[index];
	rf->ev[index] = ctx;
	if (!rf->on_list) {
		list_add_tail(&rf->node, &rdev->ev_files);
		rf->on_list = true;
		rdev->ev_users++;
	}
	spin_unlock_irqrestore(&rdev->ev_lock, flags);
	if (old)
		eventfd_ctx_put(old);

	/* FUN_140004018: index 1 with messages already queued fires at once */
	spin_lock_irqsave(&rdev->msg_lock, flags);
	pending = !kfifo_is_empty(&rdev->msgs);
	spin_unlock_irqrestore(&rdev->msg_lock, flags);
	if (index == RPP_EVENT_MPU_MSG && pending)
		eventfd_signal(ctx);
	return 0;
}

int rpp_event_unregister(struct rpp_file *rf, unsigned int index)
{
	struct rpp_dev *rdev = rf->rdev;
	struct eventfd_ctx *old;
	unsigned long flags;
	int i;

	if (index >= RPP_EVENT_MAX)
		return -EOVERFLOW;
	spin_lock_irqsave(&rdev->ev_lock, flags);
	old = rf->ev[index];
	rf->ev[index] = NULL;
	for (i = 0; i < RPP_EVENT_MAX && !rf->ev[i]; i++)
		;
	if (rf->on_list && i == RPP_EVENT_MAX) {
		list_del(&rf->node);
		rf->on_list = false;
		rdev->ev_users--;
	}
	spin_unlock_irqrestore(&rdev->ev_lock, flags);
	if (!old)
		return -ENOENT;	/* "already free" */
	eventfd_ctx_put(old);
	return 0;
}

void rpp_events_release(struct rpp_file *rf)
{
	unsigned int i;

	for (i = 0; i < RPP_EVENT_MAX; i++)
		if (rf->ev[i])
			rpp_event_unregister(rf, i);
}

/* ---- interrupts ----------------------------------------------------- */

#define MSG_REG_ACK	0x2080168
#define MSG_REG_STATUS	0x208016c
#define MSG_REG_OFF	0x2080170

/* FUN_14000b1c0 */
irqreturn_t rpp_msg_irq(int irq, void *data)
{
	struct rpp_dev *rdev = data;
	struct rpp_msg m = {};
	unsigned long flags;
	int i;

	m.timestamp_ns = ktime_get_real_ns();
	m.status = rpp_reg_read(rdev, MSG_REG_STATUS);
	m.payload_off = rpp_reg_read(rdev, MSG_REG_OFF);
	rpp_reg_write(rdev, MSG_REG_ACK, 1);
	if (!rdev->sim && !rpp_dev_is_dead(rdev) && m.payload_off < 0x7ffffdc &&
	    m.payload_off + 32 <= rdev->bar_len[RPP_BAR_MEM])
		for (i = 0; i < 8; i++)
			m.payload[i] = ioread32(rdev->bar[RPP_BAR_MEM] + m.payload_off + i * 4);

	spin_lock_irqsave(&rdev->msg_lock, flags);
	if (kfifo_is_full(&rdev->msgs))
		kfifo_skip(&rdev->msgs);	/* Windows drops the oldest */
	kfifo_put(&rdev->msgs, m);
	spin_unlock_irqrestore(&rdev->msg_lock, flags);

	rpp_events_fire(rdev, RPP_EVENT_MPU_MSG);
	return IRQ_HANDLED;
}

/*
 * FUN_14000ae90 (RppMpuDpc) + FUN_14000edb8 (rpp_mpu_get_interrupt_info):
 * firmware PVT notification (MSI vector 10). On legacy/BAR-mapped configs
 * (cfg_version < 3 or cmd_base == 0xfffffffe) BAR0+0x60 holds alert type
 * (1 = temp > 97C, 2 = voltage < 720mV, 3 = critical), +0x70 pvt, +0x18 clk.
 */
irqreturn_t rpp_note_irq(int irq, void *data)
{
	struct rpp_dev *rdev = data;

	rdev->note_count++;
	if (!rdev->sim && !rpp_dev_is_dead(rdev) && rdev->bar[RPP_BAR_MEM] &&
	    (rdev->cfg_version < 3 || rdev->cmd_base == CMD_BASE_BAR)) {
		u32 type = ioread32(rdev->bar[RPP_BAR_MEM] + 0x60);
		u32 pvt = ioread32(rdev->bar[RPP_BAR_MEM] + 0x70);
		u32 clk = ioread32(rdev->bar[RPP_BAR_MEM] + 0x18);

		if (type == 0xffffffff) {
			rpp_mark_dead(rdev, "note-irq");
			return IRQ_HANDLED;
		}
		if (type == 1)
			dev_warn_ratelimited(rdev->dev,
					     "MPU PVT warning: temp > 97C, freq reduced to %u MHz (pvt %#x)\n",
					     clk, pvt);
		else if (type == 2)
			dev_warn_ratelimited(rdev->dev,
					     "MPU PVT warning: voltage < 720mV, freq reduced to %u MHz (pvt %#x)\n",
					     clk, pvt);
		else if (type == 3)
			dev_err_ratelimited(rdev->dev,
					    "MPU PVT critical alert (pvt %#x, clk %u MHz)\n",
					    pvt, clk);
	}
	return IRQ_HANDLED;
}

/* ---- ioctls --------------------------------------------------------- */

/* FUN_14001fd1c (0x914) */
long rpp_ioctl_set_param(struct rpp_dev *rdev, void __user *uarg)
{
	struct rpp_set_param p;
	int ret;

	if (copy_from_user(&p, uarg, sizeof(p)))
		return -EFAULT;
	if (!rdev->fw_loaded && p.selector != RPP_PARAM_NOP)
		return -ENODEV;

	switch (p.selector) {
	case RPP_PARAM_POWER:
		ret = rpp_mpu_set_power(rdev, p.arg[0]);
		if (!ret)
			rdev->power_req = p.arg[0];
		return ret;
	case RPP_PARAM_FREQ:
		ret = rpp_mpu_set_freq(rdev, p.arg[0]);
		if (!ret)
			rdev->freq_param = p.arg[0];
		return ret;
	case RPP_PARAM_IDLE:
		/*
		 * FUN_14000f7d0 returns success for any argument when the idle
		 * flag (devext+0xf68) is clear, which it is on this device.
		 */
		return 0;
	case RPP_PARAM_NOP:
		return 0;
	default:
		return -EINVAL;
	}
}

/* FUN_14001f59c (0x915): last user done, return to the requested power state */
long rpp_ioctl_release(struct rpp_dev *rdev)
{
	rdev->acquired = false;
	if (!rdev->fw_loaded || rdev->ev_users || !(mpu_cmds & CMD_POWER))
		return 0;
	return rpp_mpu_set_power(rdev, rdev->power_req);
}

/* FUN_14001f778 (0x916): wake the MPU before use (opcode 5 arg 0 = active) */
long rpp_ioctl_acquire(struct rpp_dev *rdev)
{
	rdev->acquired = true;
	if (!rdev->fw_loaded || rdev->ev_users || !(mpu_cmds & CMD_POWER))
		return 0;
	return rpp_mpu_set_power(rdev, 0);
}

/* FUN_14001fbe0 (0x90e) */
long rpp_ioctl_get_msg(struct rpp_dev *rdev, void __user *uarg)
{
	struct rpp_msg m;
	unsigned long flags;
	int got;

	spin_lock_irqsave(&rdev->msg_lock, flags);
	got = kfifo_get(&rdev->msgs, &m);
	spin_unlock_irqrestore(&rdev->msg_lock, flags);
	if (!got)
		return -EAGAIN;
	return copy_to_user(uarg, &m, sizeof(m)) ? -EFAULT : 0;
}

/*
 * 0x90f / 0x910: DMA straight to/from the caller's pages (Windows locks an
 * MDL and programs one eDMA block per scatter-gather element). The user
 * buffer is host_addr + host_offset, size bytes; the device side starts at
 * dev_addr + dev_offset (FUN_140003810/3c60). See rpp_xfer_check().
 */
long rpp_ioctl_dma_zc(struct rpp_dev *rdev, void __user *uarg, int dir)
{
	int engine = dir == RPP_XFER_WRITE ? RPP_ENGINE_READ : RPP_ENGINE_WRITE;
	enum dma_data_direction ddir = dir == RPP_XFER_WRITE ? DMA_TO_DEVICE : DMA_FROM_DEVICE;
	struct rpp_dma_xfer x;
	struct sg_table sgt;
	struct scatterlist *sg;
	struct page **pages;
	unsigned long start, first;
	unsigned int npages, i;
	u64 dev, host;
	int pinned, ret;
	bool safe = true;	/* set false if any segment's DMA stop is unproven */

	if (copy_from_user(&x, uarg, sizeof(x)))
		return -EFAULT;
	ret = rpp_xfer_check(&x, true, &dev, &host);
	if (ret)
		return ret;
	if (!(rdev->ready_flags & RPP_READY_LINK))
		return -ENODEV;

	start = host;
	first = start & PAGE_MASK;
	npages = DIV_ROUND_UP(start + x.size - first, PAGE_SIZE);
	pages = kvmalloc_array(npages, sizeof(*pages), GFP_KERNEL);
	if (!pages)
		return -ENOMEM;
	pinned = pin_user_pages_fast(first, npages,
				     dir == RPP_XFER_READ ? FOLL_WRITE : 0, pages);
	if (pinned != npages) {
		ret = pinned < 0 ? pinned : -EFAULT;
		goto unpin;
	}
	ret = sg_alloc_table_from_pages(&sgt, pages, npages, start - first, x.size, GFP_KERNEL);
	if (ret)
		goto unpin;
	ret = dma_map_sgtable(rdev->dev, &sgt, ddir, 0);
	if (ret)
		goto free_sg;

	mutex_lock(&rdev->xfer_lock[engine]);
	for_each_sgtable_dma_sg(&sgt, sg, i) {
		dma_addr_t h = sg_dma_address(sg);
		u32 len = sg_dma_len(sg);
		bool seg_safe;

		ret = dir == RPP_XFER_WRITE ?
		      rpp_edma_xfer(rdev, engine, 0, h, dev, len, 100000, &seg_safe) :
		      rpp_edma_xfer(rdev, engine, 0, dev, h, len, 100000, &seg_safe);
		if (!seg_safe)
			safe = false;	/* sticky: one unprovable segment taints all */
		if (ret)
			break;
		dev += len;
	}
	mutex_unlock(&rdev->xfer_lock[engine]);

	if (!safe) {
		/*
		 * Hardware may still reach these pages: do not unmap, free the
		 * SG table, or unpin. Hand the whole set to quarantine, which
		 * pins rdev so the pages and mapping outlive this fd. The pages
		 * are not marked dirty (completion was not proven).
		 */
		rpp_quarantine_pages(rdev, pages, pinned, &sgt, ddir);
		return ret ? ret : -EIO;
	}

	dma_unmap_sgtable(rdev->dev, &sgt, ddir, 0);
	if (!ret)
		rpp_events_fire(rdev, RPP_EVENT_DMA_DONE);
free_sg:
	sg_free_table(&sgt);
unpin:
	if (pinned > 0)
		unpin_user_pages_dirty_lock(pages, pinned, dir == RPP_XFER_READ && !ret);
	kvfree(pages);
	return ret;
}
