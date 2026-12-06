CC ?= gcc
AR ?= ar
CFLAGS ?= -Wall -Wextra -O2 -fPIC

PREFIX ?= /usr/local
OBJS := librpp.o rpp_runtime.o rpp_llm.o

all: librpp.a librpp.so

librpp.o: librpp.c rpp.h ../driver/rpp_uapi.h
	$(CC) $(CFLAGS) -c -o $@ librpp.c

rpp_runtime.o: rpp_runtime.c rpp_runtime.h rpp.h
	$(CC) $(CFLAGS) -c -o $@ rpp_runtime.c

rpp_llm.o: rpp_llm.c rpp_llm.h rpp_runtime.h rpp.h
	$(CC) $(CFLAGS) -c -o $@ rpp_llm.c

librpp.a: $(OBJS)
	$(AR) rcs $@ $(OBJS)

librpp.so: $(OBJS)
	$(CC) -shared -o $@ $(OBJS)

install: all
	install -d $(DESTDIR)$(PREFIX)/include $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/lib/pkgconfig
	install -m 644 rpp.h $(DESTDIR)$(PREFIX)/include/rpp.h
	install -m 644 rpp_runtime.h $(DESTDIR)$(PREFIX)/include/rpp_runtime.h
	install -m 644 rpp_llm.h $(DESTDIR)$(PREFIX)/include/rpp_llm.h
	install -m 644 librpp.a $(DESTDIR)$(PREFIX)/lib/librpp.a
	install -m 755 librpp.so $(DESTDIR)$(PREFIX)/lib/librpp.so
	install -m 644 rpp.pc $(DESTDIR)$(PREFIX)/lib/pkgconfig/rpp.pc

clean:
	rm -f $(OBJS) librpp.a librpp.so
