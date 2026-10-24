// SPDX-License-Identifier: GPL-2.0-only
/*
 * OS-independent firmware.bin / config.bin parser. Every rule below is taken
 * from rpp_firmware_load (Windows FUN_14000c348); line refs are to the cleaned
 * decompilation documented in HARDWARE_INTERFACE.md §5.
 *
 * Blob layouts (little-endian):
 *
 *   "signed" blob (u32 magic 0xCACC at +0):
 *     +0x00 magic, +0x04 crc (makes the backward CRC of [4..end] zero),
 *     +0x08 offset of first element (config) / unused (firmware),
 *     +0x0C header size = offset of first element (firmware), +0x10 fw size,
 *     +0x14 sel nibble (patched by the driver for firmware).
 *     Elements: { u32 next; u32 size; u64 dev_addr; u8 data[size]; } chained by
 *     'next' (blob offset), 0xFFFFFFFF terminates. Elements come in pairs:
 *     payload element + 0x100-byte signature element.
 *
 *   "raw" blob (no magic): the bytes themselves, forward CRC of the whole file
 *     must be zero.
 */
#include "rpp_blob.h"

#ifdef __KERNEL__
#include <linux/errno.h>
#include <linux/string.h>
#else
#include <string.h>
#include <errno.h>
#endif

/* CRC table copied from rpp_drv_win.sys @0x1400168c0 == CRC-32 poly 0x04C11DB7 */
static u32 crc_tab[256];
static int crc_ready;

static void crc_init(void)
{
	u32 i, j, c;

	if (crc_ready)
		return;
	for (i = 0; i < 256; i++) {
		c = i << 24;
		for (j = 0; j < 8; j++)
			c = (c & 0x80000000u) ? (c << 1) ^ 0x04C11DB7u : c << 1;
		crc_tab[i] = c;
	}
	crc_ready = 1;
}

u32 rpp_crc32_fwd(const u8 *p, size_t n)
{
	u32 c = 0xFFFFFFFFu;

	crc_init();
	while (n--)
		c = (c << 8) ^ crc_tab[((c >> 24) ^ *p++) & 0xff];
	return c;
}

u32 rpp_crc32_bwd(const u8 *last, size_t n)
{
	u32 c = 0xFFFFFFFFu;

	crc_init();
	while (n--)
		c = (c << 8) ^ crc_tab[((c >> 24) ^ *last--) & 0xff];
	return c;
}

static u32 rd32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }
static u16 rd16(const u8 *p) { return p[0] | p[1] << 8; }
static u64 rd64(const u8 *p) { return rd32(p) | (u64)rd32(p + 4) << 32; }

/* Validate that an element header + its payload lies inside the blob. */
static int elem_ok(size_t len, u32 off)
{
	return off <= len && len - off >= 16;
}

static int elem_payload_ok(const u8 *b, size_t len, u32 off)
{
	u32 size;

	if (!elem_ok(len, off))
		return 0;
	size = rd32(b + off + 4);
	return size <= len - off - 16;
}

static int plan_add(struct rpp_blob_plan *plan, const u8 *b, size_t len,
		    u32 elem, u32 timeout)
{
	if (plan->n >= RPP_BLOB_MAX_XFERS || !elem_payload_ok(b, len, elem))
		return -EINVAL;
	plan->x[plan->n].dev_addr = rd64(b + elem + 8);
	plan->x[plan->n].off = elem + 16;
	plan->x[plan->n].len = rd32(b + elem + 4);
	plan->x[plan->n].timeout = timeout;
	plan->n++;
	return 0;
}

static u32 max_freq(const u8 *rec, u32 sel)
{
	/* freq table = 4 dwords at record+0x18; index = sel & 0xf (Windows does
	 * not bound-check the index; values >= 4 read past the table, we return 0) */
	u32 idx = sel & 0xf;

	if (idx >= 4)
		return 0;
	return (rd32(rec + 0x18 + idx * 4) >> 21) * 2;
}

void rpp_blob_parse_record(const u8 *rec, struct rpp_cfg_info *info)
{
	memset(info, 0, sizeof(*info));
	info->version = rd16(rec + 0x30);
	info->chip = rd16(rec + 0x2a);
	if (info->version > 2) {
		info->has_info = 1;
		info->sel = rd32(rec + 0x28);
		info->max_freq = max_freq(rec, info->sel);
		info->cmd_base = rd32(rec + 0x34);
	}
}

int rpp_blob_plan_config(const u8 *b, size_t len, u16 chip, u32 workmode,
			 struct rpp_blob_plan *plan, struct rpp_cfg_info *info)
{
	memset(plan, 0, sizeof(*plan));
	memset(info, 0, sizeof(*info));

	if (len < 4)
		return -EINVAL;

	if (rd32(b) == RPP_BLOB_MAGIC) {
		u32 rec, sig, i;
		const u8 *data;

		/* "config.bin damage": backward CRC over [len-1 .. 4] must be 0 */
		if (rpp_crc32_bwd(b + len - 1, len - 4) != 0)
			return -EBADMSG;
		if (len < 12)
			return -EINVAL;
		rec = 8;			/* local_e0 = blob + 8 */
		sig = rd32(b + 8);		/* puVar9 = blob + hdr[2] */
		for (i = 0; i < RPP_BLOB_MAX_ELEMS; i++) {
			if (!elem_payload_ok(b, len, rec) || !elem_ok(len, sig))
				return -EINVAL;
			if (rd32(b + rec + 4) < 0x38)	/* need fields up to +0x37 */
				return -EINVAL;
			if (rd16(b + rec + 16 + 0x2a) == chip || rd32(b + sig) == 0xFFFFFFFFu)
				break;
			rec = rd32(b + sig);
			if (!elem_ok(len, rec))
				return -EINVAL;
			sig = rd32(b + rec);
		}
		data = b + rec + 16;
		info->version = rd16(data + 0x30);
		info->cmd_base = rd32(data + 0x34);
		info->chip = rd16(data + 0x2a);
		info->sel = rd32(data + 0x28);
		if (workmode < 4)
			info->sel = (info->sel & ~0xFu) | workmode;
		info->max_freq = max_freq(data, info->sel);
		info->fw_sel = info->sel;
		info->has_info = 1;
		if (plan_add(plan, b, len, rec, 1000) || plan_add(plan, b, len, sig, 1000))
			return -EINVAL;
		return 0;
	}

	/* raw config */
	if (rpp_crc32_fwd(b, len) != 0)
		return -EBADMSG;
	if (len < 0x40)
		return -EINVAL;
	info->version = rd16(b + 0x30);
	plan->n = 1;
	plan->x[0].dev_addr = RPP_DEV_CFG_RAW_ADDR;
	plan->x[0].off = 0;
	plan->x[0].len = len;
	plan->x[0].timeout = 1000;
	if (info->version <= 2)
		return 0;

	info->has_info = 1;
	if (info->version == 3) {
		/* "exceeds control header 2 space": truncate to 0x100 */
		if (len > RPP_BLOB_MAX_RAW_CFG_V3)
			plan->x[0].len = RPP_BLOB_MAX_RAW_CFG_V3;
		info->cmd_base = rd32(b + 0x34);
		info->chip = rd16(b + 0x2a);
	} else {
		u32 n = (u32)(len - 4) >> 6, i, rec = 0;

		for (i = 0; i < n; i++) {
			rec = i * 0x40;
			if (rd16(b + rec + 0x2a) == chip)
				break;
		}
		info->sel = rd32(b + rec + 0x28);
		/* Windows patches the record in place when WorkingModeConfig < 4;
		 * the caller must apply this patch to its copy before the DMA. */
		if (workmode < 4)
			info->sel = (info->sel & ~0xFu) | workmode;
		info->max_freq = max_freq(b + rec, info->sel);
		info->cmd_base = rd32(b + rec + 0x34);
		info->chip = rd16(b + rec + 0x2a);
		plan->x[0].off = rec;
		plan->x[0].len = 0x40;
	}
	return 0;
}

int rpp_blob_plan_firmware(const u8 *b, size_t len, u32 sel,
			   struct rpp_blob_plan *plan, u32 *hdr_patch_off,
			   u32 *hdr_patch_val)
{
	memset(plan, 0, sizeof(*plan));
	*hdr_patch_off = 0;
	*hdr_patch_val = 0;

	if (len < 4)
		return -EINVAL;

	if (rd32(b) == RPP_BLOB_MAGIC) {
		u32 hsz, e, s, i;

		if (len < RPP_BLOB_HDR_SIZE)
			return -EINVAL;
		/* "firmware.bin size exceeds ICCM space" */
		if (rd32(b + 0x10) > RPP_BLOB_MAX_FW)
			return -EFBIG;
		if (rpp_crc32_bwd(b + len - 1, len - 4) != 0)
			return -EBADMSG;
		hsz = rd32(b + 0x0c);
		if (hsz > len)
			return -EINVAL;
		/* hdr+0x14 = config sel nibble, then the header goes to 0x10100410c0 */
		*hdr_patch_off = 0x14;
		*hdr_patch_val = sel & 0xf;
		plan->x[0].dev_addr = RPP_DEV_FW_HDR_ADDR;
		plan->x[0].off = 0;
		plan->x[0].len = hsz;
		plan->x[0].timeout = 1000;
		plan->n = 1;

		e = hsz;
		if (!elem_ok(len, e))
			return -EINVAL;
		s = rd32(b + e);
		for (i = 0; i < RPP_BLOB_MAX_ELEMS; i++) {
			if (plan_add(plan, b, len, e, 100000) ||
			    plan_add(plan, b, len, s, 1000))
				return -EINVAL;
			if (rd32(b + s) == 0xFFFFFFFFu)
				break;
			e = rd32(b + s);
			if (!elem_ok(len, e))
				return -EINVAL;
			s = rd32(b + e);
		}
		return 0;
	}

	/* raw firmware straight into ICCM */
	if (len > RPP_BLOB_MAX_FW)
		return -EFBIG;
	if (rpp_crc32_fwd(b, len) != 0)
		return -EBADMSG;
	plan->n = 1;
	plan->x[0].dev_addr = RPP_DEV_FW_RAW_ADDR;
	plan->x[0].off = 0;
	plan->x[0].len = len;
	plan->x[0].timeout = 100000;
	return 0;
}
