/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Pure (OS-independent) parser for the RPP firmware.bin / config.bin blobs.
 *
 * Mirrors rpp_firmware_load (Windows FUN_14000c348) byte for byte; see
 * HARDWARE_INTERFACE.md §5. Built both into the kernel module and into the
 * userspace test tools/test_blob.c, which checks it against the shipped blobs.
 */
#ifndef _RPP_BLOB_H_
#define _RPP_BLOB_H_

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <stdint.h>
#include <stddef.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#endif

#define RPP_BLOB_MAGIC		0x0000CACC	/* "signed" blob (element chain) */
#define RPP_BLOB_HDR_SIZE	0x40
#define RPP_BLOB_MAX_FW		0x10000		/* hdr[0x10] / raw size must be <= 64 KiB ("exceeds ICCM") */
#define RPP_BLOB_MAX_RAW_CFG_V3	0x100		/* raw config v3 truncated to 0x100 */
#define RPP_BLOB_MAX_ELEMS	100		/* Windows loop bound */
#define RPP_CHIP_ANY		0xFFFF		/* config element that matches any chip */

/* Device addresses used by the loader (40-bit MPU address space) */
#define RPP_DEV_FW_HDR_ADDR	0x10100410C0ULL	/* signed firmware header goes here */
#define RPP_DEV_FW_RAW_ADDR	0x1010100000ULL	/* raw (unsigned) firmware goes to ICCM */
#define RPP_DEV_CFG_RAW_ADDR	0x101004FD00ULL	/* raw (unsigned) config record */

/* One DMA write the loader must perform: blob[off .. off+len) -> dev_addr */
struct rpp_blob_xfer {
	u64 dev_addr;
	u32 off;
	u32 len;
	u32 timeout;	/* Windows mpu_xfer timeout argument (poll iterations) */
};

#define RPP_BLOB_MAX_XFERS	(2 * RPP_BLOB_MAX_ELEMS + 1)

struct rpp_blob_plan {
	unsigned int n;
	struct rpp_blob_xfer x[RPP_BLOB_MAX_XFERS];
};

/* Fields the loader extracts from the selected config record */
struct rpp_cfg_info {
	u32 version;	/* devext+0xfc0: config version (u16 at record+0x30) */
	u32 cmd_base;	/* devext+0xfc4: MPU command block offset (record+0x34) */
	u32 sel;	/* record+0x28 with WorkingModeConfig override; low nibble -> fw hdr+0x14 */
	u32 max_freq;	/* devext+0xfd4: (freq_tbl[sel & 0xf] >> 21) * 2 */
	u32 fw_sel;	/* local_100: value patched into fw hdr+0x14. Only set
			 * from a SIGNED config; stays 0 for a raw config */
	u16 chip;	/* chip id of the selected record (record+0x2a) */
	int has_info;	/* version/cmd_base valid (version > 2) */
};

/*
 * CRC-32/MPEG-2 style: poly 0x04C11DB7, MSB first, init 0xFFFFFFFF, no final
 * XOR (Windows FUN_14000bd88 forward, FUN_14000bdb8 backward, table @0x1400168c0).
 */
u32 rpp_crc32_fwd(const u8 *p, size_t n);
u32 rpp_crc32_bwd(const u8 *last, size_t n);	/* walks p[0], p[-1], ... */

/* Return 0 or a negative errno-style code (-22 = EINVAL). */
int rpp_blob_plan_config(const u8 *b, size_t len, u16 chip, u32 workmode,
			 struct rpp_blob_plan *plan, struct rpp_cfg_info *info);
int rpp_blob_plan_firmware(const u8 *b, size_t len, u32 sel,
			   struct rpp_blob_plan *plan, u32 *hdr_patch_off,
			   u32 *hdr_patch_val);
/* Parse a 0x40-byte config record read back from 0x101004fd00 (already-loaded path). */
void rpp_blob_parse_record(const u8 *rec, struct rpp_cfg_info *info);

#endif /* _RPP_BLOB_H_ */
