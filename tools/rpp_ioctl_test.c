// SPDX-License-Identifier: GPL-2.0-only
/*
 * Edge-case tests for the ported ioctls (0x902 6/7, 0x90a/b, 0x90e,
 * 0x90f/0x910, 0x914, 0x915/0x916). Runs against the real card or sim=1.
 * Prints one PASS/FAIL line per case and a final summary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/eventfd.h>
#include <sys/wait.h>
#include "../driver/rpp_uapi.h"

static int fd, fails, passes;

#define CASE(name, cond) do { if (cond) { passes++; printf("PASS %s\n", name); } \
	else { fails++; printf("FAIL %s (errno %d %s)\n", name, errno, strerror(errno)); } } while (0)

static int xfer(unsigned long cmd, void *buf, uint32_t n, uint64_t dev)
{
	struct rpp_dma_xfer x = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)buf, .dev_addr = dev,
				  .chan = RPP_XFER_CHAN_A };

	return ioctl(fd, cmd, &x);
}

/* full descriptor: host base + offset, window size, device base + offset, chan */
static int xfer2(unsigned long cmd, void *base, uint32_t hoff, uint64_t mem, uint32_t n,
		 uint64_t dev, uint32_t doff, uint8_t chan)
{
	struct rpp_dma_xfer x = { .abi = RPP_DMA_ABI, .size = n, .host_addr = (uintptr_t)base, .host_offset = hoff,
				  .mem_size = mem, .dev_addr = dev, .dev_offset = doff,
				  .chan = chan };

	return ioctl(fd, cmd, &x);
}

static uint64_t hw(int sub)
{
	struct rpp_hw_params p = { .subcmd = sub };

	return ioctl(fd, RPP_IOCTL_GET_HW_PARAM, &p) ? ~0ull : p.data.raw[0];
}

static int setp(uint64_t sel, uint32_t a)
{
	struct rpp_set_param p = { .selector = sel, .arg = { a } };

	return ioctl(fd, RPP_IOCTL_SET_PARAM, &p);
}

static long long vmstat(const char *key)
{
	char k[64];
	long long v, r = -1;
	FILE *f = fopen("/proc/vmstat", "r");

	while (f && fscanf(f, "%63s %lld", k, &v) == 2)
		if (!strcmp(k, key))
			r = v;
	if (f)
		fclose(f);
	return r;
}

/* module parameters under /sys/module/rpp/parameters (sim builds expose these) */
static long long modparam(const char *name)
{
	char path[96];
	long long v = -1;
	FILE *f;

	snprintf(path, sizeof(path), "/sys/module/rpp/parameters/%s", name);
	f = fopen(path, "r");
	if (f) {
		if (fscanf(f, "%lld", &v) != 1)
			v = -1;
		fclose(f);
	}
	return v;
}

static int modparam_set(const char *name, unsigned v)
{
	char path[96];
	FILE *f;

	snprintf(path, sizeof(path), "/sys/module/rpp/parameters/%s", name);
	f = fopen(path, "w");
	if (!f)
		return -1;
	fprintf(f, "%u", v);
	return fclose(f);
}

static int is_sim(void)
{
	char buf[8] = "";
	FILE *f = fopen("/sys/module/rpp/parameters/sim", "r");

	if (!f)
		return 0;
	if (!fgets(buf, sizeof(buf), f)) { /* ignore */ }
	fclose(f);
	return buf[0] == 'Y' || buf[0] == '1';
}

int main(int argc, char **argv)
{
	const char *path = argc > 1 ? argv[1] : "/dev/rpp0";
	int mbox = getenv("RPP_MBOX") != NULL;	/* driver loaded with mpu_cmds=3 */

	fd = open(path, O_RDWR);
	if (fd < 0) { perror(path); return 2; }

	/* ---- 0x90f / 0x910 zero-copy DMA ---- */
	{
		long pg = sysconf(_SC_PAGESIZE);
		size_t big = 4u << 20;
		uint8_t *a = aligned_alloc(pg, big), *b = aligned_alloc(pg, big);

		for (size_t i = 0; i < big; i++) a[i] = (uint8_t)(i * 2654435761u >> 13);
		CASE("zc: 4 MiB page-aligned round-trip",
		     !xfer(RPP_IOCTL_DMA_WRITE_ZC, a, big, 0x100000) &&
		     !(memset(b, 0, big), xfer(RPP_IOCTL_DMA_READ_ZC, b, big, 0x100000)) &&
		     !memcmp(a, b, big));
		CASE("zc: 1 byte at odd host offset",
		     !xfer(RPP_IOCTL_DMA_WRITE_ZC, a + pg - 1, 1, 0x7) &&
		     !(b[0] = 0, xfer(RPP_IOCTL_DMA_READ_ZC, b + 3, 1, 0x7)) && b[3] == a[pg - 1]);
		/* page-boundary straddle, read back with the bounce path (0x918) */
		CASE("zc write / bounce read agree across page boundary",
		     !xfer(RPP_IOCTL_DMA_WRITE_ZC, a + pg - 100, 200, 0x3000) &&
		     !(memset(b, 0, 200), xfer(RPP_IOCTL_DMA_READ, b, 200, 0x3000)) &&
		     !memcmp(a + pg - 100, b, 200));
		CASE("bounce write / zc read agree",
		     !xfer(RPP_IOCTL_DMA_WRITE, a + 5, 9000, 0x9000) &&
		     !(memset(b, 0, 9000), xfer(RPP_IOCTL_DMA_READ_ZC, b + 1, 9000, 0x9000)) &&
		     !memcmp(a + 5, b + 1, 9000));
		CASE("zc: size 0 -> EINVAL", xfer(RPP_IOCTL_DMA_WRITE_ZC, a, 0, 0) && errno == EINVAL);
		CASE("zc: size > 64 MiB (0x04000000) -> EINVAL",
		     xfer(RPP_IOCTL_DMA_WRITE_ZC, a, 0x4000001, 0) && errno == EINVAL);
		CASE("dev address overflow (u64 wrap) -> EINVAL",
		     xfer(RPP_IOCTL_DMA_WRITE_ZC, a, 32, ~0ull - 16) && errno == EINVAL);
		CASE("zc: dev_addr + dev_offset wrap -> EINVAL",
		     xfer2(RPP_IOCTL_DMA_WRITE_ZC, a, 0, 0, 16, ~0ull - 4, 8, 2) && errno == EINVAL);
		CASE("mem_size > 0x20000000 -> EINVAL",
		     xfer2(RPP_IOCTL_DMA_WRITE_ZC, a, 0, 0x20000001, 16, 0, 0, 2) && errno == EINVAL);
		CASE("host_offset + size beyond mem_size -> EINVAL",
		     xfer2(RPP_IOCTL_DMA_WRITE_ZC, a, 100, 110, 16, 0, 0, 2) && errno == EINVAL);
		CASE("bounce: chan 0 rejected (Windows needs 2 or 3)",
		     xfer2(RPP_IOCTL_DMA_WRITE, a, 0, 0, 16, 0, 0, 0) && errno == EINVAL);
		CASE("bounce: chan 3 accepted",
		     !xfer2(RPP_IOCTL_DMA_WRITE, a, 0, 0, 16, 0x5000, 0, 3));
		/*
		 * ABI gate (finding #3). A request that does not carry the ABI
		 * stamp is the shape a stale caller built against the old 0x40
		 * layout would present. It must be rejected with EINVAL before
		 * any transfer, while a correctly stamped request still works.
		 * This asserts the gate is a positive handshake, not luck.
		 */
		{
			struct rpp_dma_xfer stale = { .size = 64, .host_addr = (uintptr_t)a,
						      .dev_addr = 0x5000, .chan = RPP_XFER_CHAN_A };
			struct rpp_dma_xfer ok = stale;

			/* stale.abi == 0 (the old layout's reserved word) */
			CASE("abi: unstamped request rejected before DMA (-EINVAL)",
			     ioctl(fd, RPP_IOCTL_DMA_WRITE, &stale) && errno == EINVAL);
			CASE("abi: unstamped zero-copy request rejected (-EINVAL)",
			     ioctl(fd, RPP_IOCTL_DMA_WRITE_ZC, &stale) && errno == EINVAL);
			stale.abi = RPP_DMA_ABI - 1;	/* wrong magic, not just zero */
			CASE("abi: wrong magic rejected (-EINVAL)",
			     ioctl(fd, RPP_IOCTL_DMA_WRITE, &stale) && errno == EINVAL);
			ok.abi = RPP_DMA_ABI;
			CASE("abi: correctly stamped request still accepted",
			     !ioctl(fd, RPP_IOCTL_DMA_WRITE, &ok));
		}
		/* zc: device side is dev_addr + dev_offset; host side host_addr + host_offset */
		CASE("zc: dev_offset and host_offset both applied",
		     !xfer2(RPP_IOCTL_DMA_WRITE_ZC, a, 40, 40 + 300, 300, 0x60000, 0x123, 0) &&
		     !(memset(b, 0, 300), xfer(RPP_IOCTL_DMA_READ, b, 300, 0x60123)) &&
		     !memcmp(a + 40, b, 300));
		CASE("bounce: dev_offset ignored like Windows, host_offset applied",
		     !xfer2(RPP_IOCTL_DMA_WRITE, a, 7, 0, 64, 0x70000, 0x999, 2) &&
		     !(memset(b, 0, 64), xfer2(RPP_IOCTL_DMA_READ_ZC, b, 0, 0, 64, 0x70000, 0, 0)) &&
		     !memcmp(a + 7, b, 64));
		CASE("zc: NULL host buffer -> EFAULT",
		     xfer(RPP_IOCTL_DMA_WRITE_ZC, NULL, 64, 0) && errno == EFAULT);
		CASE("zc: kernel address -> EFAULT",
		     xfer(RPP_IOCTL_DMA_READ_ZC, (void *)0xffff888000000000ull, 64, 0) && errno == EFAULT);
		{
			uint8_t *ro = mmap(NULL, pg, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
			CASE("zc read into read-only page -> EFAULT",
			     xfer(RPP_IOCTL_DMA_READ_ZC, ro, 64, 0) && errno == EFAULT);
			CASE("zc write from read-only page works",
			     !xfer(RPP_IOCTL_DMA_WRITE_ZC, ro, 64, 0));
			munmap(ro, pg);
		}
		free(a);
		free(b);
	}

	/* ---- zero-copy must unpin every page, including on error paths ---- */
	{
		long pg = sysconf(_SC_PAGESIZE);
		uint8_t *c = aligned_alloc(pg, 64 * pg);
		long long a0 = vmstat("nr_foll_pin_acquired"), r0 = vmstat("nr_foll_pin_released");
		int i;

		memset(c, 7, 64 * pg);
		for (i = 0; i < 200; i++) {
			xfer(RPP_IOCTL_DMA_WRITE_ZC, c, 64 * pg, 0);
			xfer(RPP_IOCTL_DMA_READ_ZC, c + 1, 64 * pg - 2, 0);
			xfer2(RPP_IOCTL_DMA_WRITE_ZC, c, 0, 0x20000001, 16, 0, 0, 0);	/* rejected */
			xfer2(RPP_IOCTL_DMA_WRITE_ZC, NULL, 0, 0, 64 * pg, 0, 0, 0);	/* EFAULT */
		}
		long long da = vmstat("nr_foll_pin_acquired") - a0;
		long long dr = vmstat("nr_foll_pin_released") - r0;
		printf("info pins: acquired %lld released %lld\n", da, dr);
		CASE("zc: every pinned page released (no pin leak)", a0 >= 0 && da > 0 && da == dr);
		free(c);
	}

	/* ---- 0x90a / 0x90b events ---- */
	{
		int e1 = eventfd(0, EFD_NONBLOCK), e2 = eventfd(0, EFD_NONBLOCK);
		struct rpp_event_reg r = { .eventfd = e1, .index = 0 };
		eventfd_t v = 0;
		uint8_t buf[64] = { 1 };

		CASE("event: index 16 -> EOVERFLOW",
		     (r.index = 16, ioctl(fd, RPP_IOCTL_REG_EVENT, &r)) && errno == EOVERFLOW);
		CASE("event: non-eventfd fd -> EINVAL",
		     (r.index = 0, r.eventfd = fd, ioctl(fd, RPP_IOCTL_REG_EVENT, &r)) && errno == EINVAL);
		CASE("event: bad fd -> EBADF",
		     (r.eventfd = 9999, ioctl(fd, RPP_IOCTL_REG_EVENT, &r)) && errno == EBADF);
		r.eventfd = e1;
		CASE("event: register index 0", !ioctl(fd, RPP_IOCTL_REG_EVENT, &r));
		r.eventfd = e2;
		CASE("event: re-register index 0 replaces fd", !ioctl(fd, RPP_IOCTL_REG_EVENT, &r));
		xfer(RPP_IOCTL_DMA_WRITE, buf, sizeof(buf), 0);
		CASE("event: only the replacing fd fires",
		     eventfd_read(e1, &v) && errno == EAGAIN && !eventfd_read(e2, &v) && v == 1);
		CASE("event: failed DMA does not fire",
		     (xfer(RPP_IOCTL_DMA_WRITE, buf, 0, 0), eventfd_read(e2, &v)) && errno == EAGAIN);
		{
			int fd2 = open(path, O_RDWR), e3 = eventfd(0, EFD_NONBLOCK);
			struct rpp_event_reg r3 = { .eventfd = e3, .index = 0 };

			ioctl(fd2, RPP_IOCTL_REG_EVENT, &r3);
			xfer(RPP_IOCTL_DMA_WRITE, buf, sizeof(buf), 0);
			CASE("event: two open files both notified",
			     !eventfd_read(e2, &v) && !eventfd_read(e3, &v));
			close(fd2);	/* release must drop its registration */
			xfer(RPP_IOCTL_DMA_WRITE, buf, sizeof(buf), 0);
			CASE("event: closed file no longer notified, other still is",
			     (eventfd_read(e3, &v), errno == EAGAIN) && !eventfd_read(e2, &v));
			close(e3);
		}
		CASE("event: unregister", !ioctl(fd, RPP_IOCTL_UNREG_EVENT, &r));
		CASE("event: unregister again -> ENOENT",
		     ioctl(fd, RPP_IOCTL_UNREG_EVENT, &r) && errno == ENOENT);
		xfer(RPP_IOCTL_DMA_WRITE, buf, sizeof(buf), 0);
		CASE("event: unregistered fd not notified", eventfd_read(e2, &v) && errno == EAGAIN);
		/* register then close the eventfd: driver holds its own ref */
		r.eventfd = e1;
		ioctl(fd, RPP_IOCTL_REG_EVENT, &r);
		close(e1);
		CASE("event: DMA after user closed eventfd is safe",
		     !xfer(RPP_IOCTL_DMA_WRITE, buf, sizeof(buf), 0));
		ioctl(fd, RPP_IOCTL_UNREG_EVENT, &r);
		close(e2);
	}

	/* ---- 0x90e message queue ---- */
	{
		struct rpp_msg m;
		int n = 0;

		while (!ioctl(fd, RPP_IOCTL_GET_MSG, &m)) n++;
		CASE("msg: drained queue returns EAGAIN", errno == EAGAIN);
		CASE("msg: bad user pointer -> EFAULT or EAGAIN",
		     ioctl(fd, RPP_IOCTL_GET_MSG, (void *)1) && (errno == EFAULT || errno == EAGAIN));
		printf("info msg: drained %d\n", n);
		if (getenv("RPP_EXPECT_MSGS"))
			CASE("msg: all ISR-queued messages delivered", n == atoi(getenv("RPP_EXPECT_MSGS")));
	}

	/* ---- 0x902 6/7, 0x914, 0x915/0x916 ---- */
	if (!mbox) {
		CASE("mailbox off: power cmd -> EPERM", setp(RPP_PARAM_POWER, 1) && errno == EPERM);
		CASE("mailbox off: freq cmd -> EPERM", setp(RPP_PARAM_FREQ, 0x1d) && errno == EPERM);
	} else {
		uint64_t f0 = hw(7);

		CASE("mailbox: boot defaults power=1 freq=0x1d", hw(6) == 1 && f0 == 0x1d);
		CASE("mailbox: power 0 acked, hw_param 6 == 0",
		     !setp(RPP_PARAM_POWER, 0) && hw(6) == 0);
		CASE("mailbox: power 1 acked, hw_param 6 == 1",
		     !setp(RPP_PARAM_POWER, 1) && hw(6) == 1);
		CASE("mailbox: freq 0x29 accepted, hw_param 7 == 0x29",
		     !setp(RPP_PARAM_FREQ, 0x29) && hw(7) == 0x29);
		CASE("mailbox: power restored after freq change", hw(6) == 1);
		/* requested state 0, acquire must wake to 1, release must drop back to 0 */
		CASE("mailbox: acquire wakes to 1, release returns to requested 0",
		     !setp(RPP_PARAM_POWER, 0) && hw(6) == 0 &&
		     !ioctl(fd, RPP_IOCTL_ACQUIRE) && hw(6) == 1 &&
		     !ioctl(fd, RPP_IOCTL_RELEASE) && hw(6) == 0);
		setp(RPP_PARAM_POWER, 1);
		/* FUN_14001f778/f59c: with a registered event (devext+0xf58 != 0) they skip power */
		{
			int e = eventfd(0, EFD_NONBLOCK);
			struct rpp_event_reg r = { .eventfd = e, .index = 1 };

			CASE("mailbox: acquire/release leave power alone while an event is registered",
			     !setp(RPP_PARAM_POWER, 0) && !ioctl(fd, RPP_IOCTL_REG_EVENT, &r) &&
			     !ioctl(fd, RPP_IOCTL_ACQUIRE) && hw(6) == 0 &&
			     !setp(RPP_PARAM_POWER, 1) && !ioctl(fd, RPP_IOCTL_RELEASE) && hw(6) == 1);
			ioctl(fd, RPP_IOCTL_UNREG_EVENT, &r);
			close(e);
		}
		setp(RPP_PARAM_FREQ, f0);
	}

	/* ---- concurrency: DMA vs power/freq vs events vs msg, separate fds ---- */
	{
		enum { W = 5, ITER = 300 };
		int st, bad = 0, w;
		pid_t pid[W];

		for (w = 0; w < W; w++) {
			pid[w] = fork();
			if (pid[w])
				continue;
			int f = open(path, O_RDWR), err = 0, i;
			size_t n = 3 * 4096 + 77;
			uint8_t *a = malloc(n), *b = malloc(n);

			fd = f;
			for (i = 0; i < ITER && !err; i++) {
				uint64_t dev = 0x800000 + (uint64_t)w * 0x100000;

				switch (w) {
				case 0: case 1:	/* own device region, zc write / bounce read */
					memset(a, (uint8_t)(i + w * 50), n);
					a[i % n] ^= 0x5a;
					err = xfer(RPP_IOCTL_DMA_WRITE_ZC, a + 3, n - 3, dev + i) ||
					      xfer(RPP_IOCTL_DMA_READ, b, n - 3, dev + i) ||
					      memcmp(a + 3, b, n - 3);
					break;
				case 2:		/* bounce write / zc read */
					memset(a, (uint8_t)i, n);
					err = xfer(RPP_IOCTL_DMA_WRITE, a, n, dev) ||
					      xfer(RPP_IOCTL_DMA_READ_ZC, b, n, dev) || memcmp(a, b, n);
					break;
				case 3: {	/* events + messages */
					int e = eventfd(0, EFD_NONBLOCK);
					struct rpp_event_reg r = { .eventfd = e, .index = i & 1 };
					struct rpp_msg m;

					err = ioctl(f, RPP_IOCTL_REG_EVENT, &r) ||
					      ioctl(f, RPP_IOCTL_UNREG_EVENT, &r);
					if (ioctl(f, RPP_IOCTL_GET_MSG, &m) && errno != EAGAIN)
						err = 1;
					close(e);
					break;
				}
				case 4:		/* power / freq / acquire / release */
					if (mbox)
						err = setp(RPP_PARAM_POWER, i & 1) ||
						      setp(RPP_PARAM_FREQ, (i & 2) ? 0x29 : 0x1d) ||
						      ioctl(f, RPP_IOCTL_ACQUIRE) || ioctl(f, RPP_IOCTL_RELEASE);
					else
						err = ioctl(f, RPP_IOCTL_ACQUIRE) || ioctl(f, RPP_IOCTL_RELEASE) ||
						      hw(6) == ~0ull || hw(7) == ~0ull;
					break;
				}
				if (err)
					fprintf(stderr, "stress worker %d iter %d failed: %s\n", w, i,
						strerror(errno));
			}
			_exit(err);
		}
		for (w = 0; w < W; w++)
			if (waitpid(pid[w], &st, 0) != pid[w] || !WIFEXITED(st) || WEXITSTATUS(st))
				bad++;
		CASE("stress: 5 concurrent workers x 300 iters, data intact, no errors", !bad);
		if (mbox) {
			setp(RPP_PARAM_POWER, 1);
			setp(RPP_PARAM_FREQ, 0x1d);
			CASE("stress: state consistent afterwards", hw(6) == 1 && hw(7) == 0x1d);
		}
	}

	CASE("set_param: unknown selector -> EINVAL", setp(0x12345, 0) && errno == EINVAL);
	CASE("set_param: NOP selector ok", !setp(RPP_PARAM_NOP, 0));
	CASE("set_param: idle accepts any arg (Windows FUN_14000f7d0, idle flag clear)",
	     !setp(RPP_PARAM_IDLE, 0) && !setp(RPP_PARAM_IDLE, 1) && !setp(RPP_PARAM_IDLE, 2));
	CASE("set_param: power 2 -> EINVAL", setp(RPP_PARAM_POWER, 2) && errno == EINVAL);
	CASE("set_param: bad user pointer -> EFAULT",
	     ioctl(fd, RPP_IOCTL_SET_PARAM, (void *)1) && errno == EFAULT);
	CASE("acquire/release ok", !ioctl(fd, RPP_IOCTL_ACQUIRE) && !ioctl(fd, RPP_IOCTL_RELEASE));
	CASE("hw_param: unknown subcmd -> EINVAL", hw(99) == ~0ull && errno == EINVAL);
	/* ---- lifetime ---- */
	CASE("unknown ioctl -> ENOTTY", ioctl(fd, _IO(RPP_IOCTL_MAGIC, 0x7f)) && errno == ENOTTY);

	/*
	 * ---- P1 DMA recovery (sim only; must be LAST: poisons engines) ----
	 * These exercise the unprovable-stop paths that real hardware only hits
	 * on fault. Engine poison has no clear path by design, so every DMA
	 * after this will be rejected; keep it at the end of the run.
	 */
	if (is_sim() && getenv("RPP_RECOVERY") && modparam("sim_fault") >= 0) {
		long pg = sysconf(_SC_PAGESIZE);
		uint8_t *c = aligned_alloc(pg, 64 * pg);
		long long q0 = modparam("quar_count");
		long long a0 = vmstat("nr_foll_pin_acquired"), r0 = vmstat("nr_foll_pin_released");

		memset(c, 9, 64 * pg);

		/* engine-level unprovable stop: retain + poison that engine */
		modparam_set("sim_fault", 1);
		CASE("recovery: engine-stall fault fails the transfer",
		     xfer(RPP_IOCTL_DMA_WRITE_ZC, c, 64 * pg, 0) != 0);
		CASE("recovery: unprovable stop quarantines resources",
		     modparam("quar_count") == q0 + 1);
		CASE("recovery: poisoned engine rejects next submit (-EIO)",
		     xfer(RPP_IOCTL_DMA_WRITE_ZC, c, pg, 0) && errno == EIO);

		/* pages from the quarantined transfer must NOT have been unpinned */
		{
			long long da = vmstat("nr_foll_pin_acquired") - a0;
			long long dr = vmstat("nr_foll_pin_released") - r0;

			printf("info recovery pins: acquired %lld released %lld (retention expected)\n",
			       da, dr);
			CASE("recovery: quarantined pages stay pinned (retained, not freed)",
			     da > dr);
		}

		/* all-ones fault poisons BOTH engines AND latches device-dead */
		long long w_before = modparam("dev_writes");
		long long d_before = modparam("dead_events");

		modparam_set("sim_fault", 2);
		CASE("recovery: device-gone fault fails the transfer",
		     xfer(RPP_IOCTL_DMA_READ_ZC, c, 64 * pg, 0) != 0);

		/* ---- P2 device-dead latch + MMIO choke point ---- */
		CASE("p2: all-ones observation latched device-dead",
		     modparam("dead_events") == d_before + 1);
		CASE("p2: hw ioctl (DMA) after dead -> ENODEV",
		     xfer(RPP_IOCTL_DMA_READ_ZC, c, pg, 0) && errno == ENODEV);
		CASE("p2: hw ioctl (bounce) after dead -> ENODEV",
		     xfer(RPP_IOCTL_DMA_WRITE, c, pg, 0) && errno == ENODEV);
		CASE("p2: SET_PARAM after dead -> ENODEV",
		     setp(RPP_PARAM_POWER, 1) && errno == ENODEV);
		CASE("p2: ACQUIRE after dead -> ENODEV",
		     ioctl(fd, RPP_IOCTL_ACQUIRE) && errno == ENODEV);
		CASE("p2: RELEASE after dead -> ENODEV",
		     ioctl(fd, RPP_IOCTL_RELEASE) && errno == ENODEV);
		/* non-hardware ioctls must still work */
		CASE("p2: PING still works after dead", !ioctl(fd, RPP_IOCTL_PING));
		CASE("p2: hw_param (cached) still works after dead", hw(4) != ~0ull);
		/* the choke point: zero device writes issued across the latch */
		CASE("p2: no device MMIO writes after device-dead",
		     modparam("dev_writes") == w_before);
		/* P1 state persists; device-dead did not clear it. Two transfers
		 * quarantined so far: the engine-stall and the device-gone one. */
		CASE("p2: quarantine entries persist after device-dead",
		     modparam("quar_count") == q0 + 2);

		free(c);
	}

	printf("SUMMARY %d passed, %d failed\n", passes, fails);
	close(fd);
	return fails ? 1 : 0;
}
