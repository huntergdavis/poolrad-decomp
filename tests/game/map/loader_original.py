import ctypes as C
from pathlib import Path
import sys
from unittest.mock import patch

from map_events import check, dos, frame_entry, put, trace


def loader(size=0x402, sp=0x8000, stop=None, window=0x100):
    case = dict(seed=0x10c7, layout=0, layout_tuple=(0x3000, 0x3000, sp),
                stop=stop, al={"9": 0xab57}, pokes=[])
    bp = (sp - 2) & 0xffff

    def local(distance, value, width, when):
        put(case, 0x30000 + ((bp - distance) & 0xffff), value, width, when)

    local(-6, 0x56, 1, 4)
    local(2, size, 2, 5)
    local(6, 0x4200ffff, 4, 5)
    put(case, 0x36a5c, 0x5100fffc, 4, 5)
    first = 6 if size == 0x402 else 12
    local(8, 0xff7f, 2, first)
    local(6, 0x4900a123, 4, first + 1)
    put(case, 0x36a5c, 0x5300fe56, 4, first + 2)
    local(2, 0xdead, 2, first + 3)
    local(-6, 0xf8, 1, first + 4)
    put(case, 0x349d2, 0x50000000 | window, 4, first + 4)
    put(case, 0x50000, 0xa5)
    put(case, 0x60000, 0x5a)
    return case


def cases():
    yield "scripted quit returns", loader(0), False
    yield "quit refuses", loader(0x401, stop=11), False
    yield "live offsets, pointers, size and ID", loader(), False
    for call in range(6, 11):
        yield f"stop valid path {call}", loader(stop=call), False
    yield "source push over destination pointer", loader(sp=0x6a5c + 0x116), False
    yield "window word FFFF", loader(window=0xfe75), True
    yield "stack wraps", loader(sp=0), False
    yield "saved BP crosses", loader(sp=1), True
    for sp in range(0xfffc, 0x10000):
        yield f"RETF 2 {sp:04x}", loader(sp=sp), sp != 0xfffc


def les_cases():
    # Entry SP minus eight locates the local far pointer. The fixture
    # writes 4200:FFFF (segment:offset) contiguously after call five.
    # Distinguish wrapped bytes without touching the following size word.
    for sp, segment in ((5, 0x8800), (6, 0x9988), (7, 0xaa99), (8, 0x4200)):
        case = loader(sp=sp, stop=6)
        if sp != 8:
            width = sp - 4
            put(case, 0x30000, 0xaa9988 & ((1 << (8 * width)) - 1), width, 5)
        yield sp, case, segment


def source_segment(events):
    # Refused first Move: return IP, CS, count, destination far pointer,
    # then the source offset and segment at SP+10 and SP+12.
    assert len(events) == 6
    seg, off, state, memory = events[5][:4]
    assert (seg, off) == (0x0af8, 0x1685)
    if isinstance(state, bytes):
        cpu = dos.Cpu.from_buffer_copy(state)
        ss, sp = cpu.ss, cpu.sp
    else:
        ss, sp = state["ss"], state["sp"]
    assert dos.word(memory, ss, sp) == 0x117e
    at = dos.linear(ss, sp + 12)
    return memory[at:at + 2]


def check_les():
    out = Path(sys.argv[1])
    row = dos.load("OVL_03BD_10C7")
    ref = dos.build([row], out)[row["id"]]
    image, stubs = dos.original(row)
    callback = C.CDLL(str(out / "loader.so")).typed_loader
    physical = C.CDLL(str(out / "loader_bus.so")).typed_loader
    callback.argtypes = physical.argtypes = ref.argtypes
    probes = splits = 0
    for sp, case, segment in les_cases():
        label = f"LES SS:{(sp - 8) & 0xffff:04X} entry SP={sp:04X}"
        with patch.object(dos, "LAYOUTS", [case["layout_tuple"]]), patch.object(dos, "entry", frame_entry):
            dos.compare(row, image, stubs, physical, label, case, set())
            original = dos.run_original(row, image, stubs, case, set())[0]
            retained = trace(row, image, ref, case)
            observed = trace(row, image, callback, case)
            bus = trace(row, image, physical, case)
            assert observed == retained and retained[0] == bus[0] == dos.CALL_ABORT, label
            assert source_segment(bus[1]) == source_segment(original) == b"\x00\x42", label
            assert source_segment(observed[1]) == source_segment(retained[1]) == segment.to_bytes(2, "little"), label
            split = bus != retained
            assert split == (sp != 8), label
            splits += split
            probes += 1
            print(label, f"Move 6 source segment: physical/original=4200 callback/retained={segment:04X}")
    assert (probes, splits) == (4, 3)
    print("10C7 LES additional directed", probes, "observable splits", splits)


if __name__ == "__main__":
    check("loader", "03BD_10C7", cases)
    check_les()
