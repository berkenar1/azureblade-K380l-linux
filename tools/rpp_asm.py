#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""
rpp_asm.py - Micro-Assembler & Disassembler for AzurEngine / AzureBlade RPP NPU

Assembles human-readable .rasm programs into executable 16-byte TLV .rpp graph
binaries runnable directly via `rpp_cli run` / `rpp_exec --graph` / `librpp`.
Also disassembles any compiled RPP TLV graph binary (`--disasm`).

Directives:
  .input  <name> <ddr_addr> <byte_size>
  .output <name> <ddr_addr> <byte_size>
  .data       <ddr_addr> <u32 ...>
  .cdma_desc  <ddr_addr> <u32 ...>
  .kern_para  <ddr_addr> <u32 ...>
  .kern_func  <ddr_addr> <u32 ...>
  .queue  <q_id> <ddr_addr>

Scheduler instructions (inside .queue, each encodes to 32 bytes / 256 bits):
  START   <event_id>
  END     <event_id>
  END_IRQ <event_id>
  REGW3   <val0> <reg0>, <val1> <reg1>, <val2> <reg2>
  KICK_Q  <q_id> <head_addr> <tail_addr>
  RAW     <w0> <w1> <w2> <w3> <w4> <w5> <w6> <w7>
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

RPP_SEC_TYPE_MASK = 0xFF7FFFF0
RPP_SEC_META = 0x00000800
RPP_SEC_IO_INPUT = 0x00001000
RPP_SEC_IO_OUTPUT = 0x00002000
RPP_SEC_QUEUE_MAP = 0x00004000
RPP_SEC_CDMA_DATA = 0x00010000
RPP_SEC_CDMA_DESC = 0x00040000
RPP_SEC_KERN_PARA = 0x00080000
RPP_SEC_KERN_FUNC = 0x00100000
RPP_SEC_SCHE_DESC = 0x00200000

RPP_SCHE_CMD_MAGIC = 0xFFF1C105
RPP_SCHED_DEV_BASE = 0x02080000
RPP_TENSOR_DESC_SIZE = 0x120

SEC_NAMES = {
    RPP_SEC_META: "META",
    RPP_SEC_IO_INPUT: "IO_INPUT",
    RPP_SEC_IO_OUTPUT: "IO_OUTPUT",
    RPP_SEC_QUEUE_MAP: "QUEUE_MAP",
    RPP_SEC_CDMA_DATA: "CDMA_DATA",
    RPP_SEC_CDMA_DESC: "CDMA_DESC",
    RPP_SEC_KERN_PARA: "KERN_PARA",
    RPP_SEC_KERN_FUNC: "KERN_FUNC",
    RPP_SEC_SCHE_DESC: "SCHE_DESC",
}


def parse_int(tok: str) -> int:
    return int(tok.rstrip(","), 0)


def pack_tlv(content_type: int, payload: bytes, dev_addr: int = 0) -> bytes:
    return struct.pack("<IIQ", content_type, len(payload), dev_addr) + payload


def pack_tensor_desc(name: str, dev_addr: int, byte_size: int, flags: int = 0) -> bytes:
    nb = name.encode("ascii")[:255]
    nb = nb.ljust(256, b"\x00")
    return nb + struct.pack("<4IQII", 0, 0, 0, 0, dev_addr, byte_size, flags)


def encode_cmd(op: str, args: list[str], lineno: int) -> bytes:
    op = op.upper()
    if op == "START":
        if len(args) != 1:
            raise ValueError(f"line {lineno}: START expects <event_id>")
        ev = parse_int(args[0]) & 0xFFF
        return struct.pack("<8I", (ev << 8) | 0x01, 0, 0, 0, 0, 0, 0, 0)
    if op == "END":
        if len(args) != 1:
            raise ValueError(f"line {lineno}: END expects <event_id>")
        ev = parse_int(args[0]) & 0xFFF
        return struct.pack("<8I", (ev << 8) | 0x02, 0, 0, 0, 0, 0, 0, 0)
    if op == "END_IRQ":
        if len(args) != 1:
            raise ValueError(f"line {lineno}: END_IRQ expects <event_id>")
        ev = parse_int(args[0]) & 0xFFF
        return struct.pack("<8I", (ev << 8) | 0x22, 0, 0, 0, 0, 0, 0, 0)
    if op == "REGW3":
        if len(args) != 6:
            raise ValueError(f"line {lineno}: REGW3 expects 3 pairs: v0 r0, v1 r1, v2 r2")
        vals = [parse_int(a) for a in args]
        return struct.pack(
            "<8I",
            RPP_SCHE_CMD_MAGIC, 0,
            vals[0], vals[1],
            vals[2], vals[3],
            vals[4], vals[5],
        )
    if op == "KICK_Q":
        if len(args) != 3:
            raise ValueError(f"line {lineno}: KICK_Q expects <q_id> <head_addr> <tail_addr>")
        q = parse_int(args[0])
        head = parse_int(args[1])
        tail = parse_int(args[2])
        if not (0 <= q < 10):
            raise ValueError(f"line {lineno}: queue {q} out of range 0..9")
        return struct.pack(
            "<8I",
            RPP_SCHE_CMD_MAGIC, 0,
            head, RPP_SCHED_DEV_BASE + q * 4,
            tail, RPP_SCHED_DEV_BASE + 0x60 + q * 4,
            1, RPP_SCHED_DEV_BASE + 0x90 + q * 4,
        )
    if op == "RAW":
        if len(args) != 8:
            raise ValueError(f"line {lineno}: RAW expects 8 u32 words")
        ws = [parse_int(a) for a in args]
        return struct.pack("<8I", *ws)
    raise ValueError(f"line {lineno}: unknown opcode '{op}'")


def assemble(src: str) -> bytes:
    inputs: list[bytes] = []
    outputs: list[bytes] = []
    sections: list[tuple[int, int, bytes]] = []
    cur_queue: tuple[int, int, bytearray] | None = None

    def flush_queue() -> None:
        nonlocal cur_queue
        if cur_queue is not None:
            qid, qddr, qbytes = cur_queue
            sections.append((RPP_SEC_QUEUE_MAP, 0, struct.pack("<3I", qid, len(qbytes), qddr)))
            sections.append((RPP_SEC_SCHE_DESC, qddr, bytes(qbytes)))
            cur_queue = None

    raw_sec_map = {
        ".data": RPP_SEC_CDMA_DATA,
        ".cdma_desc": RPP_SEC_CDMA_DESC,
        ".kern_para": RPP_SEC_KERN_PARA,
        ".kern_func": RPP_SEC_KERN_FUNC,
    }

    for lineno, raw_line in enumerate(src.splitlines(), 1):
        line = raw_line.split("#", 1)[0].split(";", 1)[0].strip()
        if not line:
            continue
        toks = line.replace(",", " ").split()
        head = toks[0]
        args = toks[1:]

        if head == ".input":
            flush_queue()
            if len(args) != 3:
                raise ValueError(f"line {lineno}: .input expects <name> <ddr_addr> <byte_size>")
            inputs.append(pack_tensor_desc(args[0], parse_int(args[1]), parse_int(args[2])))
        elif head == ".output":
            flush_queue()
            if len(args) != 3:
                raise ValueError(f"line {lineno}: .output expects <name> <ddr_addr> <byte_size>")
            outputs.append(pack_tensor_desc(args[0], parse_int(args[1]), parse_int(args[2])))
        elif head in raw_sec_map:
            flush_queue()
            if len(args) < 2:
                raise ValueError(f"line {lineno}: {head} expects <ddr_addr> <u32 ...>")
            addr = parse_int(args[0])
            words = [parse_int(a) for a in args[1:]]
            sections.append((raw_sec_map[head], addr, struct.pack(f"<{len(words)}I", *words)))
        elif head == ".queue":
            flush_queue()
            if len(args) != 2:
                raise ValueError(f"line {lineno}: .queue expects <q_id> <ddr_addr>")
            qid = parse_int(args[0])
            qddr = parse_int(args[1])
            if not (0 <= qid < 10):
                raise ValueError(f"line {lineno}: queue {qid} out of range 0..9")
            cur_queue = (qid, qddr, bytearray())
        else:
            if cur_queue is None:
                raise ValueError(f"line {lineno}: instruction '{head}' outside .queue block")
            cur_queue[2].extend(encode_cmd(head, args, lineno))

    flush_queue()

    out = bytearray()
    if inputs:
        out.extend(pack_tlv(RPP_SEC_IO_INPUT | 0x8, b"".join(inputs), 0))
    if outputs:
        out.extend(pack_tlv(RPP_SEC_IO_OUTPUT | 0x8, b"".join(outputs), 0))
    for stype, saddr, spayload in sections:
        out.extend(pack_tlv(stype, spayload, saddr))
    return bytes(out)


def disassemble_cmd(cmd: bytes) -> str:
    w = struct.unpack("<8I", cmd)
    op = w[0] & 0x1F
    if w[0] == RPP_SCHE_CMD_MAGIC and w[1] == 0:
        # Recognize KICK_Q macro
        r0, r1, r2 = w[3], w[5], w[7]
        if (
            w[6] == 1
            and RPP_SCHED_DEV_BASE <= r0 < RPP_SCHED_DEV_BASE + 40
            and (r0 - RPP_SCHED_DEV_BASE) % 4 == 0
            and r1 == r0 + 0x60
            and r2 == r0 + 0x90
        ):
            q = (r0 - RPP_SCHED_DEV_BASE) // 4
            return f"KICK_Q  {q} 0x{w[2]:08x} 0x{w[4]:08x}"
        return f"REGW3   0x{w[2]:08x} 0x{w[3]:08x}, 0x{w[4]:08x} 0x{w[5]:08x}, 0x{w[6]:08x} 0x{w[7]:08x}"
    if op == 0x01 and all(x == 0 for x in w[1:]):
        return f"START   {(w[0] >> 8) & 0xFFF}"
    if op == 0x02 and all(x == 0 for x in w[1:]):
        ev = (w[0] >> 8) & 0xFFF
        return f"{'END_IRQ' if (w[0] & 0x20) else 'END    '} {ev}"
    return "RAW     " + " ".join(f"0x{x:08x}" for x in w)


def disassemble(blob: bytes) -> str:
    lines: list[str] = []
    off = 0
    last_qmap: dict[int, int] = {}
    while off + 16 <= len(blob):
        ctype, length, dev_addr = struct.unpack_from("<IIQ", blob, off)
        payload = blob[off + 16 : off + 16 + length]
        off += 16 + length
        masked = ctype & RPP_SEC_TYPE_MASK
        name = SEC_NAMES.get(masked, f"UNKNOWN_0x{ctype:08x}")

        if masked in (RPP_SEC_IO_INPUT, RPP_SEC_IO_OUTPUT):
            directive = ".input" if masked == RPP_SEC_IO_INPUT else ".output"
            for i in range(0, len(payload), RPP_TENSOR_DESC_SIZE):
                rec = payload[i : i + RPP_TENSOR_DESC_SIZE]
                if len(rec) < RPP_TENSOR_DESC_SIZE:
                    break
                tname = rec[:256].split(b"\x00", 1)[0].decode("ascii", "replace")
                taddr, tsize, _ = struct.unpack_from("<QII", rec, 0x110)
                lines.append(f"{directive:<7} {tname} 0x{taddr:08x} {tsize}")
        elif masked == RPP_SEC_QUEUE_MAP and len(payload) == 12:
            qid, qsize, qbase = struct.unpack("<3I", payload)
            last_qmap[qbase] = qid
            lines.append(f"# QUEUE_MAP q={qid} base=0x{qbase:08x} size={qsize}")
        elif masked == RPP_SEC_SCHE_DESC:
            qid = last_qmap.get(dev_addr, 2)
            lines.append(f".queue  {qid} 0x{dev_addr:08x}")
            for i in range(0, len(payload), 32):
                chunk = payload[i : i + 32]
                if len(chunk) == 32:
                    lines.append("    " + disassemble_cmd(chunk))
        elif masked in (RPP_SEC_CDMA_DATA, RPP_SEC_CDMA_DESC, RPP_SEC_KERN_PARA, RPP_SEC_KERN_FUNC):
            dmap = {
                RPP_SEC_CDMA_DATA: ".data",
                RPP_SEC_CDMA_DESC: ".cdma_desc",
                RPP_SEC_KERN_PARA: ".kern_para",
                RPP_SEC_KERN_FUNC: ".kern_func",
            }
            nwords = len(payload) // 4
            words = struct.unpack(f"<{nwords}I", payload[: nwords * 4])
            preview = " ".join(f"0x{x:08x}" for x in words[:8])
            suffix = f" # ... ({len(payload)} B total)" if nwords > 8 else ""
            lines.append(f"{dmap[masked]} 0x{dev_addr:08x} {preview}{suffix}")
        else:
            lines.append(f"# {name} len={length} dev_addr=0x{dev_addr:08x}")
    return "\n".join(lines) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description="AzureBlade RPP micro-assembler & disassembler")
    ap.add_argument("input", type=Path, help="Input .rasm source (or .rpp binary with --disasm)")
    ap.add_argument("-o", "--output", type=Path, help="Output .rpp binary (or .rasm with --disasm)")
    ap.add_argument("--disasm", action="store_true", help="Disassemble an RPP TLV .rpp binary")
    args = ap.parse_args()

    if args.disasm:
        text = disassemble(args.input.read_bytes())
        if args.output:
            args.output.write_text(text)
        else:
            sys.stdout.write(text)
        return 0

    blob = assemble(args.input.read_text())
    out = args.output or args.input.with_suffix(".rpp")
    out.write_bytes(blob)
    print(f"assembled {args.input} -> {out} ({len(blob)} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
