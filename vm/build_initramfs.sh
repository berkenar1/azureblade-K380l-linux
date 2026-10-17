#!/bin/bash
# Builds vm/initramfs.cpio.gz: static init + rpp.ko + firmware + rpp_test
set -e
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
W="$ROOT/vm/rootfs"
rm -rf "$W"; mkdir -p "$W"/{proc,sys,dev,lib/firmware/rpp}
gcc -static -O2 -o "$W/init" "$ROOT/vm/init.c"
gcc -static -O2 -o "$W/rpp_test" "$ROOT/tools/rpp_test.c"
cp "$ROOT/driver/rpp.ko" "$W/rpp.ko"
cp "$ROOT"/extracted/code*/Source/{firmware,config}.bin "$W/lib/firmware/rpp/"
(cd "$W" && find . | cpio -o -H newc --quiet | gzip -9) > "$ROOT/vm/initramfs.cpio.gz"
ls -l "$ROOT/vm/initramfs.cpio.gz"
