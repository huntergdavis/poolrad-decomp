#!/usr/bin/env python3
"""Original-byte full-state parity for the readable U38 batch-1 handlers."""

import ctypes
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
    "23a4": {
        "start": 0x23A4, "end": 0x23C2, "instructions": 12,
        "sha": "23bdf12714731e6096b6388aa0d14f0ed327e72a6da1297aac9e7b1d50dd82c9",
        "symbol": "pr_u38_handler_23a4", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_23a4.c"],
    },
    "1ba8": {
        "start": 0x1BA8, "end": 0x1C8D, "instructions": 86,
        "sha": "b9c8e02ab99754575487bd7a3231c91f6ea3f21e9c226beb9f157c972058ac64",
        "symbol": "pr_u38_handler_1ba8", "modes": 5,
        "sources": ["src/recovered/overlay_u38_handler_1ba8.c"],
    },
    "23c2": {
        "start": 0x23C2, "end": 0x23E0, "instructions": 12,
        "sha": "6449872ce0317073774b9d9a78fbfa478ac43711f766c821a3881e6befb89085",
        "symbol": "pr_u38_handler_23c2", "modes": 1,
        "sources": ["src/recovered/overlay_u38_handler_23c2.c"],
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
    0x0254: 6, 0x0B0B: 12, 0x16EC: 4, 0x0BB8: 4,
    0x0025: 12, 0x09E3: 4,
    0x001F: 10, 0x0089: 8, 0x234A: 4,
    0x15EB: 8,
    0x006B: 12, 0x0052: 12,
    0x2122: 6,
    0x23B7: 4, 0x2199: 10, 0x19DE: 2,
    0x1A29: 12, 0x005C: 4, 0x0061: 4,
    0x0039: 20, 0x002A: 10, 0x0084: 0,
}
ROW_ARG_BYTES = {
    "1ba8": {0x0043: 8, 0x0048: 10},
    "1cad": {0x0043: 8},
    "1e77": {0x0043: 24, 0x0048: 8},
    "23ec": {0x0048: 12},
}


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


def put_ptr(ram, base, seg, off):
    helper.put16(ram, base, 0, off)
    helper.put16(ram, base, 2, seg)


def init_07e0(ram, cpu, mode):
    rec = (0x4000, 0x0100)
    node1 = (0x5000, 0x0800)
    node2 = (0x6000, 0x0900)
    helper.put16(ram, cpu.ss, cpu.sp + 4, int(mode in (1, 3, 7)))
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


def init_0a65(ram, cpu, mode):
    rec = (0x4000, 0x0100)
    q = (0x5000, 0x0800)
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


def init_0bcf(ram, cpu, mode):
    del ram, cpu, mode


def init_14eb(ram, cpu, mode):
    del mode
    rec = (0x4000, 0x0200)
    helper.put16(ram, cpu.ss, cpu.sp + 6, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 8, rec[0])
    helper.put16(ram, cpu.ss, cpu.sp + 10, 0x5555)
    helper.put16(ram, cpu.ss, cpu.sp + 12, 0x6666)
    ram[helper.physical(rec[0], rec[1] + 3)] = 0x99


def init_16bb(ram, cpu, mode):
    rec = (0x4000, 0x0200)
    p1 = (0x5000, 0x0300)
    p2 = (0x6000, 0x0400)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, p2[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, p2[0])
    ram[helper.physical(p2[0], p2[1] + 0x2E)] = 2 if mode == 1 else 5


def init_1935(ram, cpu, mode):
    rec = (0x4000, 0x0200)
    p1 = (0x5000, 0x0300)
    tgt = (0x6000, 0x0400)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])
    ram[helper.physical(tgt[0], tgt[1] + 0x10)] = 0x13 if mode == 0 else 0x12


def init_23a4(ram, cpu, mode):
    del mode
    rec = (0x4000, 0x0200)
    p1 = (0x5000, 0x0300)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, 0x1111)
    helper.put16(ram, p1[0], p1[1] + 0x0C, 0x2222)


def init_1ba8(ram, cpu, mode):
    rec = (0x4000, 0x0100)
    helper.put16(ram, cpu.ss, cpu.sp + 10, 0x3333)
    helper.put16(ram, cpu.ss, cpu.sp + 12, 0x4444)
    if mode == 0:
        helper.put16(ram, cpu.ds, 0x5D96, 0)
        helper.put16(ram, cpu.ds, 0x5D98, 0)
        return
    helper.put16(ram, cpu.ds, 0x5D96, rec[1])
    helper.put16(ram, cpu.ds, 0x5D98, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x104, 0)
    helper.put16(ram, rec[0], rec[1] + 0x106, 0)
    if mode == 1:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 0
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 0
    elif mode == 2:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 1
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 5
    elif mode == 3:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 1
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 2
        ram[helper.physical(cpu.ds, 0x6816)] = 3
        ram[helper.physical(rec[0], rec[1] + 0x2E)] = 5
    elif mode == 4:
        ram[helper.physical(rec[0], rec[1] + 0x10D)] = 1
        ram[helper.physical(rec[0], rec[1] + 0x10E)] = 2
        ram[helper.physical(cpu.ds, 0x6816)] = 6
        ram[helper.physical(rec[0], rec[1] + 0x2E)] = 7


def init_23c2(ram, cpu, mode):
    del mode
    rec = (0x4000, 0x0200)
    p1 = (0x5000, 0x0300)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, 0x1111)
    helper.put16(ram, p1[0], p1[1] + 0x0C, 0x2222)


def init_23ec(ram, cpu, mode):
    del mode
    rec = (0x4000, 0x0200)
    p1 = (0x5000, 0x0300)
    tgt = (0x6000, 0x0400)
    helper.put16(ram, cpu.ss, cpu.sp + 10, rec[1])
    helper.put16(ram, cpu.ss, cpu.sp + 12, rec[0])
    helper.put16(ram, rec[0], rec[1] + 0x108, p1[1])
    helper.put16(ram, rec[0], rec[1] + 0x10A, p1[0])
    helper.put16(ram, p1[0], p1[1] + 0x0A, tgt[1])
    helper.put16(ram, p1[0], p1[1] + 0x0C, tgt[0])


def _stub_word(target, index, salt):
    hi = ((target >> 4) ^ (index * 0x29) ^ salt) & 0xFF
    if hi == 0:
        hi = 0xA7
    lo = ((target & 0xFF) ^ (index * 0x71) ^ (salt >> 1)) & 0xFF
    return (hi << 8) | lo


def effect(row, target, ram, cpu, index, mode):
    # Distinct, unpredictable return values so callers cannot hardcode them.
    cpu.ax = _stub_word(target, index, 0xC3)
    cpu.dx = _stub_word(target, index, 0xB5)

    # Preserve control-flow-relevant AL semantics for 14eb.
    if row == "14eb" and target == 0x001F:
        cpu.ax = (cpu.ax & 0xFF00) | (0 if mode == 0 else 1)
    elif row == "14eb" and target == 0x0089:
        cpu.ax = (cpu.ax & 0xFF00) | (1 if mode == 2 else 0)
    # Preserve control-flow-relevant AL semantics for 1ba8/23ec (AH stays poisoned).
    elif row == "1ba8" and target == 0x23B7:
        cpu.ax = (cpu.ax & 0xFF00) | (2 if mode in (3, 4) else 0)
    elif row == "23ec" and target == 0x2199:
        cpu.ax = (cpu.ax & 0xFF00) | (1 if mode == 0 else 0)

    # 1935 re-reads DS:6826/6828 from memory after calls; mutate them so a
    # constant-folded mutant diverges.
    if row == "1935":
        helper.put16(ram, cpu.ds, 0x6826,
                     _stub_word(target, index, 0x5D) or 0xBEEF)
        helper.put16(ram, cpu.ds, 0x6828,
                     _stub_word(target, index, 0x6E) or 0xC0DE)
    # 23ec re-reads DS:6826/6828 from memory after calls; mutate them so a
    # constant-folded mutant diverges (same pattern as 1935).
    if row == "23ec":
        helper.put16(ram, cpu.ds, 0x6826,
                     _stub_word(target, index, 0x5D) or 0xBEEF)
        helper.put16(ram, cpu.ds, 0x6828,
                     _stub_word(target, index, 0x6E) or 0xC0DE)

    # 1ba8 reads node memory after callbacks; mutate control-flow-driving fields
    # to mode-consistent but non-init values so cached reads diverge.
    if row == "1ba8":
        ptr_off = helper.get16(ram, cpu.ss, (cpu.bp - 4) & 0xFFFF)
        ptr_seg = helper.get16(ram, cpu.ss, (cpu.bp - 2) & 0xFFFF)
        if ptr_off or ptr_seg:
            # +10D: read after 002A (nonzero means "has entry").
            if target == 0x002A:
                val = 0 if mode == 1 else 0xA5
                ram[helper.physical(ptr_seg, ptr_off + 0x10D)] = val
            # +10E/+2E/DS:6814[idx]: read after 23B7 on the matching path.
            if target == 0x23B7:
                if mode == 2:
                    # AL is 0 (stub); make +10E differ from init (5) but != 0.
                    ram[helper.physical(ptr_seg, ptr_off + 0x10E)] = 0x3C
                elif mode in (3, 4):
                    # AL is 2 (stub); +10E must equal AL for the branch.
                    ram[helper.physical(ptr_seg, ptr_off + 0x10E)] = 2
                    idx = 2
                    # DS:[6814+idx] compared against 6 after 23B7.
                    if mode == 3:
                        ram[helper.physical(cpu.ds, 0x6814 + idx)] = 4  # <6, !=init 3
                        ram[helper.physical(ptr_seg, ptr_off + 0x2E)] = 4  # !=7, !=init 5
                    else:
                        ram[helper.physical(cpu.ds, 0x6814 + idx)] = 9  # >=6, !=init 6
                        ram[helper.physical(ptr_seg, ptr_off + 0x2E)] = 7  # ==7
            # +104/+106: read after 0084 (and other paths) to advance pointer.
            # Init sets them to 0 (end of list); keep 0 so the loop terminates.
            if target in (0x002A, 0x23B7, 0x0043, 0x0048, 0x0B0B, 0x0084):
                helper.put16(ram, ptr_seg, ptr_off + 0x104, 0)
                helper.put16(ram, ptr_seg, ptr_off + 0x106, 0)

    cpu.flags = 0x7202
    row_args = ROW_ARG_BYTES.get(row, {})
    arg = row_args[target] if target in row_args else ARG_BYTES[target]
    # 0052 is called twice in 1935 with different argument frame sizes.
    if row == "1935" and target == 0x0052:
        arg = 4 if index == 1 else 12
    apply_retf(cpu, ram, arg)


def make_case(row, body, ins, mode, layout):
    ds, ss, sp = layout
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
    cpu = helper.Cpu(0xA5CD, 0x3456, 0x5678, 0x789A, 0x9ABC,
                     0xBCDE, 0x7777, sp, OV, start, ds, 0x1111,
                     ss, 0x72D3)
    helper.put16(ram, ss, sp, 0x1234)
    helper.put16(ram, ss, sp + 2, 0xD000)
    for i in range(5):
        helper.put16(ram, ss, sp + 4 + 2 * i, 0xA100 + i)
    if row == "07e0":
        init_07e0(ram, cpu, mode)
    elif row == "0a65":
        init_0a65(ram, cpu, mode)
    elif row == "0bcf":
        init_0bcf(ram, cpu, mode)
    elif row == "14eb":
        init_14eb(ram, cpu, mode)
    elif row == "16bb":
        init_16bb(ram, cpu, mode)
    elif row == "1935":
        init_1935(ram, cpu, mode)
    elif row == "23a4":
        init_23a4(ram, cpu, mode)
    elif row == "1ba8":
        init_1ba8(ram, cpu, mode)
    elif row == "23c2":
        init_23c2(ram, cpu, mode)
    elif row == "23ec":
        init_23ec(ram, cpu, mode)
    else:
        raise AssertionError(row)
    return ram, cpu, targets


def compare(row, label, model, callback_type, body, ins):
    mode, layout = label
    memory, cpu, targets = make_case(row, body, ins, mode, layout)
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    expected_events = []
    reached = [False]
    start, end = ROWS[row]["start"], ROWS[row]["end"]

    def on_code(emu, address, size, user):
        del size, user
        if address in targets:
            target = targets[address]
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            expected_events.append((target, helper.snap(state), frame(snapshot, state)))
            effect(row, target, snapshot, state, len(expected_events) - 1, mode)
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == helper.physical(0xD000, 0x1234):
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
        effect(row, target, ptr, state, len(actual_events) - 1, mode)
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


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in ROWS:
        raise SystemExit("usage: check_overlay_u38_batch1.py ROW")
    row = sys.argv[1]
    body, ins = source(row)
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
        layouts = ((0x3000, 0xE000, 0x8000), (0x3000, 0x3000, 0x7000),
                   (0xF123, 0xE000, 0x0002))
        cases = [(mode, layout) for mode in range(ROWS[row]["modes"])
                 for layout in layouts]
        for label in cases:
            compare(row, label, model, callback_type, body, ins)
    print(f"u38:{row} original-byte full-state parity: {len(cases)} cases")


if __name__ == "__main__":
    main()
