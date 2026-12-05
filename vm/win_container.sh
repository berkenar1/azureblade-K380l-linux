#!/bin/bash
# Omarchy-style unattended Windows 11 VM using Podman + dockurr/windows.
# Automatically downloads the official Windows 11 ISO, installs unattended,
# and exposes the desktop at http://127.0.0.1:8006 (and RDP on 127.0.0.1:3389).
#
# Usage:
#   1) Boot with AzureBlade (0000:04:00.0) passed through via VFIO (needs sudo):
#        sudo ./vm/win_container.sh --card [--storage /path/to/existing/storage]
#   2) Boot with VFIO + live BAR MMIO trace (writes vm/logs/win-mmio-*.log):
#        sudo ./vm/win_container.sh --card --trace-mmio [--storage /path/to/existing/storage]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WINDIR="$ROOT/vm/win"
STORAGE="$WINDIR/storage"
SHARE="$WINDIR/share"
BDF="0000:04:00.0"

CARD=0
TRACE=0
RAM="8G"
CORES="6"
DISK_SIZE="64G"

while [ $# -gt 0 ]; do
	case "$1" in
	--card) CARD=1 ;;
	--trace-mmio) TRACE=1 ;;
	--mem) RAM="${2:?missing mem}"; shift ;;
	--cpus) CORES="${2:?missing cpus}"; shift ;;
	--storage) STORAGE="${2:?missing storage dir}"; shift ;;
	-h|--help) sed -n '2,13p' "$0"; exit 0 ;;
	*) echo "Unknown option: $1" >&2; exit 2 ;;
	esac
	shift
done

RUNTIME=""
if command -v podman >/dev/null 2>&1; then
	RUNTIME="podman"
elif command -v docker >/dev/null 2>&1; then
	RUNTIME="docker"
else
	echo "Neither podman nor docker found." >&2
	exit 2
fi

mkdir -p "$STORAGE" "$SHARE" "$ROOT/vm/logs"
if [ -f "$ROOT/yalc037fft930gh0.exe" ] && [ ! -f "$SHARE/yalc037fft930gh0.exe" ]; then
	cp "$ROOT/yalc037fft930gh0.exe" "$SHARE/"
fi

cleanup() {
	if [ "$CARD" = 1 ]; then
		echo "" > "/sys/bus/pci/devices/$BDF/driver_override" 2>/dev/null || true
		echo "$BDF" > "/sys/bus/pci/devices/$BDF/driver/unbind" 2>/dev/null || true
		echo "$BDF" > /sys/bus/pci/drivers_probe 2>/dev/null || true
	fi
	if [ -n "${SUDO_UID:-}" ]; then
		chown -R "$SUDO_UID:$SUDO_GID" "$WINDIR" "$ROOT/vm/logs" 2>/dev/null || true
	fi
}
trap cleanup EXIT

# Stop any existing azureblade-win11 container (both rootful and rootless under SUDO_USER)
# so it releases port 8006 and unlocks data.img before we start.
"$RUNTIME" stop -t 15 azureblade-win11 >/dev/null 2>&1 || true
"$RUNTIME" rm -f azureblade-win11 >/dev/null 2>&1 || true
if [ "$EUID" = 0 ] && [ -n "${SUDO_USER:-}" ]; then
	sudo -u "$SUDO_USER" "$RUNTIME" stop -t 15 azureblade-win11 >/dev/null 2>&1 || true
	sudo -u "$SUDO_USER" "$RUNTIME" rm -f azureblade-win11 >/dev/null 2>&1 || true
fi

# Verify data.img is not still locked by another QEMU process
if [ -f "$STORAGE/data.img" ] && command -v fuser >/dev/null 2>&1; then
	if fuser "$STORAGE/data.img" >/dev/null 2>&1; then
		echo "ERROR: $STORAGE/data.img is still in use by another process:" >&2
		fuser -v "$STORAGE/data.img" >&2 || true
		echo "Stop that VM first, then re-run this script." >&2
		exit 1
	fi
fi

# Rootful Podman uses netavark bridge + DNAT for -p 127.0.0.1:8006:8006;
# route_localnet=1 is required so loopback DNAT packets aren't dropped as martians,
# and ufw (if active) must permit local podman0 bridge traffic.
if [ "$EUID" = 0 ]; then
	sysctl -qw net.ipv4.conf.all.route_localnet=1 2>/dev/null || true
	if command -v ufw >/dev/null 2>&1 && systemctl is-active --quiet ufw 2>/dev/null; then
		ufw allow in on podman0 >/dev/null 2>&1 || true
		ufw route allow in on podman0 >/dev/null 2>&1 || true
		ufw route allow out on podman0 >/dev/null 2>&1 || true
	fi
fi

ARGS=(
	run --rm -it
	--name azureblade-win11
	--ip 10.88.0.50
	--device /dev/kvm
	--device /dev/net/tun
	--cap-add NET_ADMIN
	-p 127.0.0.1:8006:8006
	-p 127.0.0.1:3389:3389/tcp
	-e "VERSION=11"
	-e "RAM_SIZE=$RAM"
	-e "CPU_CORES=$CORES"
	-e "DISK_SIZE=$DISK_SIZE"
	-v "$STORAGE:/storage"
	-v "$SHARE:/data"
)

QEMU_EXTRA=""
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
	GRP=$(basename "$(readlink -f "/sys/bus/pci/devices/$BDF/iommu_group")")
	echo "== passing VFIO group $GRP (/dev/vfio/$GRP) + $BDF"
	ARGS+=(
		--privileged
		--device /dev/vfio/vfio
		--device "/dev/vfio/$GRP"
		--ulimit memlock=-1:-1
	)
	QEMU_EXTRA="-device pcie-root-port,id=rp0,bus=pcie.0,slot=1,chassis=1,pref64-reserve=256M,mem-reserve=16M -device vfio-pci,host=$BDF,bus=rp0,x-pci-sub-vendor-id=0x17aa,x-pci-sub-device-id=0x3801"
fi

if [ "$TRACE" = 1 ]; then
	TLOG="win-mmio-$(date +%Y%m%d-%H%M%S).log"
	echo "== VFIO MMIO trace -> $ROOT/vm/logs/$TLOG"
	ARGS+=(-v "$ROOT/vm/logs:/logs")
	QEMU_EXTRA="$QEMU_EXTRA -trace vfio_region_write* -trace vfio_region_read* -D /logs/$TLOG"
fi

if [ -n "$QEMU_EXTRA" ]; then
	ARGS+=(-e "ARGUMENTS=$QEMU_EXTRA")
fi

echo "== starting Windows container via $RUNTIME"
echo "== open http://10.88.0.50:8006 in your browser (RDP: 10.88.0.50:3389, shared folder: \\\\host.lan\\Data)"
"$RUNTIME" "${ARGS[@]}" docker.io/dockurr/windows
