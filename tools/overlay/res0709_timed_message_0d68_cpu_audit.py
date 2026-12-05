#!/usr/bin/env python3
"""Compare the original timed-message caller and its real recovered composition."""

import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
import subprocess
import tempfile

CHECKER_ROWS = ("RES_0709_0D68",)
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "resident_0709_timed_message_0d68_cpu.c",
    "resident_0709_printer_0626_cpu.c",
    "resident_0709_space_05eb_cpu.c",
    "resident_0709_glyph_01df_cpu.c",
    "system_strstore_fullstate_0b25.c",
    "system_runtime_leaves_cpu.c",
    "resident_0709_delay_wrapper_0dbe_cpu.c",
    "resident_a40_delay_029c_cpu.c",
    "memory_bus.c",
    "ega_hw.c",
)
SIZE = 1 << 20
CS, DS, SS, SYS, CRT = 0x8800, 0x5000, 0x2000, 0x6000, 0x0A40
START_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
# Original segment, entry, end, fixture segment and body hash.
SPANS = (
    (0x0709, 0x0D68, 0x0DBE, CS, "71f6cb1365940a88acaf2cd986d4a09918c14871a4d52a44a11fcc7f5d53030b"),
    (0x0709, 0x05EB, 0x0626, CS, "a41af7187ac3e0bf5a09311bad9fae220c498f0f9aad9492438661381d4b1171"),
    (0x0709, 0x0626, 0x06A7, CS, "b9cd1d6249e9f10945fcf39c09ae313ba672693230d20b29d342bc04bd9894ed"),
    (0x0709, 0x01DF, 0x05EB, CS, "a9d1c72241b6810c3e0995b03cca98edc56cb76734e948333e360d82ef7e1840"),
    (0x0709, 0x0DBE, 0x0DD3, CS, "a7b0396a671f47e30f7123716ac21bce6271d5508b6f4acbe9e7fad20aae861d"),
    (0x0AF8, 0x0B25, 0x0B49, SYS, "009955722e8f73d0a0f7076aa418d141f642c5a729b2a58dfa7a7a3922989118"),
    (0x0AF8, 0x182A, 0x183D, SYS, "738c9a82c7faab6335f0952cc5d989d273cb85828a0735f34966220f370d012c"),
    (CRT, 0x029C, 0x02C9, CRT, "d493452e23ca3a0e81d53c6c6e31171d56f543409f3881247d729c5e394e29cb"),
)
CASES = (
    ("default", b"AbZ", 1, False, 2822, 5312),
    ("empty", b"", 1, False, 2720, 5120),
    ("truncate", b"A" * 45, 1, False, 4080, 7680),
    ("zero-delay", b"AbZ", 0, False, 2822, 5312),
    ("bad-store", b"AbZ", 1, True, 0, 0),
)


class Cpu(ct.Structure):
    _fields_ = [(name, ct.c_uint16) for name in "ax bx cx dx si di bp sp cs ip ds es ss flags".split()]


OUT = ct.CFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_uint16, ct.c_uint16, ct.c_uint,
                    ct.c_uint16, ct.c_uint16)
IN = ct.CFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_uint16, ct.c_uint, ct.c_uint16,
                   ct.c_uint16, ct.POINTER(ct.c_uint16))
WRITE = ct.CFUNCTYPE(None, ct.c_void_p, ct.c_uint16, ct.c_uint8)


class Ports(ct.Structure):
    _fields_ = [("ctx", ct.c_void_p), ("out", OUT), ("in_", IN)]


class Ega(ct.Structure):
    _fields_ = [
        ("plane", (ct.c_uint8 * 65536) * 4), ("latch", ct.c_uint8 * 4),
        ("seq_index", ct.c_uint8), ("seq", ct.c_uint8 * 5),
        ("gc_index", ct.c_uint8), ("gc", ct.c_uint8 * 9),
    ]


class Bus(ct.Structure):
    _fields_ = [
        ("ram", ct.POINTER(ct.c_uint8)), ("ega", ct.POINTER(Ega)),
        ("ports", ct.POINTER(Ports)), ("on_vram_write", WRITE), ("ctx", ct.c_void_p),
    ]


def physical(segment, offset):
    return ((segment << 4) + offset) & (SIZE - 1)


def put_word(memory, segment, offset, value):
    at = physical(segment, offset)
    memory[at:at + 2] = value.to_bytes(2, "little")


def original_spans(media):
    from resident_loader_map import unpack

    exe = (media / "START.EXE").read_bytes()
    assert len(exe) == 65231 and sha256(exe).hexdigest() == START_SHA
    image = bytes(unpack(exe)[0])
    for segment, start, end, fixture_segment, digest in SPANS:
        body = image[physical(segment, start):physical(segment, end)]
        assert sha256(body).hexdigest() == digest, (segment, start, end)
        yield physical(fixture_segment, start), body


def fixture(spans, text, factor, malformed):
    memory = bytearray([0xA5]) * SIZE
    for at, body in spans:
        memory[at:at + len(body)] = body
    for offset in (0x020A, 0x063F, 0x0D7F):
        put_word(memory, CS, offset, SYS)
    if malformed:
        memory[physical(CS, 0x0D7C)] = 0x90
    memory[physical(DS, 0x49E2)] = factor
    put_word(memory, DS, 0x84FC, 1)
    memory[0x400] = 0xF8
    memory[physical(DS, 0x4A1E)] = 1
    for offset, value in ((0x4A16, 0xA000), (0x4A18, 0xA200), (0x5E20, 0x1000), (0x5E22, 0x7000)):
        put_word(memory, DS, offset, value)
    at = physical(DS, 0x25C9)
    memory[at:at + 4] = bytes((1, 2, 4, 8))
    for index, value in enumerate((0, 0x5555, 0xAAAA, 0xFFFF)):
        put_word(memory, DS, 0x25CD + 2 * index, value)
    for index in range(256):
        memory[physical(DS, 0x25D5 + index)] = index % 4
    for index in range(8):
        put_word(memory, DS, 0x25E5 + 2 * index, 0xC000 >> (2 * index))
    for index in range(2048):
        memory[physical(0x7000, 0x1000 + index)] = ((index * 37 + (index >> 3) * 13) ^ 0xA6) & 255
    at = physical(0x4000, 0x0800)
    memory[at:at + len(text) + 1] = bytes([len(text)]) + text
    for index, value in enumerate((0x7000, 0x9001, 14, 0x0800, 0x4000, 0xA502, 0xA503, 0xA5A5)):
        put_word(memory, SS, 0x8000 + 2 * index, value)
    cpu = Cpu(0x1234, 0x3456, 0x5678, 0x789A, 0x9ABC, 0xBCDE, 0x7777, 0x8000,
              CS, 0x0D68, DS, 0x1111, SS, 0x08D7 if malformed else 2)
    return memory, cpu


def library(directory):
    output = directory / "message.so"
    subprocess.run(
        ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-O2", "-fPIC",
         "-shared", "-I", str(ROOT / "include"),
         *[str(ROOT / "src/recovered" / source) for source in SOURCES], "-o", str(output)],
        check=True,
    )
    lib = ct.CDLL(str(output))
    lib.pr_ega_reset.argtypes = [ct.POINTER(Ega)]
    lib.pr_ega_reset.restype = None
    fn = lib.pr_r0709_timed_message_0d68_cpu
    fn.argtypes = [ct.POINTER(Bus), ct.c_size_t, ct.POINTER(Cpu),
                   ct.c_size_t, ct.c_uint64, ct.c_void_p]
    fn.restype = ct.c_int
    return lib


def original(memory, cpu, malformed):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INSN, UC_HOOK_MEM_WRITE, UC_HOOK_INTR
    from unicorn import x86_const as x86

    registers = tuple(getattr(x86, "UC_X86_REG_" + ("EFLAGS" if n == "flags" else n.upper()))
                      for n, _ in Cpu._fields_)
    vm = Uc(UC_ARCH_X86, UC_MODE_16)
    ram = (ct.c_uint8 * SIZE).from_buffer_copy(memory)
    vm.mem_map_ptr(0, SIZE, 7, ct.addressof(ram))
    vm.mem_map_ptr(SIZE, SIZE, 7, ct.addressof(ram))
    for (name, _), register in zip(Cpu._fields_, registers):
        vm.reg_write(register, getattr(cpu, name))
    ports, writes, calls = [], [], []
    starts = set()
    stop = None

    def code(emulator, address, size, data):
        nonlocal stop
        cs, ip = (emulator.reg_read(r) for r in (x86.UC_X86_REG_CS, x86.UC_X86_REG_IP))
        if (cs, ip) == (0x9001, 0x7000) or (malformed and (cs, ip) == (CS, 0x0D7C)):
            stop = "code" if malformed and (cs, ip) == (CS, 0x0D7C) else "return"
            emulator.emu_stop()
            return
        if cs == CS and 0x0D68 <= ip < 0x0DBE:
            starts.add(ip)
        if (cs == CS and ip in (0x0D7C, 0x0D8E, 0x0DA1, 0x0DA5, 0x0DB5)) or (cs, ip) == (CRT, 0x029C):
            calls.append((cs, ip))

    def out(emulator, port, size, value, data):
        ports.append((port, size, value))

    def write(emulator, access, address, size, value, data):
        writes.append((address, size, value))

    def interrupt(emulator, number, data):
        nonlocal stop
        stop = f"interrupt {number}"
        emulator.emu_stop()

    vm.hook_add(UC_HOOK_CODE, code)
    vm.hook_add(UC_HOOK_INSN, out, None, 1, 0, x86.UC_X86_INS_OUT)
    vm.hook_add(UC_HOOK_MEM_WRITE, write, begin=0xA0000, end=0xAFFFF)
    vm.hook_add(UC_HOOK_INTR, interrupt)
    vm.emu_start(physical(CS, 0x0D68), 0, count=400000)
    assert stop == ("code" if malformed else "return"), (stop, calls)
    if not malformed:
        assert calls == [(CS, 0x0D7C), (CS, 0x0D8E), (CS, 0x0DA1),
                         (CS, 0x0DA5), (CRT, 0x029C), (CS, 0x0DB5)]
        assert len(starts) == 48
    state = [vm.reg_read(r) & 65535 for r in registers]
    return state, bytes(ram), ports, writes


def recovered(lib, memory, cpu, malformed):
    ram = (ct.c_uint8 * SIZE).from_buffer_copy(memory)
    ega = Ega()
    lib.pr_ega_reset(ct.byref(ega))
    for index, plane in enumerate(ega.plane):
        ct.memset(ct.addressof(plane), 0x31 + index * 0x27, 65536)
    ports, writes = [], []

    @OUT
    def out(ctx, port, value, size, cs, ip):
        ports.append((port, size, value))
        return 0

    @WRITE
    def write(ctx, offset, value):
        writes.append((0xA0000 + offset, 1, value))

    env = Ports(None, out, IN())
    bus = Bus(ram, ct.pointer(ega), ct.pointer(env), write, None)
    status = lib.pr_r0709_timed_message_0d68_cpu(ct.byref(bus), SIZE, ct.byref(cpu), 65536, 65536, None)
    assert status == (2 if malformed else 0), (status, cpu.cs, cpu.ip, cpu.sp)
    return [getattr(cpu, name) for name, _ in Cpu._fields_], bytes(ram), ports, writes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization")
    with tempfile.TemporaryDirectory(prefix="poolrad-0d68-") as directory:
        lib = library(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
            return
        spans = list(original_spans(args.media))
        for name, text, factor, malformed, outs, operands in CASES:
            memory, cpu = fixture(spans, text, factor, malformed)
            a, aram, ap, aw = original(memory, cpu, malformed)
            b, bram, bp, bw = recovered(lib, memory, cpu, malformed)
            assert a == b, (name, a, b)
            assert aram[:0xA0000] == bram[:0xA0000] and aram[0xB0000:] == bram[0xB0000:], name
            assert ap == bp and len(ap) == outs, (name, len(ap), len(bp))
            assert aw == bw and len(aw) == operands, (name, len(aw), len(bw))
            print(f"PASS {name}: CPU14, ordinary RAM, {outs} OUTs, {operands} EGA operands")
        print("5 exact cases, 4 composed returns, 48 starts, 12444 OUTs, 23424 EGA operands")


if __name__ == "__main__":
    main()
