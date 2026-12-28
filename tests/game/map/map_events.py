"""DOS16 call checkpoints; directed physical and callback cases are distinct."""
import ctypes as C
import gc
from pathlib import Path
import sys
from unittest.mock import patch

from pair_original import dos, frame_entry, put  # put is also used by both fixture modules

if not __debug__:
    raise SystemExit("assertions required")


def trace(row, image, model, case, transfer=None):
    # Directed cases only. Near calls here use PUSH CS and far returns.
    ram, regs, _ = dos.entry(row, image, case)
    data = (C.c_uint8 * dos.RAM_SIZE).from_buffer(ram)
    state = dos.Cpu(**regs)
    args = {(c["seg"], c["off"]): c["args"] for c in row["calls"]}
    events = []

    @dos.CALLBACK
    def outside(_, seg, off, memory, cpu):
        now = {n: getattr(cpu[0], n) for n in dos.REGS}
        events.append((seg, off, bytes(cpu[0]), bytes(data)))
        k = len(events)
        if case["stop"] == k or (seg, off) not in args or k > 20:
            return 0
        dos.stub(case, k, ram, now, args[seg, off])
        if transfer and transfer[0] == k:
            now[transfer[1]] ^= 1
        for name, value in now.items():
            setattr(cpu[0], name, value)
        return 1

    status = model(data, dos.RAM_SIZE, C.byref(state), outside, None)
    return status, events, bytes(state), bytes(data)


def check(name, key, directed, witness=None):
    out = Path(sys.argv[1])
    row = dos.load("OVL_" + key)
    ref = dos.build([row], out)[row["id"]]
    image, stubs = dos.original(row)

    def load(suffix):
        lib = C.CDLL(str(out / (name + suffix + ".so")))
        model = getattr(lib, "typed_" + name)
        model.argtypes = ref.argtypes
        return model

    callback, bus = load(""), load("_bus")
    # Argument failures belong to the C entry wrapper, not to the original.
    memory = (C.c_uint8 * dos.RAM_SIZE)()
    for model in (ref, callback, bus):
        reject = dos.CALLBACK(lambda *_: 0)
        for ip, size, call in ((0, dos.RAM_SIZE, reject),
                               (row["start"], dos.RAM_SIZE - 1, reject),
                               (row["start"], dos.RAM_SIZE, dos.CALLBACK())):
            state = dos.Cpu(ip=ip)
            before = bytes(state)
            assert model(memory, size, C.byref(state), call, None) == 1
            assert bytes(state) == before and bytes(memory) == bytes(dos.RAM_SIZE)

    returned, stopped = set(), set()
    sites, refusals = set(), set()
    for n, case in enumerate(row["cases"], 1):
        reached = stopped if case["stop"] else returned
        lengths = []
        result = dos.run_original(row, image, stubs, case, reached, lengths)
        for k, event in enumerate(result[0], 1):
            seg, off, cpu, memory = event[:4]
            site = (seg, off, dos.word(memory, cpu["ss"], cpu["sp"]))
            sites.add(site)
            if k == case["stop"]:
                refusals.add(site)
        # Reuse exactly this immutable original trace across all three comparisons.
        def replay(_row, _image, _stubs, _case, _reached, measured, _synthetic):
            measured.extend(lengths)
            return result

        with patch.object(dos, "run_original", replay):
            for model in (ref, callback, bus):
                dos.compare(row, image, stubs, model, n, case, reached)
        del result
        gc.collect()
    expected = {"03BD_10C7": (57, 16, 124), "0068_0294": (143, 15, 247),
                "0068_0989": (138, 36, 374), "0068_0D6D": (136, 46, 350)}
    if key in ("0068_0989", "0068_0D6D"):
        assert returned == set(dos.instruction_starts(row, image))
        assert sum(bool(c["stop"]) for c in row["cases"]) == (69 if key == "0068_0989" else 46)
    assert sites == refusals
    assert (len(row["cases"]), len(refusals), len(returned)) == expected[key]
    print(key, "stored", len(row["cases"]), "aborts", sum(bool(c["stop"]) for c in row["cases"]),
          "sites refused", len(refusals), "returning starts", len(returned),
          "union", len(returned | stopped), flush=True)

    splits = transfers = 0
    for n, (label, case, split) in enumerate(directed(), 1):
        layout = case["layout_tuple"]
        with patch.object(dos, "LAYOUTS", [layout]), patch.object(dos, "entry", frame_entry):
            dos.compare(row, image, stubs, bus, label, case, set())
            expected = trace(row, image, ref, case)
            assert expected[0] == (dos.CALL_ABORT if case["stop"] else dos.OK), label
            assert trace(row, image, callback, case) == expected, label
            physical = trace(row, image, bus, case)
            assert (physical != expected) == split, label
            if witness:
                witness(label, case, physical)
            del physical
            splits += split
            if n == 1:
                for k in range(1, len(expected[1]) + 1):
                    for reg in ("bp", "cs", "ip"):
                        bad = trace(row, image, ref, case, (k, reg))
                        assert bad[0] == 3 and len(bad[1]) == k
                        assert trace(row, image, callback, case, (k, reg)) == bad
                        transfers += 1
                        del bad
            del expected
            gc.collect()
    print(key, "directed", n, "observable splits", splits, "C-only transfers", transfers)
