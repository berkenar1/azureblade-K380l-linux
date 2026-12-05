CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

all: rpp_test test_blob rpp_ioctl_test rpp_queues rpp_exec

rpp_test: rpp_test.c
	$(CC) $(CFLAGS) -o $@ $<

rpp_ioctl_test: rpp_ioctl_test.c
	$(CC) $(CFLAGS) -o $@ $<

rpp_queues: rpp_queues.c
	$(CC) $(CFLAGS) -o $@ $<

rpp_exec: rpp_exec.c
	$(CC) $(CFLAGS) -o $@ $<

test_blob: test_blob.c ../driver/rpp_blob.c ../driver/rpp_blob.h
	$(CC) $(CFLAGS) -o $@ test_blob.c ../driver/rpp_blob.c

clean:
	rm -f rpp_test test_blob rpp_ioctl_test rpp_queues rpp_exec
