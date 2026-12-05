#!/usr/bin/env python3
"""Compare the archive-selector restore against owner-supplied DOS media."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
from struct import pack
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_PROT_ALL

from overlay_inventory import find_units
from resident_loader_map import unpack, relocations, HEADER_BYTES
from res0802_selector_094a_cpu_audit import Cpu, REGS, FLAG_BITS, START_SHA, OVR_SHA, physical, require

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_0802_095D",)
SOURCE = "src/recovered/resident_0802_selector_restore_095d_cpu.c"
BODY_SHA = "13477f07f12a705a2d81da71b7a8c095ddaa2b0862535095dd2be3a6d3b24d54"
SIZE, ENTRY, END = 1 << 20, 0x095D, 0x0968


def pinned_input(media):
    exe, ovr = (media / "START.EXE").read_bytes(), (media / "GAME.OVR").read_bytes()
    require(sha256(exe).hexdigest() == START_SHA, "START.EXE SHA-256")
    require(sha256(ovr).hexdigest() == OVR_SHA, "GAME.OVR SHA-256")
    image, origin, fill, _ = unpack(exe)
    start, end = 0x897D, 0x8988
    body = bytes(image[start:end])
    require(sha256(body).hexdigest() == BODY_SHA, "expanded body hash")
    require([HEADER_BYTES + n for n in origin[start:end]] == list(range(0x89B4, 0x89BF)),
            "packed body provenance")
    sites, _ = relocations(exe, image)
    require(not any(fill[start:end]) and not set(sites) & set(range(start - 1, end)),
            "body contains loader fill or relocation")
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    instructions = list(md.disasm(body, ENTRY))
    require([i.mnemonic for i in instructions] == ["push", "mov", "mov", "mov", "pop", "retf"]
            and instructions[-1].address + instructions[-1].size == END
            and instructions[-1].op_str == "", "leaf extent and plain far return")
    unit = next(u for u in find_units(exe[HEADER_BYTES:], ovr) if u["stub_para"] == 0x6F)
    base = unit["ovr_offset"]
    for site in (0x0664, 0x23CC):
        call = list(md.disasm(ovr[base+site:base+site+5], site))
        require(len(call) == 1 and call[0].mnemonic == "lcall" and
                call[0].op_str == "0x802, 0x95d" and site+3 in unit["fixups"],
                f"original ingress +{site:04X}")
    return body, {i.address for i in instructions}


def build(directory):
    strict = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
              "-I", str(ROOT / "include")]
    so = directory / "restore.so"
    subprocess.run([*strict, "-shared", "-fPIC", "-Wl,--no-undefined",
                    str(ROOT / SOURCE), "-o", str(so)], check=True)
    consumer = directory / "consumer"
    subprocess.run([*strict, str(ROOT / SOURCE), "-x", "c", "-", "-o", str(consumer)],
                   text=True, check=True, input=r'''
#include "poolrad/recovered/resident_0802_selector_restore_095d_cpu.h"

int main(void)
{
    static uint8_t ram[PR_SYSTEM_LEAF_RAM_SIZE];
    pr_system_leaf_cpu cpu = {.ip = 0x095Du, .sp = 0x8000u, .flags = 0x0603u};

    ram[0x5377u] = 0x5Au;
    return pr_res_0802_selector_restore_095d_cpu(ram, sizeof ram, &cpu)
               != PR_SYSTEM_LEAF_RETURNED ||
           ram[0x5376u] != 0x5Au || cpu.ax != 0x5Au || cpu.flags != 0x0603u;
}
''')
    subprocess.run([str(consumer)], check=True)
    leaf = ct.CDLL(str(so)).pr_res_0802_selector_restore_095d_cpu
    leaf.argtypes = [ct.POINTER(ct.c_uint8), ct.c_size_t, ct.POINTER(Cpu)]
    leaf.restype = ct.c_int
    return leaf


def put(memory, at, data):
    for i, byte in enumerate(data):
        memory[(at+i) & (SIZE-1)] = byte


def state(cpu):
    return tuple(getattr(cpu, name) for name, _ in Cpu._fields_)


def compare(leaf, body, starts, *, value, flags, cs, ds, ss, sp):
    memory = bytearray(SIZE)
    put(memory, physical(cs, ENTRY), body)
    put(memory, physical(ss, sp), pack("<HH", 0x2143, 0x6521))
    memory[physical(ds, 0x5377)] = value
    initial = Cpu(0xA5C7, 0x1234, 0x4321, 0xEE0C, 0x4422, 0x2030,
                  0xB142, sp, cs, ENTRY, ds, 0x3000, ss, flags)
    original = (ct.c_uint8 * SIZE).from_buffer_copy(memory)
    candidate = (ct.c_uint8 * SIZE).from_buffer_copy(memory)
    em = Uc(UC_ARCH_X86, UC_MODE_16)
    em.mem_map_ptr(0, SIZE, UC_PROT_ALL, ct.addressof(original))
    em.mem_map_ptr(SIZE, 0x10000, UC_PROT_ALL, ct.addressof(original))
    for reg, word in zip(REGS, state(initial)):
        em.reg_write(reg, word)
    visited = set()
    returned = []

    def hook(uc, location, _length, _context):
        words = [uc.reg_read(reg) & 0xFFFF for reg in REGS]
        words[9] = (location - (words[8] << 4)) & 0xFFFF
        if words[8] == cs and words[9] in starts:
            visited.add(words[9])
        else:
            returned.append(tuple(words))
            uc.emu_stop()

    em.hook_add(UC_HOOK_CODE, hook)
    em.emu_start((cs << 4) + ENTRY, SIZE + 0x10000, count=7)
    require(visited == starts and len(returned) == 1, "original did not execute all six starts")
    require(leaf(candidate, SIZE, ct.byref(initial)) == 0, "C rejected an admitted frame")
    require(state(initial) == returned[0], f"CPU mismatch for {cs:x}:{ss:x}:{sp:x}")
    require(bytes(candidate) == bytes(original), f"RAM mismatch for {cs:x}:{ss:x}:{sp:x}")


def replay(leaf, body, starts):
    count = 0
    for value in range(256):
        flags = 2 | sum(1 << bit for j, bit in enumerate(FLAG_BITS) if (value + (value << 3)) & (1 << j))
        compare(leaf, body, starts, value=value, flags=flags,
                cs=(0x1802, 0x4802, 0x8802)[value % 3], ds=0x5100, ss=0x3200, sp=0x8000)
        count += 1
    flag_mask = 2 | sum(1 << bit for bit in FLAG_BITS)
    for ds, ss, offsets in (
        (0x5100, 0x5100, range(0x5372, 0x537B)),
        (0xFAC8, 0xFFFF, (2, 3, 6, 7, 8, 9, 0xFFFA, 0xFFFB)),
        (0x5100, 0x3200, (2, 3, 0xFFFA, 0xFFFB)),
    ):
        for sp in offsets:
            for flags, value in ((2, 0), (flag_mask, 0xFF), (0x0ED7, 0x37)):
                compare(leaf, body, starts, value=value, flags=flags,
                        cs=0x4802, ds=ds, ss=ss, sp=sp)
                count += 1
    print(f"{count} exact CPU/FLAGS/full-RAM comparisons, {len(starts)}/6 original starts")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="poolrad-095d-") as directory:
        leaf = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        else:
            replay(leaf, *pinned_input(args.media))


if __name__ == "__main__":
    main()
