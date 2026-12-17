#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: Generic table-driven Unicorn differential verifier library and CLI
"""Table-driven Unicorn 16-bit differential, coverage, and device-effects verifier for pr_vm.

Compiles a private shared library for registered pr_vm modules and compares C execution against real DOS v1.3 8086 bytes in Unicorn 2.1.4
across directed boundary cases, optional Pillar 3 recorded corpus fixtures, and
randomized trials:
  - All 13 16-bit register fields (AX..SS)
  - Raw 16-bit 8086 FLAGS (0xFFFF default; explicit mask only when declared)
  - Complete 1 MiB ordinary RAM byte-for-byte comparison + A0000..AFFFF backing-RAM non-contamination
  - Complete 4x64 KiB EGA planar VRAM, 4 latches, and Sequencer/GC register state
  - Ordered EGA device-effects transcript (port OUT/IN + VRAM writes)
  - Runtime callee entry/return sequence parity
  - Original-byte instruction-start coverage via Unicorn UC_HOOK_CODE
"""

import argparse
import ctypes as ct
import hashlib
import json
import multiprocessing as mp
import os
from pathlib import Path
import random
import struct
import subprocess
import sys
import tempfile
import time
import uuid

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone import x86_const as CX
from unicorn import (
    Uc,
    UC_ARCH_X86,
    UC_MODE_16,
    UC_HOOK_CODE,
    UC_HOOK_MEM_READ,
    UC_HOOK_MEM_WRITE,
    UC_HOOK_INSN,
    UC_HOOK_INTR,
)
from unicorn import x86_const as UX

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import overlay_inventory as oi  # noqa: E402
import resident_loader_map as rlm  # noqa: E402
import vm_build_cache as vbc  # noqa: E402

RAM_SIZE = 1 << 20
RAW_FLAGS_MASK = 0xFFFF
SENTINEL_RET_CS = 0x0F00
SENTINEL_RET_IP = 0x00F0
LOAD_BASE_PARAS = 0x1000  # Place resident image at 0x10000..0x24000, clear of IVT & stack

PR_VM_DEV_PORT_IN = 0
PR_VM_DEV_PORT_OUT = 1
PR_VM_DEV_VRAM_WRITE = 2
PR_VM_ERR_BUDGET = 2  # pr_vm_status (include/poolrad/vm.h): the C step budget ran out (lifted bodies call pr_vm_tick per instruction)

# Per-case execution caps. A case that hits either cap is a TIMEOUT failure, never a PASS and never a skipped
# auto-cover candidate. Before these caps, an original or a C model that never returns (for example a table walk
# with no terminator in the supplied world) hung the run until an outer kill. 0 disables a cap.
DEFAULT_INSN_CAP = 20_000_000       # original (Unicorn) instructions per case
DEFAULT_C_STEP_BUDGET = 20_000_000  # C model pr_vm_tick steps per case


class OriginalPreReturnStopError(RuntimeError):
    """Raised when Unicorn stops before reaching the function return sentinel."""


class ExecutionBudgetExhaustedError(AssertionError):
    """TIMEOUT: the original exceeded the instruction cap, or the C model exceeded its step budget.

    Deliberately not an OriginalPreReturnStopError, so the auto-cover pass cannot skip it: the row fails."""


class PrCpu(ct.Structure):
    _fields_ = [
        (name, ct.c_uint16)
        for name in ("ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ip", "ds", "es", "ss", "flags")
    ]


class PrEga(ct.Structure):
    _fields_ = [
        ("plane", (ct.c_uint8 * 0x10000) * 4),
        ("latch", ct.c_uint8 * 4),
        ("seq_index", ct.c_uint8),
        ("seq", ct.c_uint8 * 5),
        ("gc_index", ct.c_uint8),
        ("gc", ct.c_uint8 * 9),
    ]


class PrBinding(ct.Structure):
    _fields_ = [("runtime_cs", ct.c_uint16), ("canonical_seg", ct.c_uint16)]


class PrIoEvent(ct.Structure):
    _fields_ = [
        ("addr", ct.c_uint16),
        ("value", ct.c_uint16),
        ("size", ct.c_uint8),
        ("kind", ct.c_uint8),
        ("cs", ct.c_uint16),
        ("ip", ct.c_uint16),
    ]


class PrIoTrace(ct.Structure):
    _fields_ = [
        ("events", ct.POINTER(PrIoEvent)),
        ("capacity", ct.c_size_t),
        ("count", ct.c_size_t),
        ("overflow", ct.c_size_t),
        ("in_fifo", ct.POINTER(ct.c_uint16)),
        ("in_count", ct.c_size_t),
        ("in_cursor", ct.c_size_t),
    ]


class PrCallEvent(ct.Structure):
    _fields_ = [
        ("site_cs", ct.c_uint16),
        ("site_ip", ct.c_uint16),
        ("callee_seg", ct.c_uint16),
        ("callee_off", ct.c_uint16),
        ("is_return", ct.c_uint8),
        ("reserved", ct.c_uint8),
    ]


class PrCallTrace(ct.Structure):
    _fields_ = [
        ("events", ct.POINTER(PrCallEvent)),
        ("capacity", ct.c_size_t),
        ("count", ct.c_size_t),
        ("overflow", ct.c_size_t),
    ]


FALLBACK_FN = ct.CFUNCTYPE(
    ct.c_int,
    ct.c_void_p,
    ct.c_uint16,
    ct.c_uint16,
    ct.c_uint16,
    ct.c_int,
    ct.c_void_p,
)

INT_SERVICE_FN = ct.CFUNCTYPE(
    ct.c_int,
    ct.c_void_p,
    ct.c_uint8,
    ct.POINTER(PrCpu),
    ct.c_void_p,
)

CORE_SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
)

UC_REGS = (
    ("ax", UX.UC_X86_REG_AX),
    ("bx", UX.UC_X86_REG_BX),
    ("cx", UX.UC_X86_REG_CX),
    ("dx", UX.UC_X86_REG_DX),
    ("si", UX.UC_X86_REG_SI),
    ("di", UX.UC_X86_REG_DI),
    ("bp", UX.UC_X86_REG_BP),
    ("sp", UX.UC_X86_REG_SP),
    ("cs", UX.UC_X86_REG_CS),
    ("ip", UX.UC_X86_REG_IP),
    ("ds", UX.UC_X86_REG_DS),
    ("es", UX.UC_X86_REG_ES),
    ("ss", UX.UC_X86_REG_SS),
)


def _bind_shared_library(so_path: Path, register_symbols):
    lib = ct.CDLL(str(so_path))
    lib.pr_vm_registry_clear.argtypes = []
    lib.pr_vm_registry_clear.restype = None
    lib.pr_vm_registry_clear()

    if hasattr(lib, "pr_borland_rtl_register_all"):
        fn = getattr(lib, "pr_borland_rtl_register_all")
        fn.argtypes = []
        fn.restype = None
        fn()

    for sym in register_symbols:
        fn = getattr(lib, sym)
        fn.argtypes = []
        fn.restype = None
        fn()

    lib.pr_ega_reset.argtypes = [ct.POINTER(PrEga)]
    lib.pr_ega_reset.restype = None
    lib.pr_ega_read.argtypes = [ct.POINTER(PrEga), ct.c_uint16]
    lib.pr_ega_read.restype = ct.c_uint8
    lib.pr_ega_write.argtypes = [ct.POINTER(PrEga), ct.c_uint16, ct.c_uint8]
    lib.pr_ega_write.restype = ct.c_int
    lib.pr_ega_out.argtypes = [ct.POINTER(PrEga), ct.c_uint16, ct.c_uint16, ct.c_uint]
    lib.pr_ega_out.restype = ct.c_int

    lib.pr_vm_harness_exec.argtypes = [
        ct.c_uint16, ct.c_uint16, ct.c_uint16,
        ct.POINTER(PrBinding), ct.c_size_t,
        ct.POINTER(PrCpu), ct.POINTER(ct.c_uint8), ct.POINTER(PrEga),
        ct.POINTER(PrIoTrace), ct.POINTER(PrCallTrace),
        ct.c_uint64, FALLBACK_FN, ct.c_void_p,
        INT_SERVICE_FN, ct.c_void_p,
        ct.POINTER(ct.c_uint16), ct.POINTER(ct.c_uint16),
    ]
    lib.pr_vm_harness_exec.restype = ct.c_int
    return lib


def compile_shared_library(
    extra_sources,
    out_so: Path,
    *,
    obj_cache_dir=None,
    compile_jobs=None,
    include_dirs=None,
) -> dict:
    all_rel = list(CORE_SOURCES) + list(dict.fromkeys(extra_sources))
    return vbc.build_shared_object(
        all_rel,
        out_so,
        root=ROOT,
        include_dirs=include_dirs,
        cache_dir=obj_cache_dir,
        workers=compile_jobs,
    )


def build_shared_library(
    extra_sources,
    register_symbols,
    cache_dir=None,
    *,
    obj_cache_dir=None,
    compile_jobs=None,
    include_dirs=None,
    return_stats=False,
):
    with tempfile.TemporaryDirectory(dir=cache_dir) as private_dir:
        so_path = Path(private_dir) / "libpoolrad_vm.so"
        stats = compile_shared_library(
            extra_sources,
            so_path,
            obj_cache_dir=obj_cache_dir,
            compile_jobs=compile_jobs,
            include_dirs=include_dirs,
        )
        lib = _bind_shared_library(so_path, register_symbols)
    if return_stats:
        return lib, stats
    return lib


class MediaImageLoader:
    """Prepares relocated resident image + overlay unit arenas + INT 3Fh far-jmp stubs in 1 MiB RAM."""

    def __init__(self, root=ROOT, load_base=LOAD_BASE_PARAS):
        self.root = root
        self.load_base = load_base
        start_bytes = (root / "resources" / "DOS" / "POOLRAD" / "START.EXE").read_bytes()
        ovr_bytes = (root / "resources" / "DOS" / "POOLRAD" / "GAME.OVR").read_bytes()
        if hashlib.sha256(start_bytes).hexdigest() != rlm.START_SHA256:
            raise ValueError("START.EXE hash mismatch")
        if hashlib.sha256(ovr_bytes).hexdigest() != rlm.OVR_SHA256:
            raise ValueError("GAME.OVR hash mismatch")

        self.unpacked_resident = bytes(rlm.unpack(start_bytes)[0])
        im = bytearray(self.unpacked_resident)
        fixups, _ = rlm.relocations(start_bytes, im)
        for off in fixups:
            val = struct.unpack_from("<H", im, off)[0]
            struct.pack_into("<H", im, off, (val + load_base) & 0xFFFF)

        self.ovr_bytes = ovr_bytes
        self.units = {}
        self.stub_targets = {}
        arena_para = 0x5000  # 0x50000..0x8FFFF overlay pool arenas (below A0000 VRAM)
        for u in oi.find_units(start_bytes[rlm.HEADER_BYTES:], ovr_bytes):
            code = bytearray(ovr_bytes[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]])
            for foff in u["fixups"]:
                val = struct.unpack_from("<H", code, foff)[0]
                struct.pack_into("<H", code, foff, (val + load_base) & 0xFFFF)
            entry = {
                "unit": u,
                "relocated_code": bytes(code),
                "raw_code": bytes(ovr_bytes[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]),
                "arena_cs": arena_para,
                "stub_para": u["stub_para"],
                "memory_segment": u["memory_segment"],
            }
            self.units[u["stub_para"]] = entry
            if u["memory_segment"] is not None:
                self.units[u["memory_segment"]] = entry
                sseg = u["memory_segment"]
                for idx, raw_entry in enumerate(u["entries"]):
                    soff = 0x20 + 5 * idx
                    pos = 16 * sseg + soff
                    if im[pos] == 0xCD and im[pos + 1] == 0x3F:
                        # Patch 5-byte INT 3Fh stub in relocated RAM to JMP FAR arena_cs:raw_entry
                        im[pos:pos + 5] = b"\xEA" + struct.pack("<HH", raw_entry, arena_para)
                        self.stub_targets[(sseg, soff)] = (u["stub_para"], raw_entry)
            paras = (len(code) + 255) >> 4
            arena_para += max(paras, 0x0100)

        self.relocated_resident = bytes(im)

    def raw_function_bytes(self, fn_row: dict) -> bytes:
        domain = fn_row["domain"]
        cseg = int(fn_row["canonical_seg"], 16)
        off = int(fn_row["offset"], 16)
        nbytes = int(fn_row["code_bytes"])
        if domain == "overlay":
            raw = self.units[cseg]["raw_code"][off:off + nbytes]
        else:
            im_off = (cseg << 4) + off
            raw = self.unpacked_resident[im_off:im_off + nbytes]
        if hashlib.sha256(raw).hexdigest() != fn_row["code_sha256"]:
            raise ValueError(f"{fn_row['id']}: raw code SHA-256 mismatch against manifest")
        return raw

    def populate_base_ram(self, ram_buf: bytearray, active_overlay_segs=()):
        base_phys = self.load_base << 4
        ram_buf[base_phys:base_phys + len(self.relocated_resident)] = self.relocated_resident
        s_phys = (SENTINEL_RET_CS << 4) + SENTINEL_RET_IP
        ram_buf[s_phys] = 0x90
        bindings = []
        seen_arenas = set()
        for seg in active_overlay_segs:
            if seg in self.units:
                uinfo = self.units[seg]
                if uinfo["arena_cs"] in seen_arenas:
                    continue
                seen_arenas.add(uinfo["arena_cs"])
                aphys = uinfo["arena_cs"] << 4
                code = uinfo["relocated_code"]
                ram_buf[aphys:aphys + len(code)] = code
                bindings.append((uinfo["arena_cs"], uinfo["stub_para"]))
        return bindings


def _collect_active_overlay_segs(loader: MediaImageLoader, fn_row: dict, all_rows_by_addr: dict):
    segs = []
    visited = set()

    def visit(row):
        cseg = int(row["canonical_seg"], 16)
        key = (cseg, int(row["offset"], 16))
        if key in visited:
            return
        visited.add(key)
        if row["domain"] == "overlay" and cseg not in segs:
            segs.append(cseg)
        for c in row.get("calls", []):
            if "target_seg" in c and "target_off" in c:
                tseg = int(c["target_seg"], 16)
                toff = int(c["target_off"], 16)
                resolved = loader.stub_targets.get((tseg, toff), (tseg, toff))
                if resolved[0] in loader.units and resolved[0] not in segs:
                    segs.append(resolved[0])
                if resolved in all_rows_by_addr:
                    visit(all_rows_by_addr[resolved])

    visit(fn_row)
    return segs


def apply_case_overrides(ram: bytearray, ega: PrEga, cpu: PrCpu, case_spec: dict,
                         ds_seg: int, es_seg: int, ss_seg: int):
    seg_map = {"ds": ds_seg, "es": es_seg, "ss": ss_seg}
    for patch in case_spec.get("ram_patches", []):
        s_key = str(patch["seg"]).lower()
        p_seg = seg_map[s_key] if s_key in seg_map else (
            int(patch["seg"], 0) if isinstance(patch["seg"], str) else int(patch["seg"])
        )
        p_off = int(patch["off"], 0) if isinstance(patch["off"], str) else int(patch["off"])
        if "hex" in patch:
            raw = bytes.fromhex(patch["hex"])
        elif "fill_byte" in patch:
            raw = bytes([int(patch["fill_byte"], 0) if isinstance(patch["fill_byte"], str) else int(patch["fill_byte"])]) * int(patch["len"])
        else:
            raise ValueError(f"Unsupported ram_patch: {patch}")
        phys = ((p_seg << 4) + p_off) & (RAM_SIZE - 1)
        ram[phys:phys + len(raw)] = raw

    for ep in case_spec.get("ega_plane_patches", []):
        plane_idx = int(ep["plane"])
        off = int(ep["off"], 0) if isinstance(ep["off"], str) else int(ep["off"])
        raw = bytes.fromhex(ep["hex"]) if "hex" in ep else bytes([int(ep["fill_byte"])]) * int(ep["len"])
        for idx, bval in enumerate(raw):
            ega.plane[plane_idx][(off + idx) & 0xFFFF] = bval

    if "ega_regs" in case_spec:
        er = case_spec["ega_regs"]
        if "seq_index" in er:
            ega.seq_index = int(er["seq_index"])
        for k, v in er.get("seq", {}).items():
            ega.seq[int(k)] = int(v)
        if "gc_index" in er:
            ega.gc_index = int(er["gc_index"])
        for k, v in er.get("gc", {}).items():
            ega.gc[int(k)] = int(v)
        for idx, lv in enumerate(er.get("latch", [])):
            ega.latch[idx] = int(lv)

    for rname, rval in case_spec.get("reg_overrides", {}).items():
        setattr(cpu, rname, int(rval, 0) if isinstance(rval, str) else int(rval))


def make_trial_world(rng: random.Random, loader: MediaImageLoader, fn_row: dict,
                     trial_idx: int, all_rows_by_addr: dict, lib, case_spec: dict = None):
    ram = bytearray(RAM_SIZE)
    domain = fn_row["domain"]
    cseg = int(fn_row["canonical_seg"], 16)
    entry_off = int(fn_row["offset"], 16)

    ovl_segs = _collect_active_overlay_segs(loader, fn_row, all_rows_by_addr)
    bindings = loader.populate_base_ram(ram, ovl_segs)
    runtime_cs = loader.units[cseg]["arena_cs"] if domain == "overlay" else (cseg + loader.load_base)

    ds_seg = 0x3000
    ss_seg = 0x4000
    es_seg = 0x3800
    ds_base = ds_seg << 4
    es_base = es_seg << 4
    ss_base = ss_seg << 4

    # Seed backing RAM inside A0000..AFFFF with deterministic canary pattern to verify zero flat-RAM leakage
    for idx in range(0xA0000, 0xB0000, 256):
        ram[idx:idx + 256] = bytes(((idx >> 8) ^ j) & 0xFF for j in range(256))

    palette = (1, 2, 3, 4, 5, 6)
    for i in range(0, 0x8000, 2):
        w0 = palette[rng.randrange(len(palette))]
        w1 = palette[rng.randrange(len(palette))]
        ram[ds_base + i:ds_base + i + 2] = w0.to_bytes(2, "little")
        ram[es_base + i:es_base + i + 2] = w1.to_bytes(2, "little")

    for off in range(0, 0x4000, 32):
        ram[ds_base + off] = rng.randint(1, 8)
        ram[es_base + off] = rng.randint(1, 8)

    sp = 0x7E00
    is_near = fn_row.get("ret_kind") == "near"
    ret_ip = 0xFFF0 if is_near else SENTINEL_RET_IP
    if is_near:
        ram[((runtime_cs << 4) + ret_ip) & (RAM_SIZE - 1)] = 0x90

    if is_near:
        struct.pack_into("<H", ram, ss_base + sp, ret_ip)
        arg_base = 2
    else:
        struct.pack_into("<HH", ram, ss_base + sp, ret_ip, SENTINEL_RET_CS)
        arg_base = 4

    for woff in range(arg_base, 40, 2):
        val = rng.choice([1, 2, 3, 4])
        struct.pack_into("<H", ram, ss_base + sp + woff, val)

    buf_cursor = 0x0100
    for fp_off in fn_row.get("far_ptr_sp_offsets", []):
        seg_choice = ds_seg if (buf_cursor & 0x0100) else es_seg
        struct.pack_into("<HH", ram, ss_base + sp + fp_off, buf_cursor, seg_choice)
        tbase = (seg_choice << 4) + buf_cursor
        struct.pack_into("<HHHHH", ram, tbase, rng.randint(1, 4), rng.randint(1, 4), 1, 1, 1)
        ram[tbase + 8] = rng.randint(0, 3)
        struct.pack_into("<HHH", ram, tbase + 0x11, 8, 0, 0)
        buf_cursor += 0x0100

    for g_ds_off in fn_row.get("global_far_ptr_ds_offsets", []):
        if g_ds_off in (0x4A20, 0x5E52, 0x5E56):
            continue
        struct.pack_into("<HH", ram, ds_base + g_ds_off, buf_cursor, es_seg)
        tbase = es_base + buf_cursor
        struct.pack_into("<HHHHH", ram, tbase, rng.randint(1, 4), rng.randint(1, 4), 1, 1, 1)
        ram[tbase + 8] = rng.randint(0, 3)
        struct.pack_into("<HHH", ram, tbase + 0x11, 8, 0, 0)
        buf_cursor += 0x0100

    # Default RES_0464 graphics globals (valid non-aperture CGA/Tandy segments & EGA plane masks 1,2,4,8)
    ram[ds_base + 0x25F6:ds_base + 0x25FA] = bytes((1, 2, 4, 8))
    ram[ds_base + 0x4A1E] = trial_idx % 3
    for g_off, buf_off in ((0x4A20, 0x1000), (0x5E52, 0x1800), (0x5E56, 0x2000)):
        struct.pack_into("<HH", ram, ds_base + g_off, buf_off, es_seg)
        bphys = es_base + buf_off
        struct.pack_into("<HHHHH", ram, bphys, rng.randint(1, 4), rng.randint(1, 4), 1, 1, 1)
        ram[bphys + 8] = rng.randint(1, 2)
        struct.pack_into("<HHH", ram, bphys + 0x11, 8, 0, 0)
    for row_i in range(168):
        struct.pack_into("<H", ram, ds_base + 0x4EC0 + 2 * (row_i + 8), 0x3400)
        struct.pack_into("<H", ram, ds_base + 0x5050 + 2 * (row_i + 8), row_i * 0x28)
        struct.pack_into("<H", ram, ds_base + 0x51E0 + 2 * (row_i + 8), 0x3600)
        struct.pack_into("<H", ram, ds_base + 0x4AD0 + 2 * row_i, 0)
        struct.pack_into("<H", ram, ds_base + 0x4C20 + 2 * row_i, 0xFFFF)
        struct.pack_into("<H", ram, ds_base + 0x4D70 + 2 * row_i, 0)
    ram[ds_base + 0x4A28:ds_base + 0x4AD0] = b"\x00" * (0x4AD0 - 0x4A28)
    strip_n = trial_idx % 4
    for s_i in range(strip_n):
        ram[ds_base + 0x4A28 + s_i] = 1
        struct.pack_into("<H", ram, ds_base + 0x4AD0 + 2 * s_i, 2 * s_i)
        struct.pack_into("<H", ram, ds_base + 0x4C20 + 2 * s_i, 0)
        struct.pack_into("<H", ram, ds_base + 0x4D70 + 2 * s_i, 7 if (s_i % 2) else 3)

    cpu = PrCpu(
        ax=rng.choice([0, 1, 5, 42, 0x0080, 0x1234, 0xFFFE]),
        bx=rng.choice([0x0100, 0x0200, 0, 1, 7]),
        cx=rng.choice([0, 1, 4, 12]),
        dx=rng.choice([0, 1, 0xFFFF]),
        si=rng.choice([0x0100, 0x0200, 0x0040]),
        di=rng.choice([0x0500, 0x0600, 0x0700]),
        bp=0x7F80,
        sp=sp,
        cs=runtime_cs,
        ip=entry_off,
        ds=ds_seg,
        es=es_seg,
        ss=ss_seg,
        flags=0x0202,  # IF=1, R1=1, DF=0
    )
    for rname, rval in fn_row.get("reg_overrides", {}).items():
        setattr(cpu, rname, int(rval, 0) if isinstance(rval, str) else int(rval))

    ega_init = PrEga()
    lib.pr_ega_reset(ct.byref(ega_init))
    apply_case_overrides(ram, ega_init, cpu, {"ram_patches": fn_row.get("fixtures", [])},
                         ds_seg, es_seg, ss_seg)
    if case_spec is not None:
        apply_case_overrides(ram, ega_init, cpu, case_spec, ds_seg, es_seg, ss_seg)

    stop_lin = ((runtime_cs << 4) + ret_ip) if is_near else ((SENTINEL_RET_CS << 4) + SENTINEL_RET_IP)
    return cpu, ram, ega_init, bindings, stop_lin


def make_corpus_world(record: dict, loader: MediaImageLoader, fn_row: dict, all_rows_by_addr: dict, lib):
    """Build a verifiable entry state from a Pillar 3 corpus_bank.py JSONL record."""
    if "ram_path" in record and Path(record["ram_path"]).is_file():
        raw_ram = bytearray(Path(record["ram_path"]).read_bytes())
    else:
        raise ValueError(f"Corpus record missing readable ram_path: {record.get('source_run')}")
    if len(raw_ram) != RAM_SIZE:
        raise ValueError(f"Expected 1 MiB corpus RAM, got {len(raw_ram)}")

    ovl_segs = _collect_active_overlay_segs(loader, fn_row, all_rows_by_addr)
    bindings = []
    er = record["entry_regs"]
    cseg = int(fn_row["canonical_seg"], 16)
    entry_off = int(fn_row["offset"], 16)
    if fn_row["domain"] == "overlay":
        bindings.append((er["cs"], cseg))
        load_base = loader.load_base
    else:
        load_base = (er["cs"] - cseg) & 0xFFFF

    s_phys = (SENTINEL_RET_CS << 4) + SENTINEL_RET_IP
    raw_ram[s_phys] = 0x90
    sp_phys = ((er["ss"] << 4) + er["sp"]) & (RAM_SIZE - 1)
    is_near = fn_row.get("ret_kind") == "near"
    if is_near:
        ret_ip = 0xFFF0
        raw_ram[((er["cs"] << 4) + ret_ip) & (RAM_SIZE - 1)] = 0x90
        struct.pack_into("<H", raw_ram, sp_phys, ret_ip)
        stop_lin = (er["cs"] << 4) + ret_ip
    else:
        struct.pack_into("<HH", raw_ram, sp_phys, SENTINEL_RET_IP, SENTINEL_RET_CS)
        stop_lin = s_phys

    cpu = PrCpu(
        ax=er["ax"], bx=er["bx"], cx=er["cx"], dx=er["dx"],
        si=er["si"], di=er["di"], bp=er["bp"], sp=er["sp"],
        cs=er["cs"], ip=entry_off, ds=er["ds"], es=er["es"], ss=er["ss"],
        flags=er["flags"] | 0x0002,
    )
    ega_init = PrEga()
    lib.pr_ega_reset(ct.byref(ega_init))
    return cpu, raw_ram, ega_init, bindings, stop_lin, load_base


class ReusableUnicorn16:
    """Single mapped 16-bit Unicorn instance with instruction coverage, call/return, and EGA device tracing."""

    def __init__(self, lib):
        self.lib = lib
        self.ega = PrEga()
        self.uc = Uc(UC_ARCH_X86, UC_MODE_16)
        self.uc.mem_map(0, RAM_SIZE + 0x10000)

        self.body_cs = 0
        self.body_start = 0
        self.body_end = 0
        self.observed_body_pcs = set()
        self.branch_map = {}             # jcc_pc -> (target_pc, fallthrough_pc)
        self.pending_branch = None       # (jcc_pc, target_pc, fallthrough_pc)
        self.observed_branch_outcomes = set()  # {(jcc_pc, bool_taken)}
        self._run_body_pcs = set()
        self._run_branch_outcomes = set()
        self.callee_entries = {}  # linear_addr -> (canonical_seg, offset)
        self.return_stack = []    # [(expected_ret_lin, canonical_seg, offset)]
        self.call_events = []     # [(callee_seg, callee_off, is_return)]
        self.dev_events = []      # [(kind, addr, value, size)]
        self.int_service_fn = None
        self.insn_cap = DEFAULT_INSN_CAP
        self.insn_count = 0
        self.budget_exhausted = False

        def hook_code(_uc, address, _size, _data):
            self.insn_count += 1
            if self.insn_cap and self.insn_count > self.insn_cap:
                self.budget_exhausted = True
                _uc.emu_stop()
                return
            cs_now = _uc.reg_read(UX.UC_X86_REG_CS) & 0xFFFF
            ip_now = (address - (cs_now << 4)) & 0xFFFF
            if cs_now == self.body_cs and self.body_start <= ip_now < self.body_end:
                if self.pending_branch is not None:
                    b_pc, b_tgt, b_fall = self.pending_branch
                    self.pending_branch = None
                    if ip_now == b_tgt:
                        self._run_branch_outcomes.add((b_pc, True))
                    elif ip_now == b_fall:
                        self._run_branch_outcomes.add((b_pc, False))
                self._run_body_pcs.add(ip_now)
                if ip_now in self.branch_map:
                    b_tgt, b_fall = self.branch_map[ip_now]
                    self.pending_branch = (ip_now, b_tgt, b_fall)

            while self.return_stack and address == self.return_stack[-1][0]:
                _, c_seg, c_off = self.return_stack.pop()
                self.call_events.append((c_seg, c_off, 1))

            if address in self.callee_entries:
                c_seg, c_off, is_far_callee = self.callee_entries[address]
                ss_now = _uc.reg_read(UX.UC_X86_REG_SS) & 0xFFFF
                sp_now = _uc.reg_read(UX.UC_X86_REG_SP) & 0xFFFF
                sp_lin = ((ss_now << 4) + sp_now) & (RAM_SIZE - 1)
                if is_far_callee:
                    r_ip, r_cs = struct.unpack_from("<HH", bytes(_uc.mem_read(sp_lin, 4)), 0)
                    ret_lin = (r_cs << 4) + r_ip
                else:
                    r_ip = struct.unpack_from("<H", bytes(_uc.mem_read(sp_lin, 2)), 0)[0]
                    ret_lin = (cs_now << 4) + r_ip
                self.call_events.append((c_seg, c_off, 0))
                self.return_stack.append((ret_lin, c_seg, c_off))

        def hook_vram_read(_uc, _access, address, size, _value, _data):
            if 0xA0000 <= address < 0xB0000:
                for b in range(size):
                    val = self.lib.pr_ega_read(ct.byref(self.ega), ct.c_uint16((address - 0xA0000 + b) & 0xFFFF))
                    _uc.mem_write(address + b, bytes([val]))

        def hook_vram_write(_uc, _access, address, size, value, _data):
            if 0xA0000 <= address < 0xB0000:
                for b in range(size):
                    off16 = (address - 0xA0000 + b) & 0xFFFF
                    byte_val = (value >> (8 * b)) & 0xFF
                    self.dev_events.append((PR_VM_DEV_VRAM_WRITE, off16, byte_val, 1))
                    self.lib.pr_ega_write(ct.byref(self.ega), ct.c_uint16(off16), ct.c_uint8(byte_val))

        def hook_out(_uc, port, size, value, _data):
            if size in (1, 2):
                masked = (value & 0xFF) if size == 1 else (value & 0xFFFF)
                self.dev_events.append((PR_VM_DEV_PORT_OUT, port & 0xFFFF, masked, size))
                self.lib.pr_ega_out(ct.byref(self.ega), ct.c_uint16(port), ct.c_uint16(masked), ct.c_uint(size))

        def hook_in(_uc, port, size, _data):
            self.dev_events.append((PR_VM_DEV_PORT_IN, port & 0xFFFF, 0, size))
            return 0

        self.uc.hook_add(UC_HOOK_CODE, hook_code)
        self.uc.hook_add(UC_HOOK_MEM_READ, hook_vram_read, None, 0xA0000, 0xAFFFF)
        self.uc.hook_add(UC_HOOK_MEM_WRITE, hook_vram_write, None, 0xA0000, 0xAFFFF)
        self.uc.hook_add(UC_HOOK_INSN, hook_out, None, 1, 0, UX.UC_X86_INS_OUT)
        self.uc.hook_add(UC_HOOK_INSN, hook_in, None, 1, 0, UX.UC_X86_INS_IN)
        self.uc.hook_add(UC_HOOK_INTR, self._hook_intr)

    def set_int_service(self, service_fn):
        """Install the software-interrupt environment stub (same declared stub the C service plays).

        service_fn(intno, before: PrCpu) -> PrCpu after, or None to refuse. The returned state is the CPU after the
        interrupt completes (as IRET would leave it); the stub is register-only and never touches RAM.
        """
        self.int_service_fn = service_fn

    def _hook_intr(self, uc, intno, _data):
        """Run the declared INT stub at the INT; the original continues after it exactly as the C model does."""
        if self.int_service_fn is None:
            raise RuntimeError(f"original reached undeclared INT {intno:#04x} at {uc.reg_read(UX.UC_X86_REG_CS):04x}:{uc.reg_read(UX.UC_X86_REG_IP):04x}")
        at_int = PrCpu()
        for name, ucreg in UC_REGS:
            setattr(at_int, name, uc.reg_read(ucreg) & 0xFFFF)
        at_int.flags = uc.reg_read(UX.UC_X86_REG_EFLAGS) & 0xFFFF
        after = self.int_service_fn(intno, at_int)
        if after is None:
            raise RuntimeError(f"INT stub refused {intno:#04x}")
        for name, ucreg in UC_REGS:
            uc.reg_write(ucreg, getattr(after, name))
        uc.reg_write(UX.UC_X86_REG_EFLAGS, after.flags)

    def run(self, cpu_in: PrCpu, ram_in: bytearray, ega_in: PrEga, stop_lin: int,
            body_cs: int, body_start: int, body_end: int, callee_entries: dict):
        self.body_cs = body_cs
        self.body_start = body_start
        self.body_end = body_end
        self.pending_branch = None
        self._run_body_pcs = set()
        self._run_branch_outcomes = set()
        self.callee_entries = callee_entries
        self.return_stack.clear()
        self.call_events.clear()
        self.dev_events.clear()
        self.insn_count = 0
        self.budget_exhausted = False

        self.uc.mem_write(0, bytes(ram_in))
        self.uc.mem_write(RAM_SIZE, bytes(ram_in[:0x10000]))
        ct.memmove(ct.byref(self.ega), ct.byref(ega_in), ct.sizeof(PrEga))

        for name, ucreg in UC_REGS:
            self.uc.reg_write(ucreg, getattr(cpu_in, name))
        self.uc.reg_write(UX.UC_X86_REG_EFLAGS, cpu_in.flags)

        start_lin = (cpu_in.cs << 4) + cpu_in.ip
        self.uc.emu_start(start_lin, stop_lin)

        out_cpu = PrCpu()
        for name, ucreg in UC_REGS:
            setattr(out_cpu, name, self.uc.reg_read(ucreg) & 0xFFFF)
        out_cpu.flags = self.uc.reg_read(UX.UC_X86_REG_EFLAGS) & 0xFFFF
        out_ram = bytearray(self.uc.mem_read(0, RAM_SIZE))
        ega_out = PrEga()
        ct.memmove(ct.byref(ega_out), ct.byref(self.ega), ct.sizeof(PrEga))
        return out_cpu, out_ram, ega_out, list(self.dev_events), list(self.call_events)


def _int_service_c(service_fn, intno, cpu_ptr):
    """ctypes adapter: run the Python INT stub on the C CPU state and write the completed state back."""
    before = PrCpu()
    ct.memmove(ct.byref(before), cpu_ptr, ct.sizeof(PrCpu))
    after = service_fn(intno, before)
    if after is None:
        return 1
    ct.memmove(cpu_ptr, ct.byref(after), ct.sizeof(PrCpu))
    return 0


def _build_callee_entry_map(all_rows_by_addr: dict, loader: MediaImageLoader,
                            load_base: int, bindings: list, root_key: tuple):
    ovl_rt = {cseg: rt for rt, cseg in bindings}
    cmap = {}
    for (cseg, coff), r in all_rows_by_addr.items():
        if (cseg, coff) == root_key:
            continue
        is_far = r.get("ret_kind") != "near"
        if r["domain"] == "overlay":
            if cseg not in ovl_rt:
                continue
            rt_cs = ovl_rt[cseg]
        else:
            rt_cs = (cseg + load_base) & 0xFFFF
        cmap[(rt_cs << 4) + coff] = (cseg, coff, is_far)
    return cmap


def _extract_branch_map(decoded_insns):
    bmap = {}
    for ins in decoded_insns:
        mn = ins.mnemonic
        if mn in luv.JCC_MAP or mn in ("jcxz", "loop", "loope", "loopz", "loopne", "loopnz"):
            tgt = ins.operands[0].imm & 0xFFFF
            fall = (ins.address + ins.size) & 0xFFFF
            bmap[ins.address] = (tgt, fall)
    return bmap


def _extract_static_hints(decoded_insns, fn_row):
    imms = {0, 1, 2, 3, 4, 7, 8, 16, 0x7F, 0x80, 0xFE, 0xFF, 0x7FFF, 0x8000, 0xFFFF}
    bp_args = set()
    ds_offs = set()
    is_near = fn_row.get("ret_kind") == "near"
    arg_floor = 4 if is_near else 6
    for ins in decoded_insns:
        for op in ins.operands:
            if op.type == CX.X86_OP_IMM and ins.mnemonic not in ("jmp", "call", "lcall", "ret", "retf") and ins.mnemonic not in luv.JCC_MAP:
                v = op.imm & 0xFFFF
                imms.add(v)
                imms.add((v - 1) & 0xFFFF)
                imms.add((v + 1) & 0xFFFF)
            elif op.type == CX.X86_OP_MEM:
                m = op.mem
                if m.base == CX.X86_REG_BP and m.index == CX.X86_REG_INVALID and m.disp >= arg_floor:
                    # [BP+disp] maps to [SP + disp - 2] at entry (before PUSH BP).
                    bp_args.add((m.disp - 2, op.size))
                elif m.base == CX.X86_REG_INVALID and m.index == CX.X86_REG_INVALID and m.segment in (CX.X86_REG_INVALID, CX.X86_REG_DS):
                    ds_offs.add((m.disp & 0xFFFF, op.size))
    return sorted(imms), sorted(bp_args), sorted(ds_offs)


def _execute_and_compare_case(
    *,
    fid,
    label,
    case_spec,
    cpu_init,
    ram_init,
    ega_init,
    bindings,
    stop_lin,
    case_load_base,
    cseg,
    off,
    code_bytes,
    flags_mask,
    all_rows_by_addr,
    loader,
    lib,
    runner,
    io_trace,
    call_trace,
    post_case_hook=None,
    int_service_fn=None,
    int_service_ctx=None,
    c_step_budget=DEFAULT_C_STEP_BUDGET,
):
    ega_c = PrEga()
    ct.memmove(ct.byref(ega_c), ct.byref(ega_init), ct.sizeof(PrEga))
    ega_u = PrEga()
    ct.memmove(ct.byref(ega_u), ct.byref(ega_init), ct.sizeof(PrEga))

    cpu_c = PrCpu()
    ct.memmove(ct.byref(cpu_c), ct.byref(cpu_init), ct.sizeof(PrCpu))
    ram_c = (ct.c_uint8 * RAM_SIZE).from_buffer_copy(ram_init)
    bind_arr = (PrBinding * len(bindings))(*[PrBinding(a, b) for a, b in bindings])
    callee_seg = ct.c_uint16(0)
    callee_off = ct.c_uint16(0)
    io_trace.count = 0
    io_trace.overflow = 0
    io_trace.in_count = 0
    io_trace.in_cursor = 0
    call_trace.count = 0
    call_trace.overflow = 0

    callee_map = _build_callee_entry_map(
        all_rows_by_addr, loader, case_load_base, bindings, (cseg, off)
    )
    runner.set_int_service(int_service_fn)
    cpu_u, ram_u, ega_u_out, u_dev_events, u_call_events = runner.run(
        cpu_init, ram_init, ega_u, stop_lin,
        cpu_init.cs, off, off + code_bytes, callee_map,
    )

    if runner.budget_exhausted:
        raise ExecutionBudgetExhaustedError(
            f"{fid} [{label}]: TIMEOUT: original exceeded the instruction cap ({runner.insn_cap}) "
            f"before the return sentinel; stopped at {cpu_u.cs:04X}:{cpu_u.ip:04X}"
        )
    if (cpu_u.cs << 4) + cpu_u.ip != stop_lin:
        raise OriginalPreReturnStopError(f"{fid} [{label}]: original stopped before the return sentinel")
    run_pcs = set(runner._run_body_pcs)
    run_branches = set(runner._run_branch_outcomes)
    io_trace.capacity = len(u_dev_events)
    io_trace.events = (PrIoEvent * io_trace.capacity)()
    call_trace.capacity = len(u_call_events)
    call_trace.events = (PrCallEvent * call_trace.capacity)()

    rc = lib.pr_vm_harness_exec(
        ct.c_uint16(cseg),
        ct.c_uint16(off),
        ct.c_uint16(case_load_base),
        bind_arr if bindings else None,
        ct.c_size_t(len(bindings)),
        ct.byref(cpu_c),
        ram_c,
        ct.byref(ega_c),
        ct.byref(io_trace),
        ct.byref(call_trace),
        ct.c_uint64(c_step_budget),
        FALLBACK_FN(0),
        None,
        (INT_SERVICE_FN(lambda _vm, no, cpu, _ctx: _int_service_c(int_service_fn, no, cpu)) if int_service_fn else INT_SERVICE_FN(0)),
        None,
        ct.byref(callee_seg),
        ct.byref(callee_off),
    )
    if rc == PR_VM_ERR_BUDGET:
        raise ExecutionBudgetExhaustedError(
            f"{fid} [{label}]: TIMEOUT: C model exceeded the step budget ({c_step_budget}) after the original returned"
        )
    if rc != 0:
        raise AssertionError(
            f"{fid} [{label}]: pr_vm returned status={rc} "
            f"(unmapped callee 0x{callee_seg.value:04X}:0x{callee_off.value:04X})"
        )
    if io_trace.overflow or call_trace.overflow:
        raise AssertionError(f"{fid} [{label}]: trace buffer overflow")

    for rname, _ in UC_REGS:
        vc = getattr(cpu_c, rname)
        vu = getattr(cpu_u, rname)
        if vc != vu:
            raise AssertionError(
                f"{fid} [{label}]: register {rname} mismatch: C=0x{vc:04X} vs Unicorn=0x{vu:04X}"
            )
    fc = cpu_c.flags & flags_mask
    fu = cpu_u.flags & flags_mask
    if fc != fu:
        raise AssertionError(
            f"{fid} [{label}]: FLAGS mismatch (mask 0x{flags_mask:04X}): "
            f"C=0x{cpu_c.flags:04X} vs Unicorn=0x{cpu_u.flags:04X}"
        )

    ram_c_bytes = bytes(ram_c)
    if ram_c_bytes[0xA0000:0xB0000] != ram_init[0xA0000:0xB0000]:
        raise AssertionError(
            f"{fid} [{label}]: C leaked flat-RAM write into EGA aperture A0000..AFFFF"
        )
    if ram_c_bytes[:0xA0000] != ram_u[:0xA0000] or ram_c_bytes[0xB0000:] != ram_u[0xB0000:]:
        for idx in range(RAM_SIZE):
            if 0xA0000 <= idx < 0xB0000:
                continue
            if ram_c_bytes[idx] != ram_u[idx]:
                raise AssertionError(
                    f"{fid} [{label}]: RAM mismatch at 0x{idx:05X}: "
                    f"C=0x{ram_c_bytes[idx]:02X} vs Unicorn=0x{ram_u[idx]:02X}"
                )

    if bytes(ega_c) != bytes(ega_u_out):
        raise AssertionError(f"{fid} [{label}]: EGA planar/latch/register state mismatch")

    c_dev_events = [
        (int(io_trace.events[i].kind), int(io_trace.events[i].addr),
         int(io_trace.events[i].value), int(io_trace.events[i].size))
        for i in range(io_trace.count)
    ]
    if c_dev_events != u_dev_events:
        raise AssertionError(
            f"{fid} [{label}]: ordered device-effects mismatch: "
            f"C({len(c_dev_events)}) vs Unicorn({len(u_dev_events)})"
        )

    c_call_events = [
        (int(call_trace.events[i].callee_seg), int(call_trace.events[i].callee_off),
         int(call_trace.events[i].is_return))
        for i in range(call_trace.count)
    ]
    if c_call_events != u_call_events:
        raise AssertionError(
            f"{fid} [{label}]: runtime call/return trace mismatch: "
            f"C={c_call_events[:8]} vs Unicorn={u_call_events[:8]}"
        )
    callee_entries = sum(1 for _, _, is_ret in c_call_events if is_ret == 0)

    if post_case_hook is not None:
        post_case_hook(
            fid=fid,
            label=label,
            case_spec=case_spec,
            cpu_init=cpu_init,
            ram_init=ram_init,
            ega_init=ega_init,
            cpu_out=cpu_c,
            ram_out=ram_c_bytes,
            ega_out=ega_c,
            dev_events=c_dev_events,
            call_events=c_call_events,
        )
    # Commit Unicorn coverage ONLY after full C execution and differential comparison succeed.
    runner.observed_body_pcs.update(run_pcs)
    runner.observed_branch_outcomes.update(run_branches)
    return callee_entries


def _verify_one_function(
    fn_row,
    *,
    all_rows_by_addr,
    loader,
    lib,
    runner,
    corpus_records,
    trials,
    seed,
    enforce_coverage,
    auto_cover_budget=0,
    post_case_hook=None,
    int_service_fn=None,
    insn_cap=DEFAULT_INSN_CAP,
    c_step_budget=DEFAULT_C_STEP_BUDGET,
):
    fid = fn_row["id"]
    cseg = int(fn_row["canonical_seg"], 16)
    off = int(fn_row["offset"], 16)
    code_bytes = int(fn_row["code_bytes"])
    flags_mask = int(fn_row.get("flags_mask", hex(RAW_FLAGS_MASK)), 16)

    raw_span = loader.raw_function_bytes(fn_row)
    tail_stops = {0x00DF, 0x00E2} if fn_row.get("canonical_seg") == "0x0AF8" else None
    decoded_insns = luv.decode_cfg(raw_span, off, external_tail_targets=tail_stops)
    expected_starts = {ins.address for ins in decoded_insns}
    if len(expected_starts) != int(fn_row["instruction_count"]):
        raise AssertionError(
            f"{fid}: decoded instruction count {len(expected_starts)} != manifest {fn_row['instruction_count']}"
        )
    unreachable_starts = {
        int(x, 16) if isinstance(x, str) else int(x)
        for x in fn_row.get("unreachable_starts", [])
    }
    branch_map = _extract_branch_map(decoded_insns)
    expected_branches = {(pc, True) for pc in branch_map} | {(pc, False) for pc in branch_map}
    infeasible_branches = set()
    for item in fn_row.get("infeasible_branch_outcomes", []):
        bpc = int(item["pc"], 16) if isinstance(item["pc"], str) else int(item["pc"])
        infeasible_branches.add((bpc, bool(item["taken"])))

    runner.insn_cap = insn_cap
    runner.observed_body_pcs = set()
    runner.branch_map = branch_map
    runner.observed_branch_outcomes = set()
    io_trace = PrIoTrace()
    call_trace = PrCallTrace()
    rng = random.Random(seed ^ int(hashlib.sha256(fid.encode()).hexdigest()[:8], 16))

    cases = []
    for idx, dcase in enumerate(fn_row.get("directed_cases", [])):
        label = dcase.get("name", f"directed_{idx}")
        w = make_trial_world(rng, loader, fn_row, idx, all_rows_by_addr, lib, case_spec=dcase)
        cases.append((label, dcase, *w, loader.load_base))
    for idx, crec in enumerate(corpus_records):
        label = f"corpus_{crec.get('source_run', idx)}"
        w = make_corpus_world(crec, loader, fn_row, all_rows_by_addr, lib)
        cases.append((label, None, *w))
    for t in range(trials):
        w = make_trial_world(rng, loader, fn_row, t, all_rows_by_addr, lib, case_spec=None)
        cases.append((f"trial_{t}", None, *w, loader.load_base))

    total_callee_calls = 0
    total_executed = 0
    for label, case_spec, cpu_init, ram_init, ega_init, bindings, stop_lin, case_load_base in cases:
        try:
            total_callee_calls += _execute_and_compare_case(
                fid=fid,
                label=label,
                case_spec=case_spec,
                cpu_init=cpu_init,
                ram_init=ram_init,
                ega_init=ega_init,
                bindings=bindings,
                stop_lin=stop_lin,
                case_load_base=case_load_base,
                cseg=cseg,
                off=off,
                code_bytes=code_bytes,
                flags_mask=flags_mask,
                all_rows_by_addr=all_rows_by_addr,
                loader=loader,
                lib=lib,
                runner=runner,
                io_trace=io_trace,
                call_trace=call_trace,
                post_case_hook=post_case_hook,
                int_service_fn=int_service_fn,
                c_step_budget=c_step_budget,
            )
        except OriginalPreReturnStopError as exc:
            raise AssertionError(str(exc)) from exc
        total_executed += 1

    # Optional live coverage-guided mutation pass: ALWAYS runs both Unicorn and C live.
    exported_seeds = []
    required_starts = expected_starts - unreachable_starts
    required_branches = expected_branches - infeasible_branches
    if auto_cover_budget > 0 and (
        len(runner.observed_body_pcs) < len(required_starts)
        or len(runner.observed_branch_outcomes) < len(required_branches)
    ):
        imms, bp_args, ds_offs = _extract_static_hints(decoded_insns, fn_row)
        far_ptr_sp = set(fn_row.get("far_ptr_sp_offsets", []))
        scalar_bp = [(o, sz) for (o, sz) in bp_args if o not in far_ptr_sp and (o - 2) not in far_ptr_sp]
        global_fp_ds = set(fn_row.get("global_far_ptr_ds_offsets", [])) | {0x4A20, 0x5E52, 0x5E56}
        scalar_ds = [(o, sz) for (o, sz) in ds_offs if o not in global_fp_ds and (o - 2) not in global_fp_ds]
        cover_rng = random.Random(seed ^ 0xC07E5EED ^ int(hashlib.sha256(fid.encode()).hexdigest()[:8], 16))
        corpus_specs = [{}]

        # Mirror make_trial_world's far-pointer target buffers so the mutator
        # can flip fields inside dereferenced structs/records (es:[di+k], ds:[si+k]).
        ptr_targets = []
        buf_cursor = 0x0100
        for _fp_off in fn_row.get("far_ptr_sp_offsets", []):
            seg_name = "ds" if (buf_cursor & 0x0100) else "es"
            ptr_targets.append((seg_name, buf_cursor))
            buf_cursor += 0x0100
        for g_ds_off in fn_row.get("global_far_ptr_ds_offsets", []):
            if g_ds_off in (0x4A20, 0x5E52, 0x5E56):
                continue
            ptr_targets.append(("es", buf_cursor))
            buf_cursor += 0x0100

        # Enrich immediate pool with boundary neighbors (imm-1, imm, imm+1, 0, 1, 0xFF, 0xFFFF).
        imm_pool = sorted({
            v & 0xFFFF
            for base_v in (list(imms) + [0, 1, 0x7F, 0x80, 0xFF, 0xFFFF])
            for v in (base_v - 1, base_v, base_v + 1)
        })

        # Phase 1: deterministic zero/boundary sweep on scalar args, globals, and pointer targets.
        det_queue = []
        for sp_off, sz in scalar_bp[:12]:
            for v in (0, 1, 0xFF if sz == 1 else 0xFFFF):
                hx = f"{v & 0xFF:02x}" if sz == 1 else struct.pack("<H", v & 0xFFFF).hex()
                det_queue.append({"ram_patches": [{"seg": "ss", "off": hex(0x7E00 + sp_off), "hex": hx}], "reg_overrides": {}})
        for doff, sz in scalar_ds[:12]:
            for v in (0, 1, 0xFF if sz == 1 else 0xFFFF):
                hx = f"{v & 0xFF:02x}" if sz == 1 else struct.pack("<H", v & 0xFFFF).hex()
                det_queue.append({"ram_patches": [{"seg": "ds", "off": hex(doff), "hex": hx}], "reg_overrides": {}})
        for seg_name, base_off in ptr_targets[:6]:
            for field_off in (0, 2, 3, 4, 8):
                det_queue.append({"ram_patches": [{"seg": seg_name, "off": hex(base_off + field_off), "hex": "0000"}], "reg_overrides": {}})

        for step in range(auto_cover_budget):
            if (required_starts <= runner.observed_body_pcs) and (required_branches <= runner.observed_branch_outcomes):
                break
            if step < len(det_queue) and step < max(1, auto_cover_budget // 3):
                base_cand = det_queue[step]
                cand = {
                    "name": f"autocover_{step}",
                    "ram_patches": list(base_cand["ram_patches"]),
                    "reg_overrides": dict(base_cand["reg_overrides"]),
                }
            else:
                # Bias 60% toward newer corpus entries to climb multi-branch chains.
                if len(corpus_specs) > 1 and cover_rng.random() < 0.6:
                    parent = corpus_specs[cover_rng.randrange(len(corpus_specs) // 2, len(corpus_specs))]
                else:
                    parent = corpus_specs[cover_rng.randrange(len(corpus_specs))]
                patches = list(parent.get("ram_patches", []))
                reg_ovr = dict(parent.get("reg_overrides", {}))
                n_mut = cover_rng.randint(1, 3)
                for _ in range(n_mut):
                    choice_pool = ["reg"]
                    if scalar_bp:
                        choice_pool.extend(["bp", "bp"])
                    if scalar_ds:
                        choice_pool.extend(["ds", "ds"])
                    if ptr_targets:
                        choice_pool.extend(["ptr", "ptr"])
                    kind = cover_rng.choice(choice_pool)
                    val = cover_rng.choice(imm_pool) if cover_rng.random() < 0.85 else cover_rng.randrange(0x10000)
                    if kind == "bp":
                        sp_off, sz = cover_rng.choice(scalar_bp)
                        hx = f"{val & 0xFF:02x}" if sz == 1 else struct.pack("<H", val & 0xFFFF).hex()
                        patches.append({"seg": "ss", "off": hex(0x7E00 + sp_off), "hex": hx})
                    elif kind == "ds":
                        doff, sz = cover_rng.choice(scalar_ds)
                        stride = cover_rng.choice((0, 0, 0, sz, 2 * sz))
                        hx = f"{val & 0xFF:02x}" if sz == 1 else struct.pack("<H", val & 0xFFFF).hex()
                        patches.append({"seg": "ds", "off": hex((doff + stride) & 0xFFFF), "hex": hx})
                    elif kind == "ptr":
                        seg_name, base_off = cover_rng.choice(ptr_targets)
                        field_off = cover_rng.choice((0, 1, 2, 3, 4, 6, 8, 10, 12, 0x11, 0x13, 0x15))
                        sz = cover_rng.choice((1, 2))
                        hx = f"{val & 0xFF:02x}" if sz == 1 else struct.pack("<H", val & 0xFFFF).hex()
                        patches.append({"seg": seg_name, "off": hex((base_off + field_off) & 0xFFFF), "hex": hx})
                    else:
                        rname = cover_rng.choice(("ax", "bx", "cx", "dx", "si", "di"))
                        reg_ovr[rname] = hex(val & 0xFFFF)
                cand = {"name": f"autocover_{step}", "ram_patches": patches[-16:], "reg_overrides": reg_ovr}
            before_pcs = len(runner.observed_body_pcs)
            before_br = len(runner.observed_branch_outcomes)
            w = make_trial_world(cover_rng, loader, fn_row, trials + step, all_rows_by_addr, lib, case_spec=cand)
            try:
                total_callee_calls += _execute_and_compare_case(
                    fid=fid,
                    label=cand["name"],
                    case_spec=cand,
                    cpu_init=w[0],
                    ram_init=w[1],
                    ega_init=w[2],
                    bindings=w[3],
                    stop_lin=w[4],
                    case_load_base=loader.load_base,
                    cseg=cseg,
                    off=off,
                    code_bytes=code_bytes,
                    flags_mask=flags_mask,
                    all_rows_by_addr=all_rows_by_addr,
                    loader=loader,
                    lib=lib,
                    runner=runner,
                    io_trace=io_trace,
                    call_trace=call_trace,
                    post_case_hook=post_case_hook,
                    int_service_fn=int_service_fn,
                    c_step_budget=c_step_budget,
                )
            except OriginalPreReturnStopError:
                # Coverage was NOT committed because C comparison never ran.
                continue
            total_executed += 1
            if len(runner.observed_body_pcs) > before_pcs or len(runner.observed_branch_outcomes) > before_br:
                corpus_specs.append(cand)
                exported_seeds.append(cand)

    if total_executed == 0:
        raise AssertionError(f"{fid}: zero compared cases executed; refusing PASS")

    missing_starts = sorted(required_starts - runner.observed_body_pcs)
    unexpected_reached = sorted(unreachable_starts & runner.observed_body_pcs)
    if unexpected_reached:
        raise AssertionError(
            f"{fid}: declared unreachable start(s) actually executed: "
            + ", ".join(f"0x{x:04X}" for x in unexpected_reached)
        )
    unexpected_branches = sorted(infeasible_branches & runner.observed_branch_outcomes)
    if unexpected_branches:
        raise AssertionError(
            f"{fid}: declared infeasible branch outcome(s) actually observed: "
            + ", ".join(f"0x{pc:04X}:{'T' if tk else 'F'}" for pc, tk in unexpected_branches)
        )
    if enforce_coverage and missing_starts:
        raise AssertionError(
            f"{fid}: incomplete original-instruction-start coverage "
            f"({len(runner.observed_body_pcs)}/{len(required_starts)}); missing: "
            + ", ".join(f"0x{x:04X}" for x in missing_starts[:16])
        )

    missing_branches = sorted(required_branches - runner.observed_branch_outcomes)
    row_summary = {
        "id": fid,
        "cases": total_executed,
        "corpus_cases": len(corpus_records),
        "observed_starts": len(runner.observed_body_pcs),
        "expected_starts": len(expected_starts),
        "observed_branch_outcomes": len(runner.observed_branch_outcomes),
        "expected_branch_outcomes": len(expected_branches),
        "missing_branch_outcomes": [
            {"pc": f"0x{pc:04X}", "taken": tk} for pc, tk in missing_branches[:16]
        ],
        "callee_entries": total_callee_calls,
        "flags_mask": f"0x{flags_mask:04X}",
        "status": "PASS",
    }
    if enforce_coverage:
        out_line = f"ROW_EXECUTED {fid} PASS"
    else:
        coverage = "partial" if missing_starts else "complete reachable"
        out_line = (
            f"FIXTURE_AGREEMENT {fid}: {total_executed} cases, {coverage} coverage "
            f"({len(runner.observed_body_pcs)}/{len(required_starts)} reachable starts, "
            f"{len(expected_starts)} decoded); "
            "strict eligibility unassessed"
        )
    return row_summary, out_line, exported_seeds


# Per-run immutable context for forked parallel workers (keyed by run_id so respawned
# workers always see their own immutable context without global overwrite).
_FORK_CTX_BY_RUN = {}
_WORKER_CTX = None
_WORKER_LIB = None
_WORKER_RUNNER = None


def _fork_worker_init(run_id):
    # Keep Pool initializer infallible so missing symbols or CDLL/Unicorn setup
    # errors never trigger multiprocessing.Pool's infinite worker respawn loop.
    global _WORKER_CTX, _WORKER_LIB, _WORKER_RUNNER
    _WORKER_CTX = _FORK_CTX_BY_RUN[run_id]
    _WORKER_LIB = None
    _WORKER_RUNNER = None


def _fork_worker_run(idx_row):
    global _WORKER_LIB, _WORKER_RUNNER
    if _WORKER_LIB is None:
        # Lazily bind on first task so any setup/symbol failure surfaces directly
        # to the parent as a normal task error with zero replacement-worker loop.
        _WORKER_LIB = _bind_shared_library(Path(_WORKER_CTX["so_path"]), _WORKER_CTX["reg_syms"])
        _WORKER_RUNNER = ReusableUnicorn16(_WORKER_LIB)
    idx, fn_row = idx_row
    fid = fn_row["id"]
    try:
        row_summary, out_line, seeds = _verify_one_function(
            fn_row,
            all_rows_by_addr=_WORKER_CTX["all_rows_by_addr"],
            loader=_WORKER_CTX["loader"],
            lib=_WORKER_LIB,
            runner=_WORKER_RUNNER,
            corpus_records=_WORKER_CTX["corpus_by_id"].get(fid, []),
            trials=_WORKER_CTX["trials"],
            seed=_WORKER_CTX["seed"],
            enforce_coverage=_WORKER_CTX["enforce_coverage"],
            auto_cover_budget=_WORKER_CTX["auto_cover_budget"],
            post_case_hook=None,
            insn_cap=_WORKER_CTX["insn_cap"],
            c_step_budget=_WORKER_CTX["c_step_budget"],
        )
    except Exception as exc:
        if type(exc).__name__ == "UcError":
            raise RuntimeError(f"{fid}: Unicorn {type(exc).__name__}: {exc}") from None
        raise
    return idx, row_summary, out_line, seeds


def _collect_manifest_sources(manifests, extra_sources):
    c_sources = list(extra_sources)
    include_dirs = [ROOT / "include"]
    for m in manifests:
        for s in m.get("c_sources") or [m["c_source"]]:
            if s not in c_sources:
                c_sources.append(s)
        hdr = m.get("c_header")
        if hdr:
            hp = Path(hdr)
            if hp.is_absolute() and hp.parent not in include_dirs:
                include_dirs.append(hp.parent)
    return c_sources, include_dirs


def verify_manifest(manifest_paths, extra_sources=(), trials=16, seed=0x504F4F4C,
                    target_ids=None, corpus_jsonl: Path = None,
                    enforce_coverage=False, post_case_hook=None,
                    obj_cache_dir=None, compile_jobs=None, workers=1,
                    auto_cover_budget=0, int_service_fn=None,
                    insn_cap=DEFAULT_INSN_CAP, c_step_budget=DEFAULT_C_STEP_BUDGET):
    t_total0 = time.monotonic()
    manifests = [json.loads(Path(p).read_text()) for p in manifest_paths]
    c_sources, include_dirs = _collect_manifest_sources(manifests, extra_sources)
    reg_syms = [m["register_symbol"] for m in manifests]

    all_rows_by_addr = {}
    ordered_target_rows = []
    for m in manifests:
        for fn_row in m["functions"]:
            all_rows_by_addr[(int(fn_row["canonical_seg"], 16), int(fn_row["offset"], 16))] = fn_row
            if target_ids is None or fn_row["id"] in target_ids:
                ordered_target_rows.append(fn_row)

    if target_ids:
        missing = set(target_ids) - {row["id"] for row in all_rows_by_addr.values()}
        if missing:
            raise ValueError(f"target IDs absent from manifests: {sorted(missing)}")

    corpus_by_id = {}
    if corpus_jsonl is None:
        retained = ROOT / "resources/corpus/retained_index.jsonl"
        corpus_jsonl = retained if retained.is_file() else None
    if corpus_jsonl is not None:
        for line in Path(corpus_jsonl).read_text().splitlines():
            if line.strip():
                rec = json.loads(line)
                corpus_by_id.setdefault(rec["id"], []).append(rec)

    loader = MediaImageLoader()
    cpu_cap = min(os.cpu_count() or 1, 8)
    use_workers = max(1, min(int(workers or 1), cpu_cap, len(ordered_target_rows) or 1))

    exported_by_id = {}
    summary = {"functions_verified": 0, "total_trials": 0, "rows": []}

    with tempfile.TemporaryDirectory(prefix="pr-vm-run-") as so_dir:
        so_path = Path(so_dir) / "libpoolrad_vm.so"
        build_stats = compile_shared_library(
            c_sources,
            so_path,
            obj_cache_dir=obj_cache_dir,
            compile_jobs=compile_jobs,
            include_dirs=include_dirs,
        )
        t_exec0 = time.monotonic()
        if use_workers > 1 and post_case_hook is None and hasattr(os, "fork"):
            run_id = uuid.uuid4().hex
            _FORK_CTX_BY_RUN[run_id] = {
                "so_path": str(so_path),
                "reg_syms": reg_syms,
                "all_rows_by_addr": all_rows_by_addr,
                "loader": loader,
                "corpus_by_id": corpus_by_id,
                "trials": trials,
                "seed": seed,
                "enforce_coverage": enforce_coverage,
                "auto_cover_budget": auto_cover_budget,
                "insn_cap": insn_cap,
                "c_step_budget": c_step_budget,
            }
            ctx = mp.get_context("fork")
            pool = ctx.Pool(
                processes=use_workers,
                initializer=_fork_worker_init,
                initargs=(run_id,),
            )
            try:
                results = pool.map(_fork_worker_run, list(enumerate(ordered_target_rows)))
                pool.close()
                pool.join()
            except BaseException:
                pool.terminate()
                pool.join()
                raise
            finally:
                _FORK_CTX_BY_RUN.pop(run_id, None)
            results.sort(key=lambda x: x[0])
            for _, row_summary, out_line, seeds in results:
                summary["functions_verified"] += 1
                summary["total_trials"] += row_summary["cases"]
                summary["rows"].append(row_summary)
                if seeds:
                    exported_by_id[row_summary["id"]] = seeds
                print(out_line, flush=True)
        else:
            lib = _bind_shared_library(so_path, reg_syms)
            runner = ReusableUnicorn16(lib)
            for fn_row in ordered_target_rows:
                row_summary, out_line, seeds = _verify_one_function(
                    fn_row,
                    all_rows_by_addr=all_rows_by_addr,
                    loader=loader,
                    lib=lib,
                    runner=runner,
                    corpus_records=corpus_by_id.get(fn_row["id"], []),
                    trials=trials,
                    seed=seed,
                    enforce_coverage=enforce_coverage,
                    auto_cover_budget=auto_cover_budget,
                    post_case_hook=post_case_hook,
                    int_service_fn=int_service_fn,
                    insn_cap=insn_cap,
                    c_step_budget=c_step_budget,
                )
                summary["functions_verified"] += 1
                summary["total_trials"] += row_summary["cases"]
                summary["rows"].append(row_summary)
                if seeds:
                    exported_by_id[row_summary["id"]] = seeds
                print(out_line, flush=True)
        exec_s = round(time.monotonic() - t_exec0, 4)

    summary["build_stats"] = build_stats
    summary["exec_s"] = exec_s
    summary["workers"] = use_workers
    summary["total_s"] = round(time.monotonic() - t_total0, 4)
    if exported_by_id:
        summary["exported_seeds"] = exported_by_id
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--manifest", action="append", required=True, help="Manifest JSON file(s)")
    parser.add_argument("--extra-source", action="append", default=[], help="Additional C source path(s) relative to repo root")
    parser.add_argument("--corpus", type=Path, default=None, help="Optional Pillar 3 corpus JSONL file")
    parser.add_argument("--target-id", action="append", default=None, help="Verify only selected function ID(s)")
    parser.add_argument("--trials", type=int, default=16)
    parser.add_argument("--obj-cache", type=Path, default=None, help="Optional isolated content-addressed .o cache directory")
    parser.add_argument("--compile-jobs", type=int, default=None, help="Parallel C compile jobs (capped to host CPU limit)")
    parser.add_argument("--workers", type=int, default=1, help="Parallel live Unicorn worker processes (capped to host CPU limit)")
    parser.add_argument("--auto-cover", type=int, default=0, help="Live coverage-guided mutation budget per function (0=off)")
    parser.add_argument("--insn-cap", type=int, default=DEFAULT_INSN_CAP,
                        help="Original instructions per case before a TIMEOUT failure (0=no cap)")
    parser.add_argument("--c-step-budget", type=int, default=DEFAULT_C_STEP_BUDGET,
                        help="C model pr_vm_tick steps per case before a TIMEOUT failure (0=no budget)")
    parser.add_argument("--export-seeds", type=Path, default=None, help="Write discovered covering directed_cases to JSON")
    parser.add_argument("--report-json", type=Path, default=None, help="Write full timing/coverage summary JSON")
    coverage = parser.add_mutually_exclusive_group()
    coverage.add_argument("--require-full-coverage", action="store_true",
                          help="Fail if a reachable instruction start is missing")
    coverage.add_argument("--allow-partial-coverage", action="store_false",
                          dest="require_full_coverage", help="Report fixture coverage (default)")
    parser.set_defaults(require_full_coverage=False)
    parser.add_argument("--compile-only", action="store_true")
    args = parser.parse_args()

    manifests = [json.loads(Path(p).read_text()) for p in args.manifest]
    c_sources, include_dirs = _collect_manifest_sources(manifests, args.extra_source)
    reg_syms = [m["register_symbol"] for m in manifests]
    if args.compile_only:
        _, bstats = build_shared_library(
            c_sources,
            reg_syms,
            obj_cache_dir=args.obj_cache,
            compile_jobs=args.compile_jobs,
            include_dirs=include_dirs,
            return_stats=True,
        )
        if args.report_json:
            args.report_json.write_text(json.dumps({"build_stats": bstats}, indent=2, sort_keys=True) + "\n")
        print("CHECKER_BUILD_OK")
        return 0

    t_ids = set(args.target_id) if args.target_id else None
    res = verify_manifest(
        args.manifest,
        extra_sources=args.extra_source,
        trials=args.trials,
        target_ids=t_ids,
        corpus_jsonl=args.corpus,
        enforce_coverage=args.require_full_coverage,
        obj_cache_dir=args.obj_cache,
        compile_jobs=args.compile_jobs,
        workers=args.workers,
        auto_cover_budget=args.auto_cover,
        insn_cap=args.insn_cap,
        c_step_budget=args.c_step_budget,
    )
    if args.export_seeds and res.get("exported_seeds"):
        args.export_seeds.write_text(json.dumps(res["exported_seeds"], indent=2, sort_keys=True) + "\n")
    if args.report_json:
        args.report_json.write_text(json.dumps(res, indent=2, sort_keys=True) + "\n")
    print(
        f"UNICORN_DIFFERENTIAL_OK: verified {res['functions_verified']} functions "
        f"across {res['total_trials']} full-1MiB+EGA cases"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
