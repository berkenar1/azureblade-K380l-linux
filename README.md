# AzureBlade K-Series AI Accelerator — Linux Driver & Bringup

This repository contains reverse-engineered specifications, an open-source Linux kernel driver (`rpp.ko`), user diagnostics, standalone firmware verifiers, and an automated QEMU/KVM test harness for the **AzurEngine / AzureBlade K-series AI Acceleration Module** (PCI family `1F2E:00A1`, `1F2E:00B1`, `1F2E:00C1`, Lenovo ThinkBook Subsystem `17AA:3801`).

---

## 1. Architecture Overview

* **PCIe Identity**: Accepted device IDs: `1F2E:00A1`, `1F2E:00B1`, `1F2E:00C1`, and prototype `16C3:ABCD`. Subsystem: `17AA:3801` (Lenovo). Explicitly rejects `1F2E:00D1`.
* **Memory & Register Windows (BAR Layout)**:
  * **BAR 0**: 128 MB (64-bit prefetchable, accelerator DDR / SRAM / ICCM window).
  * **BAR 2**: 2 MB (64-bit non-prefetchable, Small-BAR aperture).
  * **BAR 4**: 4 MB (64-bit non-prefetchable, MPU / Control window covering `0x7000000..0x7400000`).
  * **eDMA Register Base**: On this hardware ("Small-BAR" configuration where slot 1 length is 2 MB), the Synopsys DW eDMA unrolled register block resides at **`BAR 4 + 0x380000`** (DBI base), *not* at BAR 2 base.
* **On-Chip MPU**: 64-bit RISC-V core (**RV64IMC + Zicsr**, machine mode) executing firmware loaded into ICCM space (`0x1010100000`).
* **DMA Engine**: Synopsys DesignWare eDMA v0 unrolled engine with 4 write and 4 read channels.
  * Direct single-block register transfers (`CH_CONTROL1`, `TRANSFER_SIZE`, `SAR`, `DAR`, plus doorbell trigger).
  * Supports 24-byte (6 DWORD) linked-list descriptors for scatter-gather transfers.
* **Firmware Handshake & Mailbox**:
  * Check liveness at device address `0x101004fffc` (returns `0x0000ABCD` when already loaded and ready).
  * Stream `config.bin` payload records to `0x101004fd00` (version 4 / 3 validated, backward CRC32 verified).
  * Stream `firmware.bin` payload to ICCM at `0x1010100000`.
  * Trigger MPU boot by writing `0x0000BEEF` to mailbox `0x101004fffc`.
  * Poll `0x101004fffc` until it reports `0x0000ABCD`. The driver polls at 10 ms intervals and prints `(i+1)*10` ms; this is a nominal lower bound (sleep count only), not measured elapsed time (true boot time is longer).

Detailed reverse-engineered register maps, decompilation notes, and protocol analysis are in [`HARDWARE_INTERFACE.md`](HARDWARE_INTERFACE.md).

---

## 2. Directory Structure

```text
├── driver/                 # Out-of-tree Linux kernel driver (rpp.ko)
│   ├── rpp_drv.h           # Core header, register definitions, hardware context
│   ├── rpp_uapi.h          # Shared userspace ABI (IOCTLs, data structs, static asserts)
│   ├── rpp_main.c          # PCI driver registration, BAR probing, power management, params
│   ├── rpp_edma.c          # Synopsys DesignWare eDMA unrolled engine & rpp_mpu_xfer
│   ├── rpp_firmware.c      # Firmware & config streaming, liveness check, handshake
│   ├── rpp_blob.c / .h     # Blob format parser (0x0000CACC), backward CRC table, DMA plan
│   ├── rpp_mpu.c           # MPU mailbox protocol (power/freq), MSI ISRs, message FIFO, eventfd
│   ├── rpp_cdev.c          # /dev/rppN character device, IOCTL dispatcher, revocable mmap
│   ├── rpp_sim.c           # Software-simulated card (faux_device) for hardware-free testing
│   └── Makefile            # Kernel module build definition
├── tools/                  # Userspace bringup and testing utilities
│   ├── rpp_test.c          # Hardware query, eDMA round-trip test (4B/4K/1M), BAR0 cross-check
│   ├── rpp_ioctl_test.c    # Edge-case test suite for all 14 IOCTLs, zero-copy DMA, eventfd
│   ├── test_blob.c         # Standalone userspace validator for rpp_blob.c against blobs
│   ├── blob_plan.py        # Python script extracting CRC table from .sys and dumping DMA plan
│   └── Makefile            # Tools build definition
├── vm/                     # Automated QEMU/KVM virtual machine test harness
│   ├── test.sh             # Main automated test runner (plain QEMU or --card VFIO passthrough)
│   ├── sim_test.sh         # Hardware-free VM runner testing rpp.ko sim=1
│   ├── init.c              # Minimal guest init process parsing rpp_params= and running tests
│   ├── sim_init.c          # Guest init process for simulated card testing
│   ├── build_initramfs.sh  # Packs rootfs, rpp.ko, firmware, and test tools into cpio.gz
│   ├── run_vm.sh           # Interactive QEMU VM runner with VFIO card passthrough
│   └── logs/               # Timestamped guest serial execution logs & crash traces
├── extracted/              # Extracted Windows driver files (from yalc037fft930gh0.exe)
│   └── code$GetExtractPath$/Source/
│       ├── rpp_drv_win.sys # Shipped Windows KMDF 1.15 driver
│       ├── firmware.bin    # RISC-V MPU binary image (0x0000CACC blob format)
│       ├── config.bin      # Device configuration parameters
│       ├── rpp_drv_win.inf # Windows setup information
│       └── rpp_drv_win.cat # Authenticode catalog
├── decomp/                 # Ghidra decompilation notes and exports
│   ├── DecompileAll.java   # Headless Ghidra script exporting all 277 functions
│   ├── all_decompiled.c    # Complete decompiled output of rpp_drv_win.sys
│   ├── ioctl_dispatch_14001dab0.c # WDF IOCTL dispatcher switch
│   ├── 0x14000c348.c       # Firmware loading and validation routine
│   ├── 0x140022d60.c       # BAR assignment and Small-BAR detection
│   └── 0x14002288c.c       # Device ID validation logic
├── install_firmware.sh     # Installs firmware.bin & config.bin to /lib/firmware/rpp/
├── load_driver.sh          # Build, install, insert module, and run verification
├── yalc037fft930gh0.exe    # Original vendor Windows installer executable (Inno Setup)
└── HARDWARE_INTERFACE.md   # Comprehensive reverse-engineered hardware reference
```

---

## 3. Kernel Module Parameters

The driver exposes several module parameters for debugging, crash bisection, and simulation:

| Parameter | Type | Default | Description |
|---|---|---|---|
| `sim` | `bool` | `0` | **Software card mode**: Bypasses PCIe hardware completely and registers a simulated card via `faux_device`. Useful for ioctl and memory subsystem testing on systems without the accelerator. |
| `stage` | `uint` | `2` | **Bring-up depth**: `0` = Map BARs only; `1` = Map BARs + init eDMA/iATU; `2` = Full bringup including firmware load. Logs with `KERN_EMERG` at each step to bisect bus hangs. |
| `mpu_cmds` | `uint` | `0` | **MPU mailbox commands**: Bitmask (`bit 0` = power state `0xabcd4405`, `bit 1` = frequency `0xabcd4406`). **Default is 0 (disabled)**: unaccepted voltage/frequency transitions can drop the chip off the PCIe bus. On 2026-10-24 a run that sent these commands ended in a host freeze / unplanned reboot; no MCE, AER, or panic evidence was retained, so the mechanism is unconfirmed and the path stays opt-in. |
| `msi_vecs` | `uint` | `1` | **MSI vector count**: `1` = eDMA only; `16` = eDMA + vector 1 (MPU message queue) + vector 10 (MPU notifications). |
| `workmode` | `uint` | `0xffffffff` | **WorkingModeConfig override**: Values `0`–`3` override the low nibble of the config record's mode selector (mirrors Windows registry `HKLM\...\Rpp\Parameters\WorkingModeConfig`). |

Example usage:
```bash
# Safe bringup with simulated device
sudo insmod driver/rpp.ko sim=1

# Hardware bringup enabling multi-MSI vectors
sudo insmod driver/rpp.ko msi_vecs=16
```

---

## 4. Userspace Interface (`/dev/rpp0`)

User applications communicate with the driver through `/dev/rppN` via standard file operations and IOCTLs defined in [`driver/rpp_uapi.h`](driver/rpp_uapi.h).

### Memory Mapping (`mmap`)
BARs can be mapped directly into process virtual memory using `mmap()`:
* **BAR Slot Selection**: The target BAR is encoded in the file offset via `offset = slot << RPP_MMAP_SLOT_SHIFT` (`slot << 29`):
  * `offset = 0x00000000` (Slot 0): **BAR 0** (128 MB Accelerator SRAM/DDR)
  * `offset = 0x20000000` (Slot 1): **BAR 2** (2 MB Aperture)
  * `offset = 0x40000000` (Slot 2): **BAR 4** (4 MB Control/eDMA Aperture)
* Mappings are tracked and automatically revoked on device removal or driver unload.

### IOCTL Command Reference

All 14 Windows KMDF IOCTLs have direct counterparts in the Linux driver:

| IOCTL Constant | Command Code | Struct / Arguments | Description |
|---|---|---|---|
| `RPP_IOCTL_PING` | `_IO(0x22, 0x00)` | *None* | Connection liveness test. |
| `RPP_IOCTL_MAP_BAR` | `_IOWR(0x22, 0x01)` | `struct rpp_bar_map` | Query physical address and length for BAR slot 0, 1, or 2. |
| `RPP_IOCTL_GET_HW_PARAM` | `_IOWR(0x22, 0x02)` | `struct rpp_hw_params` | Query hardware parameters by `subcmd`: `1` = BDF string, `2` = Small-BAR flag, `4` = BAR sizes, `5` = MPU firmware version block, `6` = Power state, `7` = Frequency state, `8` = PCIe link status / ready flags. |
| `RPP_IOCTL_UNMAP_BAR` | `_IOWR(0x22, 0x03)` | `struct rpp_bar_map` | Unmap BAR slot. |
| `RPP_IOCTL_REG_EVENT` | `_IOW(0x22, 0x0a)` | `struct rpp_event_reg` | Register an `eventfd` handle: `index 0` = eDMA completion, `index 1` = MPU message received. |
| `RPP_IOCTL_UNREG_EVENT` | `_IOW(0x22, 0x0b)` | `struct rpp_event_reg` | Unregister an `eventfd` handle. |
| `RPP_IOCTL_GET_MSG` | `_IOR(0x22, 0x0e)` | `struct rpp_msg` | Dequeue an MPU message from the ISR message FIFO (vector 1). |
| `RPP_IOCTL_DMA_WRITE_ZC` | `_IOW(0x22, 0x0f)` | `struct rpp_dma_xfer` | High-speed zero-copy DMA write (host to device) using pinned user pages (`pin_user_pages_fast`). |
| `RPP_IOCTL_DMA_READ_ZC` | `_IOW(0x22, 0x10)` | `struct rpp_dma_xfer` | High-speed zero-copy DMA read (device to host) using pinned user pages. |
| `RPP_IOCTL_SET_PARAM` | `_IOW(0x22, 0x14)` | `struct rpp_set_param` | Set runtime parameters via selector: `0x10000` (power state 0/1), `0x20000` (frequency selector), `0x30000` (idle allowance). |
| `RPP_IOCTL_RELEASE` | `_IO(0x22, 0x15)` | *None* | Release device worker mode / resources. |
| `RPP_IOCTL_ACQUIRE` | `_IO(0x22, 0x16)` | *None* | Acquire device worker mode. |
| `RPP_IOCTL_DMA_WRITE` | `_IOW(0x22, 0x17)` | `struct rpp_dma_xfer` | Bounce-buffer DMA transfer from host memory to accelerator device memory. |
| `RPP_IOCTL_DMA_READ` | `_IOWR(0x22, 0x18)` | `struct rpp_dma_xfer` | Bounce-buffer DMA transfer from accelerator device memory to host memory. |

---

## 5. Build & Testing Workflows

### Prerequisites
* Linux kernel headers (`linux-headers`, `linux-omarchy-headers`, etc.)
* GCC, Make, Python 3
* Optional for VM testing: `qemu-system-x86_64`, `cpio`, `gzip`

### Option A: Hardware-Free Simulated Testing (Fastest & Safest)
Test the entire driver stack, ioctl layer, memory pinning, and MPU queues without physical hardware:
```bash
./vm/sim_test.sh
```
This builds `rpp.ko`, generates a scratch initramfs, boots a local KVM guest with `sim=1`, and runs [`tools/rpp_ioctl_test`](tools/rpp_ioctl_test.c) and [`tools/rpp_test`](tools/rpp_test.c).

### Option B: Isolated VM Testing with Hardware Passthrough
For low-level bring-up, test inside QEMU with VFIO PCIe passthrough. VFIO/IOMMU confines device DMA to guest-assigned addresses and remaps interrupts, but it does not guarantee the host survives a device fault: a 2026-10-24 passthrough run still ended in a host freeze. Treat card runs as risky.
```bash
sudo ./vm/test.sh --card
```
`vm/test.sh` automatically unbinds `0000:04:00.0` from host drivers, binds it to `vfio-pci`, boots the guest with console output fsync'd line-by-line to `vm/logs/`, and runs the test suite.

### Option C: Standalone Firmware Blob Validation
Validate blob CRC tables and parser boundary checks on the host without loading the kernel module:
```bash
make -C tools
./tools/test_blob extracted/code\$GetExtractPath\$/Source/firmware.bin extracted/code\$GetExtractPath\$/Source/config.bin
```

### Option D: Host Native Driver Loading
If running directly on the hardware host:
```bash
# 1. Install firmware binaries to /lib/firmware/rpp/
./install_firmware.sh

# 2. Build driver and tools
make -C driver
make -C tools

# 3. Load driver and run verification
./load_driver.sh
```
Or manually:
```bash
sudo insmod driver/rpp.ko
sudo chmod 666 /dev/rpp0
./tools/rpp_test
./tools/rpp_ioctl_test
```
