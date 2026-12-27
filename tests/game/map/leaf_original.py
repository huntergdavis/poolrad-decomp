"""Run only against local, hash-checked inputs; no capture or media output."""
from contextlib import redirect_stdout
import ctypes as C
import gc
import io
from pathlib import Path
from struct import pack
import sys

root = Path(__file__).resolve().parents[3]
sys.path[:0] = [str(root / "tests/recovered"), str(root / "tools/overlay")]
import check_dos16_handlers as dos
import check_overlay_u3bd_in_grid_031f as directed
import u68_map_update_0109_cpu_audit as update


def clear_cases():
    # No stored DOS16 row for this unit-test binding. Recreate the three
    # full-segment wrap examples and four quarter-3 examples from the C
    # suite. Add seven unsupported selectors with a full host segment.
    probes = [(3, 5, 6, 0xff00), (255, 0, 0, 0xffff), (0, 128, 2, 0)]
    probes += [(15, 4, s, 0) for s in (0, 2, 4, 6, 1, 3, 5, 7, 8, 128, 255)]
    ds, ss, sp = dos.LAYOUTS[0]
    cases = []
    for x, y, s, base in probes:
        pokes = [[0, dos.linear(ds, 0x6a5c), pack("<HH", base, 0x5000).hex()],
                 [0, dos.linear(ss, sp + 4), pack("<HHH", s, y, x).hex()],
                 [0, 0x50000, "ff" * 65536]]
        cases.append(dict(seed=1, layout=0, pokes=pokes, al={}, stop=None))
    return dict(id="OVL_0068_0000", unit=0x68, start=0, end=0x109,
                sha256="964f2b2dd6beaf0c3bf4f23235a38fd02b4aa69a9e3c8eb81c525492111e3a55",
                fixups=[], calls=[], cases=cases)


def run(row, model):
    model.argtypes = [dos.RAM_PTR, C.c_size_t, C.POINTER(dos.Cpu), dos.CALLBACK, C.c_void_p]
    image, stubs = dos.original(row)
    reached = set()
    for n, case in enumerate(row["cases"], 1):
        dos.compare(row, image, stubs, model, n, case, reached)
        gc.collect()
    assert reached == dos.instruction_starts(row, image)
    print(row["id"], len(row["cases"]), "original cases;", len(reached),
          "starts; all 14 words and full RAM")
    return image, stubs


def reject_grid_mutants(row, model, image, stubs):
    for fault in ("AH", "AF", "frame", "status"):
        def corrupt(ram, size, state, callback, context):
            status = model(ram, size, state, callback, context)
            cpu = C.cast(state, C.POINTER(dos.Cpu)).contents
            if fault == "AH":
                cpu.ax ^= 0x100
            elif fault == "AF":
                cpu.flags ^= 0x10
            elif fault == "frame":
                ram[dos.linear(cpu.ss, cpu.sp - 11)] ^= 1
            else:
                status = 1
            return status

        try:
            dos.compare(row, image, stubs, corrupt, 1, row["cases"][0], set())
        except AssertionError as error:
            expected = {"AH": "ax", "AF": "flags", "frame": "RAM", "status": "status"}
            assert expected[fault] in str(error), error
        else:
            raise AssertionError(f"missed {fault}")
    print("031F: 4 original-comparator mutations rejected")


def main():
    lib = C.CDLL(sys.argv[1])
    row = dos.load("OVL_03BD_031F")
    image, stubs = run(row, lib.typed_grid)
    reject_grid_mutants(row, lib.typed_grid, image, stubs)
    lib.typed_grid_direct.argtypes = [dos.RAM_PTR, C.c_size_t, C.POINTER(directed.Cpu)]
    # Its normal banner identifies the registered reference, not this test.
    with redirect_stdout(io.StringIO()) as log:
        directed.compare(dos.DOS, lib.typed_grid_direct)
    assert "8 directed" in log.getvalue()
    print("031F: 8 directed original vs typed adapter, all 14 words and full RAM")
    run(clear_cases(), lib.typed_clear)
    # This audit resolves resources/DOS/POOLRAD relative to ROOT.
    if dos.DOS.parts[-3:] == ("resources", "DOS", "POOLRAD"):
        update.ROOT = dos.DOS.parents[2]
    else:
        raise ValueError("0109 needs the standard resources/DOS/POOLRAD layout")
    lib.typed_set.argtypes = [dos.RAM_PTR, C.c_size_t, C.POINTER(update.Cpu)]
    update.differential(*update.source(), lib.typed_set)


if __name__ == "__main__":
    main()
