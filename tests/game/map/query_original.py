"""Compare each typed return to retained C and the registered original checker."""
import ctypes as C
import os
from pathlib import Path
import sys
from types import SimpleNamespace
from unittest.mock import patch

root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tools/overlay"))
import ovl_03bd_057a_cpu_audit as cell
import u33_cell_lookup_012b_audit as packed
from u86_procvars_3413_audit import Cpu, SIZE

if not __debug__:
    raise SystemExit("assertions required")

media = Path(os.environ.get("POOLRAD_DOS_DIR", root / "resources/DOS/POOLRAD"))
if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
    raise ValueError("original checkers require the standard resources/DOS/POOLRAD layout")
cell.ROOT = packed.ROOT = media.parents[2]
typed = C.CDLL(sys.argv[1]).typed_query
flat_args = [C.POINTER(C.c_uint8), C.c_size_t, C.POINTER(Cpu)]
typed.argtypes = flat_args + [C.c_bool]
reference = C.CDLL(str(Path(sys.argv[1]).resolve().with_name("reference.so")))
reference.pr_u3bd_cell_057a_cpu.argtypes = [C.POINTER(cell.Bus), C.c_size_t, C.POINTER(Cpu)]
references = {0x047b: reference.pr_u3bd_nibble_047b_fullstate,
              0x0350: reference.pr_u3bd_field_0350_fullstate}
for ref in references.values():
    ref.argtypes = flat_args


def trial(ram, size, state):
    # Compare separate inputs before handing the typed result to Unicorn's
    # comparator. No C result is used to construct the typed result.
    cpu = C.cast(state, C.POINTER(Cpu)).contents
    ref_cpu = Cpu.from_buffer_copy(cpu)
    initial = C.string_at(ram, size)
    ref_ram = (C.c_uint8 * SIZE).from_buffer_copy(initial)
    if cpu.ip == 0x057a:
        bus = cell.Bus(C.addressof(ref_ram), None, None, None, None)
        status = reference.pr_u3bd_cell_057a_cpu(C.byref(bus), size, C.byref(ref_cpu))
    else:
        status = references[cpu.ip](ref_ram, size, C.byref(ref_cpu))
    actual = typed(ram, size, state, True)
    assert status == actual, f"status C={status}, typed={actual}"
    assert C.string_at(ram, size) == bytes(ref_ram), "RAM vs retained C"
    for field, _ in Cpu._fields_:
        assert getattr(cpu, field) == getattr(ref_cpu, field), f"{field} vs retained C"
    return actual


def compare_packed(label, ram, cpu, bodies, key):
    # Run the raw variant on a fresh copy of the same entry. Require its
    # entire FLAGS word in addition to (not instead of) the pinned rule.
    raw = Cpu.from_buffer_copy(cpu)
    memory = (C.c_uint8 * SIZE).from_buffer_copy(ram)
    assert typed(memory, SIZE, C.byref(raw), False) == 0
    declared = packed.declared_flags_split
    observed = []

    def check_both(got, original, writer):
        observed.append(original)
        return declared(got, original, writer)

    def compare_c(data, size, state):
        status = trial(data, size, state)
        assert bytes(memory) == bytes(data), f"{label}: raw RAM"
        return status

    # Only observe the original word passed to the real checker. Its
    # verdict, coverage accounting and split counters are unchanged.
    with patch.object(packed, "declared_flags_split", check_both):
        covered = packed.compare(label, ram, cpu, bodies, key, compare_c)
    assert observed == [raw.flags], f"{label}: raw FLAGS {raw.flags:04x} vs {observed}"
    for field, _ in Cpu._fields_:
        if field != "flags":
            assert getattr(raw, field) == getattr(cpu, field), f"{label}: raw {field}"
    return covered


def overlaps(bodies, spans):
    # Put the selected byte on the saved BP, not the pointer words.
    ram, cpu = packed.fixture(spans, "047b", ss=0xe000, ds=0x3000, facing=2,
                              buffer_at=(0xe000, 0x7ffe), buffer=bytes(1024))
    cpu.bp = 0xa505
    assert ram[0xe7ffe] == 0
    compare_packed("saved BP", ram, cpu, bodies, "047b")
    assert cpu.ax & 255 == 5

    # Outer BP=7ffe, inner BP=7ff0. Its result at 7fef is also
    # [buffer+300]. Selector zero takes the high wall and low field.
    buf = bytearray(1024)
    buf[0] = 0x30
    ram, cpu = packed.fixture(spans, "0350", ss=0xe000, facing=0,
                              buffer_at=(0xe000, 0x7cef), buffer=buf)
    assert ram[0xe7fef] == 0
    compare_packed("inner result", ram, cpu, bodies, "0350")
    assert cpu.ax & 255 == 3
    print("047B saved BP AL=5; 0350 inner result AL=3 vs original and C")


def flat_cell(bus, size, cpu):
    # The audit supplies flat RAM only. Never reinterpret a live device bus.
    b = C.cast(bus, C.POINTER(cell.Bus)).contents
    assert size == SIZE and not (b.ega or b.ports or b.on_vram_write or b.ctx)
    return trial(C.cast(b.ram, C.POINTER(C.c_uint8)), size, cpu)


def reject_mutants(cell_bodies, decoded, bodies, spans):
    def corrupt(ram, size, state):
        cpu = C.cast(state, C.POINTER(Cpu)).contents
        entry, frame = cpu.ip, (cpu.ss * 16 + cpu.sp - 3) & (SIZE - 1)
        status = trial(ram, size, state)
        assert not status
        if entry == 0x057a:
            ram[frame] ^= 1
        elif entry == 0x047b:
            cpu.ax ^= 1
        else:
            cpu.flags ^= 1
        return status

    def bad_cell(bus, size, state):
        flat = C.cast(bus, C.POINTER(cell.Bus)).contents
        return corrupt(C.cast(flat.ram, C.POINTER(C.c_uint8)), size, state)

    for key, diagnostic in (("057a", "RAM"), ("047b", "ax"), ("0350", "flags")):
        try:
            if key == "057a":
                state = cell.fixture(cell_bodies)
                cell.compare(key, state, cell_bodies, decoded,
                             SimpleNamespace(pr_u3bd_cell_057a_cpu=bad_cell))
            else:
                ram, cpu = packed.fixture(spans, key)
                packed.compare(key, ram, cpu, bodies, key, corrupt)
        except ValueError as error:
            assert diagnostic in str(error), error
        else:
            raise AssertionError(f"missed {key} {diagnostic} mutant")
    print("3 query original-comparator mutants rejected")


def packed_case(bodies, spans, key, label, options):
    # Same generator and background choices as packed.differential.
    options = dict(options)
    seed = options.pop("seed", None)
    zero = options.pop("zero", False)
    background = packed.random.Random(seed).randbytes(SIZE) if seed is not None else (
        bytes(SIZE) if zero else None)
    ram, cpu = packed.fixture(spans, key, background=background, **options)
    return compare_packed(f"+{key} {label}", ram, cpu, bodies, key)


def main():
    cell_bodies, decoded, starts, _ = cell.source()
    wrapper = SimpleNamespace(pr_u3bd_cell_057a_cpu=flat_cell)
    print("057A original vs typed:", cell.differential(cell_bodies, decoded, starts, wrapper), flush=True)
    bodies, spans = packed.source()
    overlaps(bodies, spans)
    reject_mutants(cell_bodies, decoded, bodies, spans)
    for key in ("047b", "0350"):
        before = packed.SPLIT_ARRIVALS[0]
        cases = packed.cases(key)
        body = bodies[key]
        sites, edges = set(), set()
        for label, options in cases:
            visited, outcomes = packed_case(bodies, spans, key, label, options)
            sites.update(visited)
            edges.update(outcomes)
        assert {i.address for i in body["decoded"]} <= sites
        assert {(s, o) for s, outs in body["conditional"].items() for o in outs} <= edges
        print(key, "original vs typed:", len(cases), "starts:", len(sites),
              "outcomes:", len(edges), "declared FLAGS splits:",
              packed.SPLIT_ARRIVALS[0] - before, flush=True)


if __name__ == "__main__":
    main()
