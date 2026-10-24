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
		if (env) putenv((char *)env);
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
	static const struct { const char *params, *env, *tag; } rounds[] = {
		{ "sim=1",            "RPP_EXPECT_MSGS=3", "mailbox off" },
		{ "sim=1 mpu_cmds=3", "RPP_MBOX=1",  "mailbox on" },
	};
	int i, rc;

	mount("proc", "/proc", "proc", 0, NULL);
	mount("sysfs", "/sys", "sysfs", 0, NULL);
	mount("devtmpfs", "/dev", "devtmpfs", 0, NULL);
	for (i = 0; i < 2; i++) {
		printf("[sim] ===== round %d: %s =====\n", i, rounds[i].tag);
		if (load(rounds[i].params))
			continue;
		rc = run("/rpp_ioctl_test", rounds[i].env);
		printf("[sim] rpp_ioctl_test rc=%d (%s)\n", rc, rounds[i].tag);
		rc = run("/rpp_test", NULL);
		printf("[sim] rpp_test rc=%d (%s)\n", rc, rounds[i].tag);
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
