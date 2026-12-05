#!/bin/bash
# Native QEMU/KVM launcher for the already-installed Windows 11 image in
# vm/win/storage/data.img (created by win_container.sh). No Podman, no noVNC,
# no container networking — opens a native GTK window (or VNC with --vnc).
#
# Usage:
#   sudo ./vm/win_vm.sh --card               # Boot Win11 + AzureBlade VFIO
#   sudo ./vm/win_vm.sh --card --trace-mmio  # Boot + log BAR MMIO writes/reads
#   ./vm/win_vm.sh                           # Boot Win11 without card
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
STORAGE="$ROOT/vm/win/storage"
SHARE="$ROOT/vm/win/share"
DISK="$STORAGE/data.img"
ROM="$STORAGE/windows.rom"
VARS="$STORAGE/windows.vars"
BDF="0000:04:00.0"

CARD=0
TRACE=0
MEM="8G"
CPUS="6"
VNC=0

while [ $# -gt 0 ]; do
	case "$1" in
	--card) CARD=1 ;;
	--trace-mmio) TRACE=1 ;;
	--mem) MEM="${2:?missing mem}"; shift ;;
	--cpus) CPUS="${2:?missing cpus}"; shift ;;
	--vnc) VNC=1 ;;
	-h|--help) sed -n '2,10p' "$0"; exit 0 ;;
	*) echo "Unknown option: $1" >&2; exit 2 ;;
	esac
	shift
done

[ -f "$DISK" ] || { echo "Missing $DISK" >&2; exit 2; }
[ -f "$ROM" ] || { echo "Missing $ROM" >&2; exit 2; }
[ -f "$VARS" ] || { echo "Missing $VARS" >&2; exit 2; }

mkdir -p "$SHARE" "$ROOT/vm/logs"
if [ -f "$ROOT/yalc037fft930gh0.exe" ] && [ ! -f "$SHARE/yalc037fft930gh0.exe" ]; then
	cp "$ROOT/yalc037fft930gh0.exe" "$SHARE/"
fi

# Make sure no leftover podman container holds data.img
if command -v podman >/dev/null 2>&1; then
	podman rm -f azureblade-win11 >/dev/null 2>&1 || true
	if [ "$EUID" = 0 ] && [ -n "${SUDO_USER:-}" ]; then
		sudo -u "$SUDO_USER" podman rm -f azureblade-win11 >/dev/null 2>&1 || true
	fi
fi

cleanup() {
	if [ "$CARD" = 1 ]; then
		echo "" > "/sys/bus/pci/devices/$BDF/driver_override" 2>/dev/null || true
		echo "$BDF" > "/sys/bus/pci/devices/$BDF/driver/unbind" 2>/dev/null || true
		echo "$BDF" > /sys/bus/pci/drivers_probe 2>/dev/null || true
	fi
	if [ -n "${SUDO_UID:-}" ]; then
		chown -R "$SUDO_UID:$SUDO_GID" "$ROOT/vm/win" "$ROOT/vm/logs" 2>/dev/null || true
	fi
}
trap cleanup EXIT

MAC="02:CA:11:50:73:BC"
[ -f "$STORAGE/windows.mac" ] && MAC="$(tr -d '\r\n' < "$STORAGE/windows.mac")"

QARGS=(
	-nodefaults
	-machine type=q35,smm=off,graphics=off,vmport=off,dump-guest-core=off,hpet=off,accel=kvm
	-enable-kvm
	-global kvm-pit.lost_tick_policy=discard
	-cpu host,kvm=on,l3-cache=on,+hypervisor,migratable=no,-vmx,+invtsc,hv_passthrough
	-smp "$CPUS,sockets=1,dies=1,cores=$CPUS,threads=1"
	-m "$MEM"
	-name Windows,process=windows
	-smbios type=1,serial=PF5PAN2Y
	-device virtio-vga
	-device qemu-xhci,id=xhci,p2=7,p3=7
	-device usb-tablet
	-netdev user,id=hostnet0
	-device "virtio-net-pci,id=net0,netdev=hostnet0,romfile=,mac=$MAC"
	-drive "file=$DISK,id=data3,format=raw,cache=none,aio=native,discard=unmap,detect-zeroes=on,if=none"
	-device virtio-scsi-pci,id=data3,bus=pcie.0,addr=0xa,iothread=io2,hotplug=off
	-device scsi-hd,drive=data3,bus=data3.0,channel=0,scsi-id=0,lun=0,rotation_rate=1,bootindex=3
	-object iothread,id=io2
	-drive "id=share0,if=none,format=raw,readonly=on,file=fat:ro:$SHARE"
	-device usb-storage,drive=share0,removable=on
	-rtc base=localtime
	-global ICH9-LPC.disable_s3=1
	-global ICH9-LPC.disable_s4=1
	-drive "file=$ROM,if=pflash,unit=0,format=raw,readonly=on"
	-drive "file=$VARS,if=pflash,unit=1,format=raw"
	-object rng-random,id=objrng0,filename=/dev/urandom
	-device virtio-rng-pci,rng=objrng0,id=rng0,bus=pcie.0
	-fw_cfg name=opt/org.tianocore/UninstallMemAttrProtocol,string=y
)

if [ "$VNC" = 1 ] || [ -z "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ]; then
	echo "== display: VNC on 127.0.0.1:5900"
	QARGS+=(-display vnc=127.0.0.1:0)
else
	QARGS+=(-display gtk,gl=off)
fi

if [ "$CARD" = 1 ]; then
	[ "$EUID" = 0 ] || { echo "--card needs sudo" >&2; exit 2; }
	echo "== binding $BDF to vfio-pci"
	modprobe vfio-pci
	if [ -e "/sys/bus/pci/devices/$BDF/driver" ]; then
		DRV=$(basename "$(readlink "/sys/bus/pci/devices/$BDF/driver")")
		[ "$DRV" = rpp ] && { echo "== unloading host rpp module"; rmmod rpp; }
		[ -e "/sys/bus/pci/devices/$BDF/driver" ] && echo "$BDF" > "/sys/bus/pci/devices/$BDF/driver/unbind"
	fi
	echo vfio-pci > "/sys/bus/pci/devices/$BDF/driver_override"
	echo "$BDF" > /sys/bus/pci/drivers_probe
	[ "$(basename "$(readlink "/sys/bus/pci/devices/$BDF/driver")")" = vfio-pci ] || {
		echo "vfio-pci did not bind $BDF" >&2; exit 2
	}
	QARGS+=(
		-device "pcie-root-port,id=rp0,bus=pcie.0,slot=1,chassis=1,pref64-reserve=256M,mem-reserve=16M"
		-device "vfio-pci,host=$BDF,bus=rp0,x-pci-sub-vendor-id=0x17aa,x-pci-sub-device-id=0x3801"
	)
fi

if [ "$TRACE" = 1 ]; then
	TLOG="$ROOT/vm/logs/win-mmio-$(date +%Y%m%d-%H%M%S).log"
	echo "== VFIO MMIO trace -> $TLOG"
	QARGS+=(-trace "vfio_region_write*" -trace "vfio_region_read*" -D "$TLOG")
fi

echo "== launching native QEMU Windows 11 (RAM=$MEM, vCPUs=$CPUS, card=$CARD)"
exec qemu-system-x86_64 "${QARGS[@]}"
