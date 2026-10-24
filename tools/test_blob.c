// SPDX-License-Identifier: GPL-2.0-only
/*
 * Host-side check of driver/rpp_blob.c against the shipped firmware blobs.
 * Prints the exact DMA plan the driver will execute so it can be diffed
 * against an independent decoder (tools/blob_plan.py).
 *
 *   tools/test_blob <firmware.bin> <config.bin> [chip=7] [workmode=0xffffffff]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../driver/rpp_blob.h"

static unsigned char *slurp(const char *p, size_t *len)
{
	FILE *f = fopen(p, "rb");
	unsigned char *b;

	if (!f) { perror(p); exit(2); }
	fseek(f, 0, SEEK_END);
	*len = ftell(f);
	rewind(f);
	b = malloc(*len);
	if (fread(b, 1, *len, f) != *len) { perror("read"); exit(2); }
	fclose(f);
	return b;
}

static void dump(const char *tag, const struct rpp_blob_plan *p)
{
	unsigned int i;

	for (i = 0; i < p->n; i++)
		printf("%s %#llx off=%#x len=%#x tmo=%u\n", tag,
		       (unsigned long long)p->x[i].dev_addr, p->x[i].off,
		       p->x[i].len, p->x[i].timeout);
}

int main(int argc, char **argv)
{
	static struct rpp_blob_plan plan;
	struct rpp_cfg_info info;
	unsigned char *fw, *cfg;
	size_t fwl, cfgl;
	unsigned chip = 7, wm = 0xffffffffu, poff, pval;
	int r, fail = 0;

	if (argc < 3) {
		fprintf(stderr, "usage: %s firmware.bin config.bin [chip] [workmode]\n", argv[0]);
		return 2;
	}
	fw = slurp(argv[1], &fwl);
	cfg = slurp(argv[2], &cfgl);
	if (argc > 3) chip = strtoul(argv[3], 0, 0);
	if (argc > 4) wm = strtoul(argv[4], 0, 0);

	r = rpp_blob_plan_config(cfg, cfgl, chip, wm, &plan, &info);
	printf("config rc=%d version=%u cmd_base=%#x chip=%#x sel=%#x fw_sel=%#x max_freq=%u\n",
	       r, info.version, info.cmd_base, info.chip, info.sel, info.fw_sel, info.max_freq);
	if (r) fail = 1;
	dump("cfg", &plan);

	r = rpp_blob_plan_firmware(fw, fwl, info.fw_sel, &plan, &poff, &pval);
	printf("firmware rc=%d patch hdr+0x%x=0x%x\n", r, poff, pval);
	if (r) fail = 1;
	dump("fw", &plan);

	/* Negative tests: a flipped byte must be rejected by the CRC */
	cfg[cfgl / 2] ^= 1;
	if (rpp_blob_plan_config(cfg, cfgl, chip, wm, &plan, &info) != -EBADMSG) {
		printf("FAIL: corrupted config accepted\n"); fail = 1;
	}
	fw[fwl / 2] ^= 1;
	if (rpp_blob_plan_firmware(fw, fwl, 0, &plan, &poff, &pval) != -EBADMSG) {
		printf("FAIL: corrupted firmware accepted\n"); fail = 1;
	}
	/* Truncation must never read out of bounds (run under ASan in make check) */
	for (size_t l = 0; l < cfgl; l += 7)
		rpp_blob_plan_config(cfg, l, chip, wm, &plan, &info);
	for (size_t l = 0; l < fwl; l += 97)
		rpp_blob_plan_firmware(fw, l, 0, &plan, &poff, &pval);

	printf(fail ? "FAIL\n" : "PASS\n");
	free(fw);
	free(cfg);
	return fail;
}
