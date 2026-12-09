#!/usr/bin/env python3
"""Owner-host differential for the retained resident 0464:02A5 entry frames."""
import argparse
from collections import Counter
import ctypes as ct
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_0464_02A5",)
SOURCES = (
    "resident_0464_postprocess_02a5_cpu.c",
    "resident_464_bitmask_frame.c",
    "resident_464_bitmask.c",
    "system_string_move_leaves_cpu.c",
    "system_runtime_leaves_cpu.c",
    "memory_bus.c",
    "ega_hw.c",
)
CAPTURES = (
    ("02a5-mode0-001.Z6sNNL", "fe3dedecd0a98cef812924e721114c2ed54e851877dbb77a0895ed0756352e48",
     "0a1eaa7b84ff496e21e35c82a594a5d77fed94b06dfb1b9b644b0fcaad97275c"),
    ("02a5-mode1-armed.1MFmak", "4f7cfa2f6c97cdaae22491c61bfb899f4dbcb627d596387b8ccf1bcf4538bb5f",
     "a3a766204eea71e53f5436ebddff386c0b6fd5a769d8b5c1e763caffe79bf9f5"),
    ("02a5-mode2-armed.J39zyN", "fe636c053378e52ccb7eab6c03687f72432de8480f7f31bcd1ba12c0feffbc07",
     "8f8de0a64bc1a68dddb65667976038316af379e3e2a90c2efe6458cc2ae4ae9e"),
)
SIZE = 1 << 20
FIELDS = "ax bx cx dx si di bp sp cs ip ds es ss flags".split()
WRITE_FN = ct.CFUNCTYPE(None, ct.c_void_p, ct.c_uint16, ct.c_uint8)


class Cpu(ct.Structure):
    _fields_ = [(name, ct.c_uint16) for name in FIELDS]


class Bus(ct.Structure):
    _fields_ = [
        ("ram", ct.POINTER(ct.c_uint8)), ("ega", ct.c_void_p),
        ("ports", ct.c_void_p), ("on_vram_write", WRITE_FN), ("ctx", ct.c_void_p),
    ]


class Diagnostic(ct.Structure):
    _fields_ = [("move_calls", ct.c_int), ("move_status", ct.c_int)]


def build(directory):
    library = directory / "02a5.so"
    subprocess.run([
        "cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-O2",
        "-shared", "-fPIC", "-Wl,--no-undefined", "-I", str(ROOT / "include"),
        *[str(ROOT / "src/recovered" / source) for source in SOURCES],
        "-o", str(library),
    ], check=True)
    leaf = ct.CDLL(str(library)).pr_r0464_postprocess_02a5_cpu
    leaf.argtypes = [
        ct.POINTER(Bus), ct.c_size_t, ct.POINTER(Cpu), ct.c_size_t, ct.POINTER(Diagnostic),
    ]
    leaf.restype = ct.c_int
    return leaf


def read_capture(root, index):
    directory, cpu_sha, ram_sha = CAPTURES[index]
    cpu = (root / directory / "checkpoint.json").read_bytes()
    ram = (root / directory / "checkpoint.ram").read_bytes()
    assert sha256(cpu).hexdigest() == cpu_sha and sha256(ram).hexdigest() == ram_sha
    state = json.loads(cpu)["registers"]
    entry = Cpu(*(state.get(name, state.get("e" + name)) for name in FIELDS))
    assert (entry.cs, entry.ip, entry.flags, ram[16 * entry.ds + 0x4A1E]) == (0xC88, 0x2A5, 0x7216, index)
    return ram, entry


def branch_contract(ram):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16

    decoder = Cs(CS_ARCH_X86, CS_MODE_16)
    base = 0x0C88 << 4
    starts, branches, impossible = set(), {}, set()
    for lo, hi, count in ((0x007B, 0x00CF, 37), (0x02A5, 0x08D4, 604)):
        decoded = list(decoder.disasm(ram[base + lo:base + hi], lo))
        assert len(decoded) == count
        assert sum(ins.size for ins in decoded) == hi - lo
        for i, ins in enumerate(decoded):
            starts.add(ins.address)
            if not ins.mnemonic.startswith('j') or ins.mnemonic == 'jmp':
                continue
            fallthrough = ins.address + ins.size
            taken = int(ins.op_str, 16)
            branches[ins.address] = {fallthrough, taken}
            # XOR AX,AX; CMP AX,word; JBE always takes the unsigned branch.
            if (i >= 2 and ins.mnemonic == 'jbe'
                    and (decoded[i-2].mnemonic, decoded[i-2].op_str) == ('xor', 'ax, ax')
                    and decoded[i-1].mnemonic == 'cmp'
                    and decoded[i-1].op_str.startswith('ax, word ptr ')):
                impossible.add(fallthrough)
    assert impossible == {0x0300, 0x031D, 0x0623, 0x0640}
    assert len(starts) == 641 and len(branches) == 41
    assert all(edges <= starts for edges in branches.values())
    return starts - impossible, {ip: edges - impossible for ip, edges in branches.items()}


def compare(leaf, label, ram, entry, starts=None, moves=None, *, null=False, other=False,
            bitmask_sp=None, expect_callee=False, coverage=None, must_reach=()):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as registers

    reg_ids = [getattr(registers, "UC_X86_REG_" + ("EFLAGS" if name == "flags" else name.upper()))
               for name in FIELDS]
    core = Uc(UC_ARCH_X86, UC_MODE_16)
    original = (ct.c_uint8 * SIZE).from_buffer_copy(ram)
    for address in (0, SIZE):
        core.mem_map_ptr(address, SIZE, 7, ct.addressof(original))
    for name, register in zip(FIELDS, reg_ids):
        core.reg_write(register, getattr(entry, name))
    counts = Counter()
    returned = False
    last = None
    bitmask_entries = Counter()
    case_edges = set()

    def hook(emu, _address, _size, _context):
        nonlocal last, returned
        cs = emu.reg_read(registers.UC_X86_REG_CS)
        ip = emu.reg_read(registers.UC_X86_REG_IP)
        if (cs, ip) == (0xC88, 0x289):
            assert last == (0xC88, 0x8D1), last
            returned = True
            emu.emu_stop()
            return
        assert ((cs == 0xC88 and (ip < 0xCF or 0x2A5 <= ip < 0x8D4))
                or (cs == 0x131C and (0xA3F <= ip < 0xA57 or 0x1685 <= ip < 0x16A8))), (cs, ip)
        if coverage is not None and last is not None and last[0] == cs == 0xC88:
            if last[1] in coverage[2]:
                case_edges.add((last[1], ip))
        if bitmask_sp is not None and (cs, ip) == (0xC88, 0):
            bitmask_entries[emu.reg_read(registers.UC_X86_REG_SP)] += 1
        last = cs, ip
        counts[last] += 1

    core.hook_add(UC_HOOK_CODE, hook)
    core.emu_start(16 * entry.cs + entry.ip, 0, count=1000000)
    total = counts.total()
    assert returned and (starts is None or total == starts), (label, last, total)
    assert all(counts[0xC88, ip] for ip in must_reach), (label, must_reach)
    assert counts[0xC88, 0x2B3] == int(null)
    assert counts[0xC88, 0x7B0] == int(other)
    original_moves = counts[0x131C, 0xA3F] + counts[0x131C, 0x1685]
    assert moves is None or original_moves == moves, (label, original_moves)
    if bitmask_sp is not None:
        assert bitmask_sp == entry.sp - 0x3A
        assert bitmask_entries == {bitmask_sp: 248}, (label, bitmask_entries)
        assert core.reg_read(registers.UC_X86_REG_SP) == entry.sp + 0x12
    model = (ct.c_uint8 * SIZE).from_buffer_copy(ram)
    bus = Bus(model, None, None, WRITE_FN(), None)
    diagnostic = Diagnostic()
    status = leaf(ct.byref(bus), SIZE, ct.byref(entry), 1000000, ct.byref(diagnostic))
    if expect_callee:
        assert bitmask_sp is not None and bitmask_sp < 8
        assert (status, entry.cs, entry.ip, entry.sp) == (2, 0x0C88, 0, bitmask_sp)
        assert diagnostic.move_calls == 1
        print(f"{label} excluded: original starts={starts} RETF to 0289, "
              f"model CALLEE at 0C88:0000 SP={bitmask_sp:04X}")
        return
    assert status == 0, (label, status, entry.cs, entry.ip, entry.sp)
    expected = tuple(core.reg_read(register) & 0xFFFF for register in reg_ids)
    actual = tuple(getattr(entry, name) for name in FIELDS)
    assert actual == expected, (label, actual, expected)
    assert bytes(model) == bytes(original), label
    assert diagnostic.move_calls == original_moves
    if coverage is not None:
        seen, edges, _branches = coverage
        seen.update(ip for cs, ip in counts if cs == 0x0C88 and (0x007B <= ip < 0x00CF or 0x02A5 <= ip < 0x08D4))
        edges.update(case_edges)
    print(f"{label} starts={total} Move={original_moves} exact CPU/raw FLAGS/full RAM")


def directed_frames(captures):
    def word(ram, offset):
        return int.from_bytes(ram[offset:offset + 2], 'little')

    def far(ram, offset):
        return (word(ram, offset + 2) * 16 + word(ram, offset)) & (SIZE - 1)

    def fixture(mode):
        original, entry = read_capture(captures, mode)
        ram = bytearray(original)
        frame = (entry.ss << 4) + entry.sp
        return ram, entry, frame, far(ram, frame + 4)

    for mode, exit_ip in enumerate((0x02E4, 0x0607, 0x07C4)):
        ram, entry, _frame, obj = fixture(mode)
        ram[obj + 8] = 0
        yield f'mode-{mode}-zero-plane', ram, entry, (exit_ip,)

    for mode, row_backedge, row_target in ((0, 0x05D3, 0x0325), (1, 0x0790, 0x0648)):
        for aux in (True, False):
            ram, entry, frame, obj = fixture(mode)
            ram[obj:obj + 4] = bytes((2, 0, 2, 0))  # width and height > 1
            ram[obj + 8] = 1
            required = (row_backedge, row_target)
            if aux and mode == 0:
                assert any(ram[obj + 0x13:obj + 0x17])
                ram[frame + 8] = 3
                source = (far(ram, frame + 0x0E) + word(ram, frame + 0x0C)) & (SIZE - 1)
                ram[source:source + 16] = bytes((0x30, 0x03, 0x33, 0)) * 4
                required += (0x03AC,)
            if not aux:
                ram[obj + 0x13:obj + 0x17] = bytes(4)
                required += (0x03C8, 0x04C2, 0x05C4) if mode == 0 else (0x0692, 0x0780)
            yield f'mode-{mode}-multi-row-aux-{int(aux)}', ram, entry, required

    ram, entry, frame, obj = fixture(2)
    ram[obj + 8] = 1
    ram[obj + 0x11:obj + 0x13] = b'\x02\x00'
    assert any(ram[obj + 0x13:obj + 0x17])
    ram[frame + 8] = 3
    source = (far(ram, frame + 0x0E) + word(ram, frame + 0x0C)) & (SIZE - 1)
    ram[source:source + 2] = b'\x33\x30'
    yield 'mode-2-selector-match', ram, entry, (0x084E, 0x0871)

    ram, entry, frame, obj = fixture(2)
    # Isolate synthetic source and object segments. Two 8001h moves wrap the
    # destination payload through the header. Seed the source tail so the copy
    # preserves the geometry and supplies a non-null mask only on plane two.
    source, dest = 0x70000, 0x80000
    header = bytearray(ram[obj:obj + 0x17])
    header[8] = 2
    header[0x11:0x17] = bytes((1, 0x80, 0, 0, 0, 0))
    ram[dest:dest + len(header)] = header
    ram[source:source + 0x10000] = bytes(0x10000)
    header[0x15:0x17] = b'\x00\x90'  # auxiliary pointer 9000:0000
    ram[source + 0x10000 - len(header):source + 0x10000] = header
    ram[frame + 4:frame + 8] = b'\x00\x00\x00\x80'
    ram[frame + 0x0C:frame + 0x12] = b'\x00\x00\x00\x00\x00\x70'
    yield 'mode-2-payload-offset-wrap', ram, entry, (0x0800, 0x0819)


def replay(leaf, captures):
    expected_starts, branches = branch_contract(read_capture(captures, 0)[0])
    seen, edges = set(), set()
    coverage = (seen, edges, branches)
    for mode, (starts, moves) in enumerate(((255458, 2232), (235557, 248), (43338, 31))):
        ram, entry = read_capture(captures, mode)
        assert branch_contract(ram) == (expected_starts, branches)
        compare(leaf, f"mode-{mode}", ram, entry, starts, moves, coverage=coverage)
    for mode, null in ((0, True), (255, True), (3, False), (255, False)):
        ram, entry = read_capture(captures, 2)
        ram = bytearray(ram)
        ram[16 * entry.ds + 0x4A1E] = mode
        if null:
            dest = 16 * entry.ss + entry.sp + 4
            ram[dest:dest + 4] = bytes(4)
        compare(leaf, f"directed-{mode:02x}-null-{int(null)}", ram, entry, 10 if null else 26,
                0, null=null, other=not null, coverage=coverage)
    for sp, starts, excluded in ((0x42, 234352, False), (0x40, 234347, True)):
        ram, entry = read_capture(captures, 1)
        ram = bytearray(ram)
        segment = entry.ss << 4
        original, moved = segment + entry.sp, segment + sp
        # Copy the complete far return and 0Eh of arguments; leave all other RAM unchanged.
        ram[moved:moved + 0x12] = ram[original:original + 0x12]
        entry.sp = sp
        compare(leaf, f"directed-mode1-SP-{sp:04X}", ram, entry, starts, 248,
                bitmask_sp=sp - 0x3A, expect_callee=excluded, coverage=coverage)
    for label, ram, entry, reach in directed_frames(captures):
        compare(leaf, label, ram, entry, coverage=coverage, must_reach=reach)
    expected_edges = {(ip, target) for ip, targets in branches.items() for target in targets}
    assert seen == expected_starts, ('start differences', sorted(seen ^ expected_starts))
    assert edges == expected_edges, ('conditional-edge differences', sorted(edges ^ expected_edges))
    assert len(seen) == 637 and len(edges) == 78
    print(f'coverage {len(seen)}/637 reachable starts; {len(edges)}/78 reachable conditional edges')
    print("ROW_EXECUTED RES_0464_02A5 PASS")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--compile-only", action="store_true")
    action.add_argument("--unicorn", action="store_true")
    parser.add_argument("--captures", type=Path, default=ROOT / "resources/oracle-runs")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization")
    with tempfile.TemporaryDirectory(prefix="poolrad-02a5-") as directory:
        leaf = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        else:
            replay(leaf, args.captures)


if __name__ == "__main__":
    main()
