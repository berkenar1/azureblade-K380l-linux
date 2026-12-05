CC ?= gcc
AR ?= ar
CFLAGS ?= -Wall -Wextra -O2 -fPIC

PREFIX ?= /usr/local

all: librpp.a librpp.so

librpp.o: librpp.c rpp.h ../driver/rpp_uapi.h
	$(CC) $(CFLAGS) -c -o $@ librpp.c

librpp.a: librpp.o
	$(AR) rcs $@ $<

librpp.so: librpp.o
	$(CC) -shared -o $@ $<

install: all
	install -d $(DESTDIR)$(PREFIX)/include $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/lib/pkgconfig
	install -m 644 rpp.h $(DESTDIR)$(PREFIX)/include/rpp.h
	install -m 644 librpp.a $(DESTDIR)$(PREFIX)/lib/librpp.a
	install -m 755 librpp.so $(DESTDIR)$(PREFIX)/lib/librpp.so
	install -m 644 rpp.pc $(DESTDIR)$(PREFIX)/lib/pkgconfig/rpp.pc

clean:
	rm -f librpp.o librpp.a librpp.so
