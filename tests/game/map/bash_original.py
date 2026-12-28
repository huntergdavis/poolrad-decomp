import ctypes as C
import gc
import os
from pathlib import Path
import random
import sys
from unittest.mock import patch

from map_events import check, put, dos
sys.path.insert(0, str(dos.ROOT / "tools/overlay"))
import u68_roll_gate_0294_cpu_audit as audit


def bash(kind=0x13, off=0x100, sp=0x8000, stop=None):
    case = dict(seed=0x294, layout=0, layout_tuple=(0x3000, 0xe000, sp), stop=stop,
                al={"1": 0xb403, "2": 0xc001}, pokes=[])
    put(case, 0x35d96, 0x50000000 | off, 4)
    put(case, 0x36aad, 0x020504, 3)
    put(case, 0x50000 + off + 0x10, kind)
    put(case, 0x50000 + off + 0x16, 0x60)
    for delta in (0x104, 0x106):
        put(case, 0x50000 + ((off + delta) & 0xffff), 0, 2)
    return case


def cases():
    live = bash()
    put(live, 0x36aad, 0xff807f, 3, 3)
    put(live, 0x32736 + 255, 0x7f, when=3)
    put(live, 0x3273f + 255, 0x80, when=3)
    put(live, 0xe7ff8, 0x9b, when=4)
    yield "late party, full facing and result", live, False
    # Change selection after field, then redirect traversal after a failed roll.
    redirect = bash(0)
    put(redirect, 0xe7ff4, 0x50000300, 4, 1)
    put(redirect, 0x50310, 0x12)
    put(redirect, 0x50316, 0x63)
    redirect["al"].update({"2": 0, "3": 3})
    put(redirect, 0xe7ff9, 0x50000500, 4, 2)
    put(redirect, 0x50604, 0x50000700, 4)
    put(redirect, 0x50710, 0x19)
    put(redirect, 0x50804, 0, 4)
    yield "live selected vs cursor", redirect, False
    for k in range(1, 5):
        yield f"abort {k}", bash(stop=k), False
    for off in (0xfefb, 0xfef9):
        case = bash(0, off)
        put(case, 0x50000, 0xa5)
        put(case, 0x60000, 0)
        phantom = 0xa500 if off == 0xfefb else 0xa5000
        put(case, phantom + 0x10, 0x19)
        put(case, phantom + 0x104, 0, 4)
        case["al"]["2"] = 3
        yield f"link word {off:04x}", case, True
    # Stop at the field request (cursor LES) or first roll (selection
    # LES). These are scripted calls, not the composed CPU stack profile.
    for sp in range(3, 13):
        case = bash(sp=sp, stop=1 if sp < 8 else 2)
        if sp in (5, 6, 10, 11):
            put(case, 0xf0000 + int(sp in (6, 11)), 0x5200, 2)
        put(case, 0x52110, 0x13)  # alternate selection also requests a roll
        yield f"stack pointer SP={sp:04x}", case, sp not in (3, 7, 8, 12)
    yield "even stack wrap", bash(sp=0), False
    yield "saved BP crosses", bash(sp=1), True
    for sp in range(0xfffc, 0x10000):
        yield f"RETF {sp:04x}", bash(sp=sp), sp != 0xfffc


def composed():
    out = Path(sys.argv[1])
    ref = audit.library(out)
    typed = C.CDLL(str(out / "bash_bus.so")).typed_bash_cpu
    typed.argtypes = ref.argtypes
    media = Path(os.environ.get("POOLRAD_DOS_DIR", dos.ROOT / "resources/DOS/POOLRAD"))
    if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
        raise ValueError("expected resources/DOS/POOLRAD")
    with patch.object(audit, "ROOT", media.parents[2]), patch.object(audit.dice, "ROOT", media.parents[2]):
        bodies, decoded, _ = audit.source()

    def both(data, size, state, cap, dice, report):
        cpu = C.cast(state, C.POINTER(audit.Cpu)).contents
        other = audit.Cpu.from_buffer_copy(cpu)
        memory = (C.c_uint8 * size).from_buffer_copy(data)
        diag = audit.Diagnostic()
        expected = ref(memory, size, C.byref(other), cap, dice, C.byref(diag))
        got = typed(data, size, state, cap, dice, report)
        observed = C.cast(report, C.POINTER(audit.Diagnostic)).contents
        assert (got, observed.callee, observed.status) == (expected, diag.callee, diag.status)
        assert bytes(cpu) == bytes(other) and bytes(memory) == bytes(data)
        return got

    # Bound the lifetimes of per-emulator hooks on long serial runs.
    original = audit.compare

    def compared(name, *args, **kwargs):
        try:
            return original(name, *args, **kwargs)
        except AssertionError as exc:
            raise AssertionError(name) from exc
        finally:
            gc.collect()

    with patch.object(audit, "compare", compared):
        result = audit.differential(bodies, decoded, both)
    assert result["cases"] == 1662 and result["caller_starts"] == 247
    for off in (0xfefb, 0xfef9):
        for cap in (0, 8):
            ram, cpu = audit.build(bodies, random.Random(off), members=[(0x5000, off, 0x19, 0)])
            # Two separately addressed words; wrong high byte changes AX/DX
            # on the post-hit budget stop. The second word may start at 1.
            for delta in (0x104, 0x106):
                p = 0x50000 + ((off + delta) & 0xffff)
                ram[p:p + 2] = bytes(2)
            ram[0x50000] = 0xa5
            code, _, _, _, _ = compared(f"link {off:04x}/{cap}", (ram, cpu), bodies, decoded, both, cap)
            assert code == (5 if cap == 0 else 0)
    # #2439's saved-BP mechanism, this time inside 0294. The 0350 BP
    # is 7FE8; nested 047B saves it at 7FDA, before the low nibble read.
    # Cap zero stops after the hit decision, before any 0109 writes.
    for at, hit in (((0x2000, 0x7fda), 1), ((0x6000, 0x100), 0)):
        ram, cpu = audit.build(bodies, random.Random(123), x=0, y=0, d=2, field=3,
                               map_at=at, members=[(0x5000, 0x100, 0x19, 0)])
        selected = at[0] * 16 + at[1]
        ram[selected] = 0

        def overlap(data, *args):
            code = both(data, *args)
            assert data[selected] == (0xe8 if hit else 0)
            assert data[0x27ff8] == hit
            return code

        code, _, _, _, _ = compared(f"saved BP {at}", (ram, cpu), bodies, decoded, overlap, 0)
        assert code == 5
    print("0294 composed: four post-hit link crossings, saved-BP overlap and disjoint control")


if __name__ == "__main__":
    check("bash", "0068_0294", cases)
    composed()
