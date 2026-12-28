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


def scripted(ram, initial, model):
    # Inject a roll of one and abort at the next call. No real RNG here.
    memory = (C.c_uint8 * len(ram)).from_buffer_copy(ram)
    cpu = dos.Cpu.from_buffer_copy(initial)
    calls = []

    @dos.CALLBACK
    def outside(ctx, seg, off, data, state):
        c = state.contents
        calls.append((seg, off, c.es, c.di, bytes(c), bytes(memory)))
        if len(calls) > 1:
            return 0
        c.ax = 1
        c.ip = dos.word(memory, c.ss, c.sp)
        c.cs = dos.word(memory, c.ss, c.sp + 2)
        c.sp += 8
        return 1

    status = model(memory, len(ram), C.byref(cpu), outside, None)
    assert status == dos.CALL_ABORT and len(calls) == 2
    return calls, bytes(cpu), bytes(memory)


def callback_crossing(member, model):
    ram, initial, _ = crossing(member)
    result = scripted(ram, initial, model)
    calls = result[0]
    assert calls[0][:4] == (0xb0, 0x48, 0x5000, member)
    expected = (0, 0xa500) if member == 0xfefb else (0xa500, 0)
    assert calls[1][:4] == (0xb0, 0x48, *expected)
    return result


def check_empty(sp):
    # #2466: distinguish the physical saved BP and far return from DOS16
    # byte-offset wrapping. Put the frame at SS=2000, away from live code.
    ram, initial, high = audit.build(code, chain, random.Random(0x4df), members=[],
                                      seed=0x12345678, x=3, y=4, d=2, sp=sp)
    initial.bp = 0x7777
    ram[0x20000:0x20004] = ram[0x30000:0x30004] = bytes([0xa5]) * 4
    ram[0x20000 + sp:0x20004 + sp] = b"\x00\x70\x01\x70"
    name = f"empty SP={sp:04x}"

    def checked(data, size, state, cap, last):
        stop = both(data, size, state, cap, last)
        assert C.cast(last, C.POINTER(C.c_int))[0] == -1
        if sp == 1:
            assert (data[0x20000], data[0x30000]) == (0xa5, 0x77)
        return stop

    cpu = audit.Cpu.from_buffer_copy(initial)
    status, _, _ = audit.compare(name, ram, cpu, high, target, checked, 0)
    assert status == audit.OK and (cpu.bp, cpu.cs, cpu.ip) == (0x7777, 0x7001, 0x7000)
    assert cpu.sp == (sp + 4) & 0xffff

    def empty(model):
        data = (C.c_uint8 * len(ram)).from_buffer_copy(ram)
        state = dos.Cpu.from_buffer_copy(initial)
        reject = dos.CALLBACK(lambda *_: 0)
        assert model(data, len(ram), C.byref(state), reject, None) == dos.OK
        if sp == 1:
            assert (data[0x20000], data[0x30000]) == (0x77, 0xa5)
        if sp == 0xfffe:
            assert state.cs == 0xa5a5
        return bytes(state), bytes(data)

    assert empty(ref) == empty(typed.typed_pick_callbacks), name


def check_stack(sp, stage, mode="busy"):
    # BP=entry SP-2; MEMBER and SAVED start another 5 and 10 bytes below.
    # Two MOVs store each local. A single LES reads it back. Alternate
    # segment bytes just past SS:FFFF never alias the primary record.
    name = f"SP={sp:04x} {stage} {mode}"
    guard = stage == "code"
    link = mode == "link"
    ram, cpu, high = audit.build(
        code, chain, random.Random(0x4df), members=[(0x5000, 0x1234, 255, int(link))],
        seed=0x12345678, x=3, y=4, d=2, ss=0x7000, sp=sp,
        patch=((audit.SITE + 1, 0x49),) if guard else ())
    if mode == "matched":
        # Neutralize the high-byte store split of the offset at FFFF.
        ram[0x70000] = ram[0x80000] = 0x12
    alternate = sp in (5, 6, 10, 11)
    if alternate:
        at = 0x80000 + int(sp in (6, 11))
        ram[at:at + 2] = b"\x00\x52"
    ram[0x53234 + 0x78] = 0 if mode == "skill" else 255
    ram[0x53234 + 0x10c] = 0 if mode == "skill" else 1
    ram[0x53234 + 0x104:0x53234 + 0x108] = bytes([0x77 if link else 0, 0, 0, 0])
    ram[0x12738], ram[0x12741] = 1, 0
    ram[0x60443:0x60445] = b"\x00\xff"

    if stage == "limit" and mode == "busy":
        # Offset-wrapped callback reads the primary member, accepts roll 1
        # and reaches the first mark even when the physical record is busy.
        expected = scripted(ram, cpu, ref)
        assert expected == scripted(ram, cpu, typed.typed_pick_callbacks), name
        first, second = expected[0]
        assert first[:4] == (0xb0, 0x48, 0x5000, 0x1234)
        assert second[:2] == (0, 0x109)

    def checked(data, size, state, cap, last):
        stop = both(data, size, state, cap, last)
        assert C.cast(last, C.POINTER(C.c_int))[0] == (-1 if guard else 0)
        if guard:
            # PUSH AX for 1 then 100, retaining AH from the two-word OR.
            for distance, arg in ((14, 1), (16, 100)):
                at = 0x70000 + ((sp - distance) & 0xffff)
                assert data[at:at + 2] == [arg, 0x52], name
            if sp in (4, 9):
                assert (data[0x70000], data[0x80000]) == (0xa5, 0x50)
        else:
            assert data[0x70000 + ((sp - 8) & 0xffff)] == int(not alternate)
            marks = [4, 0x7f] if stage == "return" and not alternate else [0, 255]
            assert data[0x60443:0x60445] == marks
        return stop

    cap = 64 if stage == "return" else 0
    stop, seen, _ = audit.compare(name, ram, cpu, high, target, checked, cap)
    assert 0x0504 in seen
    if guard:
        assert stop == audit.CODE and cpu.ip == 0x0513
        assert (cpu.es, cpu.di) == (0x5200 if sp in (5, 6) else 0x5000, 0x1234)
        return
    assert {0x0518, 0x0530} <= seen and (0x0521 in seen) == (mode != "skill")
    if stage == "limit":
        assert stop == audit.LIMIT and cpu.ip == 0x04f6
        assert (cpu.ax, cpu.dx) == (0x77 if link else 0, 0)
    else:
        assert stop == audit.OK and (cpu.ax & 255) == int(not alternate)


audit.differential(target, code, chain, both)
for member in (0xfefb, 0xfef9):
    for cap in (0, 64):
        check_crossing(member, cap)
    assert callback_crossing(member, ref) == callback_crossing(member, typed.typed_pick_callbacks)
    print(f"link {member:04x} callback: wrapped member, second roll aborted")

for sp in (0, 1, 2, 0xfffc, 0xfffd, 0xfffe, 0xffff):
    check_empty(sp)
for sp in range(3, 13):
    for stage in ("code", "limit", "return"):
        check_stack(sp, stage)
for sp in (6, 11):
    for stage in ("code", "limit", "return"):
        check_stack(sp, stage, "matched")
for sp in (10, 11):
    check_stack(sp, "limit", "skill")
for sp in (5, 6):
    check_stack(sp, "limit", "link")
for sp in (13, 15):
    check_stack(sp, "code")  # dice argument word starts at FFFF
print("04DF stack: 7 empty + 42 member originals; 17 separate DOS16 callback comparisons")
