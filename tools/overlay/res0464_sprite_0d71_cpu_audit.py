#!/usr/bin/env python3
"""Directed flat-RAM loaded-entry differential for resident 0464:0D71."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
from struct import pack_into
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE

from resident_loader_map import unpack
from res0802_selector_094a_cpu_audit import Cpu, REGS, physical, require

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_0464_0D71",)
SOURCES = (
    "resident_0464_sprite_0d71_cpu", "system_longmul_0a5b_cpu",
    "system_string_move_leaves_cpu", "system_runtime_leaves_cpu",
)
SIZE = 1 << 20
CS, SYSTEM, DS, ES, SS = 0x1464, 0x1AF8, 0x3000, 0x3800, 0x4000
ENTRY, END, SP = 0x0D71, 0x1484, 0x7E00
CALLS = {0x0EC7: 0x0A5B, 0x0ED1: 0x0A5B, 0x1192: 0x1685,
         0x1221: 0x1685, 0x138C: 0x1685, 0x142B: 0x1685}
STOP = physical(0x0F00, 0x00F0)
# Each case has x, y, clip, destination rows, source rows, argument flags,
# mask presence and the optional record/stack setup.
BASE = (
    (-1, 0, 1, 8, 8), (-1, -1, 1, 8, 8), (0, 0, 0, 8, 4),
    (1, 1, 1, 8, 8), (5, 5, 1, 8, 4), (0, 0, 1, 8, 8),
)
OPTIONAL = tuple((x, y, clip, 8, 8, flags, mask, "optional")
                 for x, y, clip in ((0, 0, 0), (0, 0, 1), (-1, 0, 1))
                 for flags, mask in ((1, False), (1, True), (4, False), (5, True)))
EDGES = (
    (0, 0, 1, 8, 8, 0, False, "null-source"),
    (0, 0, 1, 8, 8, 0, False, "null-destination"),
    (0, -9, 1, 8, 8, 0, False, "ordinary"),
    (0, 9, 1, 8, 8, 0, False, "ordinary"),
    (-1, 0, 1, 8, 1, 0, False, "padded"),
    (0, 0, 0, 8, 4, 0, False, "dirty-small"),
    (0, 0, 1, 8, 8, 5, True, "dirty-small"),
)
EXTENT = (
    (0, 0, 0, 8, 4, 0, False, "dirty-large"),
    (0, 0, 1, 8, 8, 5, True, "dirty-large"),
)
CASES = tuple((mode, case) for case in (
    *(base + (0, False, "ordinary") for base in BASE), *OPTIONAL, *EDGES, *EXTENT
) for mode in range(3)) + ((3, (0, 0, 0, 8, 4, 0, False, "ordinary")),)

# The proof note derives the two vertical exclusions. The other two
# follow XOR AX,AX; CMP AX,word; JBE and are impossible unsigned branches.
UNREACHABLE = {0x0E64, 0x0EA8, 0x1121, 0x1315}


class Diagnostic(ct.Structure):
    _fields_ = [("multiply_calls", ct.c_int), ("move_calls", ct.c_int),
                ("move_status", ct.c_int)]


def state(cpu):
    return tuple(getattr(cpu, name) for name, _ in Cpu._fields_)


def pin(data, digest):
    require(sha256(data).hexdigest() == digest, ("input digest", digest))
    return data


def image_bytes(media):
    exe = pin((media / "START.EXE").read_bytes(),
              "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd")
    image = bytes(unpack(exe)[0])
    body = pin(image[0x53B1:0x5AC4], "42a9076df3357a1431eb7f4da2f1f1174614aeb747b56ef8df21f723fc9e2478")
    pin(image[0xC605:0xC628], "1941e7e4eafb9300636ac7ff777605d8ea0b96654893d1198ca3d5f0bfd93972")
    decoded = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    require(len(decoded) == 689 and sum(i.size for i in decoded) == len(body),
            "689 original starts covering the exact body")
    return image, {i.address for i in decoded}


def build(tmp):
    sources = [str(ROOT / "src/recovered" / (s + ".c")) for s in SOURCES]
    so = tmp / "sprite.so"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-O2",
                    "-fPIC", "-shared", "-Wl,--no-undefined", "-I", str(ROOT / "include"),
                    *sources, "-o", str(so)], check=True)
    fn = ct.CDLL(str(so)).pr_r0464_sprite_0d71_cpu
    fn.argtypes = [ct.POINTER(ct.c_uint8), ct.c_size_t, ct.POINTER(Cpu), ct.c_size_t,
                   ct.POINTER(Diagnostic)]
    fn.restype = ct.c_int
    return fn


def compare(fn, image, mode, case):
    x, y, clip, dst_height, src_height, flags, mask, variant = case
    m = bytearray(SIZE)
    m[0x10000:0x10000 + len(image)] = image
    for site, target in CALLS.items():
        require(int.from_bytes(m[physical(CS, site+1):physical(CS, site+3)], "little") == target,
                (site, "far target"))
        pack_into("<H", m, physical(CS, site+3), SYSTEM)
    for off, seg, width, height in ((0x100, DS, 64, dst_height), (0x200, ES, 32, src_height)):
        at = physical(seg, off)
        pack_into("<HH", m, at, width, height)
        pack_into("<H", m, at+0x11, width//8)
        m[at+0x17:at+0x217] = bytes((i*7+mode)&255 for i in range(512))
    save_seg, mask_seg = 0x4100, 0x4300
    pack_into("<HH", m, physical(DS, 0x4A24), 0x300, save_seg)
    if mask:
        pack_into("<HH", m, physical(ES, 0x0213), 0x300, mask_seg)
        at = physical(mask_seg, 0x300)
        m[at:at + 0x400] = bytes((0xA5 ^ (i * 13)) & 255 for i in range(0x400))
    m[physical(DS, 0x5370)] = clip
    m[physical(DS, 0x4A1E)] = mode
    pack_into("<10H", m, physical(SS, SP), 0x00F0, 0x0F00, 0x100, DS, 0x200, ES,
              flags, 0, x&0xFFFF, y&0xFFFF)
    if variant == "null-source":
        pack_into("<HH", m, physical(SS, SP + 8), 0, 0)
    if variant == "null-destination":
        pack_into("<HH", m, physical(SS, SP + 4), 0, 0)
    if variant == "padded":
        pack_into("<H", m, physical(ES, 0x211), 9)
    if variant in ("dirty-small", "dirty-large"):
        extent = 0x40 if variant == "dirty-large" else 0
        for row in range(16):
            m[physical(DS, 0x4A28 + row)] = 1
            pack_into("<H", m, physical(DS, 0x4AD0 + row * 2), 0)
            pack_into("<H", m, physical(DS, 0x4C20 + row * 2), extent)
            pack_into("<H", m, physical(DS, 0x4D70 + row * 2), 1)
    cpu = Cpu(0xA5C7, 0x1234, 0x4321, 0xEE0C, 0x4422, 0x2030, 0xB142,
              SP, CS, ENTRY, DS, ES, SS, 0x0ED7)
    original = Uc(UC_ARCH_X86, UC_MODE_16)
    original.mem_map(0, SIZE + 0x10000)
    original.mem_write(0, bytes(m))
    for reg, value in zip(REGS, state(cpu)):
        original.reg_write(reg, value)
    trace, aperture = [], []
    original.hook_add(UC_HOOK_CODE, lambda _uc, at, *_: trace.append(at))
    original.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE,
                      lambda _uc, _access, at, *_: aperture.append(at), None, 0xA0000, 0xAFFFF)
    original.emu_start(physical(CS, ENTRY), STOP, count=100000)
    want = tuple(original.reg_read(reg)&0xFFFF for reg in REGS)
    require(want[7:10] == (0x7E14, 0x0F00, 0x00F0) and trace[-1] == physical(CS, 0x1481),
            (mode, case, "outer RETF"))
    require(not aperture, (mode, case, "aperture access"))
    ram = (ct.c_uint8 * SIZE).from_buffer_copy(m)
    diag = Diagnostic()
    status = fn(ram, SIZE, ct.byref(cpu), 10000, ct.byref(diag))
    require(status == 0, (mode, case, status, state(cpu)))
    require(state(cpu) == want, (mode, case, "CPU/raw FLAGS", state(cpu), want))
    require(bytes(ram) == original.mem_read(0, SIZE), (mode, case, "full RAM"))
    original_calls = {ip: trace.count(physical(CS, ip)) for ip in CALLS}
    for target, count in ((0x0A5B, diag.multiply_calls), (0x1685, diag.move_calls)):
        require(count == trace.count(physical(SYSTEM, target))
                == sum(n for ip,n in original_calls.items() if CALLS[ip] == target),
                (mode, case, "dependency count", target, count, original_calls))
    print(f"case {mode} {case}: multiply={diag.multiply_calls}, move={diag.move_calls}, FLAGS={cpu.flags:04x}")
    starts = {at - (CS << 4) for at in trace if physical(CS, ENTRY) <= at < physical(CS, END)}
    if variant == "optional" and x == 0:
        background = {0x137D, 0x138C} if mode == 1 else {0x1183, 0x1192}
        masked = {0x13C5, 0x13DA} if mode == 1 else {0x11CB, 0x11E0}
        require((background & starts) == (background if flags & 4 else set()),
                (mode, case, "saved-background path"))
        require((masked & starts) == (masked if flags & 1 and mask else set()),
                (mode, case, "mask path"))
        if flags & 4:
            at = physical(save_seg, 0x300)
            require(bytes(ram[at:at + 0x400]) != m[at:at + 0x400],
                    (mode, case, "saved background must change"))
    if variant == "dirty-large":
        writes = {0x1356, 0x1362} if mode == 1 else {0x115C, 0x1168}
        require(writes <= starts, (mode, case, "dirty extent overwrite"))
    if variant in ("null-source", "null-destination"):
        require(0x0D87 in starts and 0x0D8A not in starts, (case, "null return"))
    if mode == 3:
        require(0x1275 in starts, (case, "unsupported-mode return"))
    return starts, diag.multiply_calls, diag.move_calls


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="poolrad-0d71-") as directory:
        fn = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
            return
        image, original_starts = image_bytes(args.media)
        starts, multiply, move = set(), 0, 0
        for mode, case in CASES:
            covered, mul, mov = compare(fn, image, mode, case)
            starts.update(covered)
            multiply += mul
            move += mov
        require(starts == original_starts - UNREACHABLE and UNREACHABLE <= original_starts,
                ("coverage", sorted(original_starts - starts), sorted(starts - original_starts)))
        require((len(CASES), len(starts), multiply, move) == (82, 685, 42, 1416),
                ("directed coverage", len(CASES), len(starts), multiply, move))
        print(f"AGREE {len(CASES)} outer returns; {len(starts)} starts; "
              f"{multiply} real LongInt multiply and {move} real Move calls; raw FLAGS/full RAM")


if __name__ == "__main__":
    main()
