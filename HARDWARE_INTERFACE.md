# AzureBlade K-series NPU — Driver Interface Notes (for Linux port)

Reverse-engineered from the Windows driver package `yalc037fft930gh0.exe`
(Lenovo-repackaged Inno Setup). All facts below are **observed** from the
shipped artifacts unless marked *(inferred)*. Nothing was executed.

## 1. Artifacts

| File | SHA-256 (driver) | What it is |
|------|------|------------|
| `rpp_drv_win.sys` | `2e96873c…f3d1` | KMDF 1.15 PCIe function driver, x86-64, 277 funcs |
| `rpp_drv_win.inf` | — | PnP install info |
| `firmware.bin` | — | RISC-V firmware image for the on-chip core (65080 B) |
| `config.bin` | — | Device config blob (1064 B) |
| `rpp_drv_win.cat` | — | Authenticode catalog |

Internal project name is **`rpp`** ("Reconfigurable Parallel Processor").
Source tree (from leftover debug paths):
`rpp_drv_win/driver/{Device,Queue,rpp_dev,rpp_mod,rpp_dma,rpp_hal_dma}.c`.
PDB: `rpp_drv_win.pdb`. Vendor: XDL Technologies Inc.

The shipped installer `yalc037fft930gh0.exe` is an Inno Setup self-extracting archive.
Unpacking via `innoextract yalc037fft930gh0.exe` outputs files into
`code$GetExtractPath$/Source/` (represented in this repository under `extracted/`).

## 2. PCIe identity

- **VID:DID = `1F2E:00C1`**, subsystem `17AA:3801` (Lenovo). This is the
  K-series; the probe accepts a whole **family**, not just `00C1`.
- The driver re-checks VID/DID at probe (`Rpp PCIe config incorrect deviceID…`).
  The accepted set (verified from `FUN_14002266c`, rpp_dev.c, which reads 0x100
  bytes of config space) is:
  ```
  accept if  (VEN == 0x16C3 && DEV == 0xABCD)          ; alt / prototype board
          OR (VEN == 0x1F2E && DEV in {0x00A1, 0x00B1, 0x00C1} && DEV != 0x00D1)
  ```
  (The device-ID test is `(DEV - 0xA1) & 0xFFCF == 0` → {A1,B1,C1,D1}, then D1
  excluded.) `00A1` is very likely the INF's commented "A-series"; `00D1` is
  explicitly rejected. A Linux match table must list `1F2E:00A1/00B1/00C1` and
  `16C3:ABCD`, not only `00C1`.
- MSI interrupts, `MessageNumberLimit = 16` (INF requests; 32 in a comment).
  Code also handles legacy INTx (`CmResourceTypeInterrupt INTx found`).
- Power: D3cold supported (`D3ColdSupported=0x12`), S0 idle / wake armed,
  modern-standby hints (`WdfDirectedPowerTransitionEnable`, `IdleInWorkingState`).
- Driver class `System`, KMDF 1.15, service name `Rpp`, demand-start.

## 3. BAR layout *(partially inferred)*

The driver maps multiple BARs via `RppMapHWResource` and distinguishes a
**"Small Bar"** vs **"Normal Bar"** configuration at runtime
(`Small Bar!!!!!` / `Normal Bar !!!!!!`). Each resource is logged as:

```
BAR: %d, BAR Base Address: 0x%x, Type: Memory, PhyAddress: 0x%x, Len: %x
```

- There is a dedicated **PCIe/eDMA register window** (logged as
  `before/after pcie dma regsiter addr`). The DMA controller is a
  **Synopsys DesignWare eDMA**-style block (separate read/write channels,
  linked-list descriptors, watermark/weight per channel — see §6).
- "Small Bar solution" path exists for when the device memory window is too
  small to map fully (`Unsupport address 0x%x at small bar solution`), i.e. a
  windowed/paged access mode. A Linux driver must handle both.

## 4. On-chip "MPU" (RISC-V core) + device address space

The accelerator contains a RISC-V core the driver calls the **MPU**.
Device (endpoint) addresses are 40-bit, formed as `0x10_00000000 | offset`:

| Device address | Meaning |
|---|---|
| `0x1010100000` | ICCM base — firmware code is copied here |
| `0x101004fd00`  | config region target (from `config.bin` header, see §5) |
| `0x101004fe00`  | MPU mailbox/status block (read as 0x40 bytes at firmware load) |
| `0x101004fffc`  | **handshake mailbox** — write `0xBEEF` to boot, poll for `0xABCD` ready (see §10.3) |
| `0x10100410c0`  | config-element target (written during the `0xCACC` config path) |
| `0x4ffd4` (`0x101004ffd4`), `0x26000` (`0x1010026000`) | MPU error-code / PC regs (read on timeout) |

Access to this space goes through the eDMA engine, not direct MMIO, via the
mailbox primitive **`rpp_mpu_xfer`** (`FUN_14000f3a0`):

```
rpp_mpu_xfer(dev, host_addr, dev_addr, size, direction, timeout)
  direction 0 = read from device, 1 = write to device
  - takes a per-direction mutex (read uses devext+0xE50, write +0xE20)
  - polls a ready status (FUN_140005a98) up to 99999 spins w/ KeDelayExecutionThread
  - performs the block copy via the eDMA (FUN_14000a348)
  - releases mutex
```

## 5. Blob format (firmware.bin and config.bin share it)

64-byte header, little-endian:

| Off | Size | Field | config.bin | firmware.bin |
|----|----|-------|-----------|--------------|
| 0x00 | 4 | **magic** `0x0000CACC` | ✓ | ✓ |
| 0x04 | 4 | CRC/hash (integrity; `damage(0x%x)` check) — bytes in file order; LE u32 is `0x3560E182` / `0x8BEE4A50` | 0x82E16035 | 0x504AEE8B |
| 0x08 | 4 | version/type | 0x58 | 1 |
| 0x0C | 4 | header size = `0x40` | ✓ | ✓ |
| 0x10 | 4 | target device addr (low) | 0x1004FD00 | 0x0000FCD8 |
| 0x14 | 4 | size/flags | | |
| 0x40 | … | payload | config records | **RISC-V code** (ICCM image) |

- Firmware payload starts with RISC-V instructions (`lui`, CSR writes) →
  loaded to ICCM `0x1010100000` (the address is also embedded in firmware.bin's
  own payload at offset 0x48: `00 00 10 10 10 00 00 00`), size-checked against ICCM space
  (`firmware.bin size … exceeds ICCM space`).
- `config.bin` is parsed as records and checked:
  `The firmware config version is not 0x3 … Not support` — **config version
  must be 0x3**. Also `config.bin size … exceeds control header 2 space`.
- Load sequence (`rpp_firmware_load`, `FUN_14000c348`): read MPU code version;
  old versions can't be reflashed (`old version mpu code … not support load`);
  if already loaded, skip (`firmware already loader.`); otherwise stream header
  + elements over the mailbox, each element signature-checked, then write/read
  `firmware_status` handshake until ready (or timeout).
- Files are read from the driver's own directory with `ZwCreateFile`
  (`rpp_get_firmware_path` uses `IoGetDriverDirectory`). On Linux this maps to
  `request_firmware("firmware.bin"/"config.bin")`.

## 6. eDMA engine = Synopsys DesignWare PCIe eDMA (CONFIRMED)

The register offsets touched by the HAL (`rpp_hal_dma.c`) match the standard
**DesignWare eDMA "unrolled" register map** exactly. This is important: the
mainline Linux kernel already has a driver for this IP at
`drivers/dma/dw-edma/` (`dw_edma`), which can likely be reused rather than
writing the DMA engine from scratch.

Register base = the PCIe/eDMA BAR window (`before/after pcie dma regsiter addr`).
Offsets verified from decompilation:

| Offset | Register (DW eDMA name) | Observed use |
|---|---|---|
| `0x08` | `DMA_CTRL` | wr chan count = bits[3:0], rd chan count = bits[19:16] (`FUN_140005a84`) |
| `0x0C` | `DMA_WRITE_ENGINE_EN` | write 1/0 to enable/disable write engine (`DmaSetOp`) |
| `0x2C` | `DMA_READ_ENGINE_EN` | write 1/0 to enable/disable read engine |
| `0x4C` | `DMA_WRITE_INT_STATUS` | done=bits[n], abort=bits[16+n] per channel (`DmaQueryIntSrc`) |
| `0x60/0x64` | `WRITE_DONE_IMWR_LOW/HIGH` | MSI target addr for write-done IRQ (`HalDmaInit`) |
| `0x68/0x6C` | `WRITE_ABORT_IMWR_LOW/HIGH` | MSI target addr for write-abort IRQ |
| `0x70 + n*2` | `WRITE_CHn_IMWR_DATA` (16-bit) | per-channel MSI data, write side |
| `0xA0` | `DMA_READ_INT_STATUS` | done/abort per channel, read side |
| `0xCC/0xD0` | `READ_DONE_IMWR_LOW/HIGH` | MSI target addr for read-done IRQ |
| `0xD4/0xD8` | `READ_ABORT_IMWR_LOW/HIGH` | MSI target addr for read-abort IRQ |
| `0xDC + n*2` | `READ_CHn_IMWR_DATA` (16-bit) | per-channel MSI data, read side |
| `0x200 + n*0x200` | write `CHn_CONTROL1`/status | channel done status = bits[6:5] (`FUN_140005a98`) |
| `0x300 + n*0x200` | read `CHn_CONTROL1`/status | channel done status = bits[6:5] |

`HalDmaInit` (`FUN_140006ca8`) sequence:
1. Disable both engines (`DMA_WRITE/READ_ENGINE_EN = 0`).
2. Read channel counts from `DMA_CTRL`.
3. Program done/abort IMWR MSI addresses (write + read).
4. Program per-channel IMWR MSI data for each active wr/rd channel.
5. Zero a 0x680-byte channel bookkeeping area.
6. Re-enable both engines.

Other details:
- **Linked-list descriptors**: per-channel `LLPhyAddr[]`/`LLVirAddr[]`,
  `MAX_LL_LEN`, element fields `FeedSize, LLElements, WaterMark, Recycle,
  Weight, ElementIdx`. Contiguous LL memory via `MmAllocateContiguousMemory`.
- Per-channel context block = **0x68 bytes**, array at
  `halctx + 0x108` (write) and `+ 0x108 + 0x340` (read), up to 8 channels each
  (`HalDmaState` = `FUN_140007140`). State field at +0x38 (value 4 = idle/done).
- `rpp_mpu_xfer` → `FUN_14000a348` (rpp_hal_pcie.c) → `FUN_140008cdc` submits a
  single-block descriptor `(dev, 0, direction, dev_addr, host_addr, size)`.
- Reset/flush op `DmaSetOp` (`FUN_1400060a8`) writes the engine-en reg and
  spin-waits up to 200 iterations for propagation.
- Transfer direction encoded `dirc`; single-block and scatter/ping-pong
  (`channel ping`/`channel pong`) modes exist.
- ISR path: `RppEvtInterruptIsr` → DPC `RppDmaDpc` → `HalDmaISR2`
  (`Resuming DMA transfer from non-fatal error…` on recoverable faults).

## 7. IOCTL interface (userspace API) — device type `FILE_DEVICE_UNKNOWN` (0x22)

Dispatcher: `EvtIoDeviceControl` = `FUN_14001dab0` (Queue.c). All METHOD_BUFFERED
except the two DMA ones (METHOD_OUT_DIRECT = user buffer mapped via MDL).
Sizes are the validated min input/output buffer lengths.

| IOCTL code | func | in/out min | handler | likely purpose *(inferred from size/handler)* |
|---|---|---|---|---|
| `0x226400` | 0x900 | — | (none) | no-op / open handshake (returns success) |
| `0x226404` | 0x901 | in≥0x28, out≥0x28 | `FUN_14001f058` | op taking 0x28 struct, returns 0x28 |
| `0x226408` | 0x902 | in≥0x88, out≥0x88 | `FUN_14001f914` | op taking 0x88 struct (large param block) |
| `0x22640c` | 0x903 | in≥0x28, out≥0x28 | `FUN_14001f440` | **unmap** a 0x901 BAR mapping only (`MmUnmapLockedPages` + `IoFreeMdl` on `+0x18`/`+0x20`); no register read/write |
| `0x226438` | 0x90e | out≥0x40 | `FUN_14001fbe0` | query → fills 0x40 struct (info/caps) |
| `0x22e428` | 0x90a | in≥0x10 | `FUN_140004018` | set param / power state (0x10 struct) |
| `0x22e42c` | 0x90b | in≥0x10 | `FUN_1400043ac` | set param / worker mode (0x10 struct) |
| `0x22e43c` | 0x90f | in≥0x40 | `FUN_140021938` | 0x40-byte command |
| `0x22e440` | 0x910 | in≥0x40 | `FUN_140021188` | 0x40-byte command |
| `0x22e450` | 0x914 | in≥0x88 | `FUN_14001fd1c` | 0x88 command block |
| `0x22e454` | 0x915 | — | `FUN_14001f59c` | simple action (no args) |
| `0x22e458` | 0x916 | — | `FUN_14001f778` | simple action (no args) |
| `0x22e45e` | 0x917 | in≥0x40, **OUT_DIRECT** | `FUN_14001ffac` | **DMA xfer** (user buf via MDL), 0x40 descriptor |
| `0x22e462` | 0x918 | in≥0x40, **OUT_DIRECT** | `FUN_140020898` | **DMA xfer** (user buf via MDL), 0x40 descriptor |

Notes:
- Before every IOCTL the driver records the caller's PID/SID and calls
  `RppUpgradeSidByProcessId` (`FUN_1400013f8`) — access/bookkeeping tied to the
  calling process; codes `0x22e454/0x22e450/0x226400` get a special flag.
- The two **OUT_DIRECT** IOCTLs (0x917/0x918) are the bulk host↔device DMA
  path. The 0x40-byte input descriptor carries
  `{mode, size, host_offset, host_addr, dev_offset, dev_addr, chan, mem_size}`
  (from the `H2D:`/`D2H:` log format) and the output MDL is the user data
  buffer locked for DMA.
- User-event / completion objects: the driver registers user-supplied event
  handles (`ObReferenceObjectByHandle`) indexed per-PID for async completion
  (`RppEvtUserMemoryMapAndDmaRead/Write`, `RppEvtUserFileDmaRead/Write`).

## 8. Device extension offsets seen (for struct mapping)

| devext offset | holds |
|---|---|
| +0xE20 | MPU write mutex |
| +0xE50 | MPU read mutex |
| +0xE8…+0x118 | MPU code-version / status block (0x40 bytes read from device) |
| +0x128 | pointer to MPU register/HAL context |
| +0xDC0.. | DMA enabler/transaction handles (7 channels created) |
| +0xF78 | flags; bit0 = device/firmware ready gate |

## 9. Suggested Linux driver shape *(design, not observed)*

1. PCI driver matching the family `1F2E:00A1/00B1/00C1` + `16C3:ABCD` (see §2);
   `pci_enable_device`, `pci_request_regions`,
   map BARs (handle small-BAR windowed mode), `pci_alloc_irq_vectors` for MSI.
2. At probe: verify link, map eDMA register window, discover rd/wr channels,
   allocate contiguous LL descriptor memory, program MSI addr/data.
3. `request_firmware` for `firmware.bin`/`config.bin`; validate magic
   `0x0000CACC`, CRC, config version 0x3; stream to ICCM/mailbox via eDMA using
   the `rpp_mpu_xfer` handshake; poll firmware_status.
4. Expose a chardev (`/dev/rpp0`) with an ioctl set mirroring §7, or a cleaner
   custom ABI; implement the H2D/D2H bulk path with `dma_map_sg` + the eDMA
   linked-list, completion via MSI→threaded IRQ.
5. Power management via runtime PM (D3cold).

## 10. Completed Findings (Decompilation Results)

### 10.1 Linked-List Descriptor Format (24 bytes / 6 dwords)
Each descriptor element in the Synopsys DW eDMA engine is 24 bytes (function `FUN_140005e4c`):
- `+0x00`: **Control Word** (`uint32`)
  - Bit 0: Cycle bit (`CB`)
  - Bit 2: Link bit (1 = Link element pointing to next descriptor page, 0 = data transfer)
  - Bits 3..4: Interrupt Enable (`LIE` / `RIE` / Transfer Complete interrupt)
- `+0x04`: **Transfer Size** (`uint32` bytes, max `0x04000000` = 64 MiB)
- `+0x08`: **Source Address Low** (`uint32`, SAR low)
- `+0x0C`: **Source Address High** (`uint32`, SAR high)
- `+0x10`: **Destination Address Low** (`uint32`, DAR low)
- `+0x14`: **Destination Address High** (`uint32`, DAR high)

### 10.2 Channel Register Map (BAR 2)
Base window: BAR 2 (`0x200000` = 2 MiB window).
- Channel spacing: `0x200` bytes per channel.
- Write channels: `0x200 + n * 0x200`
- Read channels: `0x300 + n * 0x200`
- Register offsets within channel block:
  - `+0x08`: `CHn_CONTROL1`
  - `+0x0C`: `CHn_LLP_LOW` (physical address of descriptor list)
  - `+0x10`: `CHn_LLP_HIGH`
  - `+0x14`: `CHn_SAR_LOW`
  - `+0x18`: `CHn_SAR_HIGH`
  - `+0x1C`: `CHn_DAR_LOW`
  - `+0x20`: `CHn_DAR_HIGH`
- Engine Doorbells:
  - Write Engine Doorbell: `BAR2 + 0x10` (`channel & 7 | (abort << 31)`)
  - Read Engine Doorbell: `BAR2 + 0x30` (`channel & 7 | (abort << 31)`)
- Engine Enables:
  - Write Engine Enable: `BAR2 + 0x0C` (1 to enable)
  - Read Engine Enable: `BAR2 + 0x2C` (1 to enable)

### 10.3 MPU Firmware Loading & Handshake Protocol
Sequence in `FUN_14000c348`:
1. Check if MPU firmware is already running:
   Read 4 bytes from mailbox register `0x101004fffc`. If `status == 0x0000ABCD`, firmware is already loaded; skip loading.
2. If not running:
   - Stream `config.bin` payload to `0x101004fd00` (length 0x40 or 0x100).
   - Stream `firmware.bin` payload (RISC-V code) to ICCM at `0x1010100000`.
   - Write boot trigger `0x0000BEEF` to `0x101004fffc` (write direction = 1).
   - Poll `0x101004fffc` up to 100 iterations (~10 ms interval).
   - When register returns `0x0000ABCD`, firmware boot is complete and ready.
   - If timeout occurs, read MPU program counter at `0x1010026000` and error code at `0x101004ffd4` for diagnostics.

### 10.4 IOCTL Data Structures
- **0x28 Struct** (`struct rpp_bar_map`, used by `0x226404` MAP_BAR and `0x22640c` UNMAP_BAR):
  ```c
  struct rpp_bar_map {
      uint8_t  status;       /* +0x00: bit 0 = mapped */
      uint8_t  bar_index;    /* +0x01: 0, 1, or 2 */
      uint16_t reserved;     /* +0x02 */
      uint32_t length;       /* +0x04: BAR size in bytes */
      uint64_t phys_addr;    /* +0x08: BAR physical address */
      uint64_t kern_va;      /* +0x10: Kernel mapped virtual address */
      uint64_t user_va;      /* +0x18: User mapped virtual address */
      uint64_t mdl_handle;   /* +0x20: OS handle */
  }; /* sizeof = 0x28 (40 bytes) */
  ```

- **0x88 Struct** (`struct rpp_hw_params`, used by `0x226408` GET_HW_PARAM):
  ```c
  struct rpp_hw_params {
      uint64_t subcmd;       /* 1=BDF, 2=SmallBAR, 4=BAR sizes, 5=MPU status, 6/7=clock, 8=caps */
      union {
          char bdf[64];      /* "04:00.0" */
          uint64_t bar_sizes[6];
          uint64_t mpu_version_block[8]; /* 64 bytes */
          struct {
              uint64_t pcie_link_status;
              uint64_t ready_flags;
              uint64_t dma_info;
          } caps;
          uint64_t raw[16];
      } data;
  }; /* sizeof = 0x88 (136 bytes) */
  ```

- **0x40 Struct** (`struct rpp_dma_xfer`, used by `0x22e45e` DMA_WRITE and `0x22e462` DMA_READ):
  ```c
  struct rpp_dma_xfer {
      uint32_t flags;        /* +0x00 */
      uint32_t size;         /* +0x04: transfer size (<= 64MB) */
      uint32_t host_offset;  /* +0x08: offset in user buffer */
      uint32_t reserved1;    /* +0x0C */
      uint64_t host_addr;    /* +0x10: user buffer pointer */
      uint64_t dev_addr;     /* +0x18: target device offset (<= 512MB) */
      uint64_t user_buf;     /* +0x20: DMA user buffer ptr (what 0x917/0x918 actually use) */
      uint32_t mem_size;     /* +0x28 */
      uint64_t reserved3;    /* +0x30 */
      uint8_t  mode;         /* +0x38: transfer mode (2 or 3) */
      uint8_t  channel;      /* +0x39: DMA channel */
      uint8_t  pad[6];       /* +0x3A */
  }; /* sizeof = 0x40 (64 bytes) */
  ```

## 11. Phase 0 verification (2026-10-17, decompiled, no hardware)

Re-derived the eDMA/mailbox leaf functions from the `.sys` to confirm the
invariants the Linux driver is built on. Every item below is **observed** in
Ghidra output.

**Confirmed exact:**
- **LL descriptor** (`FUN_140005e4c`): 24 B stride (`idx*6` dwords); `[0]`=ctrl
  (`CB`=bit0, interrupt=bits3-4 → `0x18`), `[1]`=size, `[2/3]`=SAR lo/hi,
  `[4/5]`=DAR lo/hi. Matches §10.1 and `struct rpp_edma_desc`.
- **Engine regs** (`FUN_1400060a8`/`FUN_140005a84`): `CTRL=0x08` (wr=bits[3:0],
  rd=bits[19:16]), `WR_EN=0x0C`, `RD_EN=0x2C`, 200-spin.
- **IMWR** (`FUN_140006038`/`FUN_140006088`): wr done `0x60/0x64`, wr abort
  `0x68/0x6C`, rd done `0xCC/0xD0`, rd abort `0xD4/0xD8`; data `0x70+ch*2` (wr),
  `0xDC+ch*2` (rd).
- **Doorbell** (`FUN_140005ec0`): `BAR2+0x10` (wr engine), `BAR2+0x30` (rd
  engine), value `channel&7 | abort<<31`.
- **Channel status** (`FUN_140005a98`): read at channel base `+0x00`
  (`0x200+ch*0x200` wr / `0x300+ch*0x200` rd), done = bits[6:5] (`>>5 & 3`).
- **Per-channel sw context**: `0x68` B each, at HAL ctx `+0x108` (wr) / `+0x448`
  (rd, i.e. `+0x108+0x340`); state field `+0x38`, value `4` = queued/idle.
- **Size cap**: `size-1 <= 0x3FFFFFF` → max `0x04000000` (64 MiB).
- **Direction↔engine** (`FUN_14000a348`→`FUN_140008cdc`→`FUN_140007108`/`70cc`):
  `dir=0` (read-from-device) uses DW **write** engine (sel 0, local→host);
  `dir=1` (write-to-device) uses DW **read** engine (sel 1, host→local), with
  SAR/DAR swapped per branch. **The Linux `rpp_mpu_xfer` mapping is correct.**
- **config version 0x3** check exists (`"...config version is not 0x3..."`,
  string `0x140015160`); the Linux driver does not enforce it (blobs trusted).
- **BAR assignment** (`FUN_140022d60`): memory windows are taken in PnP
  **enumeration order** into slots 0,1,2 (not by fixed BAR#); Small-Bar flag is
  set when **slot-1 length == 0x200000 (2 MiB)**. Slot 1 = the eDMA window =
  Linux `BAR2`. Consistent with the driver, but the slot→PCIe-BAR# mapping is
  only final once `lspci` confirms the silicon's BAR layout.

**Channel-arm sequence recovered** (`FUN_1400080c0`, always called from the
submit path `FUN_140008200`, then doorbell): the mailbox path is **single-block
direct-register**, not linked-list. Per-channel register offsets confirmed as
the standard DW eDMA unrolled layout (`FUN_140005dec/62a8/61e0/5ee8`), relative
to the channel base (`0x200+n*0x200` wr / `0x300+n*0x200` rd):

| Offset | Register | Source |
|---|---|---|
| `+0x00` | `CONTROL1` — write `0x04000018` for single-block; done status in bits[6:5] | `FUN_140005dec` (param=0), `FUN_140005a98` |
| `+0x04` | `CONTROL1_HIGH` — write 0 | `FUN_140005dec` |
| `+0x08` | `TRANSFER_SIZE` | `FUN_1400062a8` |
| `+0x0C/+0x10` | `SAR_LOW/HIGH` | `FUN_1400061e0` |
| `+0x14/+0x18` | `DAR_LOW/HIGH` | `FUN_140005ee8` |
| `+0x1C/+0x20` | `LLP_LOW/HIGH` — **unused** in single-block mode | — |

So `CH_CONTROL0 = 0x04000018` is **confirmed** (it is CONTROL1). The LL
descriptor writer (`FUN_140005e4c`, §10.1) and the 16×`0x60000` descriptor
buffers (`FUN_140008970`) belong to the separate bulk scatter/gather path, not
the mailbox path.

**Bug found and fixed (driver):** `rpp_drv.h` had the channel offsets shifted by
one register (labelled `+0x0C`=LLP, `+0x14`=SAR, `+0x1C`=DAR), so
`rpp_edma_transfer_sync` wrote `desc_phys→SAR`, `src→DAR`, `dst→LLP` — silent
corruption. Corrected to the table above and rewritten as a single-block
transfer (CONTROL1/SIZE/SAR/DAR + doorbell, no LLP). *Skipped:* the arbitration
weight write (`FUN_14000622c`, BAR2 `0x18/0x1C` wr, `0x38/0x3C` rd, 5 bits per
channel) — a fairness knob, not correctness; add it if channel starvation shows
up. `rpp_edma_init` still allocates `desc_ring` (now unused) as scaffolding for
the Phase 5 SG path.

## 12. Phase 0 hypotheses (assumptions the verified facts still rest on)

Everything in §11 is byte-accurate to the `.sys`. These are the load-bearing
assumptions that decompilation **cannot** settle — each needs the VM-passthrough
bring-up (or `lspci`) to confirm. Listed so a bring-up failure maps to one line.

- **H1 — BAR index mapping.** The probe assigns memory windows by enumeration
  order (slots 0,1,2) and the eDMA window is slot 1 @ 2 MiB. We assume the
  silicon exposes exactly three 64-bit memory BARs as BAR0(mem) / BAR2(eDMA) /
  BAR4(ctrl), so Linux `BAR2` == slot 1 == eDMA. *Test:* `lspci -vv` BAR sizes.
- **H2 — genuine DW eDMA.** Register offsets match the Synopsys DW eDMA
  "unrolled" map; the `CONTROL1` single-block value `0x04000018` and any vendor
  bit deviations are copied verbatim from what the driver writes, not understood.
  *Test:* a 4-byte loopback DMA completes with status bits[6:5]→done.
- **H3 — no address translation on the device side.** 40-bit device addresses
  (ICCM `0x1010100000`, config `0x101004fd00`, …) go straight into eDMA SAR/DAR
  with no inbound iATU/IOMMU step we haven't found. *Test:* firmware ICCM write
  lands (MPU boots to `0xABCD`).
- **H4 — host address is the DMA bus address.** The host side of SAR/DAR takes a
  `dma_addr_t` with no extra outbound PCIe translation. Standard for endpoint
  eDMA, unverified here.
- **H5 — single block covers the firmware image.** The 65080-byte (`0xFE38`) firmware streams in
  one single-block transfer (≤ `0x04000000` = 64 MiB cap). Matches the one-shot Windows call;
  assumes the engine does one contiguous block that large.
- **H6 — handshake is complete.** `0xBEEF`→poll→`0xABCD` plus the config write to
  `0x101004fd00` and status read at `0x101004fe00` are the whole boot protocol;
  we may be missing the config-element step to `0x10100410c0` or MPU
  version-gating. *Test:* cold boot reaches ready without it.
- **H7 — blobs usable as-is.** `firmware.bin`/`config.bin` pass the device's
  `damage()`/CRC and `config version 0x3` checks unmodified from this package.
  Holds only while we never alter the bytes.
- **H8 — polling == MSI completion.** Channel status bits[6:5] reach done
  regardless of whether MSI is armed, so the poll loop is valid before Phase 4.
  Some DW eDMA configs only update status via the LL/interrupt path. *Test:*
  the poll returns done on real transfers.
- **H9 — family compatibility.** `1F2E:00A1/00B1` and `16C3:ABCD` share the
  00C1 register/firmware interface (only 00C1 ships here). Assumed, not seen.

## 13. Hardware-confirmed: BAR layout + RISC-V MPU (2026-10-17)

The card is present on the dev host (`04:00.0`, `1f2e:00c1` rev 01), so two
things are now confirmed against real silicon rather than inferred.

### 13.1 H1 confirmed — BAR layout (`lspci -vv`)
```
Region 0: Memory at 6208000000 (64-bit, prefetchable)     [size=128M]  -> BAR0 SRAM/mem
Region 2: Memory at   84800000 (64-bit, non-prefetchable) [size=2M]    -> BAR2 eDMA
Region 4: Memory at   84400000 (64-bit, non-prefetchable) [size=4M]    -> BAR4 MPU/ctrl
```
Matches the driver's `RPP_BAR_MEM=0 / EDMA=2 / CTRL=4` exactly. BAR2 is 2 MiB, so
the Small-Bar flag (eDMA window == `0x200000`) reads **1** on this board — the
hardcoded `0` the driver shipped with was wrong; the Phase-1 fix is correct.
All three BARs are 64-bit (each consumes two config slots), which is why Linux
BAR#0/2/4 line up with the Windows enumeration slots 0/1/2.

### 13.2 MPU is a RISC-V core (RV32IMC + Zicsr, machine mode) — disassembled
The `firmware.bin` payload (after the 0x40 blob header) is a 16-byte load
sub-header — `[0]=code size`, `[4]=0xFCD8`, `[8..F]=0x1010100000` (ICCM dest) —
followed at payload+0x10 (file offset `0x50`) by RISC-V machine code.
Disassembled as **RV32IMC + Zicsr** (`llvm-objdump --mattr=+m,+c,+zicsr` on an
ELF32 wrapper at VMA `0x100000`), the entry is a textbook crt0 boot stub:
*(Note: an earlier RV64 disassembly misdecoded 16-bit RV32C `c.jal` instructions
as `c.addiw`; 32-bit `sw`/`lw` stack frames and 32-bit pointers confirm RV32IMC.)*

```
lui  a0,0x26 ; li a1,0xFF ; sw a1,0(a0) ; sw a1,4(a0)   ; mark 0xFF @ 0x26000
auipc sp,.. ; addi sp,..                                 ; init stack pointer
auipc gp,.. ; addi gp,..                                 ; init global pointer
auipc a0,.. ; csrw mtvec,a0                              ; set M-mode trap vector
lui  a0,0x26 ; li a1,0xFE ; sw a1,0(a0)                  ; mark 0xFE
<lw/sw loop>                                             ; copy .data (LMA->VMA)
<li 0; sw loop>                                          ; zero .bss
lui  a0,0x26 ; li a1,0xFD ; sw a1,0(a0)                  ; mark 0xFD
j    main
```

Confirmations:
- **It is RISC-V, not CISC and not a PLA/FPGA fabric.** We load an *instruction
  stream* (`lui/auipc/csrw/lw/sw/beq`) into ICCM and run it on a fixed CPU core;
  there is no logic bitstream. `csrw mtvec` is a RISC-V M-mode control register,
  so the ISA is certain. Observed opcodes: RV64 base I (`addiw`/`zext.b` prove
  64-bit), **M** (147 `mul`/`div`/`rem` across the body), **C** (compressed),
  **Zicsr** (`csrw`). No atomics (A), no vector (V); apparent F/D float ops are
  all in the `.rodata`/`.data` tail (decode noise), so the exercised ISA is
  **RV64IMC**, integer-only — a microcontroller-class profile, not full "G".
  The NPU tensor datapath is not a RISC-V ISA; it is driven via MMIO
  command/descriptor registers (eDMA + mailbox), not custom opcodes.
- The `0x26000` progress markers (`0xFF`→`0xFE`→`0xFD`) are written to the MPU
  status register the host reads at device addr `0x1010026000` on boot timeout
  (§4) — host and firmware agree on that register's purpose.
- The accelerator is thus a **software-programmable RISC-V control core** plus a
  fixed NPU datapath; "programmable" here means *runs software*, not
  *reconfigurable logic* like a PLA.

## 14. Userspace compute / bulk-DMA ABI (OUT_DIRECT path)

Decoded the two METHOD_OUT_DIRECT DMA ioctls `0x22e45e` (0x917) and `0x22e462`
(0x918) — handlers `FUN_14001ffac` / `FUN_140020898` in `rpp_cdev_ctrl.c`. These
are the host⇄device bulk data path an application uses to feed/collect NPU data.

Both take the 0x40 `rpp_dma_xfer` descriptor as the IRP **input** buffer and the
user data buffer as the **output** MDL. Fields actually read:

Field names come from the driver's own debug string
`"mode size host_offset host_addr dev_offset dev_addr chan mem_size"` and the
loads in `FUN_140021938` / `FUN_140021188` (0x90f/0x910). The same 0x40 layout
is used by all four DMA ioctls:

| Offset | Field | Use |
|---|---|---|
| `+0x00` | mode (u8) | logged only |
| `+0x04` | size (u32) | ≤ `0x04000000` (64 MiB) |
| `+0x08` | host_offset (u32) | start of data inside the user buffer |
| `+0x10` | host_addr (u64) | user buffer base (MDL base for 0x90f/0x910) |
| `+0x18` | mem_size (u64) | ≤ `0x20000000`; MDL length (0x90f/0x910). There is **no** device-address limit. |
| `+0x20` | (driver-internal) | Windows stores its MDL pointer here |
| `+0x28` | dev_offset (u32) | 0x90f/0x910: added to dev_addr. 0x917/0x918: ignored |
| `+0x30` | dev_addr (u64) | device-side address |
| `+0x38` | chan (u8) | 0x917/0x918: must be `2` or `3` (selects a lock/context pair) |

The earlier version of this table (dev_addr at `+0x18`, limit 0x20000000) was
wrong; corrected 2026-10-24 from disassembly at `0x140021bcd` and string
`0x140024c90`. For 0x917/0x918 the user buffer is the request's output MDL.

Per-call flow (WDF, maps cleanly to Linux):
1. Validate size / dev_addr / mode as above.
2. **Device-ready gate**: read 4 bytes of PCIe status (`FUN_14000593c`), require
   bits `&6` set and `!= 0xffffffff`; on fail clear devext `+0xf78` bit0 (the
   firmware-ready flag) and abort. → Linux: check link/`ready_flags` before DMA.
3. Take a per-direction, per-mode wait-lock; init a **DMA transaction over the
   user MDL** (`WdfDmaTransactionInitializeUsingRequest`, program routine
   `FUN_140003220` for 0x917, `FUN_140003570` for 0x918), execute, wait for the
   completion event, delete the transaction, release the lock.

Key points for the Linux port:
- The real path is **zero-copy over the user pages** (MDL), not a bounce buffer.
  The current `rpp_cdev.c` `vmalloc`+copy is a functional stand-in; the faithful
  implementation is `get_user_pages` + `dma_map_sg` feeding the eDMA (Phase 5).
- **0x917 = H2D (write)**, **0x918 = D2H (read)** — two program routines, matching
  the driver's `RPP_IOCTL_DMA_WRITE`/`_READ`. The exact direction bit to the eDMA
  is set inside the two program callbacks (`FUN_140003220`/`FUN_140003570`), which
  feed `rpp_mpu_xfer`'s engine selection (verified in §11).
- "mode 2" vs "mode 3" select **distinct DMA-transaction contexts** (separate
  devext lock/transaction handles per direction+mode, around `+0xdd8..+0xf28`;
  cf. §8). Likely a two-slot pipeline (ping/pong) rather than two meanings — the
  Linux driver can start with a single context per direction and add the second
  only if throughput needs it.
- Every transfer is still bounded by the §11 single-block eDMA primitive
  (≤ 64 MiB, SAR/DAR direct, doorbell), so no linked-list is needed for this path.
- **Linux ABI self-identifier (`struct rpp_dma_xfer`).** The Linux descriptor is
  0x40 bytes with the Windows field offsets, but an earlier in-development Linux
  layout (git `157f8da` and before) had the *same* 0x40 size and the *same*
  ioctl numbers (`0x0f/0x10/0x17/0x18`) while placing `dev_addr` at `+0x18` and
  `mem_size` at `+0x24`. Since `_IOW()` encodes only the struct size, the two
  are indistinguishable by command value, so a stale request could have its
  `dev_addr` read as `mem_size`. The `+0x0c` word (old layout: zero reserved)
  is now a required `abi` self-identifier (`RPP_DMA_ABI = 0x52504132`); the
  shared validator `rpp_xfer_check()` rejects any request lacking it with
  `-EINVAL` before pinning/mapping/doorbell. This is an explicit handshake, not
  field-value sniffing. This ABI tag is Linux-internal and has no Windows
  counterpart.

## 15. eDMA register base + interrupt facts (RppInitializeDMA, FUN_140023508)

**Critical: the eDMA register block is NOT at a BAR base.** `RppInitializeDMA`
computes the HAL base (devext `+0x128`, which every DW_EDMA_* offset in §6/§11 is
relative to) as:

```
small-bar (devext+0x98 set, i.e. BAR2 len == 0x200000):  slot2_VA(BAR4) - 0x7000000 + 0x7380000  = BAR4 + 0x380000
normal-bar:                                              slot1_VA(BAR2)             + 0x7380000  = BAR2 + 0x7380000
```

The device's eDMA block sits at device-physical `0x7380000`; a normal-bar board
exposes that whole aperture through a large BAR2, while a small-bar board maps a
4 MiB window (BAR4) covering `0x7000000..0x7400000`, so the block appears at
`BAR4 + 0x380000`. **This card is small-bar** (BAR2 = 2 MiB, §13.1), so eDMA regs
are at **BAR4 + 0x380000**.

Driver impact (fixed): `rpp_edma.c` used `rdev->bar2 + off`, which on this
hardware pointed at the wrong BAR — all eDMA MMIO (firmware load, every DMA)
would have missed. Now `rdev->edma` is computed in probe (`RPP_EDMA_OFF_SMALL`/
`_NORMAL`) and all accessors use it.

Other facts from this function:
- **Interrupt clear** (the "clear PCIe DMA interrupt" path, `FUN_1400050d8`):
  write `0xf000f` to eDMA base `+0x58` (`WRITE_INT_CLEAR`) and `+0xac`
  (`READ_INT_CLEAR`). `0xf000f` = done bits[3:0] + abort bits[16:19], 4 channels.
  With INT_STATUS at `+0x4C`/`+0xA0` (§6) this is enough for a safe ISR ack.
- **PCIe MPS/MRRS**: reads PCIe Device Control (`PCI_EXP_DEVCTL`, cfg offset `0x78`,
  since PCIe cap starts at `0x70`): bits `[7:5]` decode Max Payload Size into devext
  `+0xd58/+0xd5c` (`0x80/0xfe000000` … `0x1000/0xfff00000` for 128 B..4096 B) and
  bits `[14:12]` decode Max Read Request Size into devext `+0xd50/+0xd54`.
- **MPU interrupt enable (`rpp_mpu_isr_enable`, `FUN_14000f004`)**: in
  `D0EntryPostInterruptsEnabled` (`FUN_1400050d8`), immediately after firmware boot
  succeeds, Windows reads `cmd_base + 0x64` (`0x1010040064`, or `BAR0 + 0x64` when
  `cfg_version < 3` / `cmd_base == 0xfffffffe`), sets `(val & 0x3fff) | 0xabcd4000`,
  and writes it back. Gated in Linux by `mpu_cmds` bit 2 (`CMD_ISR_EN`).
- **PVT notifications (`RppMpuDpc`, `FUN_14000ae90` + `FUN_14000edb8`)**: MSI vector
  10 signals thermal (>97 °C, type 1) / undervoltage (<720 mV, type 2) / critical
  (type 3) alerts, read from `BAR0 + 0x60 / 0x70 / 0x18` on legacy/BAR-mapped configs.
- **DMA bookkeeping**: max single transfer = min(BAR0 len, `0x04000000`) = 64 MiB;
  a 0x10000-byte (64 KiB) scratch window at BAR0 `+0x10000` (devext `+0x8f8`).

**Phase 4 status:** ack offsets (`+0x58`/`+0xac`/`0xf000f`) and status offsets
(`+0x4C`/`+0xA0`) are now verified, so an IRQ handler can be written safely. The
IMWR→MSI target programming (devext `+0xd50..+0xd5c` masks) remains to wire up at
bring-up, since the exact per-channel IMWR writes depend on the kernel-assigned
MSI message address.

## Verified on hardware (2026-10-24, VM passthrough, vm/test.sh --card)
- Full bring-up: DBI id 0xc11f2e, eDMA 4 wr / 4 rd, bootloader 0xFEEB -> MPU ready 0xABCD in 60 ms (H6 holds).
- Reload path: status 0xABCD -> "already loaded", config record read back (version 4).
- eDMA host<->device round-trip at dev 0x1000000: 4 B, 4 KiB, 1 MiB byte-exact (H3, H4, H5 hold).
- BAR0 mmap at offset X reads the same bytes eDMA wrote to device address X: iATU inbound 0 maps BAR0 -> dev addr 0.

## Linux ioctl port status (2026-10-24)
All 14 Windows ioctls have a Linux counterpart (driver/rpp_uapi.h). Hardware status:

| Win code | Linux | Verified on card |
|---|---|---|
| 0x900 PING, 0x901 BAR map / 0x903 unmap, 0x902 hw_param 1/2/4/5/8 | same | yes |
| 0x917/0x918 bounce DMA | DMA_WRITE/READ | yes (4 B..1 MiB, byte exact) |
| 0x902 hw_param 6/7 | power / freq state | no |
| 0x90a/0x90b user events | eventfd, index 0 = DMA done, 1 = MPU msg | no |
| 0x90e MPU message | GET_MSG, filled by MSI vector 1 ISR | no (needs msi_vecs=16) |
| 0x90f/0x910 MDL DMA | DMA_WRITE_ZC/READ_ZC (pin_user_pages + SG) | no |
| 0x914 set param | SET_PARAM 0x10000 power / 0x20000 freq / 0x30000 idle | no (needs mpu_cmds) |
| 0x915/0x916 | RELEASE / ACQUIRE | no (no-op without mpu_cmds bit0) |

MPU mailbox (FUN_14000fd68 / FUN_1400102d0), MPU address 0x1010000000 + cmd_base:
`+0x90 magic (0xabcd4405 power / 0xabcd4406 freq), +0x94 arg, +0x98 0x89abcdef`;
acks at `+0x34` (power 0/1) and `+0x38` (freq echo, BAR path only).
Frequency encoding (FUN_140010720, firmware version >= 0x134da7b):
`mhz << 17 | vdd << 8 | (param & 3) | 0x18`, table index = (param >> 3) & 0xf,
tables at .rdata 0x140016cc0 (chip 7, 1000..400 MHz) and 0x140016d00/d40 (800..400 MHz).

**Host panic, 2026-10-24 07:10.** The first VM run with this code (mailbox commands
sent at boot + 16 MSI vectors) panicked the HOST even though the card was passed
through via vfio. The guest log was lost. Both features are now opt-in
(`mpu_cmds=`, `msi_vecs=`) and vm/test.sh fsyncs guest output per line.
Bisect order: default, msi_vecs=16, +mpu_cmds=1, +mpu_cmds=3.

### Decompile cross-check of the ported ioctls (2026-10-24)

Each Linux handler was re-read against its Windows function. Result:

| Ioctl | Windows | Verdict |
|---|---|---|
| 0x902 6/7 | `FUN_14001f914`: u32 at data+0 from devext `+0xfc8` / `+0xfd0` | match |
| 0x915 | `FUN_14001f59c`: if no event users (`+0xf58`==0) set power to `+0xfd8` | match |
| 0x916 | `FUN_14001f778`: if no event users and power==0, set power 1 | match |
| 0x90a/0x90b | `FUN_140004018`/`43ac`: index<16, per-process slot, index 1 fires at once if msgs queued, unregister of free slot fails | match |
| events fired | index 0 by eDMA DPC `FUN_14000a7d0`, index 1 by msg ISR `FUN_14000b1c0` | match (Linux fires index 0 for user DMA ioctls only) |
| 0x90e | `FUN_14001fbe0`: pop one 0x40 record from the 0x10000 B ring, fail if empty; ISR drops oldest when full | match |
| 0x914 power/freq | `FUN_14000fb18`/`FUN_140010720` hold **both** DMA mutexes `+0xe20`/`+0xe50` | **fixed** (Linux held neither) |
| 0x914 idle | `FUN_14000f7d0`: returns 0 for any arg when `+0xf68` clear | **fixed** (Linux rejected arg>1) |
| 0x90f/0x910 | descriptor layout above | **fixed** (wrong field offsets) |
| freq tables | 3 tables, chip 8 (`d00`) and other (`d40`) byte-identical | match (Linux uses 2) |

Sim checks (`vm/sim_test.sh`): the sim refuses an eDMA transfer whose engine
lock is not held, and a 5-process stress (zero-copy/bounce DMA with data checks,
events, messages, power/freq) runs in both rounds. Injected faults caught: wrong
dev_offset, no chan check, no mem_size check, dropped host_offset, acquire
ignoring event users, missing zero-copy lock, mailbox self-deadlock, pin leak,
release not lowering power.

## 16. Linux Driver Architecture & Module Parameters

The Linux driver implementation (`driver/`) maps the reverse-engineered hardware interface
into a modular kernel module (`rpp.ko`) with bounded DMA-fault containment
(see §18): a transfer whose stop cannot be proven is quarantined rather than
freed, and an all-ones register read latches the device dead and suppresses
further MMIO. These are terminal containment states, not crash recovery.

### 16.1 Module Parameters

| Parameter | Type | Default | Purpose |
|---|---|---|---|
| `sim` | `bool` | `0` | Exposes a simulated software card (`faux_device`) without touching hardware. Bypasses PCIe probe and implements memory copies via DDR/MPU RAM buffers. |
| `stage` | `uint` | `2` | Bring-up bisection depth: `0` = map BARs + read-only check; `1` = + eDMA/iATU init; `2` = + firmware load (full bring-up). Logs each step with `KERN_EMERG`. |
| `mpu_cmds` | `uint` | `0` | Enables MPU mailbox commands: `bit 0` = power state (`0xabcd4405`), `bit 1` = frequency (`0xabcd4406`). Kept `0` by default: on 2026-10-24 a run that sent these commands ended in a host freeze / unplanned reboot (no MCE, AER, or panic evidence was retained), so the path stays opt-in until root-caused. |
| `msi_vecs` | `uint` | `1` | Number of MSI interrupt vectors **requested** (`1` = eDMA only; `16` = eDMA + vector 1 MPU messages + vector 10 MPU notifications). This is the request ceiling only: `pci_alloc_irq_vectors()` may return fewer, and handlers for vectors 1/10 are wired only if that many are actually allocated. A requested count is not an allocated or exercised vector; whether vectors 1/10 ever fire on this board is unverified. |
| `workmode` | `uint` | `0xffffffff` | WorkingModeConfig override (values 0–3 override the config record's low nibble, mirroring Windows registry `HKLM\...\Rpp\Parameters\WorkingModeConfig`). |

### 16.2 Memory & BAR Mapping ABI
- **Revocable mmap**: Userspace can map BARs into virtual memory. BAR slot selection is encoded in the file offset:
  `slot = vma->vm_pgoff >> (RPP_MMAP_SLOT_SHIFT - PAGE_SHIFT)` (`RPP_MMAP_SLOT_SHIFT = 29`):
  - Offset `0x00000000`: BAR 0 (128 MiB SRAM)
  - Offset `0x20000000`: BAR 2 (2 MiB eDMA aperture)
  - Offset `0x40000000`: BAR 4 (4 MiB MPU/DBI window)
- All opens of one device share the character device inode's `address_space` (set in `rpp_fops_open` via `filp->f_mapping`). On driver unbind or unload, `rpp_cdev_unregister` revokes every mapping at once with `unmap_mapping_range` on that shared inode; there is no per-VMA list.

## 17. Verification Tools & Testing Infrastructure

1. **`vm/sim_test.sh`**:
   Boots a local KVM guest without hardware, loads `rpp.ko sim=1`, and runs `rpp_ioctl_test` and `rpp_test` with mailbox disabled and enabled. Confirms the simulation suite passes and the module unloads cleanly; not a memory-safety proof (the sim runs without KASAN/lockdep and never touches real MMIO).
2. **`vm/test.sh`**:
   Automated pass-through test framework. Unbinds the accelerator (`0000:04:00.0`) from the host driver, binds to `vfio-pci`, packages `vm/initramfs.cpio.gz`, launches QEMU, line-by-line fsyncs guest serial output to survive host panics, and grades execution logs.
3. **`tools/rpp_ioctl_test.c`**:
   Regression test suite that exercises all 14 IOCTLs under simulation; hardware coverage remains limited. Covers zero-copy buffer alignments, unaligned single-byte transfers, page boundary straddles, bad pointer rejection (`EFAULT`), eventfd triggers, and MPU queue semantics.
4. **`tools/test_blob.c` & `tools/blob_plan.py`**:
   Independent firmware blob validation and cross-checking. Verifies the CRC-32 reverse lookup table, config record discovery, and DMA plan against the binary specification without executing kernel code.

## 18. DMA Fault Containment (P1/P2)

Engine-poison, device-dead, and quarantine retention are **terminal** in the
current driver. No in-tree path clears them or drains quarantine.

- **Device-dead** means the driver stops issuing MMIO and rejects
  hardware-touching operations. It does **not** prove that an outstanding DMA
  transfer has stopped; safety is provided by retaining quarantined buffers and
  pinned pages (the engine may still reach that memory, so it is never freed).

- **`RPP_REG_DEAD` is 0.** It is not evidence of a live register value. Existing
  liveness checks test for all-ones (`0xffffffff`), so a dead read can never
  satisfy them.

- **BAR `mmap()` remains available after device-dead.** Userspace may read the
  BAR directly, but the kernel will not issue further MMIO.

- **`rdev->dead` is the character-device teardown flag; `rdev->device_dead` is
  the P2 bus-loss latch. They are distinct.**

- **Recovery is not implemented.** A future reset path must prove that
  outstanding DMA can no longer access retained memory before quarantine can be
  drained.

- **The 2026-10-24 power/mailbox host freeze is unresolved.** A run with
  `mpu_cmds` set ended in a host freeze/reboot after power-mailbox operations.
  No MCE, AER, or kernel panic evidence was retained, so the mechanism is
  *unproven* — it is not classified as an MCE, a PCIe bus-lockup, or any
  specific fault. P1/P2 add containment (quarantine + device-dead latch) but do
  **not** claim to fix or explain this freeze; the mailbox path stays opt-in.

- **The frequency `-EPERM` in the audited run was a software gate, not a
  firmware frequency failure.** `send_freq()` returns `-EPERM` immediately when
  `!(mpu_cmds & CMD_FREQ)`, before any mailbox word is written. Note `rpp_mpu_set_freq()`
  now checks `cfg_version < 3` and `!(mpu_cmds & CMD_FREQ)` before the power
  bracket (`set_power_locked(0)` … `set_power_locked(saved)`).

## 19. Firmware Reverse Engineering (RV32IMC) & Hardware Command Queues

Disassembling the `0xfcd8`-byte ICCM payload (`firmware.bin` offset `0x50`) as
**RV32IMC + Zicsr** at VMA `0x100000` establishes:

- **Address map**: Every 32-bit MPU local address `X` maps to host 40-bit
  device address `0x1010000000 + X`.
  - `0x00100000..0x0010fc6c`: ICCM `.text`/`.rodata` (`mtvec` @ `0x100100`, `main()` @ `0x10d646`).
  - `0x00180000..0x0018fffc`: 64 KiB DCCM SRAM (`.data` `0x180000..0x18006c`, `gp = 0x180800`, `sp = 0x18ffe0`, `mpu_ctx` @ `0x180150`).
  - `0x00020000` / `0x00021000` / `0x00022000` / `0x00023000` / `0x00024000`: CRG/clock-gating (`0x20000`), PLL/DVFS (`0x21000`), Host MSI Vector 10 trigger (`0x22100..0x22108`), Synopsys DW APB Watchdog (`0x2300c`, restart magic `0x76`), Synopsys DW APB Timers (`0x24000`, stride `0x14`), boot progress (`0x26000`).
- **Hardware bring-up sequence (`0x10be08`)** — logs progress bitmask to `0x4ffd4` (`RPP_DEV_MPU_ERR`):
  - `bit 13` (`0x2000`, `0x10b22c`): early init; `bit 0` (`0x10aa28`): config/clocks; `bit 3` (`0x10b34a`): PMIC/rails; `bit 1` (`0x10b050`): PLLs; `bit 4` (`0x10b65e`): 4-channel LPDDR controller + PHY init (`0x020c0000/0x020e0000/0x02100000/0x02120000` ctrl + `0x020d0000/0x020f0000/0x02110000/0x02130000` PHY, default 933 MHz = LPDDR4X-3733); `bit 5` (`0x10b866`): NPU scheduler (`0x02080300`) + clock/PVT (`0x03000000`); `bit 6` (`0x10b9ae`): final init.
- **`config.bin` 0x40-byte record (`0x101004fd00` → `mpu_ctx+0x1a0`, parsed by `0x10a7fa`)**:
  - `+0x00`: `0x0038cafc` (magic `0xcafc`, len `0x38`; EEPROM header @ `mpu_ctx+0x160` checked for `0xcafd`).
  - `+0x18..+0x24`: 4 working-mode frequency/voltage profiles (`mode 0..3`, selected by `(config+0x28) & 0xf`, e.g. `0x30c` = 780 MHz, `0x2ee` = 750 MHz).
  - `+0x28`: `0x00070000` (`chip_id = 7`, `workmode = 0`); `+0x2c`: `0x20250414` (build date 2025-04-14); `+0x30`: `0x00010004` (`version = 4`); `+0x34`: `0x00040000` (`cmd_base = 0x40000`).
- **Role of the MPU**: Board management, power/clock gating, PVT monitoring,
  watchdog, PCIe LTSSM link monitor (`0x020b00c0`, L0 = `0x11`), and NPU
  queue hang monitor (`0x10a270..0x10a39e`). It does **not** parse or dispatch
  compute descriptors.
- **10 Hardware Command Queues in BAR2 (`0x02080000` = `BAR2 + 0x80000`)**:
  - `0x02080030 + i*4` (`i = 0..9`): Queue `i` Read / Head Pointer.
  - `0x02080060 + i*4` (`i = 0..9`): Queue `i` Write / Tail Pointer.
  - `0x020800f4`: 10-bit Queue Idle Mask (`bit i == 0` active, `1` idle).
  - `0x02080168` / `0x0208016c` / `0x02080170`: Host MSI Vector 1 completion ACK / status / BAR0 payload offset.
  - `0x02080300`: Scheduler control/mode.
- **MPU Mailbox Protocol (`cmd_base + 0x90`, dispatcher `0x10a42c`, jump table `0x10f9bc`)**:
  - Header word: `bits[31:16] = 0xabcd`, `bits[15:14] != 0`, `bits[13:8] = payload_len (0..63)`, `bits[7:0] = opcode (1..6)`; tail `0x89abcdef` at `cmd_base + 0x94 + payload_len`.
  - Opcodes: `1` (`0x109f3e`, 25-entry config sub-dispatcher `0x10f958`), `2`/`4` (`0x109ff6`/`0x10a08a`, I2C/PMIC/EEPROM read `0x108508` & write `0x10884e`), `3` (`0x10a5c0`, soft-reset), `5` (`0x10a11a`, `0xabcd4405` power state, ack @ `+0x34`), `6` (`0x10a154` → `0x10d018`, `0xabcd4406` DVFS/freq/work mode — bit 1 toggles CRG `0x20030` clock gates, bit 3 runs `0x10cf58` PLL/VDD DVFS, ack @ `+0x38`; silently dropped when `mpu_ctx+0x210 == 1`).

---

## 20. NPU Hardware Scheduler Queues, `sche_desc` ABI, and `dNPULibrary.dll`

Reverse-engineered from `dNPULibrary.dll` (4.4 MB, AzurEngine RPP userspace
runtime & LLM graph executor, extracted from `Lenovo_AI_Now_installer.exe`
embedded 7z archive at offset `0xe4d8e8`) and cross-checked against `firmware.bin`
(`0x10a270..0x10a39e`).

### 20.1 Userspace IOCTL Parity (`osal_ioctl.c` ↔ `driver/rpp_uapi.h`)

`dNPULibrary.dll` contains 12 `DeviceIoControl` wrappers (`0x18024e6e0`–`0x18024ec10`)
that map 1-for-1 onto the Linux `/dev/rppN` IOCTLs already implemented in
`driver/rpp_uapi.h` — there are no hidden or undocumented kernel IOCTLs:

| Windows IOCTL | Fn | Linux `rpp_uapi.h` | Purpose |
|---|---|---|---|
| `0x222400` | `0x900` | `RPP_IOCTL_PING` | Health / ping |
| `0x222404` | `0x901` | `RPP_IOCTL_MAP_BAR` | Map BAR0/BAR2/BAR4 |
| `0x222408` | `0x902` | `RPP_IOCTL_GET_HW_PARAM` | Query BDF, BAR sizes, MPU version, caps |
| `0x22240c` | `0x903` | `RPP_IOCTL_UNMAP_BAR` | Unmap BAR |
| `0x222428` | `0x90a` | `RPP_IOCTL_REG_EVENT` | Register DMA / MPU completion event |
| `0x22242c` | `0x90b` | `RPP_IOCTL_UNREG_EVENT` | Unregister event |
| `0x222438` | `0x90e` | `RPP_IOCTL_GET_MSG` | Pop Vector-1 completion / MPU message |
| `0x22243c` | `0x90f` | `RPP_IOCTL_DMA_WRITE_ZC` | Zero-copy Host→Device eDMA |
| `0x222440` | `0x910` | `RPP_IOCTL_DMA_READ_ZC` | Zero-copy Device→Host eDMA |
| `0x222450` | `0x914` | `RPP_IOCTL_SET_PARAM` | Set power / freq / idle policy |
| `0x222454` | `0x915` | `RPP_IOCTL_RELEASE` | Release active device reference |
| `0x222458` | `0x916` | `RPP_IOCTL_ACQUIRE` | Acquire active device reference |

### 20.2 Hardware Scheduler Queue Register Map (`0x10_0208_0000`)

Located at device address `0x10_0208_0000`:
- **Small BAR** (`BAR2` = 2 MiB, ThinkBook 16p G6): **`BAR2 + 0x80000`**
- **Normal BAR** (`BAR2` ≥ 128 MiB): **`BAR2 + 0x02080000`**

There are **10 hardware command queues** (`q = 0..9`). Host compute graphs
submit a master `sche_desc` on **Queue 1**, which in turn programs and kicks
sub-queues `0..9`.

| Dev Addr | BAR2 (Small) | Name | Description |
|---|---|---|---|
| `0x02080000 + q*4` | `0x80000 + q*4` | `Q_HEAD_BASE[q]` | Queue `q` descriptor start / head DDR address |
| `0x02080030 + q*4` | `0x80030 + q*4` | `Q_CUR_HEAD[q]` | Queue `q` current hardware read pointer |
| `0x02080060 + q*4` | `0x80060 + q*4` | `Q_TAIL[q]` | Queue `q` descriptor end / tail DDR address |
| `0x02080090 + q*4` | `0x80090 + q*4` | `Q_START[q]` | Write `1` to arm/start Queue `q` at `Q_HEAD_BASE[q]` |
| `0x020800c0 + q*4` | `0x800c0 + q*4` | `Q_UPDATE[q]` | Write `1` after advancing `Q_TAIL[q]` to execute `[CUR_HEAD .. TAIL)` |
| `0x020800f0` | `0x800f0` | `SCHED_CTRL` | Global scheduler control (`[20:0]` queue ring size, `bit 29` = enable; reset `0x00100000`) |
| `0x020800f4` | `0x800f4` | `Q_IDLE_MASK` | 10-bit idle mask (`bit q == 1` idle, `0` busy; `0x3ff` = all idle) |
| `0x020800f8`..`0x0208010c` | `0x800f8`..`0x8010c` | `SCHED_IRQ_STAT/CFG` | Scheduler interrupt / status / config (`0x108/0x10c` cleared to `0` at init) |
| `0x02080110 + i*4` | `0x80110 + i*4` | `SCHED_Q_CREDIT[0..10]` | 11 per-queue credit/burst registers (all initialized to `0x10` at `0x18022a58e`) |
| `0x02080158` | `0x80158` | `SCHED_EVENT_RESET` | Write `0x1000 \| event_id` to reset hardware event latch (bit 12 self-clearing) |
| `0x02080168` | `0x80168` | `COMP_ACK` | MSI Vector 1 completion / MPU message ACK (write `1`) |
| `0x0208016c` | `0x8016c` | `COMP_STATUS` | Vector 1 completion status (`rpp_msg.status`, e.g. `0x21`) |
| `0x02080170` | `0x80170` | `COMP_PAYLOAD_OFF` | BAR0 byte offset of 32-byte payload (`rpp_msg.payload_off`) |
| `0x02080174` | `0x80174` | `COMP_CTRL` | Completion / IRQ control |
| `0x02080190` | `0x80190` | `SCHED_MODE` | Global scheduler mode (initialized to `0x6` at `0x18022a575`) |
| `0x02080300` | `0x80300` | `SCHED_CFG0` | Scheduler mode / configuration |
| `0x02080310` | `0x80310` | `SCHED_CFG1` | Scheduler mode / configuration |
| `0x02080320 + q*4` | `0x80320 + q*4` | `Q_CFG[q]` | Per-queue configuration / base state (dumped in `graphDumpQueues`) |

### 20.3 Compute Submission Sequence & 192-Byte (`0xC0`) `sche_desc` Format

From `graphExecWithHead` (`0x180227938`) and the descriptor builder (`0x180227fe0`):

1. **Compiled RPP Graph Sections** (loaded into device LPDDR via `RPP_IOCTL_DMA_WRITE_ZC`):
   - `g_cdma_data_module%03d.bin` — weights / tensor data
   - `g_cdma_desc_module%03d.bin` — CDMA transfer descriptors
   - `g_kern_func_module%03d.bin` — NPU kernel microcode
   - `g_kern_para_module%03d.bin` — NPU kernel parameters
   - `g_q%02d_sche_desc.bin` — per-sub-queue scheduler descriptors
2. **192-Byte (`0xC0`) Master `sche_desc` Layout** (3 × 64-byte cache lines,
   indexed by `ring_base + tid * 0xC0`):
   - `+0x00` (`u32`): **Header / Start word** = `(graph_id << 8) | 0x01`
   - `+0x04..+0x1F`: reserved / zero (28 bytes)
   - `+0x20..+0x9F`: **4 × 32-byte sub-queue kick micro-commands** (`k = 0..3`):
     - `+0x00`: `0xfff1c105` — 3-register-write command opcode
     - `+0x04`: `0x00000000`
     - `+0x08`: `sub_q_head_addr` (DDR start of `g_qXX_sche_desc.bin`)
     - `+0x0c`: `0x02080000 + q*4` (`Q_HEAD_BASE[q]`)
     - `+0x10`: `sub_q_tail_addr` (DDR end of `g_qXX_sche_desc.bin`)
     - `+0x14`: `0x02080060 + q*4` (`Q_TAIL[q]`)
     - `+0x18`: `0x00000001` (doorbell value)
     - `+0x1c`: `0x02080090 + q*4` (`Q_DOORBELL[q]`)
   - `+0xA0` (`u32`): **Completion / End word**:
     - `(end_id << 8) | 0x22` (end + completion interrupt) when `(flags & 0xe0) == 0`,
       else `(end_id << 8) | (((flags & 0x80) | 0x08) >> 2)` (`0x02` or `0x22`).
   - `+0xA4..+0xBF`: padding / zero (28 bytes)
3. **Two-Step Doorbell Kick on Queue 1** (`graphExecWithHead` @ `0x180227938`–`0x180227ab1`):
   - **Step A (Arm/reset queue head, when `flags & 0x24 == 0x24`)**:
     - Write `desc_start` (`ring_base + tid * 0xC0`) to `Q_HEAD_BASE[1]` (`0x02080004`)
     - Write `desc_start` to `Q_TAIL[1]` (`0x02080064`)
     - Write `1` to `Q_START[1]` (`0x02080094`)
   - **Step B (Advance tail & execute, when `flags & 0xC0` and `flags & 0x04`)**:
     - Read `Q_CUR_HEAD[1]` (`0x02080034`)
     - Write `desc_end` (`ring_base + (tid + 1) * 0xC0`) to `Q_TAIL[1]` (`0x02080064`)
     - Write `1` to `Q_UPDATE[1]` (`0x020800c4`)
   - Wait for completion via `RPP_IOCTL_REG_EVENT` (`RPP_EVENT_MPU_MSG`) + `RPP_IOCTL_GET_MSG`
     (and/or poll `Q_CUR_HEAD[1]` == `desc_end` and `Q_IDLE_MASK` `0x020800f4`).

### 20.4 `graphDumpQueues` (`0x1802272c0`) Diagnostic Register Ranges

On timeout or debug dump, `dNPULibrary.dll` reads:
- `0x10_0700_0000` + `0x000..0x13C` (80 dwords — DBI PCI config space; Small BAR: `BAR4 + 0x0`)
- `0x10_0738_0000` + `0x000..0x1FC` (128 dwords — DW eDMA global regs; Small BAR: `BAR4 + 0x380000`)
- `0x10_0738_0200, 0x0738_0300, ..., 0x0738_0900` (8 eDMA channel bases)
- `0x10_0208_0320 + q*4`, `0x10_0208_0060 + q*4`, `0x10_0208_0030 + q*4` (`q = 0..9`)
- `0x10_0208_00f4` (`& 0x3ff`): **Scheduler Idle Mask** (`0: BUSY, 1: IDLE`, 10 queues)
- `0x10_0300_4000` (`& 0x3`): **NPU Core Busy Mask** (`1: BUSY, 0: IDLE`, 2 cores) — confirmed from `graphPollWithMS` (`0x18022b1b0`)
- `0x10_0300_0004` (`& 0xff`): **CDMA Idle Mask** (`0: BUSY, 1:IDLE`, 8 CDMA channels) — confirmed from `graphPollWithMS` (`0x18022b1b0`).

---

## 21. Complete NPU Hardware & Runtime State Machines

Consolidated from `firmware.bin` (RV32IMC), `rpp_drv_win.sys`, `dNPULibrary.dll`
(`graph_run.c`, `graph_device.c`), and live hardware verification on `1F2E:00C1`.

### 21.1 MPU Bootloader & Firmware Lifecycle

State variable: `RPP_DEV_MAILBOX_STATUS` (`0x10_1004_FFFC`) + `ready_flags`.

```mermaid
stateDiagram-v2
    [*] --> ColdReset: PCIe D0 / FLR
    ColdReset --> BootloaderWait: BL writes 0xFEEB, bl_info @ 0x101004FE00 (magic 0xCAFD)
    BootloaderWait --> Booting: Host DMAs config.bin + firmware.bin (ICCM 0x1010100000), writes 0xBEEF
    Booting --> Online: MPU init done (LPDDR 4ch + CRG + WDT), writes 0xABCD (~10-60 ms)
    Booting --> Fault: Timeout / MPU error @ 0x101004FFD4
    Online --> PowerLow: 0xabcd4405 arg=1 (0x109cba: clock/power gate OFF)
    PowerLow --> Online: 0xabcd4405 arg=0 (0x109dfc: wake, clocks ON 0x01ff01ff)
    Online --> DVFS: 0xabcd4406 (PLL/VDD change, requires awake/arg=0; dropped if arg=1)
    DVFS --> Online: Ack @ cmd_base+0x38
    Online --> Alert: MSI Vec 10 (PVT temp/voltage) / Hang Monitor (0x10a270)
    Alert --> Online: rpp_note_irq() decode & clear
    Online --> ColdReset: Host reload sees 0xABCD (skip upload) or PCIe FLR
```

### 21.2 Userspace Runtime Power & Modern Standby (MS) State Machine

From `dNPULibrary.dll` (`graph_run.c`: `graphBusyWithMS` `0x180226720`,
`graphExitWithMS` / `graphIdleWithMS` `0x1802281f0`–`0x1802288e0`,
`graphPollWithMS` `0x18022b1b0`):
- `rppRun_t+0x00`: **Device MS State** (`0`=INIT/IDLE, `1`=WORK, `2`=BUSY, `3`=`GRAPH_STATUS_MS_WAIT`)
- `rppRun_t+0x110`: **Power Status** (`0x0b`=entering MS, `0x0d`=exiting MS / work, `0xff`=abnormal)

```mermaid
stateDiagram-v2
    [*] --> Init_0: g_graph_run_get_ins()
    Init_0 --> Work_1: graphInitQueues() + IOCTL 0x916 ACQUIRE + SCHED_CTRL |= BIT(29)
    Work_1 --> Busy_2: graphExecQueues() active
    Busy_2 --> Work_1: graphPollQueues() complete
    Work_1 --> MS_Wait_3: graphBusyWithMS() (power_status=0x0b)
    Busy_2 --> MS_Wait_3: graphBusyWithMS() waits for exec drain (power_status=0x0b)
    MS_Wait_3 --> PollDrain: graphPollWithMS() checks 0x020800f4==0x3ff, 0x03004000==0, 0x03000004==0xff
    PollDrain --> Work_1: graphExitWithMS() / graphIdleWithMS() (power_status=0x0d)
    PollDrain --> Abnormal_FF: Timeout (power_status=0xff) -> graphDumpQueues()
```

### 21.3 Graph Object Lifecycle State Machine (`graph_run.c`)

Each compiled graph transitions through explicit statuses logged in `graph_run.c`,
with two DDR residency modes: `LOAD_UNIQ` (dedicated DDR slot) and `LOAD_SHAR`
(shared DDR arena requiring reload before re-exec):

```mermaid
stateDiagram-v2
    [*] --> NULL: Graph created
    NULL --> STATUS_READ: Read & decrypt (graph_crypt.dll) + parse I/O headers (graphInitWithIO)
    STATUS_READ --> STATUS_LOAD: graphInitWithLoad() DMAs 5 bin sections (g_qXX, g_cdma_desc/data, g_kern_func/para)
    STATUS_LOAD --> STATUS_EXEC: graphExecWithCopy() + graphExecWithHead() + graphExecWithTail()
    STATUS_EXEC --> STATUS_POLL: graphPollWithIsr() / graphPollWithReg() observes completion
    STATUS_POLL --> STATUS_EXEC: LOAD_UNIQ fast re-exec (skip reload, advance tid)
    STATUS_POLL --> STATUS_LOAD: LOAD_SHAR re-copy weights/descs to shared DDR arena
    STATUS_EXEC --> STATUS_LOAD: Abort / reload requested
    STATUS_POLL --> [*]: graphShmFreeQueues() / ~graphContext()
```

### 21.4 Hardware Scheduler Queue 1 & `sche_desc` Command Engine (`BAR2 + 0x80000`)

Every `sche_desc` command is **32 bytes (256-bit)**; opcode is `word0 & 0x1f`:
- `0x01`: **START / WAIT_EVENT** (`[19:8]` = 12-bit `start_event_id`)
- `0x05`: **REG_WRITE_3** (`0xfff1c105` = 3 × `(val, reg_addr)` writes to kick sub-queues)
- `0x02`: **END / SIGNAL_EVENT** (`[19:8]` = 12-bit `end_event_id`; `bit 5` (`0x20`) = raise completion latch / Vector-1 IRQ)

Event reset before submission (`0x180227240`): for every `0x02` command in the
descriptor, write `0x1000 | event_id` to `SCHED_EVENT_RESET` (`0x02080158`).

```mermaid
stateDiagram-v2
    [*] --> Reset: CTRL=0x00100000, IDLE_MASK=0x0fff03ff
    Reset --> Initialized: Write (ring_size & 0x1fffff) | BIT(29) -> 0x020800f0, arm Q0..Q9
    Initialized --> EventReset: Write (0x1000 | end_event_id) -> 0x02080158
    EventReset --> Armed: Q_HEAD_BASE[1]=desc_start, Q_TAIL[1]=desc_start, Q_START[1]=1
    Armed --> Running: Q_TAIL[1]=desc_start+0xC0, Q_UPDATE[1]=1 (IDLE_MASK bit1 -> 0)
    Running --> SubQueueKick: Q1 fetches 0xfff1c105 -> writes Q_HEAD/TAIL/START for Q2..Q9
    SubQueueKick --> CompLatched: Q1 executes end_word (0x22) -> CUR_HEAD=desc_end, COMP_STATUS=0x21, COMP_PAYLOAD_OFF=end_addr, IDLE_MASK=0x0ffe03ff
    CompLatched --> Idle: Host/ISR reads COMP_STATUS+PAYLOAD_OFF, writes COMP_ACK(0x02080168)=1 -> IDLE_MASK=0x0fff03ff
    Idle --> EventReset: Next tid (ring_base + tid*0xC0)
```

### 21.5 Linux Kernel Driver eDMA & Fault Containment State Machine (`driver/`)

```mermaid
stateDiagram-v2
    [*] --> Idle: rpp_edma_init() (4 wr / 4 rd chans)
    Idle --> PollingWait: Submit single-block (edma_irq_works == false, e.g. VFIO)
    Idle --> IrqWait: Submit single-block (edma_irq_works == true, bare metal MSI vec 0)
    PollingWait --> IrqWait: First MSI vec 0 arrives -> edma_irq_works = true
    PollingWait --> TailVerify: INT_STATUS done bit observed (~10 us)
    IrqWait --> TailVerify: complete(xfer_done) wakes waiter
    TailVerify --> Idle: CONTROL1[6:5] leaves RUNNING/HALTED -> buffer safe to free
    PollingWait --> EnginePoisoned: Timeout or abort -> abort doorbell, quarantine buffer/pages
    IrqWait --> EnginePoisoned: Timeout or abort -> abort doorbell, quarantine buffer/pages
    TailVerify --> DeviceDead: Any register reads 0xffffffff -> rpp_mark_dead(), poison both engines
    EnginePoisoned --> [*]: Rejects new submits (-EIO) until module unload/reset
    DeviceDead --> [*]: All MMIO gated, ioctls return -ENODEV
```

---

## 22. Compiled RPP Graph Binary Container Format (`graphInitWithLoad`)

Reverse-engineered from `dNPULibrary.dll` (`0x180229740`–`0x18022a0ba`).
An unencrypted compiled RPP graph binary (`graph_param_*` / `g_weights.bin`) is
a flat stream of **16-byte little-endian TLV section headers** followed
immediately by `length` bytes of payload (next header at `offset + 0x10 + length`):

```c
struct rpp_graph_section_hdr {
    uint32_t content_type;   /* +0x00: masked with 0xff7ffff0 */
    uint32_t length;         /* +0x04: payload byte length */
    uint64_t dev_addr;       /* +0x08: target device LPDDR address (< 8 GiB / 0x200000000) */
};
```

| `content_type & 0xff7ffff0` | Section | Loader Action |
|---|---|---|
| `0x00000800` | Metadata / skip | Advance past payload |
| `0x00001000` | Input tensor header | Array of 288-byte (`0x120`) `rpp_tensor_desc` records (`name[256]`, `meta[4]`, `u64 dev_addr @ +0x110`, `u32 byte_size @ +0x118`, `u32 flags @ +0x11c`; `0x180229050`) |
| `0x00002000` | Output tensor header | Same 288-byte (`0x120`) `rpp_tensor_desc` record array |
| `0x00004000` | Queue map entry (12 B) | `{ u32 queue_id (0..9), u32 qsize, u32 qbase }` — registers up to 4 sub-queues for master `sche_desc` |
| `0x00010000` | `g_cdma_data_module%03d.bin` | DMA weights / constant tensors to `dev_addr` |
| `0x00010080` / `0x00020080` | Dynamic I/O / ext | Dynamic tensor descriptors |
| `0x00040000` | `g_cdma_desc_module%03d.bin` | DMA CDMA transfer descriptors to `dev_addr` |
| `0x00080000` | `g_kern_para_module%03d.bin` | DMA NPU kernel parameters to `dev_addr` |
| `0x00100000` | `g_kern_func_module%03d.bin` | DMA NPU kernel microcode to `dev_addr` |
| `0x00200000` | `g_q%02d_sche_desc.bin` | DMA sub-queue descriptors to `dev_addr`; master sub-queue (`q == 6`) carries `start_event_id` & `end_event_id` in its 32-byte `0x02` commands |

Note: `graph_crypt.dll` (22 KB) exports `weights_decrypt` / `weights_encrypt`
for optional encrypted weight containers. The open-source `librpp` loader
(`rpp_graph_load()` / `rpp_graph_exec()`) implements the standard unencrypted
TLV container ABI directly.

---

## 23. CDMA (`0x10_0300_0000`) & NPU Core (`0x10_0300_4000`) Init & I-Cache ABI

Reverse-engineered from `dNPULibrary.dll` (`0x18022a415`–`0x18022a5e9`,
`0x180229c4b`–`0x180229cb5`) and `firmware.bin` (`0x1094d4`, `0x10a19e`).

### 23.1 Complete Cold-Init Sequence (CDMA + Scheduler + NPU Cores)

| Step | Dev Addr (`0x10_...`) | Value | Meaning |
|---|---|---|---|
| 1 | `0x03000040` | `0x00020000` | CDMA buffer/burst config 0 |
| 2 | `0x03000044` | `0x00020000` | CDMA buffer/burst config 1 |
| 3 | `0x03000048` | `0x00021000` | CDMA buffer/burst config 2 |
| 4 | `0x03000150` | `0x00000000` | CDMA aux clear |
| 5 | `0x03000000` | `0x0a001010` | **CDMA global control / enable** |
| 6 | `0x02080194` | `1` → 1 ms → `0` | **Scheduler soft-reset pulse** |
| 7 | `0x02080180` | `0x00000011` | Scheduler arb/dispatch config |
| 8 | `0x020800f8` | `0x00000010` | Scheduler IRQ/status config |
| 9 | `0x020800fc` | `0x03004000` | **Bind scheduler to NPU Core base** |
| 10 | `0x02080104/108/10c` | `0` | Clear scheduler IRQ/cfg regs |
| 11 | `0x0300401c` | `0x00000003` | **Enable NPU Core 0 & Core 1** |
| 12 | `0x02080190` | `0x00000006` | `SCHED_MODE` |
| 13 | `0x02080110..0x138` | `0x00000010` | 11 × `SCHED_Q_CREDIT` |
| 14 | `0x020800f0` | `ring_sz \| BIT(29)` | `SCHED_CTRL` ring enable strobe |
| 15 | `Q0..Q9` | `HEAD/TAIL/START=1` | Arm all 10 hardware queues |

### 23.2 NPU Core Registers (`0x10_0300_4000`) & I-Cache Invalidation

| Dev Addr (`0x10_...`) | Access | Description |
|---|---|---|
| `0x03004000` | RO | `CORE_BUSY` (`[1:0]`, `1=BUSY, 0=IDLE`) |
| `0x0300401c` | RW | `CORE_ENABLE` (`0x3` = enable cores 0 & 1) |
| `0x03004050` / `0x03004054` | RO | Core PC / progress counters (polled by MPU hang monitor `0x10a19e`) |
| `0x03004070` / `0x03004074` | RO | 64-bit Core cycle counter (`0x1094d4`) |
| `0x03004080` | WO | `ICACHE_INV_TRIG`: write `1` to invalidate `[START .. END)` |
| `0x03004084` | RW | `ICACHE_INV_START`: DDR start addr of `g_kern_func` |
| `0x03004088` | RW | `ICACHE_INV_END`: DDR end addr (`dev_addr + length`) |

Whenever `RPP_SEC_KERN_FUNC` (`0x00100000`) is loaded by `rpp_graph_load()`,
write `dev_addr` → `0x03004084`, `dev_addr + length` → `0x03004088`, and
`1` → `0x03004080` so the NPU cores fetch fresh microcode from LPDDR.

### 23.3 CDMA Channel Registers (`0x10_0300_0008`–`0x10_0300_0094`)

From `dNPULibrary.dll` (`0x18022b61e`–`0x18022b899`, format string `"Ch%d busy: desc_addr_hi=..., desc_addr_lo=..., src_hi=..., src_lo=..., dst_hi=..., dst_lo=..., len=..."`):

| Channel | `desc_addr_hi/lo` | `src_hi/lo` | `dst_hi/lo` | `len` |
|---|---|---|---|---|
| Ch 0 | `0x03000008` / `0x0c` | `0x03000018` / `0x1c` | `0x03000020` / `0x24` | `0x03000028` |
| Ch 1 | `0x03000010` / `0x14` | `0x0300002c` / `0x30` | `0x03000034` / `0x38` | `0x0300003c` |
| Ch 2 | `0x03000050` / `0x54` | `0x03000060` / `0x64` | `0x03000068` / `0x6c` | `0x03000070` |
| Ch 3 | `0x03000058` / `0x5c` | `0x03000074` / `0x78` | `0x0300007c` / `0x80` | `0x03000084` |

- `0x03000090` (WO): Debug channel select; `0x03000094` (RO): Debug status dword.
- Writing `desc_addr_lo` (`+0x00c`, `+0x014`, `+0x054`, `+0x05c`) **immediately launches** CDMA Ch0–Ch3 to fetch a 64-byte descriptor from `{desc_addr_hi[7:0], desc_addr_lo}`.
- All `*_hi` address registers are 8-bit (`[39:32]` of the 40-bit SoC address space).

### 23.4 Live-Verified Silicon Findings (2026-12-08, `1F2E:00C1`)

- **On-Chip NPU SRAM**: **`0x10_0600_0000`** is live, directly host-accessible R/W SRAM (also observed as CDMA Ch1 boot destination `dst_hi=0x10, dst_lo=0x06000000`).
- **64-Byte CDMA 4D Sub-Descriptor (`g_cdma_desc`, from `dNPULibrary.dll` `0x180236c82`)**:
  - `+0x18..+0x24`: `blk_length0`, `blk_length1`, `blk_length2`, `blk_length3` (`4 × u32`)
  - `+0x28..+0x3c`: `src_stride0`, `dst_stride0`, `src_stride1`, `dst_stride1`, `src_stride2`, `dst_stride2` (`6 × u32`)
- **Kernel Parameter Table (`g_kern_para`, from `dNPULibrary.dll` `0x180236f45`)**:
  - `+0x48`: `u32 num_params`
  - `+0x50`: array of `u64` entries packed as `{ id:16, offs:16, size:16, padding:16 }`
- **NPU Core (`0x10_0300_4000`) Live Register Map & `op=0x00` Launch**:
  - `+0x000`: `0x00000f00` when idle; transitions to `0x00000003` (`[1:0]` = Core 0 & Core 1 BUSY) when Scheduler executes a 32-byte command with **`w0 & 0x1f == 0x00`** on `Q2`.
  - `+0x014` (`0x2` idle → `0x500` active), `+0x044` (`0x2` idle → `0xd00` active), `+0x07c` = `0x20200902` (HW date; Scheduler `+0x184` = `0x20200807`).
  - `+0x070`/`+0x074`: 64-bit Core cycle counter verified ticking at **~922 MHz** while cores execute.
  - RW registers: `+0x024`, `+0x028`, `+0x02c` (14-bit `0x3fff` mask), `+0x030`, `+0x034`, `+0x058`, `+0x064` (1-bit, reset `1`), `+0x068` (reset `0xffffffff`), `+0x084`, `+0x088`.
- **CRG (`0x10_1002_0000`) & RSTGEN (`0x10_1002_1000`)** (from `firmware.bin` MPU DCCM `0x10_1018_0000`):
  - `RSTGEN +0x18` (`0x10_1002_1018`, default `0x0007071f`): pulsing `[19:16]` (`& 0xfff0ffff` → restore) cleanly resets CDMA (`CDMA_IDLE` → `0x001e00ff`). Do **not** clear `RSTGEN +0x1c`/`+0x20` while PCIe eDMA is active (fences eDMA).
