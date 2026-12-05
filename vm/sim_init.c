// Guest init for the simulated-card test (vm/sim_test.sh). No hardware.
#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

static int run(const char *bin, const char *env)
{
	int st;
	pid_t p = fork();

	if (!p) {
		/* env is a space-separated list of KEY=VAL assignments */
		if (env) {
			char buf[128], *tok, *save;

			strncpy(buf, env, sizeof(buf) - 1);
			buf[sizeof(buf) - 1] = 0;
			for (tok = strtok_r(buf, " ", &save); tok;
			     tok = strtok_r(NULL, " ", &save))
				putenv(strdup(tok));
		}
		execl(bin, bin, NULL);
		_exit(127);
	}
	waitpid(p, &st, 0);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 128;
}

static int load(const char *params)
{
	int fd = open("/rpp.ko", O_RDONLY), r = syscall(SYS_finit_module, fd, params, 0);

	close(fd);
	if (r) perror("[sim] finit_module");
	return r;
}

int main(void)
{
	static const struct { const char *params, *env, *tag; int recovery; } rounds[] = {
		{ "sim=1 mpu_cmds=0", "RPP_EXPECT_MSGS=3", "mailbox off", 0 },
		{ "sim=1",            "RPP_MBOX=1 RPP_RECOVERY=1", "mailbox on (default)", 1 },
	};
	int i, rc;

	mount("proc", "/proc", "proc", 0, NULL);
	mount("sysfs", "/sys", "sysfs", 0, NULL);
	mount("devtmpfs", "/dev", "devtmpfs", 0, NULL);
	for (i = 0; i < 2; i++) {
		printf("[sim] ===== round %d: %s =====\n", i, rounds[i].tag);
		if (load(rounds[i].params))
			continue;
		if (rounds[i].recovery) {
			/*
			 * This round's rpp_ioctl_test ends with the P1 recovery
			 * cases, which poison the engines (no clear path), so run
			 * rpp_test first and rpp_ioctl_test last.
			 */
			rc = run("/rpp_test", NULL);
			printf("[sim] rpp_test rc=%d (%s)\n", rc, rounds[i].tag);
			rc = run("/rpp_ioctl_test", rounds[i].env);
			printf("[sim] rpp_ioctl_test rc=%d (%s)\n", rc, rounds[i].tag);
		} else {
			/* rpp_ioctl_test first so it sees the ISR-queued messages
			 * before rpp_test drains them; recovery is skipped here. */
			rc = run("/rpp_ioctl_test", rounds[i].env);
			printf("[sim] rpp_ioctl_test rc=%d (%s)\n", rc, rounds[i].tag);
			rc = run("/rpp_test", NULL);
			printf("[sim] rpp_test rc=%d (%s)\n", rc, rounds[i].tag);
		}
		if (syscall(SYS_delete_module, "rpp", O_NONBLOCK))
			perror("[sim] delete_module");
		else
			printf("[sim] unloaded (%s)\n", rounds[i].tag);
	}
	puts("[sim] done");
	sync();
	reboot(RB_POWER_OFF);
	return 0;
}
