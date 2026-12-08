#!/usr/bin/env python3
"""Compare the resident bitmap and mask mirror through RETF 8."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
import subprocess
import tempfile

from resident_loader_map import unpack

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_0464_15C7",)
SOURCES = (
    "resident_0464_mirror_15c7_cpu.c",
    "resident_464_reverse_1484.c",
    "system_string_move_leaves_cpu.c",
    "system_runtime_leaves_cpu.c",
    "memory_bus.c",
    "ega_hw.c",
)
SEGMENT, ENTRY, END = 0x0464, 0x15C7, 0x1951
UNREACHABLE = {0x165B}  # XOR AX,AX; CMP AX,word; JBE always takes the branch.
SIZE = 1 << 20
FIELDS = "ax bx cx dx si di bp sp cs ip ds es ss flags".split()
WRITE_FN = ct.CFUNCTYPE(None, ct.c_void_p, ct.c_uint16, ct.c_uint8)


class Cpu(ct.Structure):
    _fields_ = [(name, ct.c_uint16) for name in FIELDS]


class Bus(ct.Structure):
    _fields_ = [
        ("ram", ct.POINTER(ct.c_uint8)),
        ("ega", ct.c_void_p),
        ("ports", ct.c_void_p),
        ("on_vram_write", WRITE_FN),
        ("ctx", ct.c_void_p),
    ]


class Diagnostic(ct.Structure):
    _fields_ = [("move_calls", ct.c_int), ("move_status", ct.c_int)]


def build(directory):
    library = directory / "mirror.so"
    subprocess.run([
        "cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
        "-O2", "-shared", "-fPIC", "-Wl,--no-undefined", "-I", str(ROOT / "include"),
        *[str(ROOT / "src/recovered" / source) for source in SOURCES],
        "-o", str(library),
    ], check=True)
    mirror = ct.CDLL(str(library)).pr_r0464_mirror_15c7_cpu
    mirror.argtypes = [
        ct.POINTER(Bus), ct.c_size_t, ct.POINTER(Cpu), ct.c_size_t, ct.POINTER(Diagnostic),
    ]
    mirror.restype = ct.c_int
    return mirror


def pinned_image(media):
    raw = (media / "START.EXE").read_bytes()
    assert sha256(raw).hexdigest() == "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
    image = bytes(unpack(raw)[0])
    assert sha256(image[0x5C07:0x5F91]).hexdigest() == "fe2f8cb886b0d49c54e3de46eb0db3aa01fda4a9b42c5cb3d9b39038ad5294f7"
    return image


def physical(segment, offset):
    return ((segment << 4) + (offset & 0xFFFF)) & (SIZE - 1)


def put16(ram, address, value):
    ram[address:address + 2] = value.to_bytes(2, "little")


def fixture(image, mode, auxiliary):
    ram = bytearray(SIZE)
    ram[:len(image)] = image
    cpu = Cpu(cs=0x0464, ip=0x15C7, ds=0x5000, ss=0x6000,
              sp=0x8000, bp=0x1E47, flags=0x0202)
    for index, value in enumerate((0, 0x9000, 0x100, 0x7000, 0x100, 0x7100)):
        put16(ram, physical(cpu.ss, cpu.sp + 2 * index), value)
    ram[physical(cpu.ds, 0x4A1E)] = mode
    for index, mask in enumerate((3, 12, 48, 192, 768, 3072, 12288, 49152)):
        put16(ram, physical(cpu.ds, 0x25E5 + 2 * index), mask)
    for segment in (0x7000, 0x7100):
        address = physical(segment, 0x100)
        for offset, value in (
            (0, 2), (2, 2), (0x11, 0x200),
            (0x13, 0x300 if auxiliary else 0), (0x15, segment if auxiliary else 0),
        ):
            put16(ram, address + offset, value)
    for start in (0x200, 0x300):
        address = physical(0x7100, start)
        ram[address:address + 64] = bytes((29 * i + 0x93 + start // 256) % 256 for i in range(64))
    return ram, cpu


def compare(image, mirror, mode, auxiliary, variant="normal"):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as registers

    ram, cpu = fixture(image, mode, auxiliary)
    if variant in ("null-source", "null-destination"):
        offset = 8 if variant == "null-source" else 4
        address = physical(cpu.ss, cpu.sp + offset)
        ram[address:address + 4] = bytes(4)
    elif variant == "zero-width":
        put16(ram, physical(0x7100, 0x0100), 0)
    register_ids = [
        getattr(registers, "UC_X86_REG_" + ("EFLAGS" if name == "flags" else name.upper()))
        for name in FIELDS
    ]
    original_ram = (ct.c_uint8 * SIZE).from_buffer_copy(ram)
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map_ptr(0, SIZE, 7, ct.addressof(original_ram))
    emu.mem_map_ptr(SIZE, SIZE, 7, ct.addressof(original_ram))
    for name, register in zip(FIELDS, register_ids):
        emu.reg_write(register, getattr(cpu, name))
    visits = []
    parent_starts = set()
    returned = False

    def hook(core, address, _size, _data):
        nonlocal returned
        cs = core.reg_read(registers.UC_X86_REG_CS)
        ip = core.reg_read(registers.UC_X86_REG_IP)
        if (cs, ip) == (0x9000, 0):
            returned = True
            core.emu_stop()
            return
        assert ((cs == 0x0464 and 0x1484 <= ip < 0x1951)
                or (cs == 0x0AF8 and 0x1685 <= ip < 0x16A8)), (hex(cs), hex(ip))
        visits.append((cs, ip))
        if physical(SEGMENT, ENTRY) <= address < physical(SEGMENT, END):
            parent_starts.add(address - (SEGMENT << 4))

    emu.hook_add(UC_HOOK_CODE, hook)
    emu.emu_start(physical(cpu.cs, cpu.ip), 0, count=20000)
    assert returned and visits[-1] == (SEGMENT, 0x194E), (mode, auxiliary, variant, visits[-12:])
    assert emu.reg_read(registers.UC_X86_REG_SP) == 0x800C, (mode, variant, "RETF 8 cleanup")

    model_ram = (ct.c_uint8 * SIZE).from_buffer_copy(ram)
    bus = Bus(model_ram, None, None, WRITE_FN(), None)
    diagnostic = Diagnostic()
    status = mirror(ct.byref(bus), SIZE, ct.byref(cpu), 20000, ct.byref(diagnostic))
    cpu_delta = {}
    for name, register in zip(FIELDS, register_ids):
        expected = emu.reg_read(register) & 0xFFFF
        actual = getattr(cpu, name)
        if expected != actual:
            cpu_delta[name] = (hex(expected), hex(actual))
    mem_delta = next(((hex(i), hex(a), hex(b)) for i, (a, b) in
                      enumerate(zip(original_ram, model_ram)) if a != b), None)
    counts = tuple(visits.count(site) for site in (
        (0x0464, 0x1484), (0x0464, 0x1509), (0x0464, 0x1596), (0x0AF8, 0x1685),
    ))
    assert status == 0 and not cpu_delta and mem_delta is None, (
        mode, auxiliary, variant, status, cpu_delta, mem_delta,
    )
    assert diagnostic.move_calls == counts[-1], (mode, auxiliary, diagnostic.move_calls, counts)
    if variant in ("null-source", "null-destination"):
        assert 0x15DD in parent_starts and 0x15E0 not in parent_starts, variant
    if variant == "zero-width":
        assert (0x1638, 0x175A, 0x18AB)[mode] in parent_starts, (mode, variant)
    if mode == 3:
        assert 0x15FF in parent_starts and not ({0x160E, 0x172C, 0x1880} & parent_starts), variant
    print(f"mode={mode} auxiliary={int(auxiliary)} fixture={variant} "
          f"visits={len(visits)} calls={counts} exact CPU/FLAGS/RAM")
    return (len(visits), counts), parent_starts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    execution = parser.add_mutually_exclusive_group()
    execution.add_argument("--compile-only", action="store_true")
    execution.add_argument("--unicorn", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization so oracle checks execute")
    with tempfile.TemporaryDirectory(prefix="poolrad-15c7-") as directory:
        mirror = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
            return
        from capstone import Cs, CS_ARCH_X86, CS_MODE_16

        image = pinned_image(args.media)
        fixtures = tuple((mode, auxiliary, "normal")
                         for mode in range(3) for auxiliary in (False, True)) + (
            (0, False, "null-source"), (0, False, "null-destination"),
            (3, False, "unsupported-mode"),
            *((mode, False, "zero-width") for mode in range(3)),
        )
        expected = (
            (577, (0, 4, 0, 9)), (1017, (0, 8, 0, 17)),
            (1360, (16, 0, 0, 1)), (1706, (20, 0, 0, 1)),
            (788, (0, 0, 16, 1)), (1364, (0, 0, 32, 1)),
            (10, (0, 0, 0, 0)), (13, (0, 0, 0, 0)), (55, (0, 0, 0, 1)),
            (66, (0, 0, 0, 1)), (74, (0, 0, 0, 1)), (71, (0, 0, 0, 1)),
        )
        results, covered = [], set()
        for mode, auxiliary, variant in fixtures:
            observed, starts = compare(image, mirror, mode, auxiliary, variant)
            results.append(observed)
            covered.update(starts)
        assert tuple(results) == expected, results
        code = image[physical(SEGMENT, ENTRY):physical(SEGMENT, END)]
        decoded = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(code, ENTRY))
        assert len(decoded) == 340 and sum(i.size for i in decoded) == len(code)
        original_starts = {i.address for i in decoded}
        assert UNREACHABLE <= original_starts and covered == original_starts - UNREACHABLE, (
            sorted(original_starts - covered), sorted(covered - original_starts))
        print("AGREE 12 original RETF 8 returns, 339/340 parent starts, "
              "raw outer FLAGS and full RAM")


if __name__ == "__main__":
    main()
