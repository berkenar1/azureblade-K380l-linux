# AzureBlade K-Series AI Accelerator — Linux Driver & Bringup

This repository contains the reverse-engineered specifications, open-source Linux kernel driver (`rpp.ko`), and diagnostic tools for the **AzurEngine / AzureBlade K-series AI Acceleration Module** (PCI ID `1F2E:00C1`, Lenovo ThinkBook Subsystem `17AA:3801`).

---

## 1. Architecture Overview

* **PCIe Identity**: `1F2E:00C1` (Subsystem: `17AA:3801`)
* **BAR 0**: 128 MB (prefetchable, device memory / SRAM / ICCM)
* **BAR 2**: 2 MB (non-prefetchable, Synopsys DesignWare eDMA v0 unrolled engine)
* **BAR 4**: 4 MB (non-prefetchable, MPU / Mailbox / Control window)
* **On-Chip MPU**: 64-bit RISC-V core executing firmware loaded into ICCM space (`0x1010100000`).
* **DMA Engine**: Synopsys DesignWare eDMA with 24-byte Linked-List descriptors (6 DWORDs).
* **Mailbox / Firmware Handshake**:
  - Check liveness at `0x101004fffc` (returns `0x0000ABCD` when ready).
  - Stream `config.bin` to `0x101004fd00`.
  - Stream `firmware.bin` to `0x1010100000`.
  - Trigger MPU boot by writing `0x0000BEEF` to `0x101004fffc`.
  - Poll for status `0x0000ABCD`.

Detailed reverse-engineered specifications and register maps are documented in [`HARDWARE_INTERFACE.md`](HARDWARE_INTERFACE.md).

---

## 2. Directory Structure

* [`driver/`](driver/): Linux kernel driver source code
  - [`rpp_drv.h`](driver/rpp_drv.h): Core header, hardware definitions, IOCTL ABI, and structs
  - [`rpp_main.c`](driver/rpp_main.c): PCI driver registration, BAR probing, and lifecycle
  - [`rpp_edma.c`](driver/rpp_edma.c): Synopsys DesignWare eDMA engine and MPU transfer primitive (`rpp_mpu_xfer`)
  - [`rpp_firmware.c`](driver/rpp_firmware.c): Blob parser, firmware streaming, and MPU handshake
  - [`rpp_cdev.c`](driver/rpp_cdev.c): Character device `/dev/rpp0` implementing `mmap` and IOCTL interface
  - [`Makefile`](driver/Makefile): Kernel module build file
* [`tools/`](tools/): Userspace bringup and testing utility
  - [`rpp_test.c`](tools/rpp_test.c): Verifies driver responsiveness, queries hardware parameters, tests BAR0 mmap, and checks MPU status
* [`extracted/`](extracted/): Shipped Windows driver files (`rpp_drv_win.sys`, `firmware.bin`, `config.bin`)
* [`decomp/`](decomp/): Complete Ghidra decompilation and disassembly notes
* [`install_firmware.sh`](install_firmware.sh): Copies firmware blobs to `/lib/firmware/rpp/`
* [`load_driver.sh`](load_driver.sh): Automated build, install, module insertion, and verification script

---

## 3. Quick Start / Loading the Driver

### Prerequisites
* Linux kernel headers installed (e.g. `linux-headers` or `linux-omarchy-headers`)
* `build-essential` or `base-devel` (`gcc`, `make`)

### Step 1: Install Firmware Blobs
The driver loads `rpp/firmware.bin` and `rpp/config.bin` via the standard kernel firmware subsystem:
```bash
./install_firmware.sh
```

### Step 2: Build Kernel Driver and Tools
```bash
make -C driver
make -C tools
```

### Step 3: Load Driver and Verify
Run the automated loader:
```bash
./load_driver.sh
```

Or manually:
```bash
sudo insmod driver/rpp.ko
sudo chmod 666 /dev/rpp0
./tools/rpp_test
```

---

## 4. Userspace Interface (`/dev/rpp0`)

The driver creates character device `/dev/rpp0`. Applications can interact with it via:
* **`mmap()`**: Directly map BAR 0 (128 MB SRAM) into process address space for zero-copy memory buffers.
* **`RPP_IOCTL_GET_HW_PARAM`** (`0x226408`): Retrieve device information, link status, BAR sizes, and MPU firmware version.
* **`RPP_IOCTL_MAP_BAR` / `RPP_IOCTL_UNMAP_BAR`** (`0x226404` / `0x22640c`): Query physical addresses and map BARs.
* **`RPP_IOCTL_DMA_WRITE` / `RPP_IOCTL_DMA_READ`** (`0x22e45e` / `0x22e462`): Perform high-speed bulk DMA transfers between host RAM and on-chip accelerator memory.
