#!/usr/bin/env python3
"""Original-byte full-state parity for the readable U38 batch-1 handlers."""

import ctypes
from fnmatch import fnmatchcase
from hashlib import sha256
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE

import check_overlay_u38_target_select_101d as helper

ROOT = Path(__file__).resolve().parents[2]
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
OV = 0xF000
ROWS = {
    "07e0": {
        "start": 0x07E0, "end": 0x0918, "instructions": 103,
        "sha": "e69db1e310b0ec6e71b5b97975e799e122561e24d933abd9ba02922b011f4fd4",
        "symbol": "pr_u38_handler_07e0", "modes": 9,
        "sources": ["src/recovered/overlay_u38_handler_07e0.c"],
    },
    "0a65": {
        "start": 0x0A65, "end": 0x0B11, "instructions": 54,
        "sha": "6e01f0bd068676f7cce373b86d65d381ae966a4049d86637537bfc9827f48886",
        "symbol": "pr_u38_handler_0a65", "modes": 7,
        "sources": ["src/recovered/overlay_u38_handler_0a65.c"],
    },
    "0bcf": {
        "start": 0x0BCF, "end": 0x0C06, "instructions": 22,
        "sha": "9f1ec667c9bd2c225500980e91f7ea7112afcd9858ac407b2433fbd8c23dec4a",
        "symbol": "pr_u38_handler_0bcf", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_0bcf.c"],
    },
    "14eb": {
        "start": 0x14EB, "end": 0x152F, "instructions": 29,
        "sha": "b6404c1e62e4f5d7665d68e50005e0603f31c5aaafa1d7dd96ac1848ee56323d",
        "symbol": "pr_u38_handler_14eb", "modes": 3,
        "sources": ["src/recovered/overlay_u38_handler_14eb.c"],
    },
    "16bb": {
        "start": 0x16BB, "end": 0x16E6, "instructions": 17,
        "sha": "f836a42074f5f95a66aa729cf7af148d7c3d3301bd1bafec98d8ede8680fc54d",
        "symbol": "pr_u38_handler_16bb", "modes": 2,
        "sources": ["src/recovered/overlay_u38_handler_16bb.c"],
    },
    "1935": {
        "start": 0x1935, "end": 0x19D9, "instructions": 64,
        "sha": "01c6fde8e8da168ee961fd17f877bb89be4e113ba404061d475825361fa90de0",
        "symbol": "pr_u38_handler_1935", "modes": 2,
        "sources": ["src/recovered/overlay_u38_handler_1935.c"],
    },
    "19d9": {
        "start": 0x19D9, "end": 0x1A19, "instructions": 26,
        "sha": "e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938",
        "symbol": "pr_u38_handler_19d9", "modes": 2,
        "sources": ["src/recovered/overlay_u38_handler_19d9.c"],
    },
    "1a19": {
        "start": 0x1A19, "end": 0x1A4C, "instructions": 20,
        "sha": "b6a4d6dd51c5ce55d7e7546b75a15cbbb3b82f8a2436c67fb522e451f908f3de",
        "symbol": "pr_u38_handler_1a19", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_1a19.c"],
    },
    "1a4c": {
        "start": 0x1A4C, "end": 0x1A7F, "instructions": 20,
        "sha": "b1f1720911f57985b850a703d5fcf735f80cce37ace7655c4e3e0865d50faedc",
        "symbol": "pr_u38_handler_1a4c", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_1a4c.c"],
    },
    "1aaa": {
        "start": 0x1AAA, "end": 0x1B91, "instructions": 94,
        "sha": "7f0edda17913fe16133ea87f05e1f8d5181faab5193f6f03f754cb1950e07ca6",
        "symbol": "pr_u38_handler_1aaa", "modes": 6,
        "sources": ["src/recovered/overlay_u38_handler_1aaa.c"],
    },
    "1cad": {
        "start": 0x1CAD, "end": 0x1E63, "instructions": 155,
        "sha": "8c984ace9a0f459580655707da09108e1906b2464c7f420fabb88e92362a08c7",
        "symbol": "pr_u38_handler_1cad", "modes": 6,
        "sources": ["src/recovered/overlay_u38_handler_1cad.c"],
    },
    "1e77": {
        "start": 0x1E77, "end": 0x2002, "instructions": 144,
        "sha": "eadd61aa6a5ca66f960f4bc52a0bb73c7b04bfcad0bc7186890b240c3fb10d30",
        "symbol": "pr_u38_handler_1e77", "modes": 6,
        "sources": ["src/recovered/overlay_u38_handler_1e77.c"],
    },
    "23a4": {
        "start": 0x23A4, "end": 0x23C2, "instructions": 12,
        "sha": "23bdf12714731e6096b6388aa0d14f0ed327e72a6da1297aac9e7b1d50dd82c9",
        "symbol": "pr_u38_handler_23a4", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_23a4.c"],
    },
    "1ba8": {
        "start": 0x1BA8, "end": 0x1C8D, "instructions": 86,
        "sha": "b9c8e02ab99754575487bd7a3231c91f6ea3f21e9c226beb9f157c972058ac64",
        "symbol": "pr_u38_handler_1ba8", "modes": 7,
        "sources": ["src/recovered/overlay_u38_handler_1ba8.c"],
    },
    "23c2": {
        "start": 0x23C2, "end": 0x23E0, "instructions": 12,
        "sha": "6449872ce0317073774b9d9a78fbfa478ac43711f766c821a3881e6befb89085",
        "symbol": "pr_u38_handler_23c2", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_23c2.c"],
    },
    "05eb": {
        "start": 0x05EB, "end": 0x0647, "instructions": 35,
        "sha": "bb3ec9bf7f2ef1f80d82faafc0273eabeb727253daf7de13a36337386856421c",
        "symbol": "pr_u38_handler_05eb", "modes": 6,
        "sources": ["src/recovered/overlay_u38_handler_05eb.c"],
    },
    "23ec": {
        "start": 0x23EC, "end": 0x2490, "instructions": 66,
        "sha": "009714765585a5b4a4dfeafb8b98082e7a4f3d706c9e2aeb77529926e33e6328",
        "symbol": "pr_u38_handler_23ec", "modes": 2,
        "sources": ["src/recovered/overlay_u38_handler_23ec.c"],
    },
}
LOADED = {0x00BA: 0x3456, 0x0AF8: 0x4567, 0x00B0: 0x5678, 0x03E0: 0x789A,
          0x0068: 0x9ABC, 0x03DB: 0xABCD}
ARG_BYTES = {
    0x023F: 2, 0x16A8: 8, 0x1509: 8, 0x15F7: 8,
    0x0254: 6, 0x0B0B: 18, 0x16EC: 4, 0x0BB8: 4,
    0x0025: 12, 0x09E3: 4,
    0x001F: 10, 0x0089: 8, 0x234A: 4,
    0x2122: 6,
    0x23B7: 4, 0x2199: 10, 0x19DE: 2,
    0x1A29: 12, 0x005C: 4, 0x0061: 4,
    0x0039: 20, 0x002A: 10, 0x0084: 0,
    0x15EB: 8,
    0x006B: 12, 0x0052: 12,
    # U9E stub 00B0: entry 9 roll(count, range) pops 2 words (cf. OVL_0038_2D38,
    # which pushes exactly two); entry 19 (OVL_009E_1344) ends RETF 0Ah.
    0x004D: 4, 0x007F: 10,
    0x0767: 4,  # resident 00BA:0767, RETF 4
    0x008E: 4,
}
ROW_ARG_BYTES = {
    "1ba8": {0x002A: 10, 0x23B7: 4, 0x0043: 8, 0x0048: 10, 0x0B0B: 18, 0x0084: 0},
    "23ec": {0x0048: 12},
    # Callee RETF operands: resident 00BA:23B7 RETF 4; U9E entry 7 (body 0D63)
    # RETF 8; SYSTEM StrLoad 0AF8:0B0B RETF 4 (leaves the temp pointer);
    # U9E entry 20 (body 1656) RETF 14h.  Global 0B0B/0084 differ (see doc).
    "1aaa": {0x23B7: 4, 0x0043: 8, 0x0B0B: 4, 0x0084: 20},
    # Plus resident 00BA:16EC RETF 0Ch, 19DE RETF 2, 1A29 RETF 0Ch, 2199
    # RETF 0Ah; U3C6 entries 12/13 (005C/0061) RETF 4; U38 +0058 RETF 0Ah.
    # Global 16EC differs (see doc).
    "1cad": {0x0B0B: 4, 0x16EC: 12, 0x19DE: 2, 0x005C: 4, 0x0061: 4,
             0x1A29: 12, 0x2199: 10, 0x0043: 8, 0x0058: 10},
    # Plus U5E entry 8 (0048) RETF 8, U3C2 entry 5 (0039) RETF 14h, U9E
    # entry 1 (0025) RETF 0Ch.  Global 0B0B/0084/16EC differ (see doc).
    "1e77": {0x005C: 4, 0x0061: 4, 0x0048: 8, 0x0039: 20, 0x0B0B: 4,
             0x16EC: 12, 0x19DE: 2, 0x1A29: 12, 0x0043: 8, 0x0084: 20,
             0x2199: 10, 0x0025: 12},
}
# DS/SS/SP layouts still provide alias and stack-wrap coverage.
LAYOUTS = ((0x3000, 0xE000, 0x8000), (0x3000, 0x3000, 0x7000),
           (0xF123, 0xE000, 0x0002))
# 8 variants per (mode,layout): XOR patterns flip all/half/nibble bits so
# w16(seed*mul^salt) covers every bit (odd mul makes w16 a permutation).
_VARIANT_XOR = (0x0000, 0xFFFF, 0x5A5A, 0xA5A5, 0x3333, 0xCCCC, 0x0F0F, 0xF0F0)
VARIANTS = tuple(range(len(_VARIANT_XOR)))
# 8086 flag bits that are fixed by the machine or by execution context:
# bit 1 always 1; bits 3,5 reserved 0; bit 8 TF cleared to avoid single-step;
# bits 12-15 undefined/reserved 0 on 8086 real mode.
FLAG_MACHINE_MASK = 0xF12A
# Exception table: (row or '*', value-name pattern, stuck-bit mask, reason).
# This table is the only source of exceptions in assert_bit_coverage: a
# stuck bit outside every matching mask fails, and an entry that explains no
# stuck bit of any value it matches (an unused exception) also fails.
_LAYOUT_REASON = ("LAYOUTS fixes three DS/SS/SP triples (DS==SS alias, "
                  "SP=0002 stack wrap); seeded structures and stubs are "
                  "placed around these stacks, so the triple is not seeded")
EXCEPTIONS = [
    ("*", "flags", FLAG_MACHINE_MASK,
     "entry FLAGS bits 1,3,5,8,12-15 reserved/TF: fixed by 8086/machine"),
    ("*", "stub*_flags", FLAG_MACHINE_MASK,
     "stub FLAGS bits 1,3,5,8,12-15 reserved/TF: fixed by 8086/machine"),
    ("*", "cs", 0xFFFF,
     "entry CS is the overlay segment OV=F000 that holds the original bytes "
     "and the in-overlay near-call stubs in every case"),
    ("*", "ip", 0xFFFF,
     "entry IP is the row's fixed start offset in the original overlay"),
    # DS in {3000, F123}, SS in {E000, 3000}, SP in {8000, 7000, 0002}.
    ("*", "ds", 0x3EDC, "DS: " + _LAYOUT_REASON),
    ("*", "ss", 0x2FFF, "SS: " + _LAYOUT_REASON),
    ("*", "sp", 0x0FFD, "SP: " + _LAYOUT_REASON),
    ("19d9", "stub0_ax", 0x00FE,
     "AL bits 1-7 fixed 0: 008E probe returns 0/1 (control flow)"),
    ("1ba8", "stub*_ax", 0x007D,
     "AL bits 0,2-6 fixed 0: 23B7 returns AL in {0,2,80h} (control flow)"),
    ("23ec", "stub0_ax", 0x00FE,
     "AL bits 1-7 fixed 0: 2199 returns boolean AL (control flow)"),
]

def source(row):
    cfg = ROWS[row]
    ovr = (DOS / "GAME.OVR").read_bytes()
    exe = (DOS / "START.EXE").read_bytes()
    assert len(ovr) == 206105 and sha256(ovr).hexdigest() == helper.OVR_SHA
    assert len(exe) == 65231 and sha256(exe).hexdigest() == helper.EXE_SHA
    start, end = cfg["start"], cfg["end"]
    body = ovr[0xEC5B + start:0xEC5B + end]
    assert len(body) == end - start and sha256(body).hexdigest() == cfg["sha"]
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, start))
    assert len(ins) == cfg["instructions"] and sum(i.size for i in ins) == len(body)
    assert ins[-1].mnemonic == "retf" and ins[-1].op_str == "0xa"
    return body, ins


def frame(ram, cpu, words=12):
    return tuple(helper.get16(ram, cpu.ss, cpu.sp + 2 * i) for i in range(words))


def apply_retf(state, ram, argument_bytes):
    state.ip = helper.get16(ram, state.ss, state.sp)
    state.sp = (state.sp + 2) & 0xFFFF
    state.cs = helper.get16(ram, state.ss, state.sp)
    state.sp = (state.sp + 2 + argument_bytes) & 0xFFFF


def w16(seed, salt, mul=0x0137):
    return (seed * mul ^ salt) & 0xFFFF


def case_seed(mode, layout, variant):
    layout_index = LAYOUTS.index(layout)
    base = (mode * 0x00C5 + layout_index * 0x013B + 0x19) & 0xFFFF
    return (base ^ _VARIANT_XOR[variant % len(_VARIANT_XOR)]) & 0xFFFF


def _is_safe_seg(seg):
    return (0x1000 <= seg <= 0x2000) or (0x4000 <= seg <= 0xCFFF)


def safe_seg(seed, salt):
    # Map uniformly to two safe physical bands: 0x10000-0x2FEEF and
    # 0x40000-0xDFEEF, avoiding IVT/BIOS, SS=0x3000 stack, SS=0xE000 stack,
    # and code stubs at 0xF0000.  All 16 seg bits vary across the range.
    raw = w16(seed, salt, 0x01C7)
    total = 0x1001 + 0x9000  # 0xA001
    v = raw % total
    seg = (0x1000 + v) if v <= 0x1000 else (0x4000 + (v - 0x1001))
    assert _is_safe_seg(seg)
    return seg


def safe_off(seed, salt):
    # Keep 16-bit structures inside one segment (max field offset 0x120).
    # Range 0x0000-0xFEDF lets every offset bit vary.
    return w16(seed, salt, 0x01A3) % 0xFEE0


def safe_ptr(seed, salt):
    return safe_seg(seed, salt), safe_off(seed, salt + 0x5A5A)


def make_ptrs(seed):
    rec = safe_ptr(seed, 0x1000)
    n1 = safe_ptr(seed, 0x2000)
    n2 = safe_ptr(seed, 0x3000)
    # Ensure no physical overlap (0x200 byte span each).
    phys = [(s * 16 + o, s * 16 + o + 0x200) for s, o in (rec, n1, n2)]
    for i in range(3):
        for j in range(i + 1, 3):
            assert phys[i][1] <= phys[j][0] or phys[j][1] <= phys[i][0], (
                seed, i, j, phys)
    return rec, n1, n2


def init_07e0(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    node1 = ctx["node1"]
    node2 = ctx["node2"]
    # Control-flow selector and record pointer are set after arg randomisation.
    # The original tests only the byte [bp+6] against 0: write that byte (0,
    # or the seeded nonzero low byte) and keep the seeded high byte, so a
    # word-width or bit-0 read of the selector diverges.
    low = ctx["argw"][0] & 0xFF
    ram[helper.physical(cpu.ss, cpu.sp + 4)] = (
        (low or 0x5A) if mode in (1, 3, 7) else 0)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    if mode in (2, 3):
        helper.put16(ram, rec[0], rec[1] + 0xC8, node1[1])
        helper.put16(ram, rec[0], rec[1] + 0xCA, node1[0])
        ram[helper.physical(node1[0], node1[1] + 0x2E)] = 0x14
        ram[helper.physical(node1[0], node1[1] + 0x31)] = 0xF3
    elif mode in (4, 5, 7, 8):
        helper.put16(ram, rec[0], rec[1] + 0xC8, node1[1])
        helper.put16(ram, rec[0], rec[1] + 0xCA, node1[0])
        if mode in (4, 7):
            helper.put16(ram, node1[0], node1[1] + 0x2A, node2[1])
            helper.put16(ram, node1[0], node1[1] + 0x2C, node2[0])
            ram[helper.physical(node2[0], node2[1] + 0x2E)] = 0x14
            ram[helper.physical(node2[0], node2[1] + 0x31)] = 0xF3
        if mode == 8:
            ram[helper.physical(node1[0], node1[1] + 0x2E)] = 0x14
            ram[helper.physical(node1[0], node1[1] + 0x31)] = 0x00
    ram[helper.physical(rec[0], rec[1] + 0xC7)] = 0x10 if mode == 6 else 0


def init_0a65(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    q = ctx["node1"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, q[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, q[0])
    ram[helper.physical(q[0], q[1] + 1)] = 1
    ram[helper.physical(q[0], q[1] + 2)] = int(mode in (1, 2, 5))
    values = {1: 0x36, 2: 0x35, 3: 0x33, 4: 0xFF, 5: 0}
    ram[helper.physical(rec[0], rec[1] + 0x112)] = values.get(mode, 0x34)
    if mode in (1, 3):
        helper.put16(ram, cpu.ds, 0x5D92, rec[1])
        helper.put16(ram, cpu.ds, 0x5D94, rec[0])
    elif mode == 6:
        helper.put16(ram, cpu.ds, 0x5D92, (rec[1] + 1) & 0xFFFF)
        helper.put16(ram, cpu.ds, 0x5D94, rec[0])


def init_0bcf(ram, cpu, mode, ctx):
    del ram, cpu, mode, ctx


def init_14eb(ram, cpu, mode, ctx):
    del mode
    rec = ctx["rec"]
    helper.put16(ram, cpu.ss, cpu.sp + 6, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 8, rec[0])
    helper.put16(ram, cpu.ss, cpu.sp + 10, ctx["argw"][2])
    helper.put16(ram, cpu.ss, cpu.sp + 12, ctx["argw"][3])
    ram[helper.physical(rec[0], rec[1] + 3)] = ctx["recbyte"]


# 05EB: byte +11Bh of record B as the 001F stub leaves it, and DS:49F3 as the
# 007F stub leaves it.  001F returns AL=0 in mode 0.  The values sit next to
# the compared constants 1 and 5.
_05EB_LEVEL = (0x02, 0x01, 0x02, 0x80, 0x02, 0x00)
_05EB_STATE = (0x04, 0x04, 0x05, 0x04, 0x06, 0x04)


def init_05eb(ram, cpu, mode, ctx):
    a, b = ctx["node1"], ctx["rec"]
    helper.put16(ram, cpu.ss, cpu.sp + 6, a[1])
    helper.put16(ram, cpu.ss, cpu.sp + 8, a[0])
    helper.put16(ram, cpu.ss, cpu.sp + 10, b[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, b[0])
    ram[helper.physical(a[0], a[1] + 3)] = ctx["recbyte"]
    # Values that would take the other branch if they were read too early.
    ram[helper.physical(b[0], b[1] + 0x11B)] = (
        0x02 if _05EB_LEVEL[mode] <= 1 else 0x01)
    ram[helper.physical(b[0], b[1] + 0x11C)] = 0x01  # exposes a word compare
    ram[helper.physical(cpu.ds, 0x49F3)] = (
        0x04 if _05EB_STATE[mode] == 5 else 0x05)
    ram[helper.physical(cpu.ds, 0x49F4)] = 0x01      # exposes a word compare
    ram[helper.physical(cpu.ds, 0x6819)] = 0xA7
    ram[helper.physical(cpu.ds, 0x681A)] = 0x3C


def init_16bb(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    p1 = ctx["node1"]
    p2 = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, p2[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, p2[0])
    ram[helper.physical(p2[0], p2[1] + 0x2E)] = 2 if mode == 1 else 5


def init_1935(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    p1 = ctx["node1"]
    tgt = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])
    ram[helper.physical(tgt[0], tgt[1] + 0x10)] = 0x13 if mode == 0 else 0x12


def init_19d9(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    other = ctx["node1"]
    # Entry stack (before prologue): sp+0/2=ret, sp+4=arg0, sp+6=arg1, sp+8=arg2,
    # sp+10=arg3, sp+12=arg4. After prologue (push bp; mov bp,sp; sub sp,2):
    # bp=entry_sp, [bp+8]=arg1=other_off, [bp+A]=arg2=other_seg,
    # [bp+C]=arg3=rec_off, [bp+E]=arg4=rec_seg.
    helper.put16(ram, cpu.ss, cpu.sp + 6, other[1])   # [bp+0x8] other offset
    helper.put16(ram, cpu.ss, cpu.sp + 8, other[0])   # [bp+0xA] other segment
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])    # [bp+0xC] record offset
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])    # [bp+0xE] record segment
    # Seed distinct non-zero bytes around the two read offsets so a wrong
    # offset is detected. Vary per mode/variant via ctx["recbyte"] and seed.
    rec_base = helper.physical(rec[0], rec[1])
    other_base = helper.physical(other[0], other[1])
    ram[rec_base + 0x11A] = 0xA5
    ram[rec_base + 0x11B] = 0x00 if mode == 0 else 0x01
    ram[rec_base + 0x11C] = 0x5A
    ram[other_base + 0x02] = 0x3C
    ram[other_base + 0x03] = ctx["recbyte"]  # varies per case
    ram[other_base + 0x04] = 0xC3


def init_roll_apply(ram, cpu, ctx, flag_salt):
    # 1A19/1A4C: rec at [bp+0Ch]; rec+108h -> node1; node1+0Ah/+0Ch is the
    # far pointer pushed before the roll and consumed by 007F.  Neighbouring
    # words get distinct non-zero values so an off-by-two read diverges.
    rec = ctx["rec"]
    p1 = ctx["node1"]
    tgt = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x104, 0x1C3D)
    helper.put16(ram, rec[0], rec[1] + 0x106, 0x2D4E)
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, rec[0], rec[1] + 0x10C, 0x3E5F)
    helper.put16(ram, p1[0], p1[1] + 0x08, 0x4F61)
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])
    helper.put16(ram, p1[0], p1[1] + 0x0E, 0x5A72)
    # Prior latch flags vary per case so OR/AND mutants of the store diverge.
    ram[helper.physical(cpu.ds, 0x6819)] = ctx["recbyte"] ^ flag_salt


def init_1a19(ram, cpu, mode, ctx):
    del mode
    init_roll_apply(ram, cpu, ctx, 0x96)


def init_1a4c(ram, cpu, mode, ctx):
    del mode
    init_roll_apply(ram, cpu, ctx, 0x69)


# 1AAA list shapes: (node, marked, matched, kind) in list order, by mode.
# Kinds cover both notification arms and every bound of the signed tests.
_1AAA_LISTS = (
    (),
    (("node1", False, True, 0), ("node2", True, False, 0)),
    (("node1", True, True, 0x00), ("node2", True, True, 0x03)),
    (("node1", True, True, 0x04), ("node2", True, True, 0x05)),
    (("node1", True, True, 0xFF), ("node2", True, True, 0x06),
     ("rec", True, True, 0x80)),
    (("node2", True, True, 0x01), ("rec", False, False, 0x02),
     ("node1", True, True, 0x02), ("node1b", True, True, 0x7F)),
)


def init_1aaa(ram, cpu, mode, ctx):
    # Head DS:5D96 -> records linked through +104h/+106h.  A marked record
    # (+10Dh) whose +10Eh equals the AL that 23B7 returns at that call index
    # takes the 0043 roll and, for kinds 0..3 / 4..5, the StrLoad+0084 pair.
    seed = ctx["seed"]
    rec = ctx["rec"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    ptrs = {"rec": rec, "node1": ctx["node1"], "node2": ctx["node2"],
            # A fourth record at node1+10h: its fields (+72h..+74h,
            # +102h..+10Fh) miss node1's and stay within +11Fh.
            "node1b": (ctx["node1"][0], ctx["node1"][1] + 0x10)}
    shape = _1AAA_LISTS[mode]
    chain = [ptrs[name] for name, *_ in shape]
    head = chain[0] if chain else (0, 0)
    helper.put16(ram, cpu.ds, 0x5D96, head[1])
    helper.put16(ram, cpu.ds, 0x5D98, head[0])
    index = 0
    for position, (name, marked, matched, kind) in enumerate(shape):
        seg, off = ptrs[name]
        link = chain[position + 1] if position + 1 < len(chain) else (0, 0)
        al = _stub_word(0x23B7, index, 0xC3, seed) & 0xFF
        ram[helper.physical(seg, off + 0x10C)] = ctx["recbyte"] ^ 0x3C
        ram[helper.physical(seg, off + 0x10D)] = (
            (ctx["recbyte"] | 1) if marked else 0)
        ram[helper.physical(seg, off + 0x10E)] = al if matched else al ^ 0x5A
        ram[helper.physical(seg, off + 0x10F)] = al ^ 0xFF
        ram[helper.physical(seg, off + 0x72)] = kind ^ 0x11
        ram[helper.physical(seg, off + 0x73)] = kind
        ram[helper.physical(seg, off + 0x74)] = kind ^ 0x22
        helper.put16(ram, seg, off + 0x102, 0x6B1D)
        helper.put16(ram, seg, off + 0x104, link[1])
        helper.put16(ram, seg, off + 0x106, link[0])
        helper.put16(ram, seg, off + 0x108, 0x7C2E)
        if marked:
            index += 1  # 23B7
            if matched:
                index += 1  # 0043
                if kind <= 5:
                    index += 2  # 0B0B, 0084


def _al_gate(ax, nonzero):
    # Gate AL for a stub whose AL drives a branch: 0, or the stub's own AL
    # (5Ah if that happens to be 0).  AH is left as the stub returned it.
    return (ax & 0xFF00) | (((ax & 0xFF) or 0x5A) if nonzero else 0)


# 1CAD: 2199 returns AL=0 (no list scan) in these modes; the final 0043
# returns AL=0 (the +0058 notice runs) in these modes.
_1CAD_NO_SCAN = (0, 5)
_1CAD_NOTICE = (0, 3, 4)
# 1CAD target-list shapes by mode: (node, mark, {field: byte}) in list order.
# A node matches when marked and one of +2Fh/+30h/+31h is 76h; neighbours
# +2Eh/+32h carry 76h and the tag bytes carry 75h/77h near misses.
_1CAD_LISTS = (
    (),
    (),
    (("rec", 0, {0x2F: 0x76, 0x30: 0x76, 0x31: 0x76}),
     ("node1", 1, {0x2F: 0x75, 0x30: 0x77, 0x31: 0x75}),
     ("node2", 1, {0x2F: 0x76}),
     ("node1b", 1, {0x30: 0x76})),
    (("node2", 1, {0x2F: 0x77, 0x30: 0x76}),),
    (("node1", 1, {0x2F: 0x75, 0x30: 0x77, 0x31: 0x77}),
     ("rec", 1, {0x2F: 0x77, 0x30: 0x75, 0x31: 0x76})),
    (),
)


def init_1cad(ram, cpu, mode, ctx):
    # rec at [bp+0Ch]; rec+108h -> node1; node1+0Ah/+0Ch -> target (node2),
    # published at DS:6826.  The target's +C8h list links through +2Ah.
    rec = ctx["rec"]
    p1 = ctx["node1"]
    tgt = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x104, 0x1C3D)
    helper.put16(ram, rec[0], rec[1] + 0x106, 0x2D4E)
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, rec[0], rec[1] + 0x10C, 0x3E5F)
    helper.put16(ram, p1[0], p1[1] + 0x08, 0x4F61)
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])
    helper.put16(ram, p1[0], p1[1] + 0x0E, 0x5A72)
    # Stale target pointer: overwritten at +1CC3 before any read.
    helper.put16(ram, cpu.ds, 0x6826, ctx["argw"][0])
    helper.put16(ram, cpu.ds, 0x6828, ctx["argw"][1])
    # List nodes sit in free parts of the three spans (fields <= +0B5h).
    ptrs = {"rec": rec, "node1": (p1[0], p1[1] + 0x40), "node2": tgt,
            "node1b": (p1[0], p1[1] + 0x80)}
    shape = _1CAD_LISTS[mode]
    chain = [ptrs[name] for name, _, _ in shape]
    head = chain[0] if chain else (0, 0)
    helper.put16(ram, tgt[0], tgt[1] + 0xC6, 0x6B1D)
    helper.put16(ram, tgt[0], tgt[1] + 0xC8, head[1])
    helper.put16(ram, tgt[0], tgt[1] + 0xCA, head[0])
    helper.put16(ram, tgt[0], tgt[1] + 0xCC, 0x7C2E)
    for position, (name, mark, tags) in enumerate(shape):
        seg, off = ptrs[name]
        link = chain[position + 1] if position + 1 < len(chain) else (0, 0)
        helper.put16(ram, seg, off + 0x28, 0x8D3F)
        helper.put16(ram, seg, off + 0x2A, link[1])
        helper.put16(ram, seg, off + 0x2C, link[0])
        ram[helper.physical(seg, off + 0x2E)] = 0x76
        for field in (0x2F, 0x30, 0x31):
            ram[helper.physical(seg, off + field)] = tags.get(field, 0x74)
        ram[helper.physical(seg, off + 0x32)] = 0x76
        ram[helper.physical(seg, off + 0x33)] = ctx["recbyte"] | 1
        ram[helper.physical(seg, off + 0x34)] = (ctx["recbyte"] | 1) if mark else 0
        ram[helper.physical(seg, off + 0x35)] = ctx["recbyte"] | 2


# 1E77: U5E 0048 returns AL=0 in mode 0, U3C2 0039 in mode 1, and 2199 in
# these modes (no U9E 0025 dispatch).  Record byte +10Eh per mode (None:
# seed-derived) feeds the signed amount.
_1E77_NO_DISPATCH = (2, 5)
_1E77_AMOUNT_BYTE = (None, None, None, None, 0x80, 0x7F)


def init_1e77(ram, cpu, mode, ctx):
    # rec at [bp+0Ch]; rec+108h -> node1; node1+0Ah/+0Ch -> target (node2).
    rec = ctx["rec"]
    p1 = ctx["node1"]
    tgt = ctx["node2"]
    argw = ctx["argw"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x106, 0x2D4E)
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    amount = _1E77_AMOUNT_BYTE[mode]
    ram[helper.physical(rec[0], rec[1] + 0x10D)] = ctx["recbyte"] ^ 0xA5
    ram[helper.physical(rec[0], rec[1] + 0x10E)] = (
        ctx["recbyte"] if amount is None else amount)
    ram[helper.physical(rec[0], rec[1] + 0x10F)] = ctx["recbyte"] ^ 0x5A
    helper.put16(ram, p1[0], p1[1] + 0x08, 0x4F61)
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])
    helper.put16(ram, p1[0], p1[1] + 0x0E, 0x5A72)
    # Stale target pointer (overwritten at +1E8D), map pointer, prior kind.
    helper.put16(ram, cpu.ds, 0x6826, argw[0])
    helper.put16(ram, cpu.ds, 0x6828, argw[1])
    helper.put16(ram, cpu.ds, 0x6714, argw[2] ^ 0x1111)
    helper.put16(ram, cpu.ds, 0x6716, argw[2])
    helper.put16(ram, cpu.ds, 0x6718, argw[4])
    helper.put16(ram, cpu.ds, 0x671A, argw[0] ^ 0x2222)
    ram[helper.physical(cpu.ds, 0x681B)] = ctx["recbyte"] ^ 0x3C
    # Locals [bp-14h..bp-1] start as seed-derived garbage: 2199's result cell
    # [bp-6]/[bp-4] is only written by the callee, which the stub does not do.
    bp = (cpu.sp - 2) & 0xFFFF
    for k in range(2, 0x16, 2):
        helper.put16(ram, cpu.ss, (bp - k) & 0xFFFF,
                     w16(ctx["seed"], 0x6E00 + k * 0x0111, 0x0191 + k))


def init_23a4(ram, cpu, mode, ctx):
    del mode
    rec = ctx["rec"]
    p1 = ctx["node1"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, 0x1111)
    helper.put16(ram, p1[0], p1[1] + 0x0C, 0x2222)


def init_23c2(ram, cpu, mode, ctx):
    del mode
    rec = ctx["rec"]
    p1 = ctx["node1"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, 0x1111)
    helper.put16(ram, p1[0], p1[1] + 0x0C, 0x2222)


def init_23ec(ram, cpu, mode, ctx):
    del mode
    rec = ctx["rec"]
    p1 = ctx["node1"]
    tgt = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])


def init_1ba8(ram, cpu, mode, ctx):
    rec = ctx["rec"]
    node2 = ctx["node2"]
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    if mode == 0:
        helper.put16(ram, cpu.ds, 0x5D96, 0)
        helper.put16(ram, cpu.ds, 0x5D98, 0)
        return
    helper.put16(ram, cpu.ds, 0x5D96, rec[1])
    helper.put16(ram, cpu.ds, 0x5D98, rec[0])
    # Default: single-node list.
    helper.put16(ram, rec[0], rec[1] + 0x104, 0)
    helper.put16(ram, rec[0], rec[1] + 0x106, 0)
    # Modes 2, 3 and 4 start with a two-node list: first node links to node2.
    if mode in (2, 3, 4):
        helper.put16(ram, rec[0], rec[1] + 0x104, node2[1])
        helper.put16(ram, rec[0], rec[1] + 0x106, node2[0])
        helper.put16(ram, node2[0], node2[1] + 0x104, 0)
        helper.put16(ram, node2[0], node2[1] + 0x106, 0)
        helper.put16(ram, node2[0], node2[1] + 0x10D, 0)
        helper.put16(ram, node2[0], node2[1] + 0x10E, 5)
    if mode == 1:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 1
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 0
    elif mode == 2:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 0
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
    elif mode == 3:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 0
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
        ram[helper.physical(cpu.ds, 0x6816)] = 9
        ram[helper.physical(rec[0], rec[1] + 0x2E)] = 7
    elif mode == 4:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 0
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
        ram[helper.physical(cpu.ds, 0x6816)] = 3
        ram[helper.physical(rec[0], rec[1] + 0x2E)] = 5
    elif mode == 5:
        # +10Dh becomes 0 after 002A while +10Eh stays nonzero: the node is
        # skipped, so a test of the wrong one of the two bytes diverges.
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 1
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
    elif mode == 6:
        # The 23B7 stub sets +10Eh to 80h: the table index is sign-extended.
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 0
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
        ram[helper.physical(rec[0], rec[1] + 0x2E)] = 7


def _stub_word(target, index, salt, seed):
    hi = ((target >> 4) ^ (index * 0x29) ^ salt ^ (seed & 0xFF)) & 0xFF
    if hi == 0:
        hi = 0xA7
    lo = ((target & 0xFF) ^ (index * 0x71) ^ (salt >> 1) ^ ((seed >> 8) & 0xFF)) & 0xFF
    return (hi << 8) | lo


def _stub_seg(target, index, salt, seed):
    # Segment value: must keep DX:AX physical within 1MB if used as far pointer.
    v = _stub_word(target, index, salt, seed) % 0xC000
    if (v & 0xFF00) == 0x9000:
        v = (v & 0x00FF) | 0xA000
    return v


def frame_constants(seed):
    # CS uses a 0x0107 step so both bytes move across cases.
    ret_cs = (0x1234 + seed * 0x0107) & 0xFFFF
    ret_ip = w16(seed, 0x5C3A, 0x013D)
    # BP is a passthrough value (pushed then popped); keep it full-width.
    bp = w16(seed, 0xA55A, 0x01F3)
    # Keep exit physical address within mapped RAM and below OV code/stubs.
    ret_cs %= 0xC000  # 0x0000-0xBFFF => phys <= 0xCFFEF
    if (ret_cs & 0xFF00) == 0x9000:
        ret_cs = (ret_cs & 0x00FF) | 0xA000
    if ret_cs == 0xD000:
        ret_cs = 0xC001
    if ret_cs == OV:
        ret_cs ^= 0x0001
    if ret_ip == 0x1234:
        ret_ip ^= 0x8001
    if bp == 0x7777:
        bp ^= 0x8002
    phys = ret_cs * 16 + ret_ip
    assert phys < helper.RAM_SIZE
    assert phys < helper.physical(OV, 0)  # below code/stub segment
    assert len({ret_cs, ret_ip, bp, OV}) == 4
    assert ret_cs not in (0xD000, OV) and ret_ip != 0x1234 and bp != 0x7777
    assert (ret_cs & 0xFF00) != 0x9000
    return ret_cs, ret_ip, bp

def stub_flags(seed, index):
    # Derive per call from seed; keep reserved bits valid.
    # 8086: bit 1 always 1, bits 3,5 reserved 0, bit 8 TF clear, 12-15 0.
    raw = w16(seed, 0x7C3D + index * 0x02C1, 0x01B7 + index * 0x0022)
    return (raw & 0x0ED5) | 0x0002


def effect(row, target, ram, cpu, index, mode, seed):
    # Distinct, unpredictable return values so callers cannot hardcode them.
    cpu.ax = _stub_word(target, index, 0xC3, seed)
    cpu.dx = _stub_seg(target, index, 0xB5, seed)

    # 14eb tests AL with `or al,al` after 001F and 0089: AL is 0, or the
    # stub's own nonzero AL, so a bit-0 or word-width test diverges.
    if row == "14eb" and target == 0x001F:
        cpu.ax = _al_gate(cpu.ax, mode != 0)
    elif row == "14eb" and target == 0x0089:
        cpu.ax = _al_gate(cpu.ax, mode == 2)
    elif row == "05eb" and target == 0x001F:
        cpu.ax = _al_gate(cpu.ax, mode != 0)
    elif row == "1ba8" and target == 0x23B7:
        cpu.ax = (cpu.ax & 0xFF00) | {3: 2, 4: 2, 6: 0x80}.get(mode, 0)
    elif row == "23ec" and target == 0x2199:
        cpu.ax = (cpu.ax & 0xFF00) | (1 if mode == 0 else 0)
    elif row == "19d9" and target == 0x008E:
        cpu.ax = (cpu.ax & 0xFF00) | (0 if mode == 0 else 1)
    elif row == "1cad" and target == 0x2199:
        cpu.ax = _al_gate(cpu.ax, mode not in _1CAD_NO_SCAN)
    elif row == "1cad" and target == 0x0043:
        cpu.ax = _al_gate(cpu.ax, mode not in _1CAD_NOTICE)
    elif row == "1e77" and target == 0x0048:
        cpu.ax = _al_gate(cpu.ax, mode != 0)
    elif row == "1e77" and target == 0x0039:
        cpu.ax = _al_gate(cpu.ax, mode != 1)
    elif row == "1e77" and target == 0x2199:
        cpu.ax = _al_gate(cpu.ax, mode not in _1E77_NO_DISPATCH)

    # 1935 re-reads DS:6826/6828 from memory after calls; mutate them so a
    # constant-folded mutant diverges.
    if row == "1935":
        helper.put16(ram, cpu.ds, 0x6826,
                     _stub_word(target, index, 0x5D, seed) or 0xBEEF)
        helper.put16(ram, cpu.ds, 0x6828,
                     _stub_word(target, index, 0x6E, seed) or 0xC0DE)
    # 23ec re-reads DS:6826/6828 from memory after calls; mutate them so a
    # constant-folded mutant diverges (same pattern as 1935).
    if row == "23ec":
        helper.put16(ram, cpu.ds, 0x6826,
                     _stub_word(target, index, 0x5D, seed) or 0xBEEF)
        helper.put16(ram, cpu.ds, 0x6828,
                     _stub_word(target, index, 0x6E, seed) or 0xC0DE)

    # 05eb rereads record B through its frame slots after 001F, and DS:49F3 and
    # DS:5D92/5D94 after 007F.  Mode 4 also moves the frame slots to record A.
    if row == "05eb" and target == 0x001F:
        if mode == 4:
            for slot in (0x0C, 0x0E):
                helper.put16(ram, cpu.ss, (cpu.bp + slot) & 0xFFFF,
                             helper.get16(ram, cpu.ss, (cpu.bp + slot - 4) & 0xFFFF))
        off = helper.get16(ram, cpu.ss, (cpu.bp + 0x0C) & 0xFFFF)
        seg = helper.get16(ram, cpu.ss, (cpu.bp + 0x0E) & 0xFFFF)
        ram[helper.physical(seg, off + 0x11B)] = _05EB_LEVEL[mode]
    if row == "05eb" and target == 0x007F:
        ram[helper.physical(cpu.ds, 0x49F3)] = _05EB_STATE[mode]
        helper.put16(ram, cpu.ds, 0x5D92, _stub_word(target, index, 0x5D, seed))
        helper.put16(ram, cpu.ds, 0x5D94, _stub_word(target, index, 0x6E, seed))

    # 1ba8 reads node memory after callbacks; mutate control-flow-driving fields
    # to mode-consistent but non-init values so cached reads diverge.
    if row == "1ba8":
        ptr_off = helper.get16(ram, cpu.ss, (cpu.bp - 4) & 0xFFFF)
        ptr_seg = helper.get16(ram, cpu.ss, (cpu.bp - 2) & 0xFFFF)
        if ptr_off or ptr_seg:
            if target == 0x002A:
                val = 0 if mode in (1, 5) else 0xA5
                ram[helper.physical(ptr_seg, ptr_off + 0x10D)] = val
            if target == 0x23B7:
                if mode == 2:
                    ram[helper.physical(ptr_seg, ptr_off + 0x10E)] = 0x3C
                elif mode in (3, 4):
                    # stub sets +0x10E equal to AL it returns (2) -> falls through
                    ram[helper.physical(ptr_seg, ptr_off + 0x10E)] = 2
                    idx = 2
                    # values next to the compared constants 6 and 7
                    if mode == 3:
                        ram[helper.physical(cpu.ds, 0x6814 + idx)] = 5
                        ram[helper.physical(ptr_seg, ptr_off + 0x2E)] = 6
                    else:
                        ram[helper.physical(cpu.ds, 0x6814 + idx)] = 6
                        ram[helper.physical(ptr_seg, ptr_off + 0x2E)] = 7
                    # nonzero next byte: a word read of either field diverges
                    ram[helper.physical(cpu.ds, 0x6814 + idx + 1)] = 1
                    ram[helper.physical(ptr_seg, ptr_off + 0x2F)] = 1
                elif mode == 6:
                    ram[helper.physical(ptr_seg, ptr_off + 0x10E)] = 0x80
                    ram[helper.physical(cpu.ds, 0x6794)] = 6  # 6814h - 80h
                    ram[helper.physical(cpu.ds, 0x6894)] = 5  # 6814h + 80h
                    ram[helper.physical(ptr_seg, ptr_off + 0x2E)] = 8
            # bonus path: keep 1BFB taken in mode 2 (0x3C != 0)
            if target in (0x002A, 0x23B7, 0x0043, 0x0048, 0x0B0B, 0x0084):
                # Mode 4: stub changes link to 0 after callback (stale-pointer test).
                if mode == 4:
                    helper.put16(ram, ptr_seg, ptr_off + 0x104, 0)
                    helper.put16(ram, ptr_seg, ptr_off + 0x106, 0)
    # 1ba8 B2: rewrite caller frame slots after one callback in one mode,
    # identically on both sides, so a cached pointer diverges.
    if row == "1ba8" and target == 0x0043 and mode == 3:
        helper.put16(ram, cpu.ss, (cpu.bp - 4) & 0xFFFF, 0)
        helper.put16(ram, cpu.ss, (cpu.bp - 2) & 0xFFFF, 0)

    cpu.flags = stub_flags(seed, index)
    row_args = ROW_ARG_BYTES.get(row, {})
    arg = row_args[target] if target in row_args else ARG_BYTES[target]
    # 0052 is called twice in 1935/23ec with different argument frame sizes.
    if target == 0x0052 and (row == "1935" or row == "23ec"):
        arg = 4 if index == 1 else 12
    apply_retf(cpu, ram, arg)


def make_case(row, body, ins, mode, layout, variant):
    ds, ss, sp = layout
    seed = case_seed(mode, layout, variant)
    ret_cs, ret_ip, bp = frame_constants(seed)
    ram = bytearray(helper.RAM_SIZE)
    start = ROWS[row]["start"]
    end = ROWS[row]["end"]
    at = helper.physical(OV, start)
    ram[at:at + len(body)] = body
    targets = {}
    for i in ins:
        if i.mnemonic == "lcall":
            match = re.fullmatch(r"(0x[0-9a-f]+), (0x[0-9a-f]+)", i.op_str)
            assert match, (row, i.address, i.op_str)
            static_seg, off = (int(x, 16) for x in match.groups())
            loaded = LOADED[static_seg]
            helper.put16(ram, OV, i.address + 3, loaded)
            targets[helper.physical(loaded, off)] = off
        elif i.mnemonic == "call":
            match = re.fullmatch(r"(0x[0-9a-f]+)", i.op_str)
            if not match:
                continue
            off = int(match.group(1), 16)
            if start <= off < end:
                continue
            targets[helper.physical(OV, off)] = off
    # Entry CPU state is fully seed-derived (both bytes vary) per case.
    ax = w16(seed, 0xB341, 0x0143)
    bx = w16(seed, 0x24C7, 0x0151)
    cx = w16(seed, 0x6E13, 0x0163)
    dx = w16(seed, 0xD2A9, 0x017F)
    si = w16(seed, 0x91E5, 0x018D)
    di = w16(seed, 0x3B7C, 0x0199)
    es = w16(seed, 0x58A1, 0x01AB)
    flags = ((w16(seed, 0x7C3D, 0x01B7) & 0x0ED5) | 0x0002)  # no TF
    cpu = helper.Cpu(ax, bx, cx, dx, si, di, bp, sp, OV, start, ds, es, ss, flags)
    helper.put16(ram, ss, sp, ret_ip)
    helper.put16(ram, ss, sp + 2, ret_cs)
    # Five argument words are seed-derived; init_* overwrites control-flow args.
    argw = [w16(seed, 0xA100 + i * 0x1111, 0x01C3 + i * 2) for i in range(4)]
    for i, value in enumerate(argw):
        helper.put16(ram, ss, sp + 4 + 2 * i, value)
    # Keep argument slots within the 16-bit stack word range.
    argw5 = w16(seed, 0xF00D, 0x01D1)
    helper.put16(ram, ss, sp + 12, argw5)
    argw = argw + [argw5]

    # Per-case pointer chain; keep every structure in safe low RAM.
    rec, node1, node2 = make_ptrs(seed)
    for seg, _off in (rec, node1, node2):
        assert (0x1000 <= seg <= 0x2000) or (0x4000 <= seg <= 0xCFFF)
    ctx = {
        "rec": rec, "node1": node1, "node2": node2,
        "argw": argw, "recbyte": w16(seed, 0x9933, 0x01E7) & 0xFF,
    }
    ctx["seed"] = seed  # rows that force a stub-AL match in memory

    if row == "07e0":
        init_07e0(ram, cpu, mode, ctx)
    elif row == "0a65":
        init_0a65(ram, cpu, mode, ctx)
    elif row == "0bcf":
        init_0bcf(ram, cpu, mode, ctx)
    elif row == "14eb":
        init_14eb(ram, cpu, mode, ctx)
    elif row == "05eb":
        init_05eb(ram, cpu, mode, ctx)
    elif row == "16bb":
        init_16bb(ram, cpu, mode, ctx)
    elif row == "1935":
        init_1935(ram, cpu, mode, ctx)
    elif row == "19d9":
        init_19d9(ram, cpu, mode, ctx)
    elif row == "1a19":
        init_1a19(ram, cpu, mode, ctx)
    elif row == "1a4c":
        init_1a4c(ram, cpu, mode, ctx)
    elif row == "1aaa":
        init_1aaa(ram, cpu, mode, ctx)
    elif row == "1cad":
        init_1cad(ram, cpu, mode, ctx)
    elif row == "1e77":
        init_1e77(ram, cpu, mode, ctx)
    elif row == "23a4":
        init_23a4(ram, cpu, mode, ctx)
    elif row == "1ba8":
        init_1ba8(ram, cpu, mode, ctx)
    elif row == "23c2":
        init_23c2(ram, cpu, mode, ctx)
    elif row == "23ec":
        init_23ec(ram, cpu, mode, ctx)
    else:
        raise AssertionError(row)
    return ram, cpu, targets, ret_cs, ret_ip, seed, ctx


def compare(row, label, model, callback_type, body, ins):
    mode, layout, variant = label
    memory, cpu, targets, ret_cs, ret_ip, seed, _ctx = make_case(
        row, body, ins, mode, layout, variant)
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    expected_events = []
    reached = [False]
    start, end = ROWS[row]["start"], ROWS[row]["end"]
    exit_addr = helper.physical(ret_cs, ret_ip)

    def on_code(emu, address, size, user):
        del size, user
        if address in targets:
            target = targets[address]
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            expected_events.append((target, helper.snap(state), frame(snapshot, state)))
            effect(row, target, snapshot, state, len(expected_events) - 1, mode, seed)
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == exit_addr:
            reached[0] = True
            emu.emu_stop()
        else:
            assert helper.physical(OV, start) <= address < helper.physical(OV, end), \
                (row, label, hex(address))

    original.hook_add(UC_HOOK_CODE, on_code)
    original.emu_start(helper.physical(OV, start), helper.RAM_SIZE, count=1000)
    assert reached[0], (row, label)
    expected_ram = bytes(original.mem_read(0, helper.RAM_SIZE))
    ram = (ctypes.c_uint8 * helper.RAM_SIZE).from_buffer_copy(memory)
    actual_events = []

    @callback_type
    def external(context, target, ptr, size, state_ptr):
        del context
        assert size == helper.RAM_SIZE
        state = state_ptr.contents
        actual_events.append((target, helper.snap(state), frame(ptr, state)))
        effect(row, target, ptr, state, len(actual_events) - 1, mode, seed)
        return 1

    assert model(ram, helper.RAM_SIZE, ctypes.byref(cpu), external, None) == 0
    if bytes(ram) != expected_ram:
        diff = [i for i, (a, b) in enumerate(zip(ram, expected_ram)) if a != b]
        raise AssertionError((row, label, "RAM", [hex(i) for i in diff[:12]]))
    if actual_events != expected_events:
        for event_index, (actual, expected) in enumerate(zip(actual_events, expected_events)):
            if actual != expected:
                raise AssertionError((row, label, "event", event_index,
                                      "expected", expected, "actual", actual))
        raise AssertionError((row, label, "event counts",
                              len(expected_events), len(actual_events)))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        actual, expected = getattr(cpu, name), original.reg_read(reg) & 0xFFFF
        assert actual == expected, (row, label, name, hex(actual), hex(expected))

def observe_case(row, body, ins, mode, layout, variant):
    """Values one case actually runs on, read back from what make_case
    built (entry registers, return far pointer and argument words on the
    stack, pointer chain) and from what effect() returned at each stub call
    in the original-byte run (AX, DX, FLAGS)."""
    memory, cpu, targets, ret_cs, ret_ip, seed, ctx = make_case(
        row, body, ins, mode, layout, variant)
    vals = {name: getattr(cpu, name) for name, _ in helper.Cpu._fields_}
    vals["ret_ip"] = helper.get16(memory, cpu.ss, cpu.sp)
    vals["ret_cs"] = helper.get16(memory, cpu.ss, cpu.sp + 2)
    for i in range(5):
        vals[f"arg{i}"] = helper.get16(memory, cpu.ss, cpu.sp + 4 + 2 * i)
    for key in ("rec", "node1", "node2"):
        vals[f"{key}_seg"], vals[f"{key}_off"] = ctx[key]
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    calls = [0]
    reached = [False]
    start, end = ROWS[row]["start"], ROWS[row]["end"]
    exit_addr = helper.physical(ret_cs, ret_ip)

    def on_code(emu, address, size, user):
        del size, user
        if address in targets:
            target = targets[address]
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            index = calls[0]
            calls[0] += 1
            effect(row, target, snapshot, state, index, mode, seed)
            vals[f"stub{index}_ax"] = state.ax
            vals[f"stub{index}_dx"] = state.dx
            vals[f"stub{index}_flags"] = state.flags
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == exit_addr:
            reached[0] = True
            emu.emu_stop()
        else:
            assert helper.physical(OV, start) <= address < helper.physical(OV, end), \
                (row, (mode, layout, variant), hex(address))

    original.hook_add(UC_HOOK_CODE, on_code)
    original.emu_start(helper.physical(OV, start), helper.RAM_SIZE, count=1000)
    assert reached[0], (row, (mode, layout, variant))
    return vals


def row_exceptions(row):
    return [(index, pattern, mask, reason)
            for index, (rown, pattern, mask, reason) in enumerate(EXCEPTIONS)
            if rown in ("*", row)]


def assert_bit_coverage(row, body=None, ins=None, report=False):
    """Assert every bit varies for every observed value, except bits named in
    EXCEPTIONS; also fail on an exception that explains no stuck bit."""
    if body is None or ins is None:
        body, ins = source(row)
    cases = [(mode, layout, variant)
             for mode in range(ROWS[row]["modes"])
             for layout in LAYOUTS
             for variant in VARIANTS]
    # Collect per-value bitmasks across all cases.
    seen = {}  # name -> {'or':0,'and':0xFFFF,'count':0}
    for mode, layout, variant in cases:
        vals = observe_case(row, body, ins, mode, layout, variant)
        for name, value in vals.items():
            if name not in seen:
                seen[name] = {"or": 0, "and": 0xFFFF, "count": 0}
            seen[name]["or"] |= value & 0xFFFF
            seen[name]["and"] &= value & 0xFFFF
            seen[name]["count"] += 1

    entries = row_exceptions(row)
    used = {index: 0 for index, *_ in entries}
    failures = []
    lines = []
    for name in sorted(seen.keys()):
        info = seen[name]
        stuck = (~(info["or"] ^ info["and"])) & 0xFFFF  # bits that never changed
        explained = 0
        reasons = []
        for index, pattern, mask, reason in entries:
            if fnmatchcase(name, pattern):
                explained |= mask
                used[index] |= stuck & mask
                if stuck & mask:
                    reasons.append(f"0x{stuck & mask:04X}: {reason}")
        unexplained = stuck & ~explained
        status = "OK" if unexplained == 0 else "FAIL"
        lines.append(f"  {status} {name}: stuck=0x{stuck:04X} seen={info['count']}"
                     + (f"  exc={'; '.join(reasons)}" if reasons else ""))
        if unexplained:
            failures.append(f"bit coverage failure: row={row} value={name} "
                            f"stuck_bits=0x{unexplained:04X} (stuck=0x{stuck:04X})")
    for index, pattern, mask, reason in entries:
        if not used[index]:
            failures.append(f"unused bit-coverage exception: row={row} "
                            f"{EXCEPTIONS[index][0]}:{pattern} mask=0x{mask:04X} "
                            f"({reason})")
    if report:
        print(f"{row} ({len(cases)} cases)")
        for line in lines:
            print(line)
    if failures:
        raise AssertionError("\n".join(failures))
    return lines


def main():
    if len(sys.argv) == 3 and sys.argv[1] == "--bit-coverage":
        row = sys.argv[2]
        if row == "all":
            rows = list(ROWS.keys())
        elif row in ROWS:
            rows = [row]
        else:
            raise SystemExit("usage: check_overlay_u38_batch1.py [--bit-coverage] ROW|all")
        for r in rows:
            body, ins = source(r)
            assert_bit_coverage(r, body, ins, report=True)
        return
    if len(sys.argv) != 2 or sys.argv[1] not in ROWS:
        raise SystemExit("usage: check_overlay_u38_batch1.py [--bit-coverage] ROW|all")
    row = sys.argv[1]
    body, ins = source(row)
    assert_bit_coverage(row, body, ins, report=False)
    callback_type = ctypes.CFUNCTYPE(
        ctypes.c_int, ctypes.c_void_p, ctypes.c_int,
        ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(helper.Cpu))
    with tempfile.TemporaryDirectory(prefix=f"poolrad-u38-{row}-",
                                     dir=os.environ.get("POOLRAD_SCRATCH")) as tmp:
        library = Path(tmp) / "model.so"
        command = ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
                   "-shared", "-fPIC", "-I", str(ROOT / "include"),
                   "-I", str(ROOT / "src/recovered")]
        command += [str(ROOT / p) for p in ROWS[row]["sources"]]
        command += ["-o", str(library)]
        subprocess.run(command, check=True)
        model = getattr(ctypes.CDLL(str(library)), ROWS[row]["symbol"])
        model.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t,
                          ctypes.POINTER(helper.Cpu), callback_type, ctypes.c_void_p]
        model.restype = ctypes.c_int
        cases = [(mode, layout, variant)
                 for mode in range(ROWS[row]["modes"])
                 for layout in LAYOUTS
                 for variant in VARIANTS]
        for label in cases:
            compare(row, label, model, callback_type, body, ins)
    print(f"u38:{row} original-byte full-state parity: {len(cases)} cases")


if __name__ == "__main__":
    main()
