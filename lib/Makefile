CC ?= gcc
AR ?= ar
CFLAGS ?= -Wall -Wextra -O2 -fPIC

all: librpp.a librpp.so

librpp.o: librpp.c rpp.h ../driver/rpp_uapi.h
	$(CC) $(CFLAGS) -c -o $@ librpp.c

librpp.a: librpp.o
	$(AR) rcs $@ $<

librpp.so: librpp.o
	$(CC) -shared -o $@ $<

clean:
	rm -f librpp.o librpp.a librpp.so
