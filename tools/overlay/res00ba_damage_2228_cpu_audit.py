#!/usr/bin/env python3
"""Compare the loaded resident damage routine through its outer RETF."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
from struct import pack
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import (
    Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_MEM_READ,
    UC_HOOK_MEM_WRITE, UC_PROT_ALL,
)

from resident_loader_map import unpack
from res0802_selector_094a_cpu_audit import Cpu, REGS, physical, require

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_00BA_2228",)
SOURCES = (
    "src/recovered/resident_00ba_damage_2228_cpu.c",
    "src/recovered/system_runtime_leaves_cpu.c",
)
N = 1 << 20
ENTRY, END = 0x2228, 0x2326
CS, SYSTEM, DS, SS, SP = 0x10BA, 0x1AF8, 0x3000, 0x4000, 0x7E00
APERTURE = slice(0xA0000, 0xB0000)
CASES = (
    # HP, damage, incoming status, mode
    (12, 3, 0, 0), (10, 10, 0, 0), (9, 10, 0, 0), (1, 10, 0, 5),
    (1, 11, 0, 0), (1, 11, 0, 5), (8, 8, 1, 0), (0, 1, 1, 5),
    (12, 0, 0, 5), (12, 3, 6, 0), (12, 3, 4, 0), (12, 3, 5, 0),
)


def pin(data, expected, label):
    require(sha256(data).hexdigest() == expected, label)
    return data


def original_inputs(media):
    exe = pin((media / "START.EXE").read_bytes(),
              "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd", "START.EXE")
    image = pin(bytes(unpack(exe)[0]),
                "a42a57e68d3f7815831821cc9365bb917befda45a58e958544451fc7a878df8e", "expanded image")
    body = pin(image[0x2DC8:0x2EC6],
               "08e4239eab367ea4279eb9884c7e83e670b68108b6360186c08f36b205e6cb10", "2228 body")
    leaf = pin(image[0xBD40:0xBD61],
               "753159dded0f3f45bb0352cb9483a15271d85888b6c1b127f8631879473ec62c", "0DC0 body")
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    ins = list(md.disasm(body, ENTRY))
    require(len(ins) == 80 and ins[-1].mnemonic == "retf" and
            ins[-1].op_str == "6" and ins[-1].address + ins[-1].size == END,
            "80 starts and RETF 6 extent")
    calls = [(i.address, i.op_str) for i in ins if i.mnemonic == "lcall"]
    require(calls == [(0x22D7, "0xaf8, 0xdc0")], "original far call")
    return image[0x2DA8:0x2DC8] + body, leaf, {i.address for i in ins}


def state(cpu):
    return tuple(getattr(cpu, field) for field, _ in Cpu._fields_)


def compare(run, code, leaf, starts, case):
    hp, damage, status, mode = case
    memory = bytearray(bytes(range(256)) * (N // 256))

    def put(seg, off, data):
        at = physical(seg, off)
        memory[at:at + len(data)] = data

    put(CS, 0x2208, code)
    put(CS, 0x22DA, pack("<H", SYSTEM))
    put(SYSTEM, 0x0DC0, leaf)
    put(SS, SP, pack("<5H", 0x00F0, 0x0F00, 0xAB00 | damage, 0x0100, DS))
    put(DS, 0x0208, pack("<HHBBB", 0x0400, DS, status, 0x7F, 2))
    put(DS, 0x021B, bytes([hp]))
    put(DS, 0x49F3, bytes([mode]))
    put(DS, 0x6816, b"\x43")

    initial = Cpu(0xA5C7, 0x1234, 0x4321, 0xEE0C, 0x4422, 0x2030, 0xB142,
                  SP, CS, ENTRY, DS, 0x3800, SS, 0x0ED7)
    candidate = (ct.c_uint8 * N).from_buffer_copy(memory)
    em = Uc(UC_ARCH_X86, UC_MODE_16)
    em.mem_map(0, N + 0x10000, UC_PROT_ALL)
    em.mem_write(0, bytes(memory))
    em.mem_write(N, bytes(memory[:0x10000]))
    for reg, value in zip(REGS, state(initial)):
        em.reg_write(reg, value)
    trace, aperture = [], []

    def code_hook(uc, _loc, _size, _ctx):
        trace.append((uc.reg_read(REGS[8]) & 0xFFFF, uc.reg_read(REGS[9]) & 0xFFFF))

    def aperture_hook(_uc, _access, loc, size, _value, _ctx):
        aperture.append(loc)

    em.hook_add(UC_HOOK_CODE, code_hook)
    em.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, aperture_hook,
                None, APERTURE.start, APERTURE.stop - 1)
    em.emu_start(physical(CS, ENTRY), physical(0x0F00, 0x00F0), count=150)
    returned = tuple(em.reg_read(reg) & 0xFFFF for reg in REGS)
    require(returned[7:10] == (0x7E0A, 0x0F00, 0x00F0), (case, returned, "outer RETF 6"))
    boundary = trace.index((SYSTEM, 0x0DC0))
    require(trace.count((SYSTEM, 0x0DC0)) == 1 and trace[boundary - 1] == (CS, 0x22D7)
            and trace.count((CS, 0x22DC)) == 1 and trace[-1] == (CS, 0x2323),
            (case, "real SYSTEM entry and return"))
    require(not aperture, (case, "original accessed EGA aperture"))
    require(run(candidate, N, ct.byref(initial)) == 0, (case, "C status"))
    require(state(initial) == returned, (case, state(initial), returned))
    require(bytes(candidate) == em.mem_read(0, N), (case, "backing RAM differs"))
    covered = {ip for seg, ip in trace if seg == CS}
    require(covered <= starts, (case, "unexpected original start"))
    edges = {(a, b) for a, b in zip(trace, trace[1:]) if a[0] == CS}
    return covered, edges


def build(tmp):
    strict = ["-std=c11", "-Wall", "-Wextra", "-Wconversion", "-Werror",
              "-pedantic", "-I", str(ROOT / "include")]
    sources = [str(ROOT / source) for source in SOURCES]
    so = tmp / "2228.so"
    subprocess.run(["cc", *strict, "-shared", "-fPIC", "-Wl,--no-undefined", *sources, "-o", str(so)],
                   check=True)
    consumer = tmp / "consumer"
    subprocess.run(["cc", *strict, *sources, "-x", "c", "-", "-o", str(consumer)],
                   text=True, check=True, input=r'''
#include "poolrad/recovered/resident_00ba_damage_2228_cpu.h"
int main(void)
{
    static uint8_t ram[PR_SYSTEM_LEAF_RAM_SIZE];
    pr_system_leaf_cpu cpu = {.sp = 0x8000u, .ip = 0x2228u};
    return pr_res00ba_damage_2228_cpu(ram, sizeof ram, &cpu) != PR_SYSTEM_LEAF_RETURNED
        || cpu.sp != 0x800Au || ram[0x010Cu] != 4u;
}
''')
    subprocess.run([str(consumer)], check=True)
    run = ct.CDLL(str(so)).pr_res00ba_damage_2228_cpu
    run.argtypes = [ct.POINTER(ct.c_uint8), ct.c_size_t, ct.POINTER(Cpu)]
    run.restype = ct.c_int
    return run


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="poolrad-2228-") as directory:
        run = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
            return
        code, leaf, starts = original_inputs(args.media)
        coverage, edges = set(), set()
        for case in CASES:
            seen, taken = compare(run, code, leaf, starts, case)
            coverage.update(seen)
            edges.update(taken)
        require(coverage == starts and len(edges) == 88, ("coverage", len(coverage), len(edges)))
        print(f"AGREE {len(CASES)} cases, {len(coverage)} starts, {len(edges)} target edges, "
              f"{len(CASES)} real SYSTEM entries and outer returns; raw FLAGS/full backing RAM")


if __name__ == "__main__":
    main()
