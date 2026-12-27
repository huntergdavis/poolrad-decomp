import ctypes as C
import os
import random
from pathlib import Path
import sys
import gc
from unittest.mock import patch

if not __debug__:
    raise SystemExit("assertions required")
root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tools/overlay"))
out = Path(sys.argv[1]).resolve()
media = Path(os.environ.get("POOLRAD_DOS_DIR", root / "resources/DOS/POOLRAD"))
if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
    raise ValueError("expected resources/DOS/POOLRAD")

sys.path.insert(0, str(root / "tests/recovered"))
import check_dos16_handlers as dos
import u68_movement_flag_04df_cpu_audit as audit

typed = C.CDLL(str(out / "pick.so"))
row = dos.load("OVL_0068_04DF")
ref = dos.build([row], out)[row["id"]]
typed.typed_pick_callbacks.argtypes = ref.argtypes
image, stubs = dos.original(row)
for model in (ref, typed.typed_pick_callbacks):
    reached, stopped = set(), set()
    for n, case in enumerate(row["cases"], 1):
        dos.compare(row, image, stubs, model, n, case, stopped if case["stop"] else reached)
        gc.collect()
    print(model.__name__, len(row["cases"]), "cases; returning starts", len(reached),
          "including stopped", len(reached | stopped), flush=True)

reference = audit.library(out)
typed.typed_pick_cpu.argtypes = reference.argtypes
with patch.object(audit, "ROOT", media.parents[2]), patch.object(audit.dice, "ROOT", media.parents[2]):
    target, code, chain = audit.source()


def both(ram, size, state, cap, last):
    cpu = C.cast(state, C.POINTER(audit.Cpu)).contents
    other = audit.Cpu.from_buffer_copy(cpu)
    memory = (C.c_uint8 * size).from_buffer_copy(ram)
    status = C.c_int(99)
    expected = reference(memory, size, C.byref(other), cap, C.byref(status))
    got = typed.typed_pick_cpu(ram, size, state, cap, last)
    assert got == expected and C.cast(last, C.POINTER(C.c_int))[0] == status.value
    assert bytes(cpu) == bytes(other) and bytes(memory) == bytes(ram)
    return got


def crossing(member):
    # 5000:FEFB puts the offset word at FFFF; FEF9 puts the segment
    # word there. Physical 60000 is its high byte, not 50000. Set the
    # wrong destination up to win a second roll, not merely change AX.
    ram, cpu, high = audit.build(code, chain, random.Random(0x04df),
                                 members=[(0x5000, member, 0, 1)],
                                 seed=0x12345678, x=3, y=4, d=2)
    ram[0x5ffff] = ram[0x60000] = 0
    ram[0x50000] = 0xa5
    if member == 0xfefb:
        ram[0x50001:0x50003] = bytes(2)  # segment starts at offset 0001
    else:
        ram[0x5fffd:0x5ffff] = bytes(2)
    phantom = 0xa500 if member == 0xfefb else 0xa5000
    ram[phantom + 0x78] = 255
    ram[phantom + 0x10c] = 0
    ram[phantom + 0x104:phantom + 0x108] = bytes(4)
    ram[0x12738], ram[0x12741] = 1, 0
    ram[0x60443:0x60445] = b"\x00\xff"
    return ram, cpu, high


def check_crossing(member, cap):
    ram, cpu, high = crossing(member)
    name = f"link {member:04x} cap={cap}"

    def checked(data, size, state, budget, last):
        stop = both(data, size, state, budget, last)
        assert C.cast(last, C.POINTER(C.c_int))[0] == 0
        assert int.from_bytes(data[0x14428:0x1442c], "little") == 0xcb5b9059, name
        assert data[0x60443:0x60445] == [0, 255], name
        return stop

    stop, _, _ = audit.compare(name, ram, cpu, high, target, checked, cap)
    assert stop == (audit.LIMIT if cap == 0 else audit.OK)
    assert cpu.ax == cpu.dx == 0
    print(name, audit.NAMES[stop], "one roll, seed CB5B9059, marks 00/FF")


def callback_crossing(member, model):
    # DOS16 callbacks intentionally wrap the second byte's offset.
    # Fail the first roll and abort on the second; do not run real RNG.
    ram, initial, _ = crossing(member)
    memory = (C.c_uint8 * len(ram)).from_buffer(ram)
    cpu = dos.Cpu.from_buffer_copy(initial)
    calls = []

    @dos.CALLBACK
    def outside(ctx, seg, off, data, state):
        c = state.contents
        calls.append((seg, off, c.es, c.di, bytes(c), bytes(memory)))
        if len(calls) > 1:
            return 0
        c.ax = 1
        c.ip = dos.word(ram, c.ss, c.sp)
        c.cs = dos.word(ram, c.ss, c.sp + 2)
        c.sp += 8
        return 1

    status = model(memory, len(ram), C.byref(cpu), outside, None)
    assert status == dos.CALL_ABORT and len(calls) == 2
    assert calls[0][:4] == (0xb0, 0x48, 0x5000, member)
    expected = (0, 0xa500) if member == 0xfefb else (0xa500, 0)
    assert calls[1][:4] == (0xb0, 0x48, *expected)
    return calls, bytes(cpu), bytes(memory)


audit.differential(target, code, chain, both)
for member in (0xfefb, 0xfef9):
    for cap in (0, 64):
        check_crossing(member, cap)
    assert callback_crossing(member, ref) == callback_crossing(member, typed.typed_pick_callbacks)
    print(f"link {member:04x} callback: wrapped member, second roll aborted")
