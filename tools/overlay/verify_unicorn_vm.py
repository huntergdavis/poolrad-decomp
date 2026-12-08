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
from pathlib import Path
import random
import struct
import subprocess
import sys
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import (
    Uc,
    UC_ARCH_X86,
    UC_MODE_16,
    UC_HOOK_CODE,
    UC_HOOK_MEM_READ,
    UC_HOOK_MEM_WRITE,
    UC_HOOK_INSN,
)
from unicorn import x86_const as UX

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import overlay_inventory as oi  # noqa: E402
import resident_loader_map as rlm  # noqa: E402

RAM_SIZE = 1 << 20
RAW_FLAGS_MASK = 0xFFFF
SENTINEL_RET_CS = 0x0F00
SENTINEL_RET_IP = 0x00F0
LOAD_BASE_PARAS = 0x1000  # Place resident image at 0x10000..0x24000, clear of IVT & stack

PR_VM_DEV_PORT_IN = 0
PR_VM_DEV_PORT_OUT = 1
PR_VM_DEV_VRAM_WRITE = 2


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


def build_shared_library(extra_sources, register_symbols, cache_dir=None):
    all_rel = list(CORE_SOURCES) + list(dict.fromkeys(extra_sources))
    with tempfile.TemporaryDirectory(dir=cache_dir) as private_dir:
        so_path = Path(private_dir) / "libpoolrad_vm.so"
        cmd = [
            "gcc", "-std=c11", "-O2", "-fPIC", "-shared",
            "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
            *[str(ROOT / source) for source in all_rel], "-o", str(so_path),
        ]
        subprocess.run(cmd, check=True)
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
        ct.POINTER(ct.c_uint16), ct.POINTER(ct.c_uint16),
    ]
    lib.pr_vm_harness_exec.restype = ct.c_int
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
        self.callee_entries = {}  # linear_addr -> (canonical_seg, offset)
        self.return_stack = []    # [(expected_ret_lin, canonical_seg, offset)]
        self.call_events = []     # [(callee_seg, callee_off, is_return)]
        self.dev_events = []      # [(kind, addr, value, size)]

        def hook_code(_uc, address, _size, _data):
            cs_now = _uc.reg_read(UX.UC_X86_REG_CS) & 0xFFFF
            ip_now = (address - (cs_now << 4)) & 0xFFFF
            if cs_now == self.body_cs and self.body_start <= ip_now < self.body_end:
                self.observed_body_pcs.add(ip_now)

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

    def run(self, cpu_in: PrCpu, ram_in: bytearray, ega_in: PrEga, stop_lin: int,
            body_cs: int, body_start: int, body_end: int, callee_entries: dict):
        self.body_cs = body_cs
        self.body_start = body_start
        self.body_end = body_end
        self.callee_entries = callee_entries
        self.return_stack.clear()
        self.call_events.clear()
        self.dev_events.clear()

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


def verify_manifest(manifest_paths, extra_sources=(), trials=16, seed=0x504F4F4C,
                    target_ids=None, corpus_jsonl: Path = None,
                    enforce_coverage=False, post_case_hook=None):
    manifests = [json.loads(Path(p).read_text()) for p in manifest_paths]
    c_sources = list(extra_sources) + [m["c_source"] for m in manifests]
    reg_syms = [m["register_symbol"] for m in manifests]

    all_rows_by_addr = {}
    for m in manifests:
        for fn_row in m["functions"]:
            all_rows_by_addr[(int(fn_row["canonical_seg"], 16), int(fn_row["offset"], 16))] = fn_row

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

    lib = build_shared_library(c_sources, reg_syms)
    loader = MediaImageLoader()
    runner = ReusableUnicorn16(lib)
    io_trace = PrIoTrace()
    call_trace = PrCallTrace()

    summary = {"functions_verified": 0, "total_trials": 0, "rows": []}
    for m in manifests:
        for fn_row in m["functions"]:
            fid = fn_row["id"]
            if target_ids is not None and fid not in target_ids:
                continue
            cseg = int(fn_row["canonical_seg"], 16)
            off = int(fn_row["offset"], 16)
            code_bytes = int(fn_row["code_bytes"])
            flags_mask = int(fn_row.get("flags_mask", hex(RAW_FLAGS_MASK)), 16)

            raw_span = loader.raw_function_bytes(fn_row)
            decoded_insns = luv.decode_cfg(raw_span, off)
            expected_starts = {ins.address for ins in decoded_insns}
            if len(expected_starts) != int(fn_row["instruction_count"]):
                raise AssertionError(
                    f"{fid}: decoded instruction count {len(expected_starts)} != manifest {fn_row['instruction_count']}"
                )
            unreachable_starts = {int(x, 16) if isinstance(x, str) else int(x)
                                  for x in fn_row.get("unreachable_starts", [])}

            runner.observed_body_pcs = set()
            rng = random.Random(seed ^ int(hashlib.sha256(fid.encode()).hexdigest()[:8], 16))

            cases = []
            for idx, dcase in enumerate(fn_row.get("directed_cases", [])):
                label = dcase.get("name", f"directed_{idx}")
                w = make_trial_world(rng, loader, fn_row, idx, all_rows_by_addr, lib, case_spec=dcase)
                cases.append((label, dcase, *w, loader.load_base))
            for idx, crec in enumerate(corpus_by_id.get(fid, [])):
                label = f"corpus_{crec.get('source_run', idx)}"
                w = make_corpus_world(crec, loader, fn_row, all_rows_by_addr, lib)
                cases.append((label, None, *w))
            for t in range(trials):
                w = make_trial_world(rng, loader, fn_row, t, all_rows_by_addr, lib, case_spec=None)
                cases.append((f"trial_{t}", None, *w, loader.load_base))

            total_callee_calls = 0
            for label, case_spec, cpu_init, ram_init, ega_init, bindings, stop_lin, case_load_base in cases:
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
                cpu_u, ram_u, ega_u_out, u_dev_events, u_call_events = runner.run(
                    cpu_init, ram_init, ega_u, stop_lin,
                    cpu_init.cs, off, off + code_bytes, callee_map,
                )

                if (cpu_u.cs << 4) + cpu_u.ip != stop_lin:
                    raise AssertionError(f"{fid} [{label}]: original stopped before the return sentinel")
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
                    ct.c_uint64(0),
                    FALLBACK_FN(0),
                    None,
                    ct.byref(callee_seg),
                    ct.byref(callee_off),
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
                total_callee_calls += sum(1 for _, _, is_ret in c_call_events if is_ret == 0)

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

                summary["total_trials"] += 1

            required_starts = expected_starts - unreachable_starts
            missing_starts = sorted(required_starts - runner.observed_body_pcs)
            unexpected_reached = sorted(unreachable_starts & runner.observed_body_pcs)
            if unexpected_reached:
                raise AssertionError(
                    f"{fid}: declared unreachable start(s) actually executed: "
                    + ", ".join(f"0x{x:04X}" for x in unexpected_reached)
                )
            if enforce_coverage and missing_starts:
                raise AssertionError(
                    f"{fid}: incomplete original-instruction-start coverage "
                    f"({len(runner.observed_body_pcs)}/{len(required_starts)}); missing: "
                    + ", ".join(f"0x{x:04X}" for x in missing_starts[:16])
                )

            summary["functions_verified"] += 1
            summary["rows"].append({
                "id": fid,
                "cases": len(cases),
                "corpus_cases": len(corpus_by_id.get(fid, [])),
                "observed_starts": len(runner.observed_body_pcs),
                "expected_starts": len(expected_starts),
                "callee_entries": total_callee_calls,
                "flags_mask": f"0x{flags_mask:04X}",
                "status": "PASS",
            })
            if enforce_coverage:
                print(f"ROW_EXECUTED {fid} PASS", flush=True)
            else:
                coverage = "partial" if missing_starts else "complete reachable"
                print(f"FIXTURE_AGREEMENT {fid}: {len(cases)} cases, {coverage} coverage "
                      f"({len(runner.observed_body_pcs)}/{len(required_starts)} reachable starts, "
                      f"{len(expected_starts)} decoded); "
                      "strict eligibility unassessed", flush=True)
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--manifest", action="append", required=True, help="Manifest JSON file(s)")
    parser.add_argument("--extra-source", action="append", default=[], help="Additional C source path(s) relative to repo root")
    parser.add_argument("--corpus", type=Path, default=None, help="Optional Pillar 3 corpus JSONL file")
    parser.add_argument("--target-id", action="append", default=None, help="Verify only selected function ID(s)")
    parser.add_argument("--trials", type=int, default=16)
    coverage = parser.add_mutually_exclusive_group()
    coverage.add_argument("--require-full-coverage", action="store_true",
                          help="Fail if a reachable instruction start is missing")
    coverage.add_argument("--allow-partial-coverage", action="store_false",
                          dest="require_full_coverage", help="Report fixture coverage (default)")
    parser.set_defaults(require_full_coverage=False)
    parser.add_argument("--compile-only", action="store_true")
    args = parser.parse_args()

    manifests = [json.loads(Path(p).read_text()) for p in args.manifest]
    c_sources = list(args.extra_source) + [m["c_source"] for m in manifests]
    reg_syms = [m["register_symbol"] for m in manifests]
    if args.compile_only:
        build_shared_library(c_sources, reg_syms)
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
    )
    print(
        f"UNICORN_DIFFERENTIAL_OK: verified {res['functions_verified']} functions "
        f"across {res['total_trials']} full-1MiB+EGA cases"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
