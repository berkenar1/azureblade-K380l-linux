#!/bin/bash
# Automated driver test: build -> pack initramfs -> boot QEMU -> grade the log.
#
#   vm/test.sh [--card] [--params "dma_enable=1"] [--timeout 60] [--no-build]
#
# default : plain QEMU, NO hardware. Only checks the module builds, loads and
#           unloads cleanly (probe never runs - no device present).
# --card  : passes 0000:04:00.0 through via vfio-pci (needs sudo). The host is
#           shielded by the IOMMU; a crash only kills the guest.
# Exit code: 0 = PASS, 1 = FAIL (oops/panic/BUG/timeout/etc.), 2 = setup error.
set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BDF=0000:04:00.0
CARD=0 PARAMS="" TMO=60 BUILD=1
while [ $# -gt 0 ]; do
	case $1 in
	--card) CARD=1 ;;
	--params) PARAMS=${2// /,}; shift ;;
	--timeout) TMO=$2; shift ;;
	--no-build) BUILD=0 ;;
	-h|--help) sed -n 2,12p "$0"; exit 0 ;;
	*) echo "unknown arg $1"; exit 2 ;;
	esac; shift
done

LOG="$ROOT/vm/logs/$(date +%Y%m%d-%H%M%S)$([ $CARD = 1 ] && echo -card).log"
mkdir -p "$ROOT/vm/logs"

if [ $BUILD = 1 ]; then
	echo "== build module + tools"
	make -C "$ROOT/driver" clean >/dev/null 2>&1
	make -C "$ROOT/driver" W=1 2>&1 | tee "$ROOT/vm/logs/build.log" | grep -E 'warning|error' 
	[ -f "$ROOT/driver/rpp.ko" ] || { echo "BUILD FAILED"; exit 2; }
	grep -q ' error' "$ROOT/vm/logs/build.log" && { echo "BUILD FAILED"; exit 2; }
	echo "== pack initramfs"
	"$ROOT/vm/build_initramfs.sh" >/dev/null || { echo "initramfs failed"; exit 2; }
fi

KERNEL=/usr/lib/modules/$(uname -r)/vmlinuz
QARGS=(-machine q35,accel=kvm -cpu host -m 1G -smp 2 -kernel "$KERNEL"
  -initrd "$ROOT/vm/initramfs.cpio.gz" -nographic -no-reboot
  -append "console=ttyS0 loglevel=8 panic=-1 rdinit=/init rpp_params=$PARAMS")
PRE=()
if [ $CARD = 1 ]; then
	[ $EUID = 0 ] || { echo "--card needs sudo"; exit 2; }
	echo "== binding $BDF to vfio-pci"
	modprobe vfio-pci
	if [ -e /sys/bus/pci/devices/$BDF/driver ]; then
		DRV=$(basename "$(readlink /sys/bus/pci/devices/$BDF/driver)")
		[ "$DRV" = rpp ] && { echo "== unloading host rpp module"; rmmod rpp || exit 2; }
		[ -e /sys/bus/pci/devices/$BDF/driver ] && echo $BDF > /sys/bus/pci/devices/$BDF/driver/unbind
	fi
	echo vfio-pci > /sys/bus/pci/devices/$BDF/driver_override
	echo $BDF > /sys/bus/pci/drivers_probe
	[ "$(basename "$(readlink /sys/bus/pci/devices/$BDF/driver)")" = vfio-pci ] || { echo "vfio-pci did not bind $BDF"; exit 2; }
	trap 'echo "" > /sys/bus/pci/devices/$BDF/driver_override; echo $BDF > /sys/bus/pci/devices/$BDF/driver/unbind 2>/dev/null; echo $BDF > /sys/bus/pci/drivers_probe 2>/dev/null' EXIT
	QARGS+=(-device vfio-pci,host=$BDF)
fi

echo "== boot guest (timeout ${TMO}s) -> $LOG"
# Guest serial goes through a pipe; each line is fsync'd to the log so it
# survives if the HOST dies (a card that drops off the bus can take the
# host down with it, IOMMU or not).
timeout -k 5 "$TMO" qemu-system-x86_64 "${QARGS[@]}" </dev/null 2>&1 |
	while IFS= read -r line; do printf '%s\n' "$line" >> "$LOG"; sync "$LOG" 2>/dev/null; done
RC=${PIPESTATUS[0]}

echo "== verdict"
FAIL=0
bad() { echo "FAIL: $1"; FAIL=1; }
[ $RC = 124 ] || [ $RC = 137 ] && bad "guest hung (timeout) - likely device/DMA hang"
grep -qE 'Kernel panic|Oops|BUG:|general protection|Call Trace|UBSAN|KASAN|soft lockup|hung task|DMAR.*fault|DMA.*fault' "$LOG" && bad "kernel fault in log"
grep -q 'module loaded' "$LOG" || bad "module did not load"
grep -q '\[init\] done' "$LOG" || bad "guest never reached clean shutdown"
[ "$(grep -c '\[init\] module unloaded' "$LOG")" = 2 ] || bad "unload/reload cycle did not complete"
if [ $CARD = 1 ]; then
	grep -q '/dev/rpp[0-9]* ready' "$LOG" || bad "probe did not complete"
	grep -q 'MPU firmware booted\|already loaded' "$LOG" || echo "NOTE: MPU not reported booted (not necessarily a failure)"
	grep -q 'DMA data path works' "$LOG" || bad "DMA round-trip failed"
	grep -q 'MPU power control works' "$LOG" || bad "MPU power control (0x914/0x915/0x916) failed"
	grep -q 'events and zero-copy DMA work' "$LOG" || bad "events / zero-copy DMA (0x90a/b/e/f/0x910) failed"
fi
grep -E 'rpp|\[init\]|eDMA|MPU|DMA|BAR0|power|event|MSI' "$LOG" | tail -45
[ -n "${SUDO_UID:-}" ] && chown -R "$SUDO_UID:$SUDO_GID" "$ROOT/driver" "$ROOT/vm" 2>/dev/null
[ $FAIL = 0 ] && echo "PASS" || echo "FAILED - full log: $LOG"
exit $FAIL
