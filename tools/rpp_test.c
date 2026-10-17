/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Userspace verification and test tool for RPP / AzureBlade
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <errno.h>

#define RPP_IOCTL_MAGIC		0x22

struct rpp_bar_map {
	uint8_t  status;
	uint8_t  bar_index;
	uint16_t reserved;
	uint32_t length;
	uint64_t phys_addr;
	uint64_t kern_va;
	uint64_t user_va;
	uint64_t handle;
};

struct rpp_hw_params {
	uint64_t subcmd;
	union {
		char bdf[64];
		uint64_t bar_sizes[6];
		uint64_t mpu_version_block[8];
		struct {
			uint64_t pcie_link_status;
			uint64_t ready_flags;
			uint64_t dma_info;
		} caps;
		uint64_t raw[16];
	} data;
};

struct rpp_dma_xfer {
	uint32_t flags;
	uint32_t size;
	uint32_t host_offset;
	uint32_t reserved1;
	uint64_t host_addr;
	uint64_t dev_addr;
	uint32_t reserved2;
	uint32_t mem_size;
	uint64_t reserved3;
	uint8_t  mode;
	uint8_t  channel;
	uint8_t  pad[6];
};

#define RPP_IOCTL_PING		_IO(RPP_IOCTL_MAGIC, 0x00)
#define RPP_IOCTL_MAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x01, struct rpp_bar_map)
#define RPP_IOCTL_GET_HW_PARAM	_IOWR(RPP_IOCTL_MAGIC, 0x02, struct rpp_hw_params)
#define RPP_IOCTL_UNMAP_BAR	_IOWR(RPP_IOCTL_MAGIC, 0x03, struct rpp_bar_map)
#define RPP_IOCTL_DMA_WRITE	_IOW(RPP_IOCTL_MAGIC, 0x17, struct rpp_dma_xfer)
#define RPP_IOCTL_DMA_READ	_IOWR(RPP_IOCTL_MAGIC, 0x18, struct rpp_dma_xfer)

int main(int argc, char *argv[])
{
	const char *devpath = "/dev/rpp0";
	int fd;
	int ret;

	if (argc > 1)
		devpath = argv[1];

	printf("==================================================\n");
	printf(" AzurEngine AzureBlade (RPP) Linux Bringup Tool   \n");
	printf("==================================================\n");
	printf("Opening %s...\n", devpath);

	fd = open(devpath, O_RDWR);
	if (fd < 0) {
		perror("open");
		fprintf(stderr, "\nEnsure the module is loaded (sudo insmod driver/rpp.ko)\n");
		return 1;
	}
	printf("[+] Successfully opened %s (fd=%d)\n", devpath, fd);

	/* 1. Ping */
	ret = ioctl(fd, RPP_IOCTL_PING);
	if (ret < 0) {
		perror("ioctl PING");
	} else {
		printf("[+] RPP_IOCTL_PING passed (driver is responsive)\n");
	}

	/* 2. Query BDF */
	{
		struct rpp_hw_params params = { .subcmd = 1 };
		ret = ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &params);
		if (ret == 0)
			printf("[+] PCIe BDF: %s\n", params.data.bdf);
		else
			perror("ioctl GET_HW_PARAM BDF");
	}

	/* 3. Query BAR sizes */
	{
		struct rpp_hw_params params = { .subcmd = 4 };
		ret = ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &params);
		if (ret == 0) {
			printf("[+] BAR 0 (Memory) size: %" PRIu64 " MB\n", params.data.bar_sizes[0] >> 20);
			printf("[+] BAR 2 (eDMA)   size: %" PRIu64 " KB\n", params.data.bar_sizes[2] >> 10);
			printf("[+] BAR 4 (Ctrl)   size: %" PRIu64 " KB\n", params.data.bar_sizes[4] >> 10);
		} else {
			perror("ioctl GET_HW_PARAM BAR sizes");
		}
	}

	/* 4. Query Capabilities & DMA info */
	{
		struct rpp_hw_params params = { .subcmd = 8 };
		ret = ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &params);
		if (ret == 0) {
			uint32_t wr_ch = params.data.caps.dma_info & 0xffff;
			uint32_t rd_ch = (params.data.caps.dma_info >> 16) & 0xffff;
			printf("[+] Ready Flags: 0x%" PRIx64 " (bit 0 = firmware online)\n",
			       params.data.caps.ready_flags);
			printf("[+] eDMA Engine: %u Write channels, %u Read channels\n",
			       wr_ch, rd_ch);
		} else {
			perror("ioctl GET_HW_PARAM Caps");
		}
	}

	/* 5. Query MPU Status Block */
	{
		struct rpp_hw_params params = { .subcmd = 5 };
		ret = ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &params);
		if (ret == 0) {
			printf("[+] MPU Info Block (first 16 bytes): ");
			for (int i = 0; i < 16; i++)
				printf("%02x ", ((uint8_t *)params.data.mpu_version_block)[i]);
			printf("\n");
		}
	}

	/* 6. Test BAR 0 Memory Map */
	{
		struct rpp_bar_map map = { .bar_index = 0 };
		ret = ioctl(fd, RPP_IOCTL_MAP_BAR, &map);
		if (ret == 0) {
			printf("[+] BAR 0 Physical Address: 0x%" PRIx64 " (Length: %u MB)\n",
			       map.phys_addr, map.length >> 20);

			/* mmap first 4KB to verify user access */
			void *mem = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
			if (mem == MAP_FAILED) {
				perror("mmap BAR 0");
			} else {
				printf("[+] BAR 0 mmap succeeded at %p\n", mem);
				uint32_t val = *(volatile uint32_t *)mem;
				printf("[+] BAR 0 offset 0 read: 0x%08x\n", val);
				munmap(mem, 4096);
			}
		} else {
			perror("ioctl MAP_BAR 0");
		}
	}

	printf("\n[+] Verification completed successfully.\n");
	close(fd);
	return 0;
}
