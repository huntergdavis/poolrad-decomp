#!/usr/bin/env python3
"""Directed flat-RAM loaded-entry differential for resident 0464:0D71."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
from struct import pack_into
import subprocess
import tempfile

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
CASES = (
    (-1, 0, 1, 8, 8), (-1, -1, 1, 8, 8), (0, 0, 0, 8, 4),
    (1, 1, 1, 8, 8), (5, 5, 1, 8, 4), (0, 0, 1, 8, 8),
)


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
    pin(image[0x53B1:0x5AC4], "42a9076df3357a1431eb7f4da2f1f1174614aeb747b56ef8df21f723fc9e2478")
    pin(image[0xC605:0xC628], "1941e7e4eafb9300636ac7ff777605d8ea0b96654893d1198ca3d5f0bfd93972")
    return image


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
    x, y, clip, dst_height, src_height = case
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
    m[physical(DS, 0x5370)] = clip
    m[physical(DS, 0x4A1E)] = mode
    pack_into("<10H", m, physical(SS, SP), 0x00F0, 0x0F00, 0x100, DS, 0x200, ES,
              0, 0, x&0xFFFF, y&0xFFFF)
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
        image = image_bytes(args.media)
        starts, multiply, move = set(), 0, 0
        for case in CASES:
            for mode in range(3):
                covered, mul, mov = compare(fn, image, mode, case)
                starts.update(covered)
                multiply += mul
                move += mov
        require((len(starts), multiply, move) == (552, 12, 192),
                ("directed coverage", len(starts), multiply, move))
        print(f"AGREE {len(CASES)*3} outer returns; {len(starts)} starts; "
              f"{multiply} real LongInt multiply and {move} real Move calls; raw FLAGS/full RAM")


if __name__ == "__main__":
    main()
