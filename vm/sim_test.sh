#!/bin/bash
# Hardware-free test of the ioctl layer: boots a KVM guest with NO card,
# loads rpp.ko sim=1 (software card, rpp_sim.c), runs tools/rpp_ioctl_test
# and tools/rpp_test with the mailbox off and on. No sudo needed; cannot
# touch the real device. Exit 0 = PASS.
#   vm/sim_test.sh [--kasan-free]   (uses the host kernel)
set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
T="${JCODE_SCRATCH_DIR:-${TMPDIR:-/tmp}}/rpp-sim.$$"
mkdir -p "$T/build" "$T/root"/{proc,sys,dev}
cp "$ROOT"/driver/*.c "$ROOT"/driver/*.h "$ROOT"/driver/Makefile "$T/build/"
make -C "$T/build" W=1 2>&1 | grep -E 'warning|error'
[ -f "$T/build/rpp.ko" ] || { echo "BUILD FAILED"; exit 2; }
cp "$T/build/rpp.ko" "$T/root/"
gcc -static -O2 -o "$T/root/init" "$ROOT/vm/sim_init.c" || exit 2
gcc -static -O2 -Wall -Wextra -o "$T/root/rpp_test" "$ROOT/tools/rpp_test.c" || exit 2
gcc -static -O2 -Wall -Wextra -o "$T/root/rpp_ioctl_test" "$ROOT/tools/rpp_ioctl_test.c" || exit 2
(cd "$T/root" && find . | cpio -o -H newc --quiet | gzip -1) > "$T/initrd.gz"
LOG="$T/guest.log"
timeout -k 5 120 qemu-system-x86_64 -machine q35,accel=kvm -cpu host -m 1G -smp 2 \
	-kernel /usr/lib/modules/$(uname -r)/vmlinuz -initrd "$T/initrd.gz" \
	-nographic -no-reboot -append "console=ttyS0 loglevel=4 panic=-1 rdinit=/init iommu=off" \
	</dev/null >"$LOG" 2>&1
RC=$?
FAIL=0
bad() { echo "FAIL: $1"; FAIL=1; }
[ $RC = 124 ] && bad "guest timed out"
grep -qaE 'Oops|BUG:|general protection|Call Trace|WARNING:|KASAN|UBSAN|refcount_t' "$LOG" && bad "kernel warning/oops"
grep -aE '^(PASS|FAIL|SUMMARY|info)|\[sim\]|\[[+-]\]' "$LOG"
[ "$(grep -ac 'rpp_ioctl_test rc=0' "$LOG")" = 2 ] || bad "rpp_ioctl_test failed"
[ "$(grep -ac 'rpp_test rc=0' "$LOG")" = 2 ] || bad "rpp_test failed"
[ "$(grep -ac '\[sim\] unloaded' "$LOG")" = 2 ] || bad "module did not unload cleanly"
grep -qa 'MPU power control works' "$LOG" || bad "power control check missing"
grep -qa 'events and zero-copy DMA work' "$LOG" || bad "events/zc check missing"
[ $FAIL = 0 ] && echo "PASS (log $LOG)" || { echo "FAILED (log $LOG)"; grep -aE 'Oops|BUG|WARNING|Call Trace' -A25 "$LOG" | head -60; }
exit $FAIL
