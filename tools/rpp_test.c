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

#include <sys/eventfd.h>
#include <poll.h>
#include "../driver/rpp_uapi.h"

int main(int argc, char *argv[])
{
	const char *devpath = "/dev/rpp0";
	int fd;
	int ret;
	int overall = 0;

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
			printf("[+] BAR 0 (Memory) size: %llu MiB\n", params.data.bar_sizes[0] >> 20);
			printf("[+] BAR 2 (eDMA)   size: %llu KiB\n", params.data.bar_sizes[2] >> 10);
			printf("[+] BAR 4 (Ctrl)   size: %llu KiB\n", params.data.bar_sizes[4] >> 10);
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
			printf("[+] Ready Flags: 0x%llx (bit 0 = firmware online)\n",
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
			printf("[+] BAR 0 Physical Address: 0x%llx (Length: %u MiB)\n",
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
	 * Uses DDR at 0x1000000 (16 MiB), well away from the MPU address space (0x10_1000_0000+).
	 */
	{
		const uint64_t dev = 0x1000000;
		const uint32_t sizes[] = { 4, 4096, 1 << 20 };
		int fail = 0, have_bar0;
		struct rpp_hw_params bs = { .subcmd = 4 };

		have_bar0 = !ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &bs) && bs.data.bar_sizes[0];

		for (unsigned s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
			uint32_t n = sizes[s];
			uint8_t *out = malloc(n), *in = calloc(1, n);

			for (uint32_t i = 0; i < n; i++)
				out[i] = (uint8_t)(i * 31 + s * 7 + 0x5a);
			struct rpp_dma_xfer w = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)out, .dev_addr = dev, .chan = RPP_XFER_CHAN_A };
			struct rpp_dma_xfer r = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)in, .dev_addr = dev, .chan = RPP_XFER_CHAN_A };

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

			if (!fail && s == 1 && !have_bar0) {
				printf("[ ] BAR0 cross-check skipped (no BAR0, simulated card)\n");
			} else if (!fail && s == 1) {
				uint8_t *m = mmap(NULL, 1 << 24 | 4096, PROT_READ, MAP_SHARED, fd, 0);
				if (m == MAP_FAILED) {
					perror("[-] mmap BAR0 for cross-check");
					fail = 1;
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
		overall |= fail;
	}

	/* 8. power / freq state (hw_param 6/7), set_param, acquire/release.
	 * Mailbox commands are opt-in (mpu_cmds=); EPERM means "disabled". */
	{
		struct rpp_hw_params p6 = { .subcmd = 6 }, p7 = { .subcmd = 7 };
		struct rpp_set_param sp = { .selector = RPP_PARAM_POWER, .arg = { 1 } };
		int ok = 1;

		if (ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &p6) || ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &p7))
			ok = 0, perror("[-] hw_param 6/7");
		else
			printf("[+] power state %llu, freq param %#llx\n",
			       p6.data.raw[0], p7.data.raw[0]);
		if (ioctl(fd, RPP_IOCTL_SET_PARAM, &sp) && errno == EPERM) {
			printf("[+] MPU mailbox disabled (mpu_cmds=0): power/freq commands skipped\n");
			goto power_done;
		}
		/* opcode 5: 1 = low-power/sleep (0x109cba), 0 = active/wake (0x109dfc) */
		sp.arg[0] = 1;
		if (ioctl(fd, RPP_IOCTL_SET_PARAM, &sp))
			ok = 0, printf("[-] SET_PARAM power=1 (sleep): %s\n", strerror(errno));
		p6.subcmd = 6;
		ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &p6);
		if (p6.data.raw[0] != 1)
			ok = 0, printf("[-] power state after =1 is %llu\n", p6.data.raw[0]);
		sp.arg[0] = 0;
		if (ioctl(fd, RPP_IOCTL_SET_PARAM, &sp))
			ok = 0, printf("[-] SET_PARAM power=0 (wake): %s\n", strerror(errno));
		p6.subcmd = 6;
		ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &p6);
		if (p6.data.raw[0] != 0)
			ok = 0, printf("[-] power state after =0 is %llu\n", p6.data.raw[0]);
		sp.selector = RPP_PARAM_FREQ;
		sp.arg[0] = p7.data.raw[0];
		if (ioctl(fd, RPP_IOCTL_SET_PARAM, &sp))
			ok = 0, printf("[-] SET_PARAM freq=%#x: %s\n", sp.arg[0], strerror(errno));
		if (ioctl(fd, RPP_IOCTL_RELEASE) || ioctl(fd, RPP_IOCTL_ACQUIRE))
			ok = 0, printf("[-] RELEASE/ACQUIRE: %s\n", strerror(errno));
power_done:
		sp.selector = 0x12345;
		if (!ioctl(fd, RPP_IOCTL_SET_PARAM, &sp) || errno != EINVAL)
			ok = 0, printf("[-] bad selector not rejected\n");
		printf(ok ? "[+] MPU power control works\n" : "[-] MPU power control FAILED\n");
		overall |= !ok;
	}

	/* 9. events (eventfd) + zero-copy DMA + message queue */
	{
		int efd = eventfd(0, EFD_NONBLOCK), ok = 1;
		struct rpp_event_reg reg = { .eventfd = efd, .index = RPP_EVENT_DMA_DONE };
		const uint32_t n = 3 * 4096 + 123;	/* unaligned, spans pages */
		uint8_t *buf = malloc(n + 64), *out = buf + 17, *in = calloc(1, n);
		eventfd_t cnt = 0;
		struct rpp_msg msg;
		int msgs = 0;

		if (ioctl(fd, RPP_IOCTL_REG_EVENT, &reg))
			ok = 0, printf("[-] REG_EVENT: %s\n", strerror(errno));
		for (uint32_t i = 0; i < n; i++)
			out[i] = (uint8_t)(i * 13 + 7);
		struct rpp_dma_xfer w = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)out, .dev_addr = 0x2000000 };
		struct rpp_dma_xfer r = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)in, .dev_addr = 0x2000000 };
		if (ioctl(fd, RPP_IOCTL_DMA_WRITE_ZC, &w) || ioctl(fd, RPP_IOCTL_DMA_READ_ZC, &r))
			ok = 0, printf("[-] zero-copy DMA: %s\n", strerror(errno));
		else if (memcmp(out, in, n))
			ok = 0, printf("[-] zero-copy DMA round-trip MISMATCH\n");
		else
			printf("[+] zero-copy DMA round-trip %u B (unaligned) OK\n", n);
		if (read(efd, &cnt, sizeof(cnt)) != sizeof(cnt) || cnt < 2)
			ok = 0, printf("[-] DMA-done eventfd count %llu (want >= 2)\n", (unsigned long long)cnt);
		else
			printf("[+] DMA-done eventfd fired %llu times\n", (unsigned long long)cnt);
		if (ioctl(fd, RPP_IOCTL_UNREG_EVENT, &reg))
			ok = 0, printf("[-] UNREG_EVENT: %s\n", strerror(errno));
		if (!ioctl(fd, RPP_IOCTL_UNREG_EVENT, &reg) || errno != ENOENT)
			ok = 0, printf("[-] double UNREG not rejected\n");
		while (!ioctl(fd, RPP_IOCTL_GET_MSG, &msg) && msgs < 64)
			msgs++;
		if (errno != EAGAIN)
			ok = 0, printf("[-] GET_MSG: %s\n", strerror(errno));
		printf("[+] MPU message queue: %d pending\n", msgs);
		if (getenv("RPP_EXPECT_MSGS") && msgs != atoi(getenv("RPP_EXPECT_MSGS")))
			ok = 0, printf("[-] expected %s queued messages\n", getenv("RPP_EXPECT_MSGS"));
		printf(ok ? "[+] events and zero-copy DMA work\n" : "[-] events / zero-copy FAILED\n");
		overall |= !ok;
		close(efd);
		free(buf);
		free(in);
	}

	printf(overall ? "\n[-] Verification FAILED.\n" : "\n[+] Verification completed successfully.\n");
	close(fd);
	return overall;
}
