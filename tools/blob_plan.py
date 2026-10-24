#!/usr/bin/env python3
"""Independent decoder of the RPP blob DMA plan, written straight from the
Windows decompilation of FUN_14000c348 (not from driver/rpp_blob.c), so the two
can be diffed. CRC table is read out of rpp_drv_win.sys itself.

usage: tools/blob_plan.py <rpp_drv_win.sys> <firmware.bin> <config.bin> [chip]
"""
import struct
import sys


def pe_reader(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    ns = struct.unpack_from('<H', d, pe + 6)[0]
    osz = struct.unpack_from('<H', d, pe + 20)[0]
    base = struct.unpack_from('<Q', d, pe + 48)[0]
    secs = []
    for i in range(ns):
        s = pe + 24 + osz + i * 40
        vsz, va, rsz, rp = struct.unpack_from('<IIII', d, s + 8)
        secs.append((va, vsz, rp))

    def rd(addr, n):
        rva = addr - base
        for va, vsz, rp in secs:
            if va <= rva < va + vsz:
                return d[rp + rva - va: rp + rva - va + n]
        raise KeyError(hex(addr))
    return rd


def main():
    sysf, fwf, cfgf = sys.argv[1:4]
    chip = int(sys.argv[4], 0) if len(sys.argv) > 4 else 7
    T = struct.unpack('<256I', pe_reader(sysf)(0x1400168c0, 1024))

    def bwd(b):  # FUN_14000bdb8(blob+len-1, len-4)
        c = 0xffffffff
        for i in range(len(b) - 1, 3, -1):
            c = ((c << 8) & 0xffffffff) ^ T[(c >> 24) ^ b[i]]
        return c

    u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]
    u16 = lambda b, o: struct.unpack_from('<H', b, o)[0]
    u64 = lambda b, o: struct.unpack_from('<Q', b, o)[0]

    cfg = open(cfgf, 'rb').read()
    assert u32(cfg, 0) == 0xcacc and bwd(cfg) == 0
    e, s = 8, u32(cfg, 8)
    for _ in range(100):
        if u16(cfg, e + 0x3a) == chip or u32(cfg, s) == 0xffffffff:
            break
        e = u32(cfg, s)
        s = u32(cfg, e)
    ver, base, sel = u16(cfg, e + 0x40), u32(cfg, e + 0x44), u32(cfg, e + 0x38)
    freq = (u32(cfg, e + 0x28 + (sel & 0xf) * 4) >> 21) * 2 if (sel & 0xf) < 4 else 0
    print('config rc=0 version=%u cmd_base=%#x chip=%#x sel=%#x fw_sel=%#x max_freq=%u'
          % (ver, base, u16(cfg, e + 0x3a), sel, sel, freq))
    for el in (e, s):
        print('cfg %#x off=%#x len=%#x tmo=1000' % (u64(cfg, el + 8), el + 16, u32(cfg, el + 4)))

    fw = open(fwf, 'rb').read()
    assert u32(fw, 0) == 0xcacc and u32(fw, 0x10) < 0x10001 and bwd(fw) == 0
    print('firmware rc=0 patch hdr+0x14=%#x' % (sel & 0xf))
    print('fw 0x10100410c0 off=0 len=%#x tmo=1000' % u32(fw, 0xc))
    e = u32(fw, 0xc)
    s = u32(fw, e)
    for _ in range(100):
        print('fw %#x off=%#x len=%#x tmo=100000' % (u64(fw, e + 8), e + 16, u32(fw, e + 4)))
        print('fw %#x off=%#x len=%#x tmo=1000' % (u64(fw, s + 8), s + 16, u32(fw, s + 4)))
        if u32(fw, s) == 0xffffffff:
            break
        e = u32(fw, s)
        s = u32(fw, e)


main()
