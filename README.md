# AzureBlade K-Series AI Accelerator — Linux Driver & Bringup

This repository contains reverse-engineered specifications, an open-source Linux kernel driver (`rpp.ko`), user diagnostics, standalone firmware verifiers, and an automated QEMU/KVM test harness for the **AzurEngine / AzureBlade K-series AI Acceleration Module** (PCI family `1F2E:00A1`, `1F2E:00B1`, `1F2E:00C1`, Lenovo ThinkBook Subsystem `17AA:3801`).

---

## 1. Architecture Overview

* **PCIe Identity**: Accepted device IDs: `1F2E:00A1`, `1F2E:00B1`, `1F2E:00C1`, and prototype `16C3:ABCD`. Subsystem: `17AA:3801` (Lenovo). Explicitly rejects `1F2E:00D1`.
* **Memory & Register Windows (BAR Layout)**:
  * **BAR 0**: 128 MB (64-bit prefetchable, accelerator LPDDR memory window @ dev addr `0`).
  * **BAR 2**: 2 MB (64-bit non-prefetchable, Small-BAR aperture mapping `0x10_0200_0000..0x10_021F_FFFF`; **10-queue Hardware Scheduler** resides at **`BAR 2 + 0x80000`** / `0x10_0208_0000`).
  * **BAR 4**: 4 MB (64-bit non-prefetchable, DBI/Control window covering `0x10_0700_0000..0x10_073F_FFFF`).
  * **eDMA Register Base**: On Small-BAR hardware (slot 1 length = 2 MB), the Synopsys DW eDMA unrolled register block resides at **`BAR 4 + 0x380000`** (DBI base), *not* at BAR 2 base.
* **On-Chip MPU**: 32-bit RISC-V core (**RV32IMC + Zicsr**, machine mode) executing `firmware.bin` loaded into ICCM (`0x10_1010_0000`) for board management, 4-channel LPDDR init, CRG clocks, DVFS, PVT monitoring, watchdog, and hang detection.
* **DMA Engine**: Synopsys DesignWare eDMA v0 unrolled engine with 4 write and 4 read channels, hybrid MSI/polling completion (auto-switches to zero-CPU IRQ completion once MSI vector 0 delivers an interrupt; falls back to ~10 µs polling under VFIO), and P1/P2 buffer quarantine + dead-device (`0xffffffff`) containment.
* **Hardware Scheduler & Multi-Queue Execution**:
  * 10 hardware queues (`0..9`) at `BAR2 + 0x80000`. Host submits 192-byte (`0xC0`) master `sche_desc` descriptors on Queue 1 (`Q_HEAD_BASE`/`Q_TAIL`/`Q_START` + `Q_UPDATE`), which dispatch sub-queues `2..9` via `0xfff1c105` 3-register-write micro-commands and latch completion at `COMP_STATUS`/`COMP_PAYLOAD_OFF` (acked via `COMP_ACK`).
* **Firmware Handshake & Power/DVFS Mailbox**:
  * Check liveness at `0x10_1004_FFFC` (`0xFEEB` = bootloader ready, `0xABCD` = online).
  * Stream `config.bin` (`0x10_1004_FD00`) and `firmware.bin` (`0x10_1010_0000`), write `0xBEEF` to `0x10_1004_FFFC`, poll for `0xABCD`.
  * Opcode 5 (`0xabcd4405`): `0` = active/wake (clocks ON), `1` = low-power/sleep (clocks OFF). Opcode 6 (`0xabcd4406`): DVFS/frequency (requires active state `0`).

Detailed reverse-engineered register maps, 5 verified hardware/runtime state machines (§21), and the compiled RPP graph TLV container ABI (§22) are in [`HARDWARE_INTERFACE.md`](HARDWARE_INTERFACE.md).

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
│   ├── dkms.conf           # DKMS configuration (auto-detects Clang/LLVM kernels)
│   └── Makefile            # Kernel module build & install targets
├── lib/                    # Userspace C runtime library (librpp.a / librpp.so / rpp.pc)
│   ├── rpp.h               # Public API: device, power/freq, DMA, scheduler, rpp_ring, TLV graph, arena
│   ├── librpp.c            # Implementation wrapping /dev/rppN + BAR2 scheduler ABI
│   ├── rpp.pc              # pkg-config descriptor (pkg-config --cflags --libs rpp)
│   └── Makefile            # Static/shared library build & install
├── python/                 # Zero-dependency Python ctypes binding over librpp.so
│   └── rpp.py              # RppDevice, RppGraph, RppRing, RppArena, pack_tlv_section
├── tools/                  # Userspace bringup, scheduler, and testing utilities
│   ├── rpp_cli.c           # Unified CLI: info, power, freq, memtest (8 GiB + MB/s), bench, run
│   ├── rpp_test.c          # Hardware query, eDMA round-trip (4B/4K/1M), BAR0, power, ZC DMA
│   ├── rpp_ioctl_test.c    # Edge-case & fault-recovery suite (154 cases in sim_test.sh)
│   ├── rpp_queues.c        # Live BAR2 10-queue scheduler + SoC CORE_BUSY/CDMA_IDLE inspector
│   ├── rpp_exec.c          # Queue 1 master sche_desc, Q1->Q2, --tlv-test, --graph runner
│   ├── test_blob.c         # Standalone userspace validator for rpp_blob.c against blobs
│   └── Makefile            # Tools build definition
├── udev/                   # udev rules for non-root /dev/rpp* access
│   └── 99-rpp.rules        # Grants 'render' group 0660 access to /dev/rpp[0-9]*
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
| `mpu_cmds` | `uint` | `7` | **MPU mailbox commands**: Bitmask (`bit 0` = power `0xabcd4405` [`0`=active, `1`=sleep], `bit 1` = frequency `0xabcd4406`, `bit 2` = MPU ISR enable `0xabcd4000` @ `cmd_base+0x64`). Default `7` (all enabled); pass `mpu_cmds=0` for minimal bringup. |
| `msi_vecs` | `uint` | `16` | **MSI vector count**: Requests up to `16` vectors (0 = eDMA, 1 = MPU/completion message queue, 10 = PVT notifications) and automatically falls back to `1` if the platform provides fewer. |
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

### Option A: Hardware-Free Simulated Testing (154/154 Cases)
Test the entire driver stack, ioctl layer, memory pinning, MPU mailbox, and fault containment without physical hardware (add `LLVM=1` on Clang-built kernels such as CachyOS):
```bash
LLVM=1 ./vm/sim_test.sh
```
This builds `rpp.ko` (`W=1`, zero warnings), boots a KVM guest with `sim=1`, and runs [`tools/rpp_ioctl_test`](tools/rpp_ioctl_test.c) and [`tools/rpp_test`](tools/rpp_test.c) in both mailbox-off (`mpu_cmds=0`) and default (`mpu_cmds=7`) rounds.

### Option B: Isolated VM Testing with Hardware Passthrough
Verify the full stack on real silicon inside an IOMMU-isolated QEMU guest (runs `rpp_test`, `rpp_queues`, `rpp_exec --subq-test`, and unload/reload):
```bash
sudo LLVM=1 ./vm/test.sh --card
```
`vm/test.sh` binds `0000:04:00.0` to `vfio-pci`, fsyncs serial output line-by-line to `vm/logs/`, and verifies DMA, MPU power/DVFS, Queue 1 → Queue 2 hardware dispatch, and clean unload/reload.

### Option C: Building `librpp`, Python Binding & Userspace Tools
```bash
make -C lib      # produces lib/librpp.a and lib/librpp.so (sudo make -C lib install)
make -C tools    # produces rpp_cli, rpp_queues, rpp_exec, rpp_test, rpp_ioctl_test, test_blob
python3 python/rpp.py
./tools/rpp_exec --dry-run
```

### Option D: Host Native Installation (DKMS + udev)
```bash
# 1. Install firmware binaries to /lib/firmware/rpp/
sudo ./install_firmware.sh

# 2. Install udev rule for non-root /dev/rpp0 access ('render' group)
sudo cp udev/99-rpp.rules /etc/udev/rules.d/
sudo udevadm control --reload-rules && sudo udevadm trigger

# 3. Build & install kernel module (add LLVM=1 on Clang kernels)
make -C driver LLVM=1
sudo make -C driver LLVM=1 install
sudo modprobe rpp

# 4. Verify live queues & Q1 -> Q2 hardware dispatch
./tools/rpp_queues
./tools/rpp_exec --subq-test
```
