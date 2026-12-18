#!/usr/bin/env python3
"""Original-byte full-state parity for U38 public entry 35 at +1086."""

import argparse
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
CHECKER_ROWS = ("OVL_0038_1086",)

callback_type = ctypes.CFUNCTYPE(
    ctypes.c_int, ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t, ctypes.POINTER(helper.Cpu))
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
BODY_SHA = "57814ae9517b0228e944dfed658634327392f6cc64275741c78facd62b103c5e"
SELECTOR_SHA = "632b609ad14b0fff262cd578a81e144d5dbeab6418ee8ef68303ff9e60cea33a"
OV = 0xF000
CHAR1 = (0x4000, 0x2300)
CHAR2 = (0x4500, 0x2800)
TARGET1 = (0x5000, 0x2200)
TARGET2 = (0x6000, 0x3300)


def source():
    ovr = (DOS / "GAME.OVR").read_bytes()
    exe = (DOS / "START.EXE").read_bytes()
    assert len(ovr) == 206105 and sha256(ovr).hexdigest() == helper.OVR_SHA
    assert len(exe) == 65231 and sha256(exe).hexdigest() == helper.EXE_SHA
    sys.path.insert(0, str(ROOT / "tools/overlay"))
    from overlay_inventory import find_units, parse_mz
    unit = next(u for u in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)
                if u["stub_para"] == 0x38)
    assert unit["ovr_offset"] == 0xEC5B
    assert unit["entries"][35] == 0x1086
    assert [i for i, off in enumerate(unit["entries"]) if off == 0x1086] == [35]
    assert 0x1048 in unit["fixups"]
    assert not any(0x1086 <= off < 0x10C1 for off in unit["fixups"])
    body = ovr[0xFCE1:0xFD1C]
    selector = ovr[0xFC78:0xFCE1]
    assert len(body) == 59 and sha256(body).hexdigest() == BODY_SHA
    assert len(selector) == 105 and sha256(selector).hexdigest() == SELECTOR_SHA
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, 0x1086))
    assert len(ins) == 24 and sum(i.size for i in ins) == len(body)
    assert [(i.address, i.op_str) for i in ins if i.mnemonic == "call"] == [
        (0x1092, "0x101d"), (0x10A2, "0x101d"), (0x10BA, "0xfac")]
    assert ins[-1].address == 0x10BE and ins[-1].mnemonic == "retf"
    assert ins[-1].op_str == "0xa"
    return body, selector


def frame(ram, cpu, words):
    return tuple(helper.get16(ram, cpu.ss, cpu.sp + 2 * i)
                 for i in range(words))


def apply_retf(state, ram, argument_bytes):
    state.ip = helper.get16(ram, state.ss, state.sp)
    state.sp = (state.sp + 2) & 0xFFFF
    state.cs = helper.get16(ram, state.ss, state.sp)
    state.sp = (state.sp + 2 + argument_bytes) & 0xFFFF


def select_effect(ram, cpu, index):
    assert index < 2
    out_off, out_seg = frame(ram, cpu, 4)[2:4]
    target = TARGET1 if index == 0 else TARGET2
    helper.put16(ram, out_seg, out_off, target[1])
    helper.put16(ram, out_seg, out_off + 2, target[0])
    cpu.ax = (cpu.ax & 0xFF00) | 1
    cpu.bx = 0xBEEF
    cpu.flags = 0x0247
    # The wrapper must reread DS:5D92/5D94 before its second selection.
    helper.put16(ram, cpu.ds, 0x5D92, CHAR2[1])
    helper.put16(ram, cpu.ds, 0x5D94, CHAR2[0])


def dispatch_effect(ram, cpu):
    ram[helper.physical(cpu.ds, 0x6818)] = 0x5A
    cpu.ax = 0xBEEF
    cpu.flags = 0x0213


def make_case(body, selector, label):
    mode, ds, ss, sp, loaded_segment = label
    ram = bytearray(helper.RAM_SIZE)
    at = helper.physical(OV, 0x1086)
    ram[at:at + len(body)] = body
    at = helper.physical(OV, 0x101D)
    ram[at:at + len(selector)] = selector
    helper.put16(ram, OV, 0x1048, loaded_segment)
    cpu = helper.Cpu(0xA5CD, 0x3456, 0x5678, 0x789A, 0x9ABC,
                     0xBCDE, 0x7777, sp, OV, 0x1086, ds, 0x1111,
                     ss, 0x72D3)
    helper.put16(ram, ss, sp, 0x1234)
    helper.put16(ram, ss, sp + 2, 0xD000)
    for i in range(5):
        helper.put16(ram, ss, sp + 4 + 2 * i, 0xA100 + i)
    helper.put16(ram, ds, 0x5D92, CHAR1[1])
    helper.put16(ram, ds, 0x5D94, CHAR1[0])
    if mode != 0:
        helper.put16(ram, CHAR1[0], CHAR1[1] + 0xCC, 0x1800)
        helper.put16(ram, CHAR1[0], CHAR1[1] + 0xCE, 0x4800)
    if mode not in (1, 4):
        helper.put16(ram, CHAR2[0], CHAR2[1] + 0xCC, 0x4400)
        helper.put16(ram, CHAR2[0], CHAR2[1] + 0xCE, 0x7000)
    ram[helper.physical(TARGET1[0], TARGET1[1] + 0x32)] = 1
    ram[helper.physical(TARGET2[0], TARGET2[1] + 0x32)] = 1 if mode == 2 else 0
    ram[helper.physical(0, 0x0032)] = 1 if mode == 1 else 0
    ram[helper.physical(ds, 0x6818)] = 0xA7
    return ram, cpu


def compare(label, model, callback_type, body, selector):
    memory, cpu = make_case(body, selector, label)
    loaded_segment = label[4]
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    expected_events = []
    reached = [False]

    def on_code(emu, address, size, user):
        del size, user
        if address == helper.physical(loaded_segment, 0x2E8B):
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            expected_events.append(("select", helper.snap(state),
                                    frame(snapshot, state, 6)))
            select_effect(snapshot, state,
                          sum(e[0] == "select" for e in expected_events) - 1)
            apply_retf(state, snapshot, 8)
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == helper.physical(OV, 0x0FAC):
            state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                                 for reg in helper.REGISTERS))
            snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
            expected_events.append(("dispatch", helper.snap(state),
                                    frame(snapshot, state, 5)))
            dispatch_effect(snapshot, state)
            apply_retf(state, snapshot, 6)
            emu.mem_write(0, bytes(snapshot))
            for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
                emu.reg_write(reg, getattr(state, name))
        elif address == helper.physical(0xD000, 0x1234):
            reached[0] = True
            emu.emu_stop()
        else:
            assert (0xF1086 <= address < 0xF10C1 or
                    0xF101D <= address < 0xF1086), (label, hex(address))

    original.hook_add(UC_HOOK_CODE, on_code)
    original.emu_start(helper.physical(OV, 0x1086), helper.RAM_SIZE, count=400)
    expected_selects = 0 if label[0] == 0 else (1 if label[0] in (1, 4) else 2)
    expected_dispatches = int(label[0] in (3, 4))
    assert reached[0], label
    assert sum(e[0] == "select" for e in expected_events) == expected_selects
    assert sum(e[0] == "dispatch" for e in expected_events) == expected_dispatches
    expected_ram = bytes(original.mem_read(0, helper.RAM_SIZE))

    ram = (ctypes.c_uint8 * helper.RAM_SIZE).from_buffer_copy(memory)
    actual_events = []

    @callback_type
    def external_select(context, ptr, size, state_ptr):
        del context
        assert size == helper.RAM_SIZE
        state = state_ptr.contents
        index = sum(e[0] == "select" for e in actual_events)
        actual_events.append(("select", helper.snap(state), frame(ptr, state, 6)))
        select_effect(ptr, state, index)
        return 1

    @callback_type
    def external_dispatch(context, ptr, size, state_ptr):
        del context
        assert size == helper.RAM_SIZE
        state = state_ptr.contents
        actual_events.append(("dispatch", helper.snap(state), frame(ptr, state, 5)))
        dispatch_effect(ptr, state)
        return 1

    assert model(ram, helper.RAM_SIZE, ctypes.byref(cpu), external_select,
                 external_dispatch, None) == 0
    if bytes(ram) != expected_ram:
        diff = [i for i, (a, b) in enumerate(zip(ram, expected_ram)) if a != b]
        raise AssertionError((label, "RAM", [hex(i) for i in diff[:12]]))
    assert actual_events == expected_events, (label, "events")
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        actual, expected = getattr(cpu, name), original.reg_read(reg) & 0xFFFF
        assert actual == expected, (label, name, hex(actual), hex(expected))


def build_model(directory):
    library = directory / "u38_1086.so"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
                    "-Werror", "-shared", "-fPIC", "-I", str(ROOT / "include"),
                    str(ROOT / "src/recovered/overlay_u38_handler_1086.c"),
                    str(ROOT / "src/recovered/overlay_u38_target_select_101d.c"),
                    str(ROOT / "src/recovered/resident_character_target_select.c"),
                    "-o", str(library)], cwd=ROOT, check=True)
    model = ctypes.CDLL(str(library)).pr_u38_handler_1086
    model.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t,
                      ctypes.POINTER(helper.Cpu), callback_type,
                      callback_type, ctypes.c_void_p]
    model.restype = ctypes.c_int
    return model


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true",
                        help="compile, load and bind the actual C model without media")
    args = parser.parse_args()
    if args.compile_only:
        with tempfile.TemporaryDirectory() as temp:
            build_model(Path(temp))
        print("CHECKER_BUILD_OK")
        return
    body, selector = source()
    callback_type = ctypes.CFUNCTYPE(
        ctypes.c_int, ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint8),
        ctypes.c_size_t, ctypes.POINTER(helper.Cpu))
    with tempfile.TemporaryDirectory(prefix="poolrad-u38-1086-",
                                     dir=os.environ.get("POOLRAD_SCRATCH")) as tmp:
        library = Path(tmp) / "model.so"
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
                        "-Werror", "-shared", "-fPIC", "-I", str(ROOT / "include"),
                        str(ROOT / "src/recovered/overlay_u38_handler_1086.c"),
                        str(ROOT / "src/recovered/overlay_u38_target_select_101d.c"),
                        str(ROOT / "src/recovered/resident_character_target_select.c"),
                        "-o", str(library)], check=True)
        model = ctypes.CDLL(str(library)).pr_u38_handler_1086
        model.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t,
                          ctypes.POINTER(helper.Cpu), callback_type,
                          callback_type, ctypes.c_void_p]
        model.restype = ctypes.c_int
        cases = [(mode, *layout, loaded_segment)
                 for loaded_segment in (0x00BA, 0x3456, 0xD123)
                 for mode in range(5)
                 for layout in ((0x3000, 0xE000, 0x8000),
                                (0x3000, 0x3000, 0x7000),
                                (0xF123, 0xE000, 0x0002))]
        for label in cases:
            compare(label, model, callback_type, body, selector)
    print(f"u38:+1086 original-byte full-state parity: {len(cases)} cases")


if __name__ == "__main__":
    main()
