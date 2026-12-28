#!/usr/bin/env python3
"""Original-byte full-state parity for U38 public entry 35 at +1086."""

import argparse
import ctypes
from fnmatch import fnmatchcase
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE

import check_overlay_u38_target_select_101d as helper
from check_overlay_u38_batch1 import (FLAG_MACHINE_MASK, LAYOUTS,
                                      frame_constants, make_ptrs,
                                      stub_flags, w16)

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("OVL_0038_1086",)

callback_type = ctypes.CFUNCTYPE(
    ctypes.c_int, ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t, ctypes.POINTER(helper.Cpu))
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
BODY_SHA = "57814ae9517b0228e944dfed658634327392f6cc64275741c78facd62b103c5e"
SELECTOR_SHA = "632b609ad14b0fff262cd578a81e144d5dbeab6418ee8ef68303ff9e60cea33a"
OV = 0xF000
MODES = 5
# Far-call segment patched at +1048 (the 101D -> 00BA:2E8B fixup).
LOADED_SEGMENTS = (0x00BA, 0x3456, 0xD123)
# Eight variants per (segment, mode, layout); the XOR patterns flip
# all/half/nibble bits of the seed so every seeded word covers all 16 bits.
VARIANT_XOR = (0x0000, 0xFFFF, 0x5A5A, 0xA5A5, 0x3333, 0xCCCC, 0x0F0F, 0xF0F0)
# Exception table: (value-name pattern, stuck-bit mask, reason).  It is the
# only source of exceptions in assert_bit_coverage: a stuck bit outside every
# matching mask fails, an excepted bit that varies in a matching value fails
# (over-wide), and an entry that explains no stuck bit fails (unused).
_LAYOUT_REASON = ("LAYOUTS fixes three DS/SS/SP triples (DS==SS alias, "
                  "SP=0002 stack wrap); seeded structures are placed around "
                  "these stacks, so the triple is not seeded")
EXCEPTIONS = [
    ("flags", FLAG_MACHINE_MASK,
     "entry FLAGS bits 1,3,5,8,12-15 reserved/TF: fixed by 8086/machine"),
    ("stub*_flags", FLAG_MACHINE_MASK,
     "stub FLAGS bits 1,3,5,8,12-15 reserved/TF: fixed by 8086/machine"),
    ("cs", 0xFFFF,
     "entry CS is the overlay segment OV=F000 that holds the original +101D "
     "and +1086 bytes and the +0FAC stub in every case"),
    ("ip", 0xFFFF, "entry IP is the fixed public entry offset +1086"),
    # DS in {3000, F123}, SS in {E000, 3000}, SP in {8000, 7000, 0002}.
    ("ds", 0x3EDC, "DS: " + _LAYOUT_REASON),
    ("ss", 0x2FFF, "SS: " + _LAYOUT_REASON),
    ("sp", 0x0FFD, "SP: " + _LAYOUT_REASON),
]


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


def case_seed(mode, layout, loaded_segment, variant):
    base = (mode * 0x00C5 + LAYOUTS.index(layout) * 0x013B +
            LOADED_SEGMENTS.index(loaded_segment) * 0x02B9 + 0x19) & 0xFFFF
    return (base ^ VARIANT_XOR[variant]) & 0xFFFF


def stub_value(seed, index, salt):
    return w16(seed, (salt + index * 0x0B17) & 0xFFFF, 0x0131 + index * 0x22)


def stub_registers(cpu, ctx, index):
    # Unpredictable AX/BX/DX/FLAGS after every callback, so C that keeps or
    # hardcodes them diverges.  Only AL is constrained (see select_effect).
    seed = ctx["seed"]
    cpu.ax = stub_value(seed, index, 0x3C1D)
    cpu.bx = stub_value(seed, index, 0x58E3)
    cpu.dx = stub_value(seed, index, 0x7A29)
    cpu.flags = stub_flags(seed, index)


def select_effect(ram, cpu, ctx, index, select_index):
    assert select_index < 2
    out_off, out_seg = frame(ram, cpu, 4)[2:4]
    target = ctx["target1"] if select_index == 0 else ctx["target2"]
    helper.put16(ram, out_seg, out_off, target[1])
    helper.put16(ram, out_seg, out_off + 2, target[0])
    stub_registers(cpu, ctx, index)
    # +104D tests only AL against 0: AL is the seeded low byte, or 5Ah.
    if cpu.ax & 0xFF == 0:
        cpu.ax |= 0x5A
    # The wrapper must reread DS:5D92/5D94 before its second selection.
    helper.put16(ram, cpu.ds, 0x5D92, ctx["char2"][1])
    helper.put16(ram, cpu.ds, 0x5D94, ctx["char2"][0])


def dispatch_effect(ram, cpu, ctx, index):
    ram[helper.physical(cpu.ds, 0x6818)] = stub_value(ctx["seed"], index,
                                                      0x1E6B) & 0xFF
    stub_registers(cpu, ctx, index)


def nonzero_pair(seed, salt):
    low = w16(seed, salt, 0x0175)
    high = w16(seed, salt ^ 0x6C6C, 0x0189)
    return low, (high or 0x4800) if low == 0 else high


def make_case(body, selector, label):
    mode, ds, ss, sp, loaded_segment, variant = label
    seed = case_seed(mode, (ds, ss, sp), loaded_segment, variant)
    ret_cs, ret_ip, bp = frame_constants(seed)
    ram = bytearray(helper.RAM_SIZE)
    at = helper.physical(OV, 0x1086)
    ram[at:at + len(body)] = body
    at = helper.physical(OV, 0x101D)
    ram[at:at + len(selector)] = selector
    helper.put16(ram, OV, 0x1048, loaded_segment)
    # Entry CPU state is seed-derived per case (both bytes vary).
    ax = w16(seed, 0xB341, 0x0143)
    bx = w16(seed, 0x24C7, 0x0151)
    cx = w16(seed, 0x6E13, 0x0163)
    dx = w16(seed, 0xD2A9, 0x017F)
    si = w16(seed, 0x91E5, 0x018D)
    di = w16(seed, 0x3B7C, 0x0199)
    es = w16(seed, 0x58A1, 0x01AB)
    flags = (w16(seed, 0x2F4B, 0x01BB) & 0x0ED5) | 0x0002  # no TF
    cpu = helper.Cpu(ax, bx, cx, dx, si, di, bp, sp, OV, 0x1086, ds, es,
                     ss, flags)
    helper.put16(ram, ss, sp, ret_ip)
    helper.put16(ram, ss, sp + 2, ret_cs)
    for i in range(5):
        helper.put16(ram, ss, sp + 4 + 2 * i,
                     w16(seed, 0xA100 + i * 0x1111, 0x01C3 + i * 2))
    # Seeded, non-overlapping structures in safe RAM: two characters, two
    # targets (the second inside the first target's 200h span).
    char1, char2, target1 = make_ptrs(seed)
    target2 = (target1[0], target1[1] + 0x100)
    ctx = {"seed": seed, "mode": mode, "loaded_segment": loaded_segment,
           "ret_cs": ret_cs, "ret_ip": ret_ip, "char1": char1,
           "char2": char2, "target1": target1, "target2": target2}
    spans = [(helper.physical(*p), helper.physical(*p) + 0x200)
             for p in (char1, char2, target1)]
    stack = helper.physical(ss, sp)
    for lo, hi in spans:
        for avoid in (helper.physical(ret_cs, ret_ip),
                      helper.physical(loaded_segment, 0x2E8B),
                      helper.physical(ds, 0x5D92), helper.physical(ds, 0x6818),
                      helper.physical(0, 0x0032)):
            assert not lo <= avoid < hi, (label, hex(avoid))
        assert hi <= (stack - 0x40) or lo >= stack + 0x10, (label, "stack")
    helper.put16(ram, ds, 0x5D92, char1[1])
    helper.put16(ram, ds, 0x5D94, char1[0])
    if mode != 0:
        cc, ce = nonzero_pair(seed, 0x4C21)
        helper.put16(ram, char1[0], char1[1] + 0xCC, cc)
        helper.put16(ram, char1[0], char1[1] + 0xCE, ce)
        ctx["char1_cc"], ctx["char1_ce"] = cc, ce
    if mode not in (1, 4):
        cc, ce = nonzero_pair(seed, 0x9D53)
        helper.put16(ram, char2[0], char2[1] + 0xCC, cc)
        helper.put16(ram, char2[0], char2[1] + 0xCE, ce)
        ctx["char2_cc"], ctx["char2_ce"] = cc, ce
    marker = w16(seed, 0x33D1, 0x01CF) & 0xFF or 0xA5
    ram[helper.physical(target1[0], target1[1] + 0x32)] = marker
    ram[helper.physical(target2[0], target2[1] + 0x32)] = (
        marker ^ 0xFF or 0x5A) if mode == 2 else 0
    ram[helper.physical(0, 0x0032)] = (marker ^ 0x3C or 0x3C) if mode == 1 else 0
    ram[helper.physical(ds, 0x6818)] = w16(seed, 0x6A07, 0x01D7) & 0xFF
    return ram, cpu, ctx


def observe_entry(memory, cpu, ctx):
    """Values the built case runs on: entry registers, the return far
    pointer and argument words on the stack, and the seeded structures."""
    vals = {name: getattr(cpu, name) for name, _ in helper.Cpu._fields_}
    vals["ret_ip"] = helper.get16(memory, cpu.ss, cpu.sp)
    vals["ret_cs"] = helper.get16(memory, cpu.ss, cpu.sp + 2)
    for i in range(5):
        vals[f"arg{i}"] = helper.get16(memory, cpu.ss, cpu.sp + 4 + 2 * i)
    vals["char1_off"] = helper.get16(memory, cpu.ds, 0x5D92)
    vals["char1_seg"] = helper.get16(memory, cpu.ds, 0x5D94)
    for key in ("char2", "target1"):
        vals[f"{key}_seg"], vals[f"{key}_off"] = ctx[key]
    for key in ("char1_cc", "char1_ce", "char2_cc", "char2_ce"):
        if key in ctx:
            vals[key] = ctx[key]
    return vals


def run_original(memory, cpu, ctx, label):
    """Run the original bytes; return events, observed values, final RAM and
    registers.  Stub values are read back after the real effect functions."""
    loaded_segment = ctx["loaded_segment"]
    vals = observe_entry(memory, cpu, ctx)
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, helper.RAM_SIZE)
    original.mem_write(0, bytes(memory))
    for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
        original.reg_write(reg, getattr(cpu, name))
    events = []
    reached = [False]
    exit_address = helper.physical(ctx["ret_cs"], ctx["ret_ip"])

    def stub(emu, kind, words, argument_bytes):
        state = helper.Cpu(*(emu.reg_read(reg) & 0xFFFF
                             for reg in helper.REGISTERS))
        snapshot = bytearray(emu.mem_read(0, helper.RAM_SIZE))
        index = len(events)
        events.append((kind, helper.snap(state), frame(snapshot, state, words)))
        if kind == "select":
            select_effect(snapshot, state, ctx, index,
                          sum(e[0] == "select" for e in events) - 1)
        else:
            dispatch_effect(snapshot, state, ctx, index)
        vals[f"stub{index}_ax"] = state.ax
        vals[f"stub{index}_bx"] = state.bx
        vals[f"stub{index}_dx"] = state.dx
        vals[f"stub{index}_flags"] = state.flags
        apply_retf(state, snapshot, argument_bytes)
        emu.mem_write(0, bytes(snapshot))
        for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS):
            emu.reg_write(reg, getattr(state, name))

    def on_code(emu, address, size, user):
        del size, user
        if address == helper.physical(loaded_segment, 0x2E8B):
            stub(emu, "select", 6, 8)
        elif address == helper.physical(OV, 0x0FAC):
            stub(emu, "dispatch", 5, 6)
        elif address == exit_address:
            reached[0] = True
            emu.emu_stop()
        else:
            assert (0xF1086 <= address < 0xF10C1 or
                    0xF101D <= address < 0xF1086), (label, hex(address))

    original.hook_add(UC_HOOK_CODE, on_code)
    original.emu_start(helper.physical(OV, 0x1086), helper.RAM_SIZE, count=400)
    mode = ctx["mode"]
    expected_selects = 0 if mode == 0 else (1 if mode in (1, 4) else 2)
    expected_dispatches = int(mode in (3, 4))
    assert reached[0], label
    assert sum(e[0] == "select" for e in events) == expected_selects
    assert sum(e[0] == "dispatch" for e in events) == expected_dispatches
    final = {name: original.reg_read(reg) & 0xFFFF
             for (name, _), reg in zip(helper.Cpu._fields_, helper.REGISTERS)}
    return events, vals, bytes(original.mem_read(0, helper.RAM_SIZE)), final


def compare(label, model, callback_type, body, selector):
    memory, cpu, ctx = make_case(body, selector, label)
    expected_events, vals, expected_ram, final = run_original(
        memory, cpu, ctx, label)

    ram = (ctypes.c_uint8 * helper.RAM_SIZE).from_buffer_copy(memory)
    actual_events = []

    @callback_type
    def external_select(context, ptr, size, state_ptr):
        del context
        assert size == helper.RAM_SIZE
        state = state_ptr.contents
        index = len(actual_events)
        select_index = sum(e[0] == "select" for e in actual_events)
        actual_events.append(("select", helper.snap(state), frame(ptr, state, 6)))
        select_effect(ptr, state, ctx, index, select_index)
        return 1

    @callback_type
    def external_dispatch(context, ptr, size, state_ptr):
        del context
        assert size == helper.RAM_SIZE
        state = state_ptr.contents
        index = len(actual_events)
        actual_events.append(("dispatch", helper.snap(state), frame(ptr, state, 5)))
        dispatch_effect(ptr, state, ctx, index)
        return 1

    assert model(ram, helper.RAM_SIZE, ctypes.byref(cpu), external_select,
                 external_dispatch, None) == 0
    if bytes(ram) != expected_ram:
        diff = [i for i, (a, b) in enumerate(zip(ram, expected_ram)) if a != b]
        raise AssertionError((label, "RAM", [hex(i) for i in diff[:12]]))
    assert actual_events == expected_events, (label, "events")
    for name, _ in helper.Cpu._fields_:
        actual, expected = getattr(cpu, name), final[name]
        assert actual == expected, (label, name, hex(actual), hex(expected))
    return vals


def all_cases():
    return [(mode, *layout, loaded_segment, variant)
            for loaded_segment in LOADED_SEGMENTS
            for mode in range(MODES)
            for layout in LAYOUTS
            for variant in range(len(VARIANT_XOR))]


def assert_bit_coverage(observed, report=False):
    """Every bit of every observed value varies across the cases, except
    bits named in EXCEPTIONS; unused and over-wide exceptions fail."""
    seen = {}
    for vals in observed:
        for name, value in vals.items():
            info = seen.setdefault(name, {"or": 0, "and": 0xFFFF, "count": 0})
            info["or"] |= value & 0xFFFF
            info["and"] &= value & 0xFFFF
            info["count"] += 1
    used = [0] * len(EXCEPTIONS)
    failures = []
    lines = []
    for name in sorted(seen):
        info = seen[name]
        stuck = ~(info["or"] ^ info["and"]) & 0xFFFF
        explained = 0
        reasons = []
        for index, (pattern, mask, reason) in enumerate(EXCEPTIONS):
            if not fnmatchcase(name, pattern):
                continue
            explained |= mask
            used[index] |= stuck & mask
            if mask & ~stuck:
                failures.append(f"over-wide bit-coverage exception: {pattern} "
                                f"mask=0x{mask:04X} but {name} varies in "
                                f"0x{mask & ~stuck:04X}")
            if stuck & mask:
                reasons.append(f"0x{stuck & mask:04X}: {reason}")
        unexplained = stuck & ~explained
        lines.append(f"  {'OK' if not unexplained else 'FAIL'} {name}: "
                     f"stuck=0x{stuck:04X} seen={info['count']}"
                     + (f"  exc={'; '.join(reasons)}" if reasons else ""))
        if unexplained:
            failures.append(f"bit coverage failure: value={name} "
                            f"stuck_bits=0x{unexplained:04X} (stuck=0x{stuck:04X})")
    for index, (pattern, mask, reason) in enumerate(EXCEPTIONS):
        if not used[index]:
            failures.append(f"unused bit-coverage exception: {pattern} "
                            f"mask=0x{mask:04X} ({reason})")
    if report:
        print(f"1086 ({len(observed)} cases)")
        for line in lines:
            print(line)
    if failures:
        raise AssertionError("\n".join(failures))
    return lines


def build_model(directory):
    library = directory / "u38_1086.so"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
                    "-Werror", "-shared", "-fPIC", "-I", str(ROOT / "include"),
                    str(ROOT / "src/recovered/overlay_u38_handler_1086.c"),
                    str(ROOT / "src/recovered/overlay_u38_target_select_101d.c"),
                    str(ROOT / "src/game/party/select_character_target_by_link_table_flags.c"),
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
    parser.add_argument("--bit-coverage", action="store_true",
                        help="report and assert bit coverage of the built cases "
                             "and stub returns (original bytes only)")
    args = parser.parse_args()
    if args.compile_only:
        with tempfile.TemporaryDirectory(prefix="poolrad-u38-1086-",
                                         dir=os.environ.get("POOLRAD_SCRATCH")) as temp:
            build_model(Path(temp))
        print("CHECKER_BUILD_OK")
        return
    body, selector = source()
    cases = all_cases()
    if args.bit_coverage:
        observed = []
        for label in cases:
            memory, cpu, ctx = make_case(body, selector, label)
            observed.append(run_original(memory, cpu, ctx, label)[1])
        assert_bit_coverage(observed, report=True)
        return
    callback_type = ctypes.CFUNCTYPE(
        ctypes.c_int, ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint8),
        ctypes.c_size_t, ctypes.POINTER(helper.Cpu))
    with tempfile.TemporaryDirectory(prefix="poolrad-u38-1086-",
                                     dir=os.environ.get("POOLRAD_SCRATCH")) as tmp:
        model = build_model(Path(tmp))
        observed = [compare(label, model, callback_type, body, selector)
                    for label in cases]
    assert_bit_coverage(observed)
    print(f"u38:+1086 original-byte full-state parity: {len(cases)} cases")


if __name__ == "__main__":
    main()
