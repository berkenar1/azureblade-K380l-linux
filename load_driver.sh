#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# 1. Install firmware if missing
if [ ! -f /lib/firmware/rpp/firmware.bin ] || [ ! -f /lib/firmware/rpp/config.bin ]; then
    echo "[*] Firmware not found in /lib/firmware/rpp, installing..."
    "$DIR/install_firmware.sh"
fi

# 2. Unload existing module if loaded
if lsmod | grep -q "^rpp "; then
    echo "[*] Unloading existing rpp module..."
    sudo rmmod rpp
fi

# 3. Insert new module
echo "[*] Inserting driver/rpp.ko..."
sudo insmod "$DIR/driver/rpp.ko"

# 4. Check dmesg
echo ""
echo "[*] Kernel log output:"
sudo dmesg | tail -n 20

# 5. Check character device
if [ -c /dev/rpp0 ]; then
    echo ""
    echo "[+] /dev/rpp0 successfully created:"
    ls -l /dev/rpp0
    sudo chmod 666 /dev/rpp0
    echo ""
    echo "[*] Running verification tool..."
    "$DIR/tools/rpp_test"
else
    echo "[-] /dev/rpp0 not found. Check dmesg above for errors."
fi
