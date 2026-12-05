/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_queues - Inspect AzurEngine / AzureBlade NPU Hardware Scheduler Queues
 *
 * Maps BAR2 (slot 1) via /dev/rppN and dumps the 10 hardware command queues
 * (0x10_0208_0000) and global scheduler / completion registers documented in
 * HARDWARE_INTERFACE.md §20.
 */
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

#include "../driver/rpp_uapi.h"

#define RPP_SMALL_BAR_LEN	(2U * 1024U * 1024U)
#define RPP_SCHED_SMALL_OFF	0x00080000U
#define RPP_SCHED_NORM_OFF	0x02080000U
#define RPP_NUM_QUEUES		10

#define Q_HEAD_BASE(q)		(0x000U + (q) * 4U)
#define Q_CUR_HEAD(q)		(0x030U + (q) * 4U)
#define Q_TAIL(q)		(0x060U + (q) * 4U)
#define Q_DOORBELL(q)		(0x090U + (q) * 4U)
#define Q_STATUS(q)		(0x0c0U + (q) * 4U)
#define Q_CFG(q)		(0x320U + (q) * 4U)

#define SCHED_CTRL		0x0f0U
#define SCHED_IDLE_MASK		0x0f4U
#define SCHED_IRQ_STAT0		0x0f8U
#define SCHED_IRQ_STAT1		0x0fcU
#define SCHED_IRQ_STAT2		0x100U
#define SCHED_IRQ_STAT3		0x104U
#define SCHED_SYNC		0x158U
#define COMP_ACK		0x168U
#define COMP_STATUS		0x16cU
#define COMP_PAYLOAD_OFF	0x170U
#define COMP_CTRL		0x174U
#define SCHED_CFG0		0x300U
#define SCHED_CFG1		0x310U

static inline uint32_t rd32(const volatile uint8_t *base, uint32_t off)
{
	return *(const volatile uint32_t *)(base + off);
}

static int read_soc_reg32(int fd, uint64_t dev_addr, uint32_t *out)
{
	void *buf = NULL;
	struct rpp_dma_xfer x = RPP_DMA_XFER_INIT;

	if (posix_memalign(&buf, 4096, 4096) != 0)
		return -1;
	memset(buf, 0, 4096);
	x.size = 4;
	x.host_addr = (uintptr_t)buf;
	x.mem_size = 4096;
	x.dev_addr = dev_addr;

	int rc = ioctl(fd, RPP_IOCTL_DMA_READ_ZC, &x);
	if (rc == 0)
		*out = *(const uint32_t *)buf;
	free(buf);
	return rc;
}

int main(int argc, char **argv)
{
	const char *dev = (argc > 1) ? argv[1] : "/dev/rpp0";
	struct rpp_bar_map bar = { .bar_index = 1 };
	uint32_t sched_off, idle_mask;
	void *map;
	const volatile uint8_t *sched;
	int fd, rc = 0;

	fd = open(dev, O_RDWR);
	if (fd < 0) {
		perror(dev);
		return 1;
	}

	if (ioctl(fd, RPP_IOCTL_MAP_BAR, &bar) < 0) {
		perror("RPP_IOCTL_MAP_BAR(slot 1 / BAR2)");
		close(fd);
		return 1;
	}

	if (bar.length == RPP_SMALL_BAR_LEN) {
		sched_off = RPP_SCHED_SMALL_OFF;
	} else if (bar.length >= RPP_SCHED_NORM_OFF + 0x400U) {
		sched_off = RPP_SCHED_NORM_OFF;
	} else {
		fprintf(stderr, "Unexpected BAR2 length: 0x%x\n", bar.length);
		close(fd);
		return 1;
	}

	map = mmap(NULL, bar.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd,
		   (off_t)1ULL << RPP_MMAP_SLOT_SHIFT);
	if (map == MAP_FAILED) {
		perror("mmap(BAR2)");
		close(fd);
		return 1;
	}

	sched = (const volatile uint8_t *)map + sched_off;
	idle_mask = rd32(sched, SCHED_IDLE_MASK);
	if (idle_mask == 0xffffffffU) {
		fprintf(stderr, "%s: BAR2+0x%x returned 0xffffffff (device/AXI unreachable), aborting\n",
			dev, sched_off + SCHED_IDLE_MASK);
		munmap(map, bar.length);
		(void)ioctl(fd, RPP_IOCTL_UNMAP_BAR, &bar);
		close(fd);
		return 1;
	}

	printf("%s: BAR2 phys=0x%" PRIx64 " len=0x%x (%s BAR), sched_off=0x%x\n",
	       dev, (uint64_t)bar.phys_addr, bar.length,
	       bar.length == RPP_SMALL_BAR_LEN ? "Small" : "Normal", sched_off);
	printf("Global: CTRL=0x%08x IDLE_MASK=0x%08x SYNC=0x%08x CFG0=0x%08x CFG1=0x%08x\n",
	       rd32(sched, SCHED_CTRL), idle_mask, rd32(sched, SCHED_SYNC),
	       rd32(sched, SCHED_CFG0), rd32(sched, SCHED_CFG1));
	printf("IRQ/Err: 0f8=0x%08x 0fc=0x%08x 100=0x%08x 104=0x%08x\n",
	       rd32(sched, SCHED_IRQ_STAT0), rd32(sched, SCHED_IRQ_STAT1),
	       rd32(sched, SCHED_IRQ_STAT2), rd32(sched, SCHED_IRQ_STAT3));
	printf("Comp:   ACK=0x%08x STATUS=0x%08x PAYLOAD_OFF=0x%08x CTRL=0x%08x\n",
	       rd32(sched, COMP_ACK), rd32(sched, COMP_STATUS),
	       rd32(sched, COMP_PAYLOAD_OFF), rd32(sched, COMP_CTRL));

	uint32_t core_st = 0, cdma_st = 0;
	if (read_soc_reg32(fd, 0x1003004000ULL, &core_st) == 0 &&
	    read_soc_reg32(fd, 0x1003000004ULL, &cdma_st) == 0) {
		printf("SoC:    CORE_BUSY=0x%x (0=idle) CDMA_IDLE=0x%02x (0xff=all idle)\n\n",
		       core_st & 0x3U, cdma_st & 0xffU);
	} else {
		printf("\n");
	}

	printf(" Q  STATE  HEAD_BASE   CUR_HEAD    TAIL        STATUS      CFG\n");
	printf("--  -----  ----------  ----------  ----------  ----------  ----------\n");
	for (unsigned q = 0; q < RPP_NUM_QUEUES; q++) {
		int idle = (idle_mask >> q) & 1U;
		printf("%2u  %-5s  0x%08x  0x%08x  0x%08x  0x%08x  0x%08x\n",
		       q, idle ? "IDLE" : "BUSY",
		       rd32(sched, Q_HEAD_BASE(q)),
		       rd32(sched, Q_CUR_HEAD(q)),
		       rd32(sched, Q_TAIL(q)),
		       rd32(sched, Q_STATUS(q)),
		       rd32(sched, Q_CFG(q)));
	}

	if (munmap(map, bar.length) < 0) {
		perror("munmap");
		rc = 1;
	}
	(void)ioctl(fd, RPP_IOCTL_UNMAP_BAR, &bar);
	close(fd);
	return rc;
}
