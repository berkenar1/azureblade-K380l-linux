CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

all: rpp_test

rpp_test: rpp_test.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f rpp_test
