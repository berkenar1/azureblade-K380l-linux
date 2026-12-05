# SPDX-License-Identifier: GPL-2.0-only

obj-m += rpp.o
rpp-y := rpp_main.o rpp_edma.o rpp_firmware.o rpp_cdev.o rpp_blob.o rpp_mpu.o rpp_sim.o

KDIR ?= /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

install: all
	$(MAKE) -C $(KDIR) M=$(PWD) modules_install
	depmod -a

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
