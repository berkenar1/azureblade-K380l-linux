# SPDX-License-Identifier: GPL-2.0-only
"""
python/rpp.py - Zero-dependency ctypes binding for AzurEngine / AzureBlade librpp.so

Example:
    from rpp import RppDevice
    with RppDevice("/dev/rpp0") as npu:
        print(npu.info())
        print(npu.sched_status())
        npu.dma_write(b"hello", 0x00100000)
        assert npu.dma_read(5, 0x00100000) == b"hello"
"""
from __future__ import annotations

import ctypes as C
import os
import struct
import sys
from pathlib import Path

RPP_NUM_QUEUES = 10
RPP_MAX_TENSORS = 32
RPP_SCHE_DESC_SIZE = 0xC0
RPP_TENSOR_DESC_SIZE = 0x120

RPP_POWER_ACTIVE = 0
RPP_POWER_SLEEP = 1

RPP_SEC_META = 0x00000800
RPP_SEC_IO_INPUT = 0x00001000
RPP_SEC_IO_OUTPUT = 0x00002000
RPP_SEC_QUEUE_MAP = 0x00004000
RPP_SEC_CDMA_DATA = 0x00010000
RPP_SEC_CDMA_DESC = 0x00040000
RPP_SEC_KERN_PARA = 0x00080000
RPP_SEC_KERN_FUNC = 0x00100000
RPP_SEC_SCHE_DESC = 0x00200000


class RppDevInfo(C.Structure):
    _fields_ = [
        ("bdf", C.c_char * 64),
        ("bar0_size", C.c_uint64),
        ("bar2_size", C.c_uint64),
        ("bar4_size", C.c_uint64),
        ("bar2_phys", C.c_uint64),
        ("ready_flags", C.c_uint32),
        ("wr_chans", C.c_uint8),
        ("rd_chans", C.c_uint8),
        ("small_bar", C.c_bool),
        ("power_state", C.c_uint32),
        ("freq_param", C.c_uint32),
    ]


class RppQueueState(C.Structure):
    _fields_ = [
        ("head_base", C.c_uint32),
        ("cur_head", C.c_uint32),
        ("tail", C.c_uint32),
        ("status", C.c_uint32),
        ("cfg", C.c_uint32),
        ("idle", C.c_bool),
    ]


class RppSchedSnapshot(C.Structure):
    _fields_ = [
        ("ctrl", C.c_uint32),
        ("idle_mask", C.c_uint32),
        ("sync", C.c_uint32),
        ("cfg0", C.c_uint32),
        ("cfg1", C.c_uint32),
        ("irq_stat", C.c_uint32 * 4),
        ("comp_ack", C.c_uint32),
        ("comp_status", C.c_uint32),
        ("comp_payload_off", C.c_uint32),
        ("comp_ctrl", C.c_uint32),
        ("core_busy", C.c_uint32),
        ("cdma_idle", C.c_uint32),
        ("soc_valid", C.c_bool),
        ("q", RppQueueState * RPP_NUM_QUEUES),
    ]


class RppSubqEntry(C.Structure):
    _fields_ = [
        ("queue", C.c_uint8),
        ("head_addr", C.c_uint32),
        ("tail_addr", C.c_uint32),
    ]


class RppTensorDesc(C.Structure):
    _fields_ = [
        ("name", C.c_char * 256),
        ("meta", C.c_uint32 * 4),
        ("dev_addr", C.c_uint64),
        ("byte_size", C.c_uint32),
        ("flags", C.c_uint32),
    ]


class RppGraph(C.Structure):
    _fields_ = [
        ("subq", RppSubqEntry * 4),
        ("num_subq", C.c_uint),
        ("start_event_id", C.c_uint16),
        ("end_event_id", C.c_uint16),
        ("sections_loaded", C.c_uint),
        ("total_dma_bytes", C.c_uint64),
        ("inputs", RppTensorDesc * RPP_MAX_TENSORS),
        ("num_inputs", C.c_uint),
        ("outputs", RppTensorDesc * RPP_MAX_TENSORS),
        ("num_outputs", C.c_uint),
    ]


class RppExecResult(C.Structure):
    _fields_ = [
        ("elapsed_us", C.c_uint64),
        ("cur_head_before", C.c_uint32),
        ("cur_head_after", C.c_uint32),
        ("idle_mask", C.c_uint32),
        ("comp_status", C.c_uint32),
        ("comp_payload_off", C.c_uint32),
        ("got_irq", C.c_bool),
        ("completed", C.c_bool),
    ]


class RppArena(C.Structure):
    _fields_ = [
        ("base", C.c_uint64),
        ("size", C.c_uint64),
        ("cursor", C.c_uint64),
    ]


class RppRing(C.Structure):
    _fields_ = [
        ("base_ddr", C.c_uint32),
        ("capacity", C.c_uint32),
        ("next_tid", C.c_uint32),
        ("armed", C.c_bool),
    ]


def _load_lib(lib_path: str | None = None) -> C.CDLL:
    if lib_path is None:
        here = Path(__file__).resolve().parent.parent / "lib" / "librpp.so"
        lib_path = str(here) if here.exists() else "librpp.so"
    lib = C.CDLL(lib_path, use_errno=True)

    lib.rpp_open.argtypes = [C.c_char_p]
    lib.rpp_open.restype = C.c_void_p
    lib.rpp_close.argtypes = [C.c_void_p]
    lib.rpp_get_info.argtypes = [C.c_void_p, C.POINTER(RppDevInfo)]
    lib.rpp_get_info.restype = C.c_int
    lib.rpp_set_power.argtypes = [C.c_void_p, C.c_uint32]
    lib.rpp_set_power.restype = C.c_int
    lib.rpp_set_freq.argtypes = [C.c_void_p, C.c_uint32]
    lib.rpp_set_freq.restype = C.c_int
    lib.rpp_dma_write.argtypes = [C.c_void_p, C.c_void_p, C.c_size_t, C.c_uint64]
    lib.rpp_dma_write.restype = C.c_int
    lib.rpp_dma_read.argtypes = [C.c_void_p, C.c_void_p, C.c_size_t, C.c_uint64]
    lib.rpp_dma_read.restype = C.c_int
    lib.rpp_soc_read32.argtypes = [C.c_void_p, C.c_uint64, C.POINTER(C.c_uint32)]
    lib.rpp_soc_read32.restype = C.c_int
    lib.rpp_sched_init.argtypes = [C.c_void_p, C.c_uint32]
    lib.rpp_sched_init.restype = C.c_int
    lib.rpp_sched_status.argtypes = [C.c_void_p, C.POINTER(RppSchedSnapshot)]
    lib.rpp_sched_status.restype = C.c_int
    lib.rpp_graph_load.argtypes = [C.c_void_p, C.c_void_p, C.c_size_t, C.POINTER(RppGraph)]
    lib.rpp_graph_load.restype = C.c_int
    lib.rpp_graph_set_input.argtypes = [C.c_void_p, C.POINTER(RppGraph), C.c_char_p, C.c_void_p, C.c_size_t]
    lib.rpp_graph_set_input.restype = C.c_int
    lib.rpp_graph_get_output.argtypes = [C.c_void_p, C.POINTER(RppGraph), C.c_char_p, C.c_void_p, C.c_size_t]
    lib.rpp_graph_get_output.restype = C.c_int
    lib.rpp_graph_exec.argtypes = [
        C.c_void_p, C.POINTER(RppGraph), C.c_uint32, C.c_uint32,
        C.c_bool, C.c_int, C.POINTER(RppExecResult),
    ]
    lib.rpp_graph_exec.restype = C.c_int
    lib.rpp_arena_init.argtypes = [C.POINTER(RppArena), C.c_uint64, C.c_uint64]
    lib.rpp_arena_alloc.argtypes = [C.POINTER(RppArena), C.c_size_t, C.c_size_t]
    lib.rpp_arena_alloc.restype = C.c_uint64
    lib.rpp_arena_reset.argtypes = [C.POINTER(RppArena)]
    lib.rpp_ring_init.argtypes = [
        C.c_void_p, C.POINTER(RppRing), C.c_uint32, C.c_uint32, C.c_uint32,
    ]
    lib.rpp_ring_init.restype = C.c_int
    lib.rpp_ring_submit.argtypes = [
        C.c_void_p, C.POINTER(RppRing), C.c_void_p, C.c_int, C.POINTER(RppExecResult),
    ]
    lib.rpp_ring_submit.restype = C.c_int
    lib.rpp_rt_wait_all_idle.argtypes = [C.c_void_p, C.c_int]
    lib.rpp_rt_wait_all_idle.restype = C.c_int
    lib.rpp_rt_read_core_cycles.argtypes = [C.c_void_p, C.POINTER(C.c_uint64)]
    lib.rpp_rt_read_core_cycles.restype = C.c_int
    return lib


def _check(rc: int, op: str) -> None:
    if rc < 0:
        err = C.get_errno()
        raise OSError(err, f"{op} failed: {os.strerror(err)}")


class RppDevice:
    def __init__(self, dev_path: str = "/dev/rpp0", lib_path: str | None = None):
        self._lib = _load_lib(lib_path)
        self._ctx = self._lib.rpp_open(dev_path.encode())
        if not self._ctx:
            err = C.get_errno()
            raise OSError(err, f"rpp_open({dev_path}) failed: {os.strerror(err)}")

    def close(self) -> None:
        if getattr(self, "_ctx", None):
            self._lib.rpp_close(self._ctx)
            self._ctx = None

    def __enter__(self) -> "RppDevice":
        return self

    def __exit__(self, *args) -> None:
        self.close()

    def info(self) -> RppDevInfo:
        out = RppDevInfo()
        _check(self._lib.rpp_get_info(self._ctx, C.byref(out)), "rpp_get_info")
        return out

    def set_power(self, state: int) -> None:
        _check(self._lib.rpp_set_power(self._ctx, state), "rpp_set_power")

    def set_freq(self, freq_param: int) -> None:
        _check(self._lib.rpp_set_freq(self._ctx, freq_param), "rpp_set_freq")

    def dma_write(self, data: bytes, dev_addr: int) -> None:
        buf = C.create_string_buffer(data, len(data))
        _check(self._lib.rpp_dma_write(self._ctx, buf, len(data), dev_addr), "rpp_dma_write")

    def dma_read(self, length: int, dev_addr: int) -> bytes:
        buf = C.create_string_buffer(length)
        _check(self._lib.rpp_dma_read(self._ctx, buf, length, dev_addr), "rpp_dma_read")
        return buf.raw

    def sched_init(self, empty_ring_base: int = 0x00104000) -> None:
        _check(self._lib.rpp_sched_init(self._ctx, empty_ring_base), "rpp_sched_init")

    def sched_status(self) -> RppSchedSnapshot:
        st = RppSchedSnapshot()
        _check(self._lib.rpp_sched_status(self._ctx, C.byref(st)), "rpp_sched_status")
        return st

    def wait_all_idle(self, timeout_ms: int = 2000) -> None:
        _check(self._lib.rpp_rt_wait_all_idle(self._ctx, timeout_ms), "rpp_rt_wait_all_idle")

    def core_cycles(self) -> int:
        c = C.c_uint64(0)
        _check(self._lib.rpp_rt_read_core_cycles(self._ctx, C.byref(c)), "rpp_rt_read_core_cycles")
        return c.value

    def load_graph(self, blob: bytes) -> RppGraph:
        g = RppGraph()
        buf = C.create_string_buffer(blob, len(blob))
        _check(self._lib.rpp_graph_load(self._ctx, buf, len(blob), C.byref(g)), "rpp_graph_load")
        return g

    def set_input(self, g: RppGraph, name: str, data: bytes) -> None:
        buf = C.create_string_buffer(data, len(data))
        _check(self._lib.rpp_graph_set_input(self._ctx, C.byref(g), name.encode(), buf, len(data)), "rpp_graph_set_input")

    def get_output(self, g: RppGraph, name: str, length: int) -> bytes:
        buf = C.create_string_buffer(length)
        _check(self._lib.rpp_graph_get_output(self._ctx, C.byref(g), name.encode(), buf, length), "rpp_graph_get_output")
        return buf.raw

    def exec_graph(
        self,
        g: RppGraph,
        desc_ddr_addr: int = 0x00100000,
        empty_ring_base: int = 0x00104000,
        want_irq: bool = True,
        timeout_ms: int = 2000,
    ) -> RppExecResult:
        res = RppExecResult()
        _check(
            self._lib.rpp_graph_exec(
                self._ctx, C.byref(g), desc_ddr_addr, empty_ring_base,
                want_irq, timeout_ms, C.byref(res),
            ),
            "rpp_graph_exec",
        )
        return res


def pack_tlv_section(content_type: int, payload: bytes, dev_addr: int = 0) -> bytes:
    return struct.pack("<IIQ", content_type, len(payload), dev_addr) + payload


if __name__ == "__main__":
    lib = _load_lib()
    assert C.sizeof(RppTensorDesc) == RPP_TENSOR_DESC_SIZE, C.sizeof(RppTensorDesc)
    arena = RppArena()
    lib.rpp_arena_init(C.byref(arena), 0x00100000, 0x01000000)
    a1 = lib.rpp_arena_alloc(C.byref(arena), 100, 64)
    a2 = lib.rpp_arena_alloc(C.byref(arena), 64, 4096)
    assert a1 == 0x00100000 and a2 == 0x00101000, (hex(a1), hex(a2))
    lib.rpp_arena_reset(C.byref(arena))
    assert arena.cursor == 0
    print(f"python/rpp.py ABI self-test PASS (librpp.so loaded, RppTensorDesc={C.sizeof(RppTensorDesc)} B, RppRing={C.sizeof(RppRing)} B, arena OK)")
