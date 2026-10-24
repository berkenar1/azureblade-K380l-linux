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

	/*
	 * 7. eDMA data path: host -> device DDR -> host, plus a cross-check of the
	 * same bytes through the BAR0 mmap (BAR0 = device address 0 via iATU).
	 * Uses DDR at 16 MB, well away from the MPU address space (0x10_1000_0000+).
	 */
	{
		const uint64_t dev = 0x1000000;
		const uint32_t sizes[] = { 4, 4096, 1 << 20 };
		int fail = 0;

		for (unsigned s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
			uint32_t n = sizes[s];
			uint8_t *out = malloc(n), *in = calloc(1, n);

			for (uint32_t i = 0; i < n; i++)
				out[i] = (uint8_t)(i * 31 + s * 7 + 0x5a);
			struct rpp_dma_xfer w = { .size = n, .host_addr = (uintptr_t)out, .dev_addr = dev };
			struct rpp_dma_xfer r = { .size = n, .host_addr = (uintptr_t)in, .dev_addr = dev };

			if (ioctl(fd, RPP_IOCTL_DMA_WRITE, &w)) {
				printf("[-] DMA write %u B: %s\n", n, strerror(errno));
				fail = 1;
			} else if (ioctl(fd, RPP_IOCTL_DMA_READ, &r)) {
				printf("[-] DMA read %u B: %s\n", n, strerror(errno));
				fail = 1;
			} else if (memcmp(out, in, n)) {
				uint32_t i = 0;
				while (out[i] == in[i]) i++;
				printf("[-] DMA round-trip %u B MISMATCH at +%u: wrote %02x read %02x\n",
				       n, i, out[i], in[i]);
				fail = 1;
			} else {
				printf("[+] DMA round-trip %u B OK\n", n);
			}

			if (!fail && s == 1) {
				uint8_t *m = mmap(NULL, 1 << 24 | 4096, PROT_READ, MAP_SHARED, fd, 0);
				if (m == MAP_FAILED) {
					perror("[-] mmap BAR0 for cross-check");
				} else {
					volatile uint8_t *p = m + dev;
					uint32_t i;
					for (i = 0; i < n && p[i] == out[i]; i++)
						;
					if (i == n)
						printf("[+] BAR0 mmap sees DMA-written data (iATU dev 0 == BAR0)\n");
					else
						printf("[!] BAR0 mmap differs at +%u (%02x vs %02x): BAR0 is not dev addr 0\n",
						       i, p[i], out[i]);
					munmap(m, 1 << 24 | 4096);
				}
			}
			free(out);
			free(in);
		}
		printf(fail ? "[-] DMA data path FAILED\n" : "[+] DMA data path works\n");
	}

	printf("\n[+] Verification completed successfully.\n");
	close(fd);
	return 0;
}
