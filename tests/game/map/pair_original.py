"""Stored callback cases plus directed alias, stop and word-boundary probes."""
import ctypes as C
import gc
from pathlib import Path
import sys
from unittest.mock import patch

if not __debug__:
    raise SystemExit("assertions required")
root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tests/recovered"))
import check_dos16_handlers as dos


def case_at(sp=0x8000, stop=None):
    return dict(seed=0x718, layout=0, pokes=[], al={}, stop=stop, sp=sp)


def put(case, address, value, size=1, when=0):
    case["pokes"].append([when, address, value.to_bytes(size, "little").hex()])


def wrapped(sp=0x8000, stop=None):
    case = case_at(sp, stop)
    # Change party after resident and again after fill. Select the clock
    # through the cell byte written after the fourth call.
    put(case, 0x36aad, 0x02ff0f, 3, 1)
    put(case, 0x32738, 2, when=1)
    put(case, 0x32741, 0x12, when=1)
    put(case, 0x36aad, 0x0b07, 2, 3)
    put(case, 0x349d6, 0x3000651d, 4, 4)
    case["al"] = {"2": 0xf35c, "3": 0x9ade, "4": 0x3d01}
    return case


def frame_entry(row, image, case, entry=dos.entry):
    ram, regs, back = entry(row, image, case)
    # Only for directed end-of-stack fixtures. Preserve the original
    # return destination in a physically contiguous frame; make each
    # alternative offset-wrapped byte different on both model inputs.
    ss, sp = regs["ss"], regs["sp"]
    for i in range(4):
        if sp + i > 0xffff:
            wrapped = dos.linear(ss, sp + i)
            ram[(ss << 4) + sp + i] = ram[wrapped]
            ram[wrapped] ^= 0x5a
    return ram, regs, back


def wrapped_cases():
    yield "late reads", wrapped()
    yield "X push aliases Y", wrapped(0x6ab2, 5)
    yield "X push aliases facing", wrapped(0x6ab3)
    alias = wrapped(0x273a)
    alias["pokes"] = [p for p in alias["pokes"] if p[1] != 0x32738]
    yield "BP aliases table", alias
    high = wrapped()
    put(high, 0x349d6, 0x5000fa6b, 4, 4)
    put(high, 0x5ffff, 0x1200, 2)
    put(high, 0x50000, 0xa5)
    yield "window FFFF (high byte masked)", high
    yield "stack even wrap", wrapped(0)
    yield "stack saved BP FFFF", wrapped(1)
    yield "stack argument FFFF", wrapped(3, 1)
    yield "stack call CS FFFF", wrapped(5, 1)
    yield "stack call IP FFFF", wrapped(7, 1)
    for sp in range(0xfffc, 0x10000):
        yield f"RETF {sp:04x}", wrapped(sp)


def tile(value=0x66, *, sp=0x8000, stop=None, base=0, flag=0, column=0):
    case = case_at(sp, stop)
    put(case, 0x36aaf, 0)
    put(case, 0x32736, 0)
    put(case, 0x3273f, 0)
    put(case, 0x349fa, 0)
    put(case, 0x33c76, column)
    put(case, 0x349d2, 0x50000000 | base, 4)
    put(case, 0x50000 + ((base + 0x186) & 0xffff), 0x5507, 2)
    put(case, 0x50000 + ((base + 0x188) & 0xffff), 0x6609, 2)
    put(case, 0x50000 + ((base + 0x344) & 0xffff), flag, 2)
    signed = (column + 7 + 128) % 256 - 128
    put(case, 0x33648 + 44 * 9 + signed, value)
    return case


def tile_cases():
    yield "message", tile()
    yield "copy abort", tile(stop=1)
    yield "display abort", tile(0x72, stop=2)
    yield "ordinary clock abort", tile(0x81, stop=1)
    yield "special clock abort", tile(0x6c, flag=256, stop=1)
    yield "blocked", tile(0xe2)
    yield "column -128", tile(0x81, column=0x79)
    yield "column wrap", tile(0x81, column=0xff)
    yield "stack even wrap", tile(0x81, sp=0)
    yield "stack saved BP FFFF", tile(0x81, sp=1)
    for sp in range(0xfffc, 0x10000):
        yield f"RETF {sp:04x}", tile(0x81, sp=sp)
    for field in (0x186, 0x188, 0x344):
        case = tile(0x66, base=0xffff - field, flag=256)
        put(case, 0x50000, 0 if field == 0x344 else 0xa5)
        yield f"split word {field:04x}", case

    alias = tile(0x81)
    put(alias, 0x349d2, 0x3000484c, 4)  # X store changes the window offset
    put(alias, 0x33648 + 15, 0x81)
    yield "X -> window pointer", alias

    alias = tile(0x81)
    put(alias, 0x349d2, 0x30000000 | (0x7ffb - 0x186), 4)
    put(alias, 0x37ffb, 0x00090007, 4)
    yield "X store -> local Y", alias

    alias = tile(0x81, sp=0x6ab3)
    put(alias, 0x3273f + 7, 4)
    put(alias, 0x33648 + 44 * 13 + 7, 0x4e)
    yield "local X -> facing before Y", alias


def record(row, image, model, case, transfer=None):
    """C-only event trace, including abort and malformed callback returns."""
    ram, regs, _ = dos.entry(row, image, case)
    data = (C.c_uint8 * dos.RAM_SIZE).from_buffer(ram)
    state = dos.Cpu(**regs)
    args = {(c["seg"], c["off"]): c["args"] for c in row["calls"]}
    trace = []

    @dos.CALLBACK
    def call(_, seg, off, memory, cpu):
        now = {n: getattr(cpu[0], n) for n in dos.REGS}
        trace.append((seg, off, bytes(cpu[0]), bytes(data)))
        number = len(trace)
        if case["stop"] == number or (seg, off) not in args or number > 5:
            return 0
        dos.stub(case, number, ram, now, args[seg, off])
        if transfer and transfer[0] == number:
            now[transfer[1]] ^= 1
        for name, value in now.items():
            setattr(cpu[0], name, value)
        return 1

    status = model(data, dos.RAM_SIZE, C.byref(state), call, None)
    return status, trace, bytes(state), bytes(data)


def check(name, address, directed):
    out = Path(sys.argv[1])
    row = dos.load("OVL_0068_" + address)
    ref = dos.build([row], out)[row["id"]]
    image, stubs = dos.original(row)

    def load(suffix):
        lib = C.CDLL(str(out / (name + suffix + ".so")))
        model = getattr(lib, "typed_" + name)
        model.argtypes = ref.argtypes
        return model

    callback, bus = load(""), load("_bus")
    # Refuse invalid entry, width or callback before touching state.
    ram = (C.c_uint8 * dos.RAM_SIZE)()
    state = dos.Cpu(ip=row["start"])
    for model in (ref, callback, bus):
        for ip, size, call in ((0, dos.RAM_SIZE, dos.CALLBACK(lambda *_: 0)),
                               (row["start"], dos.RAM_SIZE - 1, dos.CALLBACK(lambda *_: 0)),
                               (row["start"], dos.RAM_SIZE, dos.CALLBACK())):
            state.ip = ip
            before = bytes(state)
            assert model(ram, size, C.byref(state), call, None) == 1
            assert bytes(state) == before and bytes(ram) == bytes(dos.RAM_SIZE)
    returned, stopped = set(), set()
    for n, case in enumerate(row["cases"], 1):
        for model in (ref, callback, bus):
            reached = set()
            dos.compare(row, image, stubs, model, n, case, reached)
            (stopped if case["stop"] else returned).update(reached)
            gc.collect()
    print(address, "stored", len(row["cases"]), "aborts", sum(bool(c["stop"]) for c in row["cases"]),
          "returning starts", len(returned), "union", len(returned | stopped), flush=True)

    split = transfers = 0
    for n, (label, case) in enumerate(directed(), 1):
        layout = (0x3000, 0xe000 if case["sp"] < 16 else 0x3000, case["sp"])
        with patch.object(dos, "LAYOUTS", [layout]), patch.object(dos, "entry", frame_entry):
            # The odd-SP cases stop before any crossing call return;
            # the outside stub itself uses DOS16 word reads.
            dos.compare(row, image, stubs, bus, label, case, set())
            expected = record(row, image, ref, case)
            assert expected[0] == (dos.CALL_ABORT if case["stop"] else dos.OK), label
            assert record(row, image, callback, case) == expected, label
            physical = record(row, image, bus, case)
            different = case["sp"] in (1, 3, 5, 7) or case["sp"] > 0xfffc or label.startswith("split ")
            assert (physical != expected) == different, label
            split += different
            if n == 1:
                for i in range(1, len(expected[1]) + 1):
                    for reg in ("bp", "cs", "ip"):
                        bad = record(row, image, ref, case, (i, reg))
                        assert bad[0] == 3 and len(bad[1]) == i
                        assert record(row, image, callback, case, (i, reg)) == bad
                        transfers += 1
                        del bad
            del expected, physical
            gc.collect()
    print(address, "directed", n, "observable callback/physical splits", split,
          "C-only BP/CS/IP transfers", transfers)


if __name__ == "__main__":
    if sys.argv[2] == "wrapped":
        check("wrapped", "073B", wrapped_cases)
    elif sys.argv[2] == "tile":
        check("tile", "0818", tile_cases)
    else:
        raise SystemExit("unknown pair member")
