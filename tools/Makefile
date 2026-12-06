CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

all: rpp_test test_blob rpp_ioctl_test rpp_queues rpp_exec rpp_cli

rpp_test: rpp_test.c
	$(CC) $(CFLAGS) -o $@ $<

rpp_ioctl_test: rpp_ioctl_test.c
	$(CC) $(CFLAGS) -o $@ $<

rpp_queues: rpp_queues.c ../lib/librpp.c ../lib/rpp.h
	$(CC) $(CFLAGS) -o $@ rpp_queues.c ../lib/librpp.c

rpp_exec: rpp_exec.c ../lib/librpp.c ../lib/rpp.h
	$(CC) $(CFLAGS) -o $@ rpp_exec.c ../lib/librpp.c

rpp_cli: rpp_cli.c ../lib/librpp.c ../lib/rpp_runtime.c ../lib/rpp_llm.c ../lib/rpp.h ../lib/rpp_runtime.h ../lib/rpp_llm.h
	$(CC) $(CFLAGS) -o $@ rpp_cli.c ../lib/librpp.c ../lib/rpp_runtime.c ../lib/rpp_llm.c

test_blob: test_blob.c ../driver/rpp_blob.c ../driver/rpp_blob.h
	$(CC) $(CFLAGS) -o $@ test_blob.c ../driver/rpp_blob.c

clean:
	rm -f rpp_test test_blob rpp_ioctl_test rpp_queues rpp_exec rpp_cli
