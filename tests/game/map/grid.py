"""Use only the pinned synthetic case loader, not program() or original()."""
import ctypes as C
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "recovered"))
import check_dos16_handlers as dos


class Point(C.Structure):
    _fields_ = [("x", C.c_int8), ("y", C.c_int8)]


lib = C.CDLL(sys.argv[1])
trial = C.CDLL(sys.argv[2])
inside = trial.map_is_in_map_grid
inside.argtypes = [Point]
inside.restype = C.c_bool
handler = lib.pr_ovl_03bd_031f
handler.argtypes = [dos.RAM_PTR, C.c_size_t, C.POINTER(dos.Cpu), dos.CALLBACK, C.c_void_p]
adapter = trial.typed_grid
adapter.argtypes = handler.argtypes
secondary = lib.pr_u3bd_in_grid_031f
secondary.argtypes = handler.argtypes[:3]
Ram = C.c_uint8 * dos.RAM_SIZE
events = []


@dos.CALLBACK
def unexpected(*args):
    events.append(True)
    return 0


def matches(status, al, result):
    return status == dos.OK and al == result


def check(mem, cpu):
    x = mem[dos.linear(cpu.ss, cpu.sp + 6)]
    y = mem[dos.linear(cpu.ss, cpu.sp + 4)]
    result = inside(Point(x, y))
    other = dos.Cpu.from_buffer_copy(cpu)
    # Copy the entire case for JSON, only the frame window for exhaustive inputs.
    if cpu.ss:
        clone = Ram.from_buffer_copy(mem)
    else:
        clone = scratch
        clone[0x7ff0:0x8010] = mem[0x7ff0:0x8010]
    assert adapter(clone, len(clone), C.byref(other), unexpected, None) == 0
    status = handler(mem, len(mem), C.byref(cpu), unexpected, None)
    assert bytes(cpu) == bytes(other)
    if cpu.ss:
        assert bytes(mem) == bytes(clone)
    else:
        assert mem[0x7ff0:0x8010] == clone[0x7ff0:0x8010]
    assert matches(status, cpu.ax & 255, result), (x, y, status, cpu.ax, result)


row = dos.load("OVL_03BD_031F")
for case in row["cases"]:
    ram, regs, _ = dos.entry(row, bytes(row["end"] - row["start"]), case)
    cpu, other = dos.Cpu(**regs), dos.Cpu(**regs)
    ref = Ram.from_buffer_copy(ram)
    check(Ram.from_buffer(ram), cpu)
    # A separate reference-to-reference check, not a typed ABI.
    assert secondary(ref, len(ref), C.byref(other)) == 0
    assert bytes(cpu) == bytes(other) and ram == bytes(ref)

mem, scratch = Ram(), Ram()
for x in range(256):
    for y in range(256):
        mem[0x8006], mem[0x8004] = x, y
        check(mem, dos.Cpu(sp=0x8000, ip=0x031f))

# Handler-only errors: a value predicate has no RAM/IP/callback arguments.
for bad in ("mem", "size", "cpu", "callback", "ip"):
    cpu = dos.Cpu(sp=0x8000, ip=0 if bad == "ip" else 0x031f)
    before = bytes(cpu), bytes(mem)
    status = adapter(None if bad == "mem" else mem, len(mem) - (bad == "size"),
                     None if bad == "cpu" else C.byref(cpu),
                     dos.CALLBACK() if bad == "callback" else unexpected, None)
    assert status == 1 and before == (bytes(cpu), bytes(mem))

assert not events
assert not matches(1, 0, False) and not matches(0, 0, True)
print("031F: %d JSON + 65536 CPU14 comparisons; 5 adapter errors; 2 mutants rejected" % len(row["cases"]))
