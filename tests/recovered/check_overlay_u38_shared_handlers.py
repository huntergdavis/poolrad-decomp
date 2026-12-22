#!/usr/bin/env python3
"""Original-byte full-state parity for unit 0x38 handlers whose C lives in the
shared file src/recovered/overlay_u38_handler_18b5_cpu.c: +2556 and +30A5.

Unicorn runs the original handler from the whole relocated unit.  For +2556 the
original +0000 helper and the original string copy 0AF8:0B0B run too, because
the C composes models of both.  The other callees are stubs that are applied
identically on both sides.
"""

import ctypes
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE

import check_overlay_u38_target_select_101d as helper

ROOT = Path(__file__).resolve().parents[2]
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
UNIT_AT = 0xEC5B
OV = 0xE000               # where unit 0x38 is loaded
COPY_AT = 0xB781          # START.EXE file offset of the string copy (packed file)
COPY_SHA = "4681f1935f55d71f05afab0b13fff0505aa17e9a04fb372ff559ef28ed88058f"
LOADED = {0x0AF8: 0x1AF8, 0x00BA: 0x10BA, 0x00B0: 0x10B0}
SHARED = ("src/recovered/overlay_u38_handler_18b5_cpu.c",
          "src/recovered/overlay_u38_helper_cluster_cpu.c",
          "src/recovered/system_string_leaves_cpu.c")
# "calls": call site -> (target offset, bytes removed by the callee's RETF).
ROWS = {
    "2556": {
        "start": 0x2556, "end": 0x25A2, "instructions": 35,
        "sha": "c22d21cf383de60217d841a6e8d46f6e3c0fa18c5289dac8469149a471066bba",
        "symbol": "pr_u38_handler_2556_cpu", "calls": {0x2585: (0x16EC, 12)},
    },
    "30a5": {
        "start": 0x30A5, "end": 0x311B, "instructions": 41,
        "sha": "87555bc0a67742ce0d25cfb777c911ac4639c5000967bdbd2683f2ec20a5020d",
        "symbol": "pr_u38_handler_30a5_cpu",
        "calls": {0x30F6: (0x2B88, 0), 0x310B: (0x007F, 10)},
    },
}
# (DS, SS, SP, BP): separate segments, a stack in the data segment, and a stack
# whose top sits at an odd address.
LAYOUTS = ((0x3000, 0x5000, 0x8000, 0x7777), (0x3456, 0x3456, 0x5000, 0x0002),
           (0xB123, 0x6000, 0x0201, 0xFFFE))
FLAGS = (0x0002, 0x08D7, 0x0602)
# 2556: DS:681B next to and at 0Fh; DS:6819 with bit 2 set or clear.
MODES_2556 = [(spell, latch) for spell in (0x0F, 0x0E, 0x10, 0x00, 0x8F)
              for latch in (0x04, 0xFB, 0x00, 0xFF, 0x02, 0x08)]
# 30A5: argument word [BP+6], item byte +3Dh, actor byte +A0h, DS:49F3.
MODES_30A5 = [
    (0x0000, 0xA7, 0x06, 5), (0x0000, 0xA7, 0x06, 4), (0x0000, 0xA7, 0x06, 6),
    (0x0000, 0xA7, 0x07, 5), (0x0000, 0xA7, 0xA7, 5), (0x0000, 0x7A, 0x07, 4),
    (0x0000, 0x0F, 0x00, 5), (0x0000, 0xF0, 0x00, 5), (0x0000, 0xF0, 0x0F, 4),
    (0x0001, 0xA7, 0x06, 5), (0x0100, 0xA7, 0x06, 5), (0x0080, 0xA7, 0x06, 4),
    (0xFF00, 0x18, 0x01, 0), (0x0000, 0x80, 0x08, 5),
]
MODES = {"2556": MODES_2556, "30a5": MODES_30A5}


def source(row):
    cfg = ROWS[row]
    ovr = (DOS / "GAME.OVR").read_bytes()
    exe = (DOS / "START.EXE").read_bytes()
    assert len(ovr) == 206105 and sha256(ovr).hexdigest() == helper.OVR_SHA
    assert len(exe) == 65231 and sha256(exe).hexdigest() == helper.EXE_SHA
    sys.path.insert(0, str(ROOT / "tools/overlay"))
    from overlay_inventory import find_units, parse_mz
    unit = next(u for u in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)
                if u["stub_para"] == 0x38)
    assert unit["ovr_offset"] == UNIT_AT and cfg["start"] in unit["entries"]
    code = bytearray(ovr[UNIT_AT:UNIT_AT + unit["code_size"]])
    body = bytes(code[cfg["start"]:cfg["end"]])
    assert sha256(body).hexdigest() == cfg["sha"]
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, cfg["start"]))
    assert len(ins) == cfg["instructions"]
    assert sum(i.size for i in ins) == len(body)
    assert ins[-1].mnemonic == "retf" and ins[-1].op_str == "0xa"
    for at in unit["fixups"]:
        word = code[at] | code[at + 1] << 8
        if cfg["start"] <= at < cfg["end"]:
            assert word in LOADED, (row, hex(at), hex(word))
        loaded = LOADED.get(word, word)
        code[at], code[at + 1] = loaded & 0xFF, loaded >> 8
    copy = exe[COPY_AT:COPY_AT + 26]
    assert sha256(copy).hexdigest() == COPY_SHA
    return copy, bytes(code), {i.address for i in ins}


def frame(ram, cpu):
    return tuple(helper.get16(ram, cpu.ss, (cpu.sp + 2 * i) & 0xFFFF)
                 for i in range(12))


def stub(row, target, args, ram, cpu, seed, mode):
    """New registers and flags, changed memory, then the callee's far return."""
    ret_ip = helper.get16(ram, cpu.ss, cpu.sp)
    ret_cs = helper.get16(ram, cpu.ss, (cpu.sp + 2) & 0xFFFF)
    ram[helper.physical(cpu.ds, 0x6900 + (target & 0xFF))] ^= 0x5A
    if row == "30a5" and target == 0x2B88:
        # The handler rereads the actor pointer and its saved nibble.
        for slot in (0x0C, 0x0E):
            at = (cpu.bp + slot) & 0xFFFF
            helper.put16(ram, cpu.ss, at, helper.get16(ram, cpu.ss, at) ^ 0x1234)
        ram[helper.physical(cpu.ss, (cpu.bp - 5) & 0xFFFF)] ^= 0x31
        cpu.ds ^= 0x0010
    elif row == "30a5" and target == 0x007F:
        cpu.ds ^= 0x0020  # the final store uses the live DS
        ram[helper.physical(cpu.ds, 0x6821)] = 0xC7
        ram[helper.physical(cpu.ds, 0x6822)] = 0xC8
    cpu.ax, cpu.bx, cpu.cx = 0xA501 + seed, 0x5A02 + seed, 0x3C03 + seed
    cpu.dx, cpu.si, cpu.di = 0x0F04 + seed, 0xC0D5 + seed, 0xBEE6 + seed
    cpu.es ^= 0x00F0
    cpu.flags = (0x0893, 0x0446)[(seed ^ mode) & 1]
    cpu.ip, cpu.cs = ret_ip, ret_cs
    cpu.sp = (cpu.sp + 4 + args) & 0xFFFF


def make_case(row, copy, code, label):
    mode, layout, flags = label
    ds, ss, sp, bp = LAYOUTS[layout]
    seed = (mode * 7 + layout * 37 + FLAGS.index(flags) * 11) & 0xFF
    ram = bytearray((i * 7 + (i >> 8) * 13 + seed) & 0xFF
                    for i in range(4096)) * (helper.RAM_SIZE // 4096)
    at = helper.physical(LOADED[0x0AF8], 0x0B0B)
    ram[at:at + len(copy)] = copy
    at = helper.physical(OV, 0)
    ram[at:at + len(code)] = code
    cpu = helper.Cpu(0xA5CD + seed, 0x3456 + seed, 0x5678 + seed, 0x789A + seed,
                     0x9ABC + seed, 0x2CDE + seed, bp, sp, OV,
                     ROWS[row]["start"], ds, 0x1111 + seed, ss, flags)
    helper.put16(ram, ss, sp, 0x1234 + seed)
    helper.put16(ram, ss, sp + 2, 0xD000 + seed)
    item, actor = (0x7100 + seed, 0x0123 + seed), (0x9200 + seed, 0x0246 + seed)
    for slot, value in ((6, item[1]), (8, item[0]), (10, actor[1]), (12, actor[0])):
        helper.put16(ram, ss, sp + slot, value)
    if row == "2556":
        spell, latch = MODES[row][mode]
        ram[helper.physical(ds, 0x681B)] = spell
        ram[helper.physical(ds, 0x681C)] = 0x01  # exposes a word compare
        ram[helper.physical(ds, 0x6819)] = latch
        ram[helper.physical(ds, 0x6817)] = 0x91
        ram[helper.physical(ds, 0x6818)] = 0x92
    else:
        skip, record, other, state = MODES[row][mode]
        helper.put16(ram, ss, sp + 4, skip)
        ram[helper.physical(item[0], item[1] + 0x3D)] = record
        ram[helper.physical(item[0], item[1] + 0x34)] = 0xE3
        ram[helper.physical(actor[0], actor[1] + 0xA0)] = other
        ram[helper.physical(ds, 0x49F3)] = state
        ram[helper.physical(ds, 0x49F4)] = 0x01  # exposes a word compare
        ram[helper.physical(ds, 0x6819)] = 0xA7
        ram[helper.physical(ds, 0x681A)] = 0x3C
    return ram, cpu, seed, helper.physical(0xD000 + seed, 0x1234 + seed)


def compare(row, label, call_model, copy, code, starts, reached_starts):
    cfg = ROWS[row]
    memory, cpu, seed, exit_at = make_case(row, copy, code, label)
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    calls = {}
    for site, (target, args) in cfg["calls"].items():
        segment = code[site + 3] | code[site + 4] << 8
        calls[helper.physical(segment, target)] = (site, target, args)
    expected_calls, reached = [], [False]

    def on_code(emu, address, size, user):
        del size, user
        if address in calls:
            site, target, args = calls[address]
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            expected_calls.append((site, helper.snap(state), frame(snapshot, state),
                                   sha256(snapshot).hexdigest()))
            stub(row, target, args, snapshot, state, seed, label[0])
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == exit_at:
            reached[0] = True
            emu.emu_stop()
        elif address - helper.physical(OV, 0) in starts:
            reached_starts.add(address - helper.physical(OV, 0))

    original.hook_add(UC_HOOK_CODE, on_code)
    original.emu_start(helper.physical(OV, cfg["start"]), helper.RAM_SIZE, count=3000)
    assert reached[0], (row, label)
    expected_ram = bytes(original.mem_read(0, helper.RAM_SIZE))

    ram = (ctypes.c_uint8 * helper.RAM_SIZE).from_buffer_copy(memory)
    actual_calls = []

    def host(site, ptr, state_ptr):
        state = state_ptr.contents
        target, args = cfg["calls"][site]
        actual_calls.append((site, helper.snap(state), frame(ptr, state),
                             sha256(bytes(ptr[:helper.RAM_SIZE])).hexdigest()))
        stub(row, target, args, ptr, state, seed, label[0])
        return 0

    status = call_model(ram, ctypes.byref(cpu), host)
    assert status == 0, (row, label, "status", status)
    assert actual_calls == expected_calls, (row, label, "calls",
                                            actual_calls, expected_calls)
    if bytes(ram) != expected_ram:
        diff = [hex(i) for i, (a, b) in enumerate(zip(ram, expected_ram)) if a != b]
        raise AssertionError((row, label, "RAM", diff[:12]))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        actual, expected = getattr(cpu, name), original.reg_read(reg) & 0xFFFF
        assert actual == expected, (row, label, name, hex(actual), hex(expected))


def build(row, directory):
    """Link only what the row's C reaches; the shared file holds more rows."""
    symbol = ROWS[row]["symbol"]
    script, library = Path(directory) / "exports", Path(directory) / "model.so"
    script.write_text("{ global: %s; local: *; };\n" % symbol)
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
                    "-ffunction-sections", "-shared", "-fPIC", "-I",
                    str(ROOT / "include"), *(str(ROOT / p) for p in SHARED),
                    "-Wl,--gc-sections,-z,defs,--version-script=" + str(script),
                    "-o", str(library)], check=True)
    model = getattr(ctypes.CDLL(str(library)), symbol)
    model.restype = ctypes.c_int
    u8p, cpup = ctypes.POINTER(ctypes.c_uint8), ctypes.POINTER(helper.Cpu)
    if row == "2556":
        window_type = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, u8p,
                                       ctypes.c_size_t, cpup)
        model.argtypes = [u8p, ctypes.c_size_t, cpup, window_type, ctypes.c_void_p]

        def call_model(ram, cpu, host):
            window = window_type(lambda _c, ptr, _n, state: host(0x2585, ptr, state))
            return model(ram, helper.RAM_SIZE, cpu, window, None)
        return call_model
    host_type = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_uint16, u8p,
                                 ctypes.c_size_t, cpup)

    class Io(ctypes.Structure):
        _fields_ = [("context", ctypes.c_void_p), ("call", host_type)]
    model.argtypes = [u8p, ctypes.c_size_t, cpup, ctypes.POINTER(Io)]

    def call_model(ram, cpu, host):
        io = Io(None, host_type(lambda _c, site, ptr, _n, state: host(site, ptr, state)))
        return model(ram, helper.RAM_SIZE, cpu, ctypes.byref(io))
    return call_model


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in (*ROWS, "all"):
        raise SystemExit("usage: check_overlay_u38_shared_handlers.py ROW|all")
    for row in ROWS if sys.argv[1] == "all" else (sys.argv[1],):
        copy, code, starts = source(row)
        with tempfile.TemporaryDirectory(
                prefix=f"poolrad-u38-{row}-",
                dir=os.environ.get("POOLRAD_SCRATCH")) as tmp:
            call_model = build(row, tmp)
            cases = [(mode, layout, flags) for mode in range(len(MODES[row]))
                     for layout in range(len(LAYOUTS)) for flags in FLAGS]
            reached_starts = set()
            for label in cases:
                compare(row, label, call_model, copy, code, starts, reached_starts)
        assert reached_starts == starts, (row, "not reached",
                                          sorted(map(hex, starts - reached_starts)))
        print(f"u38:{row} original-byte full-state parity: {len(cases)} cases, "
              f"{len(starts)} instructions reached")


if __name__ == "__main__":
    main()
