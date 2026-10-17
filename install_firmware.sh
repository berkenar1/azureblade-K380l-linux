#!/bin/bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FW_SRC="$DIR/extracted/code\$GetExtractPath\$/Source"
FW_DST="/lib/firmware/rpp"

echo "[*] Creating $FW_DST..."
sudo mkdir -p "$FW_DST"

echo "[*] Copying firmware.bin and config.bin to $FW_DST..."
sudo cp "$FW_SRC/firmware.bin" "$FW_DST/"
sudo cp "$FW_SRC/config.bin" "$FW_DST/"

echo "[+] Firmware installed successfully in $FW_DST:"
ls -lh "$FW_DST"
