#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

static void put(const char *path, const char *val)
{
	int fd = open(path, O_WRONLY);
	if (fd >= 0) { write(fd, val, strlen(val)); close(fd); }
}

/* Module params come from the kernel cmdline: rpp_params=a=1,b=2 (commas -> spaces) */
static void get_params(char *out, size_t n)
{
	char buf[2048] = "";
	char *p;
	int fd = open("/proc/cmdline", O_RDONLY);
	out[0] = 0;
	if (fd < 0) return;
	read(fd, buf, sizeof(buf) - 1);
	close(fd);
	p = strstr(buf, "rpp_params=");
	if (!p) return;
	p += strlen("rpp_params=");
	for (size_t i = 0; i + 1 < n && p[i] && p[i] != ' ' && p[i] != '\n'; i++) {
		out[i] = p[i] == ',' ? ' ' : p[i];
		out[i + 1] = 0;
	}
}

int main(void)
{
	char params[256];
	mount("proc", "/proc", "proc", 0, NULL);
	mount("sysfs", "/sys", "sysfs", 0, NULL);
	mount("devtmpfs", "/dev", "devtmpfs", 0, NULL);
	put("/proc/sys/kernel/printk", "8 4 1 7\n");

	puts("[init] loading /rpp.ko");
	int fd = open("/rpp.ko", O_RDONLY);
	if (fd < 0 || (get_params(params, sizeof(params)), syscall(SYS_finit_module, fd, params, 0))) {
		perror("[init] finit_module");
	} else {
		puts("[init] module loaded");
		sleep(1);
		int st = 0;
		if (fork() == 0) {
			execl("/rpp_test", "rpp_test", NULL);
			perror("[init] exec rpp_test");
			_exit(1);
		}
		wait(&st);

		if (WIFEXITED(st) && WEXITSTATUS(st) == 0 && access("/dev/rpp0", F_OK) == 0) {
			puts("[init] running /rpp_queues (before)");
			if (fork() == 0) {
				execl("/rpp_queues", "rpp_queues", NULL);
				_exit(1);
			}
			wait(NULL);

			puts("[init] running /rpp_exec (TLV graph loader + Q1 -> Q2 test)");
			if (fork() == 0) {
				execl("/rpp_exec", "rpp_exec", "--tlv-test", "--timeout", "1000", NULL);
				_exit(1);
			}
			wait(NULL);

			puts("[init] running /rpp_queues (after)");
			if (fork() == 0) {
				execl("/rpp_queues", "rpp_queues", NULL);
				_exit(1);
			}
			wait(NULL);

			puts("[init] running /rpp_cli info + memtest");
			if (fork() == 0) {
				execl("/rpp_cli", "rpp_cli", "info", NULL);
				_exit(1);
			}
			wait(NULL);
			if (fork() == 0) {
				execl("/rpp_cli", "rpp_cli", "memtest", NULL);
				_exit(1);
			}
			wait(NULL);
			if (fork() == 0) {
				execl("/rpp_cli", "rpp_cli", "bench", "16", NULL);
				_exit(1);
			}
			wait(NULL);
			if (fork() == 0) {
				execl("/rpp_cli", "rpp_cli", "pipeline-test", NULL);
				_exit(1);
			}
			wait(NULL);
			if (fork() == 0) {
				execl("/rpp_cli", "rpp_cli", "llm-test", NULL);
				_exit(1);
			}
			wait(NULL);
		}

		/* remove path + second probe (firmware already running) + remove */
		for (int round = 1; round <= 2; round++) {
			puts("[init] unloading rpp");
			if (syscall(SYS_delete_module, "rpp", O_NONBLOCK)) {
				perror("[init] delete_module");
				break;
			}
			puts("[init] module unloaded");
			if (round == 2)
				break;
			puts("[init] reloading /rpp.ko");
			lseek(fd, 0, SEEK_SET);
			if (syscall(SYS_finit_module, fd, params, 0)) {
				perror("[init] finit_module (reload)");
				break;
			}
			puts("[init] module reloaded");
			sleep(1);
		}
	}
	puts("[init] done, powering off");
	sync();
	reboot(RB_POWER_OFF);
	for (;;) pause();
}
