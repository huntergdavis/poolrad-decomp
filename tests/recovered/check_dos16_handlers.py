#!/usr/bin/env python3
"""Original-byte full-state parity for routines written on src/recovered/dos16.h.

    check_dos16_handlers.py OVL_0038_0775 | RES_00BA_2B5E | all | --compile-only

A case file names the original by "unit" (an overlay unit of GAME.OVR) or by
"segment" (a resident segment of START.EXE, after its loader has expanded it).

Each case fills 1 MiB of RAM and all registers from its seed, changes the bytes
listed in dos16_cases/<ID>.json, and runs the original instructions in Unicorn
and the C from that same state. Outside calls are stubs, the same on both sides:
they set AX, BX, CX, DX, SI, DI, ES and FLAGS from the seed, may change listed
memory, and return as the callee's own RETF does. Compared are the state at
every outside call (14 registers and all RAM) and the state at the end. In a
case with "stop" the C's callback refuses that call; the C must return
CALL_ABORT with the state at the callee's entry. A row passes only if its cases
that run to the end reach every instruction; cases with "stop" do not count. The only
exception is an instruction that dos16_unreachable.json names and
dos16_unreachable.py proves, in the same run, can never run.

AF after a shift is undefined. The library sets it to 1. This checker builds the
C with 0, as Unicorn leaves it, so it says nothing about AF after a shift.
"""
import ctypes
import functools
from hashlib import sha256
import json
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

import dos16_unreachable

CHECKER_ROWS = ("OVL_0017_0000", "OVL_0017_0206", "OVL_001C_0001", "OVL_001C_02E0",
                "OVL_001C_03B4", "OVL_001C_0817", "OVL_001C_0856", "OVL_001C_0951",
                "OVL_001C_0994", "OVL_001C_0BD1", "OVL_001C_0C74", "OVL_001C_0F08",
                "OVL_001C_10D1", "OVL_001C_179B", "OVL_001C_1DB1", "OVL_001C_25CB",
                "OVL_001C_2AA2", "OVL_001C_2AC1", "OVL_001C_2B33", "OVL_001C_2B7E",
                "OVL_001C_2CCF", "OVL_001C_2DD3", "OVL_001C_2E10", "OVL_001C_3171",
                "OVL_001C_31B4", "OVL_001E_0013", "OVL_001E_00BF", "OVL_001E_0249",
                "OVL_001E_02ED", "OVL_001E_0401", "OVL_001E_0751", "OVL_001E_083A",
                "OVL_001E_0928", "OVL_001E_09D7", "OVL_001E_0D09", "OVL_0020_0916",
                "OVL_0020_0B14", "OVL_0020_0C06", "OVL_0020_0D38", "OVL_0020_12E8",
                "OVL_0020_1527", "OVL_0023_0030", "OVL_0023_0361", "OVL_0023_053E",
                "OVL_0025_0511", "OVL_0025_156D", "OVL_0025_1684", "OVL_0025_1788",
                "OVL_0025_20CC", "OVL_002F_01F6", "OVL_002F_0666", "OVL_002F_0880",
                "OVL_002F_0D45", "OVL_002F_0E45", "OVL_002F_0FFF", "OVL_002F_10F6",
                "OVL_0031_000F", "OVL_0031_0203", "OVL_0031_03E4", "OVL_0031_0545",
                "OVL_0031_07F2", "OVL_0031_0FC1", "OVL_0031_10D7", "OVL_0033_1244",
                "OVL_0033_1E31", "OVL_0038_0058", "OVL_0038_017F", "OVL_0038_0233",
                "OVL_0038_070F", "OVL_0038_0775", "OVL_0038_09C0", "OVL_0038_0A65",
                "OVL_0038_0B1B", "OVL_0038_0BCF", "OVL_0038_0C4B", "OVL_0038_0FAC",
                "OVL_0038_10DE", "OVL_0038_1168", "OVL_0038_12FB", "OVL_0038_1399",
                "OVL_0038_1545", "OVL_0038_15EB", "OVL_0038_165D", "OVL_0038_1671",
                "OVL_0038_1685", "OVL_0038_1699", "OVL_0038_16E6", "OVL_0038_170B",
                "OVL_0038_176F", "OVL_0038_18B5", "OVL_0038_19D9", "OVL_0038_1A19",
                "OVL_0038_1A4C", "OVL_0038_1AAA", "OVL_0038_1CAD", "OVL_0038_1E77",
                "OVL_0038_23A4", "OVL_0038_23C2", "OVL_0038_2610", "OVL_0038_2730",
                "OVL_0038_2866", "OVL_0038_28BF", "OVL_0038_2901", "OVL_0038_2C1C",
                "OVL_0038_2EDA", "OVL_0038_2F57", "OVL_0038_317A", "OVL_005E_0000",
                "OVL_005E_0123", "OVL_005E_02F9", "OVL_005E_0627", "OVL_005E_0C6A",
                "OVL_005E_0D23", "OVL_005E_0E82", "OVL_005E_1085", "OVL_005E_116A",
                "OVL_005E_1884", "OVL_005E_1B1E", "OVL_005E_2414", "OVL_005E_26B0",
                "OVL_005E_2998", "OVL_005E_2AA0", "OVL_005E_2C3D", "OVL_005E_3389",
                "OVL_005E_3558", "OVL_005E_37E4", "OVL_005E_39D2", "OVL_005E_3A86",
                "OVL_005E_3B93", "OVL_0068_073B", "OVL_0068_0818", "OVL_0068_0989",
                "OVL_006A_036C", "OVL_006A_04A1", "OVL_006A_05A4", "OVL_006A_077A",
                "OVL_006A_090A", "OVL_006A_0B5B", "OVL_006A_13F1", "OVL_006A_1780",
                "OVL_006A_18E5", "OVL_006A_1A97", "OVL_006A_1C59", "OVL_006A_1E6F",
                "OVL_006C_0161", "OVL_006C_1F37", "OVL_006C_306D", "OVL_006C_33E7",
                "OVL_006C_34DF", "OVL_006C_35BE", "OVL_006F_0010", "OVL_006F_0482",
                "OVL_006F_0AEC", "OVL_006F_1262", "OVL_006F_1D58", "OVL_006F_22D5",
                "OVL_0075_0006", "OVL_0075_02A4", "OVL_0075_06B3", "OVL_0077_0608",
                "OVL_0077_0D70", "OVL_0077_14D0", "OVL_0077_1734", "OVL_0077_1A8A",
                "OVL_0077_1F52", "OVL_0077_2156", "OVL_0077_24A7", "OVL_0077_299C",
                "OVL_007D_03D5", "OVL_007D_0721", "OVL_007D_0871", "OVL_007D_0925",
                "OVL_007D_09E7", "OVL_007D_0B0A", "OVL_007D_0BB2", "OVL_007D_0C9A",
                "OVL_0086_008A", "OVL_0086_08C3", "OVL_0086_0A91", "OVL_0086_0F4F",
                "OVL_0086_100F", "OVL_0086_1040", "OVL_0086_106B", "OVL_0086_10A7",
                "OVL_0086_1190", "OVL_0086_11DD", "OVL_0086_12A5", "OVL_0086_136E",
                "OVL_0086_13D8", "OVL_0086_1439", "OVL_0086_14C7", "OVL_0086_151B",
                "OVL_0086_1658", "OVL_0086_185B", "OVL_0086_190F", "OVL_0086_19C3",
                "OVL_0086_1A8A", "OVL_0086_1F41", "OVL_0086_206F", "OVL_0086_2217",
                "OVL_0086_228A", "OVL_0086_232F", "OVL_0086_2385", "OVL_0086_24D6",
                "OVL_0086_2540", "OVL_0086_266B", "OVL_0086_2764", "OVL_0086_2892",
                "OVL_0086_28BC", "OVL_0086_295B", "OVL_0086_2BB7", "OVL_0086_2C09",
                "OVL_0086_2E02", "OVL_0086_2E4D", "OVL_0086_2EE5", "OVL_0086_2F4D",
                "OVL_0086_2FD0", "OVL_0086_3058", "OVL_0086_328A", "OVL_0086_331A",
                "OVL_009E_0026", "OVL_009E_0160", "OVL_009E_0AE7", "OVL_009E_0C4F",
                "OVL_009E_0CB7", "OVL_009E_0D63", "OVL_009E_0F06", "OVL_009E_0FD2",
                "OVL_009E_100A", "OVL_009E_1041", "OVL_009E_1081", "OVL_009E_1344",
                "OVL_009E_1656", "OVL_009E_175D", "OVL_009E_1869", "OVL_03B0_10D1",
                "OVL_03B0_1140", "OVL_03B4_0000", "OVL_03B4_016D", "OVL_03B6_0207",
                "OVL_03B9_0000", "OVL_03B9_0050", "OVL_03B9_0070", "OVL_03B9_0697",
                "OVL_03BD_0000", "OVL_03BD_0174", "OVL_03BD_05F3", "OVL_03BD_10C7",
                "OVL_03C6_00E3", "OVL_03C6_0105", "OVL_03C6_0127", "OVL_03C6_02D5",
                "OVL_03C6_052B", "OVL_03C6_07D4", "OVL_03C6_0996", "OVL_03C6_0AF8",
                "OVL_03C6_1298", "OVL_03CE_0022", "OVL_03CE_01C8", "OVL_03D2_0004",
                "RES_00BA_0442", "RES_00BA_0767", "RES_00BA_08EF", "RES_00BA_09E3",
                "RES_00BA_10AD", "RES_00BA_1892", "RES_00BA_19DE", "RES_00BA_1FEB",
                "RES_00BA_234A", "RES_00BA_255B", "RES_00BA_272A", "RES_00BA_27D9",
                "RES_00BA_290B", "RES_00BA_2B5E", "RES_00BA_2B88", "RES_00BA_2C48",
                "RES_03F1_0000", "RES_03F1_02E8", "RES_042B_00A4", "RES_0464_0000",
                "RES_0464_007B", "RES_0464_00CF", "RES_0464_00FF", "RES_0464_1509",
                "RES_0464_1596", "RES_0464_2A0D", "RES_0709_0071", "RES_0709_017C",
                "RES_0709_0B66", "RES_0709_0C3F", "RES_0802_0212", "RES_0802_0356",
                "RES_0802_0425", "RES_0899_0122")

ROOT = Path(__file__).resolve().parents[2]
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
OVR_SHA = "872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614"
EXE_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
RAM_SIZE = 1 << 20
CODE_SEG = 0xF000            # where the original body is placed
REGS = ("ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ip", "ds", "es", "ss", "flags")
SCRATCH = ("ax", "bx", "cx", "dx", "si", "di", "es")   # changed by every stub
LAYOUTS = ((0x3000, 0xE000, 0x8000), (0x3000, 0x3000, 0x7000),       # DS, SS, SP
           (0xD123, 0xE000, 0x0006), (0xD123, 0xE000, 0x2106))
FLAG_BITS = 0x0ED5           # CF PF AF ZF SF IF DF OF; TF would single-step
OK, CALL_ABORT = 0, 2


class Cpu(ctypes.Structure):
    _fields_ = [(name, ctypes.c_uint16) for name in REGS]


RAM_PTR = ctypes.POINTER(ctypes.c_uint8)
CALLBACK = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_uint16, ctypes.c_uint16,
                            RAM_PTR, ctypes.POINTER(Cpu))


def linear(seg, off):
    return seg * 16 + (off & 0xFFFF)


def word(ram, seg, off):
    return ram[linear(seg, off)] | ram[linear(seg, off + 1)] << 8


@functools.lru_cache(2)
def random_ram(seed):
    return random.Random(seed).randbytes(RAM_SIZE)


def poke(ram, case, call):
    for when, address, value in case["pokes"]:
        if when == call:
            data = bytes.fromhex(value)
            ram[address:address + len(data)] = data


def load(row):
    data = json.loads((Path(__file__).parent / "dos16_cases" / (row + ".json")).read_text())
    assert data["id"] == row and data["cases"]
    return data


def program(row):
    """The unit or segment that holds the row, its loader's call segment sites, and a unit's stub words."""
    sys.path.insert(0, str(ROOT / "tools/overlay"))
    ovr, exe = (DOS / "GAME.OVR").read_bytes(), (DOS / "START.EXE").read_bytes()
    assert sha256(ovr).hexdigest() == OVR_SHA and sha256(exe).hexdigest() == EXE_SHA
    if "segment" in row:                 # a resident routine: START.EXE as its own loader expands it
        from resident_loader_map import relocations, unpack
        expanded, base = bytes(unpack(exe)[0]), row["segment"] * 16
        assert row["id"] == "RES_%04X_%04X" % (row["segment"], row["start"]) and "unit" not in row
        return expanded[base:base + 0x10000], [s - base for s in relocations(exe, expanded)[0]], None
    from overlay_inventory import find_units, parse_mz
    unit = next(u for u in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr) if u["stub_para"] == row["unit"])
    return ovr[unit["ovr_offset"]:unit["ovr_offset"] + unit["code_size"]], unit["fixups"], unit["entries"]


def never_run(row, entries):
    """The addresses the row's cases need not reach, each proved on the original bytes."""
    if not entries:
        return frozenset()
    code, _, stub_entries = program(row)
    assert stub_entries is not None, (row["id"], "no proof for a resident routine")
    addresses, lines = dos16_unreachable.prove(entries, row["start"], row["end"], row["sha256"], code, stub_entries)
    print("\n".join(lines))
    return addresses


def original(row):
    """The body from GAME.OVR or START.EXE with its call segments loaded, and the stub addresses."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    start, end = row["start"], row["end"]
    code, sites, _ = program(row)
    body = code[start:end]
    assert sha256(body).hexdigest() == row["sha256"]
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, start))
    assert sum(i.size for i in ins) == len(body) and ins[-1].mnemonic == "retf"
    far, near = set(), set()
    for i in ins:                        # the case file must list exactly the calls in the bytes
        if i.mnemonic == "lcall":
            far.add(tuple(int(x, 16) for x in i.op_str.split(", ")))
        elif i.mnemonic == "call":
            near.add((0, int(i.op_str, 16)))
    assert {(c["seg"], c["off"]) for c in row["calls"] if c["far"]} == far
    assert {(c["seg"], c["off"]) for c in row["calls"] if not c["far"]} == near
    assert sorted(site for site, _ in row["fixups"]) == sorted(f for f in sites if start <= f < end)
    loaded = dict(row["fixups"])          # each far call goes where its loaded segment word says
    assert all(c["args"] >= 0 and c["args"] % 2 == 0 for c in row["calls"])
    load_of = {(c["seg"], c["off"]): c["load"] for c in row["calls"] if c["far"]}
    for i in ins:
        if i.mnemonic == "lcall":
            assert loaded[i.address + 3] == load_of[tuple(int(x, 16) for x in i.op_str.split(", "))]
    image = bytearray(body)
    for site, value in row["fixups"]:
        image[site - start:site - start + 2] = value.to_bytes(2, "little")
    stubs = {linear(c["load"] if c["far"] else CODE_SEG, c["off"]): (c["seg"], c["off"], c["args"]) for c in row["calls"]}
    assert len(stubs) == len(row["calls"])
    return bytes(image), stubs


def instruction_starts(row, image):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    return {i.address for i in Cs(CS_ARCH_X86, CS_MODE_16).disasm(image, row["start"])}


def require_coverage(name, instructions, returned, reached, never=frozenset(), stopped=frozenset()):
    """Refuse a row whose cases never run to the end, or miss instructions when they do.

    never holds the proved addresses of never_run(). No case, stopped ones
    included, may run one of them.
    """
    assert returned, (name, "no case runs to the end")
    absent = sorted(never - instructions)
    assert not absent, (name, "listed as never run but not an instruction of the routine", [hex(a) for a in absent])
    ran = sorted(never & (reached | stopped))
    assert not ran, (name, "listed as never run but a case runs it", [hex(a) for a in ran])
    missing = sorted(instructions - never - reached)
    assert not missing, (name, "not reached by a case that runs to the end", [hex(a) for a in missing])


def entry(row, image, case):
    rng = random.Random("e%d" % case["seed"])
    ram = bytearray(random_ram(case["seed"]))
    ds, ss, sp = LAYOUTS[case["layout"]]
    at = linear(CODE_SEG, row["start"])
    ram[at:at + len(image)] = image
    ret_cs, ret_ip = rng.randrange(0x1000, 0xC000), rng.randrange(0x10000)
    for off, value in ((sp, ret_ip), (sp + 2, ret_cs)):
        ram[linear(ss, off)], ram[linear(ss, off + 1)] = value & 0xFF, value >> 8
    regs = {name: rng.randrange(0x10000) for name in REGS}
    regs.update(cs=CODE_SEG, ip=row["start"], ds=ds, ss=ss, sp=sp, flags=rng.randrange(0x10000) & FLAG_BITS | 2)
    poke(ram, case, 0)
    return ram, regs, linear(ret_cs, ret_ip)


def stub(case, number, ram, regs, args):
    """What outside call number (from 1) does to the state."""
    rng = random.Random("c%d.%d" % (case["seed"], number))
    for name in SCRATCH:
        regs[name] = rng.randrange(0x10000)
    regs["ax"] = case["al"].get(str(number), regs["ax"])
    regs["flags"] = rng.randrange(0x10000) & FLAG_BITS | 2
    regs["ip"], regs["cs"] = word(ram, regs["ss"], regs["sp"]), word(ram, regs["ss"], regs["sp"] + 2)
    regs["sp"] = (regs["sp"] + 4 + args) & 0xFFFF
    poke(ram, case, number)


def run_original(row, image, stubs, case, reached):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as x86
    ids = [getattr(x86, "UC_X86_REG_" + ("EFLAGS" if n == "flags" else n.upper())) for n in REGS]
    ram, regs, exit_at = entry(row, image, case)
    low = linear(CODE_SEG, row["start"])
    high = low + len(image)
    assert not low <= exit_at < high and exit_at not in stubs
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, RAM_SIZE)
    emu.mem_write(0, bytes(ram))
    events, done = [], []

    def read():
        return {name: emu.reg_read(i) & 0xFFFF for name, i in zip(REGS, ids)}

    def write(values):
        for name, i in zip(REGS, ids):
            emu.reg_write(i, values[name])

    def on_code(_emu, address, _size, _user):
        if address in stubs:
            seg, off, args = stubs[address]
            state, memory = read(), bytearray(emu.mem_read(0, RAM_SIZE))
            events.append((seg, off, state, bytes(memory)))
            if case["stop"] == len(events):
                done.append("stop")
                emu.emu_stop()
                return
            after = dict(state)
            stub(case, len(events), memory, after, args)
            emu.mem_write(0, bytes(memory))
            write(after)
        elif address == exit_at:
            done.append("return")
            emu.emu_stop()
        else:
            assert low <= address < high, hex(address)
            reached.add(address - (CODE_SEG << 4))

    write(regs)
    emu.hook_add(UC_HOOK_CODE, on_code)
    emu.emu_start(low, RAM_SIZE, count=20000)
    assert done == ["stop" if case["stop"] else "return"], done
    if case["stop"]:
        return events, events[-1][2], events[-1][3]
    memory = bytes(emu.mem_read(0, RAM_SIZE))
    assert memory[low:high] == image, "the case overwrites the code"
    return events, read(), memory


def difference(got_regs, got_ram, want_regs, want_ram):
    out = [(n, hex(got_regs[n]), hex(want_regs[n])) for n in REGS if got_regs[n] != want_regs[n]]
    if got_ram != want_ram:
        out.append(("RAM", [hex(i) for i in range(RAM_SIZE) if got_ram[i] != want_ram[i]][:12]))
    return out


def compare(row, image, stubs, model, number, case, reached):
    events, want_regs, want_ram = run_original(row, image, stubs, case, reached)
    ram, regs, _ = entry(row, image, case)
    memory = (ctypes.c_uint8 * RAM_SIZE).from_buffer(ram)
    state, got = Cpu(**regs), []
    args_of = {(seg, off): args for seg, off, args in stubs.values()}

    @CALLBACK
    def outside(_context, seg, off, _ram, cpu):
        now = {n: getattr(cpu[0], n) for n in REGS}
        got.append((seg, off, now, bytes(memory)))
        k = len(got)
        if case["stop"] == k or k > len(events) or (seg, off) != events[k - 1][:2]:
            return 0
        after = dict(now)
        stub(case, k, ram, after, args_of[(seg, off)])
        for n in REGS:
            setattr(cpu[0], n, after[n])
        return 1

    status = model(memory, RAM_SIZE, ctypes.byref(state), outside, None)
    where = (row["id"], "case", number)
    for k, (mine, theirs) in enumerate(zip(got, events), 1):
        assert mine[:2] == theirs[:2], where + ("call", k, mine[:2], "original", theirs[:2])
        delta = difference(mine[2], mine[3], theirs[2], theirs[3])
        assert not delta, where + ("state at call", k, delta)
    assert len(got) == len(events), where + ("calls", len(got), "original", len(events))
    delta = difference({n: getattr(state, n) for n in REGS}, bytes(memory), want_regs, want_ram)
    assert not delta, where + ("final state", delta)
    assert status == (CALL_ABORT if case["stop"] else OK), where + ("status", status)


def build(rows, folder):
    library = Path(folder) / "dos16_handlers.so"
    command = ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-O1", "-shared", "-fPIC",
               "-DDOS16_SHIFT_AF=0", "-I", str(ROOT / "include"), "-I", str(ROOT / "src/recovered")]
    command += [str(ROOT / row["source"]) for row in rows] + ["-o", str(library)]
    subprocess.run(command, check=True)
    loaded, models = ctypes.CDLL(str(library)), {}
    for row in rows:
        model = models[row["id"]] = getattr(loaded, row["symbol"])
        model.argtypes = [RAM_PTR, ctypes.c_size_t, ctypes.POINTER(Cpu), CALLBACK, ctypes.c_void_p]
        model.restype = ctypes.c_int
    return models


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in CHECKER_ROWS + ("all", "--compile-only"):
        raise SystemExit("usage: check_dos16_handlers.py ROW|all|--compile-only")
    rows = [load(row) for row in (CHECKER_ROWS if sys.argv[1] in ("all", "--compile-only") else sys.argv[1:])]
    listed = dos16_unreachable.load_list(CHECKER_ROWS)
    with tempfile.TemporaryDirectory(prefix="poolrad-dos16-") as folder:
        models = build(rows, folder)
        if sys.argv[1] == "--compile-only":
            print("CHECKER_BUILD_OK")
            return
        for row in rows:
            image, stubs = original(row)
            never = never_run(row, listed.get(row["id"]))
            reached, stopped, returned = set(), set(), 0
            for number, case in enumerate(row["cases"], 1):
                compare(row, image, stubs, models[row["id"]], number, case, stopped if case["stop"] else reached)
                returned += not case["stop"]
            require_coverage(row["id"], instruction_starts(row, image), returned, reached, never, stopped)
            print("%s original-byte full-state parity: %d cases, %d instructions reached%s" % (
                row["id"], len(row["cases"]), len(reached),
                ", %d listed as never run" % len(never) if never else ""))


if __name__ == "__main__":
    main()
