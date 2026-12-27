import ctypes as C
import os
from pathlib import Path
import sys
import hashlib
import struct

if not __debug__:
    raise SystemExit("assertions required")
root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tools/overlay"))
out = Path(sys.argv[1]).resolve()
media = Path(os.environ.get("POOLRAD_DOS_DIR", root / "resources/DOS/POOLRAD"))
if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
    raise ValueError("expected resources/DOS/POOLRAD")

from u86_procvars_3413_audit import Cpu, SIZE, OVR_SHA, REGISTERS, physical
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16

image = (media / "GAME.OVR").read_bytes()
assert hashlib.sha256(image).hexdigest() == OVR_SHA
fn = C.CDLL(str(out / "knock.so")).knock_cpu
fn.argtypes = [C.POINTER(C.c_uint8), C.c_size_t, C.POINTER(Cpu), C.c_bool]


def probe(nodes):
    ram = bytearray([0xa5]) * SIZE
    cs, ds, ss = 0x6000, 0x3000, 0xe000
    ram[0x605ab:0x6068d] = image[0x166cb + 0x5ab:0x166cb + 0x68d]
    struct.pack_into("<HH", ram, 0xe8000, 0x100, 0x8000)
    for i, address in enumerate([0x35d96] + [physical(s, (o + 0x104) & 65535) for o, s, _ in nodes]):
        offset, segment, hits = nodes[i] if i < len(nodes) else (0, 0, ())
        struct.pack_into("<HH", ram, address, offset, segment)
        for slot in hits:
            ram[physical(segment, (offset + 0x17 + slot) & 65535)] = 0x1f
    initial = Cpu(0x375a, 2, 3, 4, 5, 6, 0xa505, 0x8000, cs, 0x648, ds, 7, ss, 0x602)
    u = Uc(UC_ARCH_X86, UC_MODE_16)
    u.mem_map(0, SIZE)
    u.mem_write(0, bytes(ram))
    for (field, _), reg in zip(Cpu._fields_, REGISTERS):
        u.reg_write(reg, getattr(initial, field))
    u.emu_start(0x60648, 0x80100, count=5000)
    assert len(REGISTERS) == len(Cpu._fields_) == 14
    expected = u.mem_read(0, SIZE)
    for typed in (False, True):
        memory = (C.c_uint8 * SIZE).from_buffer_copy(ram)
        cpu = Cpu.from_buffer_copy(initial)
        assert fn(memory, SIZE, C.byref(cpu), typed) == 0
        for (field, _), reg in zip(Cpu._fields_, REGISTERS):
            assert getattr(cpu, field) == u.reg_read(reg) & 65535, (nodes, field)
        assert bytes(memory) == expected, (nodes, "RAM")


first = (0x100, 0x1111, ())
second = (0x200, 0x2222, ())
cases = [[], [(0x100, 0x1111, (0, 1))], [first, (0x200, 0x2222, (20,))],
         [first, second], [(0, 0x1111, (3,))], [(0xffe9, 0x1111, (0,))]]
for slot in range(21):
    cases.append([first, (0xfff8, 0x2222, (slot,))])
for nodes in cases:
    probe(nodes)
print("0648 directed originals:", len(cases), "all 14 CPU words, 1 MiB RAM")
