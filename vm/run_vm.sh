#!/bin/bash
# Passes the AzureBlade card (04:00.0) through to a throwaway QEMU guest.
# Run with sudo. Rebinds the card to vfio-pci, restores it afterwards.
set -e
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BDF=0000:04:00.0
modprobe vfio-pci
echo vfio-pci > /sys/bus/pci/devices/$BDF/driver_override
echo $BDF > /sys/bus/pci/drivers_probe
trap 'echo "" > /sys/bus/pci/devices/$BDF/driver_override; echo $BDF > /sys/bus/pci/devices/$BDF/driver/unbind 2>/dev/null || true' EXIT
qemu-system-x86_64 -machine q35,accel=kvm -cpu host -m 1G -smp 2 \
  -kernel /usr/lib/modules/$(uname -r)/vmlinuz \
  -initrd "$ROOT/vm/initramfs.cpio.gz" \
  -append "console=ttyS0 loglevel=8 panic=-1 rdinit=/init" \
  -device vfio-pci,host=$BDF \
  -nographic -no-reboot
