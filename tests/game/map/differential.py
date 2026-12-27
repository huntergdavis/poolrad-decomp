"""Compare independent executions. No machine-code image or byte emulator."""
from collections import Counter
import ctypes as ct
from itertools import product
from struct import pack_into
from time import perf_counter, process_time
from typing import NamedTuple

import check_dos16_handlers as d

FIELD = (0x3D5, 0x2F)
PAIR = (0xB0, 0x48)
POSITION = (0, 0x109)
SIZES = {FIELD: 6, PAIR: 4, POSITION: 6}
ABI = [d.RAM_PTR, ct.c_size_t, ct.POINTER(d.Cpu)]
MEMORY = ct.c_uint8 * d.RAM_SIZE


def bind(lib, name, lookup=False):
    f = getattr(lib, name)
    f.argtypes = ABI if lookup else ABI + [d.CALLBACK, ct.c_void_p]
    f.restype = ct.c_int
    return f


def registers(c):
    return {name: getattr(c, name) for name in d.REGS}


class Trace(NamedTuple):
    status: int
    regs: dict
    ram: bytes
    events: list


class Event(NamedTuple):
    target: tuple
    args: tuple
    regs: dict
    ram: bytes


def execute(model, initial, regs, case, join_oracle=None, lookup=False):
    ram = bytearray(initial)
    memory = MEMORY.from_buffer(ram)
    state = d.Cpu(**regs)
    events, errors = [], []
    queries = 0

    @d.CALLBACK
    def outside(_context, seg, off, mem, ptr):
        nonlocal queries
        try:
            c = ptr[0]
            target = (seg, off)
            if join_oracle and target == FIELD:
                queries += 1
                assert queries <= 8
                c.ip = 0x0350
                assert join_oracle(mem, len(ram), ptr) == 0
                return 1
            size = SIZES[target]
            # In push order, including the high bytes.
            args = tuple(d.word(ram, c.ss, c.sp + i) for i in range(size + 2, 2, -2))
            events.append(Event(target, args, registers(c), bytes(ram)))
            k = len(events)
            assert k <= 256
            if case["stop"] == k:
                return 0
            after = registers(c)
            d.stub(case, k, ram, after, size)
            if case.get("transfer_at") == k:
                after[case["change"]] ^= 1
            for name, value in after.items():
                setattr(c, name, value)
            return 1
        except BaseException as exc:  # ctypes otherwise swallows callback failures
            errors.append(exc)
            return 0

    args = (memory, len(ram), ct.byref(state))
    status = model(*args) if lookup else model(*args, outside, None)
    if errors:
        raise errors[0]
    return Trace(status, registers(state), bytes(ram), events), queries


def compare(want, got, where):
    assert want.status == got.status, (where, "status", want.status, got.status)
    assert len(want.events) == len(got.events), (where, "event count")
    for k, (a, b) in enumerate(zip(want.events, got.events), 1):
        assert a[:2] == b[:2], (where, k, "target or arguments", a[:2], b[:2])
        diff = d.difference(b.regs, b.ram, a.regs, a.ram)
        assert not diff, (where, k, "call", diff)
    diff = d.difference(got.regs, got.ram, want.regs, want.ram)
    assert not diff, (where, "exit", diff)


def negatives(trace):
    """Each corruption must independently fail the same comparison."""
    a, b, c = trace.events
    assert a.target == PAIR and b.target == c.target == POSITION

    def flip(data, at):
        return data[:at] + bytes([data[at] ^ 1]) + data[at + 1:]

    def changed(regs, name, bit):
        return {**regs, name: regs[name] ^ bit}

    mutations = [
        trace._replace(status=2),
        trace._replace(regs=changed(trace.regs, "ax", 1)),
        trace._replace(regs=changed(trace.regs, "ax", 256)),
        trace._replace(regs=changed(trace.regs, "flags", 16)),
        trace._replace(ram=flip(trace.ram, d.linear(trace.regs["ds"], 0x6dde))),
        trace._replace(events=[b, a, c]),
        trace._replace(events=[a, b]),
        trace._replace(events=[a._replace(args=(1, 8)), b, c]),
        trace._replace(events=[a._replace(regs=changed(a.regs, "di", 1)), b, c]),
        trace._replace(events=[a, b, c._replace(ram=flip(c.ram, d.linear(c.regs["ss"], c.regs["sp"] + 5)))]),
    ]
    for i, mutation in enumerate(mutations):
        try:
            compare(trace, mutation, i)
        except AssertionError:
            continue
        raise AssertionError(("missed counterexample", i))
    print(f"comparator: rejected {len(mutations)} independent corruptions")


def image(row):
    # Only relocation words are required by the two DOS16 C handlers.
    result = bytearray(row["end"] - row["start"])
    for site, value in row["fixups"]:
        pack_into("<H", result, site - row["start"], value)
    return result


def fixture_cases(row):
    for case in row["cases"]:
        ram, regs, _ = d.entry(row, image(row), case)
        yield ram, regs, case


def seed(start, layout=0):
    case = dict(seed=1701, layout=layout, pokes=[], al={}, stop=None)
    return d.entry({"start": start}, b"", case)[:2] + (case,)


def view(ram, regs, tag, packed, fields):
    ds = regs["ds"]
    ram[d.linear(ds, 0x84dc)] = tag
    # Cross both the A20 and 16-bit offset boundaries.
    pack_into("<HH", ram, d.linear(ds, 0x6a5c), 0xff80, 0xfff0)
    for page, value in [(0, packed), (1, packed ^ 0xff), (3, fields)]:
        for cell in range(256):
            address = d.linear(0xfff0, 0xff80 + 256 * page + cell) % d.RAM_SIZE
            ram[address] = value


def query_cases(start):
    points = [(0, 0), (15, 15), (16, 127), (128, 255), (255, 8)]
    for i, ((x, y), tag, facing, residue) in enumerate(product(
            points, [0, 10, 1], [0, 2, 4, 6, 1, 8, 255], [0, 0xa5, 255])):
        ram, regs, case = seed(start, i % 2)
        at = d.linear(regs["ss"], regs["sp"])
        ram[at + 4], ram[at + 6], ram[at + 8] = facing, y, x
        ram[at - 3], ram[at - 17] = residue, residue
        view(ram, regs, tag, [0, 0xff, 0x5a][i % 3], 0xe4)
        yield ram, regs, case


def joined_cases(row):
    # Exercise every bound, including 0 vs 1 on the equality-only paths.
    groups = [
        (3, 0x12, 0x5b, 1), (3, 0x12, 0x63, 1), (3, 0x12, 0x64, 2),
        (3, 0x13, 0, 3), (3, 0x14, 0, 3), (3, 0x15, 0, 4), (3, 0x16, 0, 4),
        (3, 0x17, 0, 5), (3, 0x18, 0, 7),
        (2, 3, 0, 1), (2, 7, 0, 1), (2, 8, 0, 2), (2, 15, 0, 2),
        (2, 16, 0, 3), (2, 17, 0, 3), (2, 18, 0, 3), (2, 18, 0x32, 3),
        (2, 18, 0x33, 4), (2, 18, 0x63, 4), (2, 18, 0x64, 5),
    ]

    def make(mode, t, u, answer, facing=2, tag=1, residue=0xa5, chain=False):
        ram, regs, case = seed(row["start"])
        code = d.linear(regs["cs"], row["start"])
        ram[code:code + row["end"] - row["start"]] = image(row)
        ds = d.linear(regs["ds"], 0)
        view(ram, regs, tag, 0x11, mode * 0x55)
        ram[ds + 0x6aad:ds + 0x6ab0] = bytes([255, 16, facing])
        ram[d.linear(regs["ss"], regs["sp"] - 39)] = residue
        ram[ds + 0x6dde] = 0xa5
        pack_into("<HH", ram, ds + 0x5d96, 0x500, 0x7100)
        first = d.linear(0x7100, 0x500)
        ram[first + 0x10], ram[first + 0x16] = t, u
        pack_into("<HH", ram, first + 0x104, 0x700 if chain else 0, 0x7100 if chain else 0)
        ram[first + 0x210] = 0x19
        pack_into("<I", ram, first + 0x304, 0)
        case["al"] = {"1": 0x7b00 | answer}
        case["pokes"] = [(2, ds + 0x6aad, "807fff"), (2, ds + 0x2736 + 255, "80"),
                         (2, ds + 0x273f + 255, "7f")]
        return ram, regs, case

    for mode, t, u, limit in groups:
        for response in (0, limit, limit + 1, 255):
            yield make(mode, t, u, response)
    for t, u in [(0x12, 0x5a), (0x12, 0x65), (0x19, 0), (0xff, 0)]:
        yield make(3, t, u, 1, chain=True)
    for t, u in [(2, 0), (0x12, 0x65), (0x13, 0)]:
        yield make(2, t, u, 1)
    for facing, tag, residue in product([0, 1, 4, 6, 8, 255], [0, 10, 1], [0, 0xa5]):
        yield make(3, 3, 0, 1, facing, tag, residue)
    for k, change in product([1, 2, 3], [None, "bp", "cs", "ip"]):
        ram, regs, case = make(3, 0x12, 0x5b, 1)
        if change:
            case.update(transfer_at=k, change=change)
        else:
            case["stop"] = k
        yield ram, regs, case


def redirected_field(row):
    for name in ("cs", "ip", "bp"):
        ram, regs, case = seed(row["start"])
        base = d.linear(regs["cs"], row["start"])
        ram[base:base + row["end"] - row["start"]] = image(row)
        pack_into("<I", ram, d.linear(regs["ds"], 0x5d96), 1)
        case.update(transfer_at=1, change=name)
        yield ram, regs, case


def guards(row, old, new):
    initial, regs, _ = seed(row["start"])
    refuse = d.CALLBACK(lambda *_: 0)
    for bad in ("ram", "size", "cpu", "callback", "ip"):
        for model in (old, new):
            ram = bytearray(initial)
            c = d.Cpu(**regs)
            if bad == "ip":
                c.ip ^= 1
            before = registers(c)
            status = model(None if bad == "ram" else MEMORY.from_buffer(ram),
                           len(ram) - (bad == "size"), None if bad == "cpu" else ct.byref(c),
                           d.CALLBACK() if bad == "callback" else refuse, None)
            assert status == 1 and ram == initial and registers(c) == before, (row["id"], bad)
    print(f'{row["id"]}: 5 bad entry cases rejected without writes')


def check(label, old, new, cases, *, join=None, lookup=False):
    statuses, targets, sites = Counter(), Counter(), set()
    durations = [0.0, 0.0]
    count = queries = 0
    example = None
    start = perf_counter()
    for count, (ram, regs, case) in enumerate(cases, 1):
        before = process_time()
        want, n = execute(old, ram, regs, case, join, lookup)
        middle = process_time()
        got, _ = execute(new, ram, regs, case)
        durations[0] += middle - before
        durations[1] += process_time() - middle
        compare(want, got, (label, count))
        expected = 3 if case.get("transfer_at") else 2 if case["stop"] else 0
        assert got.status == expected, (label, count, got.status, expected)
        statuses[got.status] += 1
        queries += n
        for e in got.events:
            targets[e.target] += 1
            sites.add(d.word(e.ram, e.regs["ss"], e.regs["sp"]))
        if join and not example and len(got.events) == 3 and not got.status:
            example = got
    print(f"{label}: {count} cases, statuses {dict(statuses)}, calls {dict(targets)}, "
          f"{len(sites)} sites, joined queries {queries}; "
          f"old/new CPU {durations[0]:.4f}/{durations[1]:.4f}s, wall {perf_counter()-start:.4f}s")
    if join:
        assert queries and FIELD not in targets and len(sites) == 14
        negatives(example)
    elif label == "0294 injected":
        assert statuses == {0: 128, 2: 15} and len(sites) == 15
    return count


def run(folder):
    oracle, trial = ct.CDLL(str(folder / "oracle.so")), ct.CDLL(str(folder / "trial.so"))
    grid, scan = d.load("OVL_03BD_031F"), d.load("OVL_0068_0294")
    assert {(c["seg"], c["off"]): c["args"] for c in scan["calls"]} == SIZES
    leaf, typed_leaf = bind(oracle, grid["symbol"]), bind(trial, "trial_grid")
    guards(grid, leaf, typed_leaf)
    assert check("031F", leaf, typed_leaf, fixture_cases(grid)) == 22
    for start, name in [(0x047b, "nibble"), (0x0350, "field")]:
        full = bind(oracle, f"pr_u3bd_{name}_{start:04x}_fullstate", lookup=True)
        check(f"{start:04X} raw", full, bind(trial, "trial_" + name), query_cases(start), lookup=True)
    old, injected = bind(oracle, scan["symbol"]), bind(trial, "trial_injected")
    guards(scan, old, injected)
    check("0294 injected", old, injected, fixture_cases(scan))
    check("0294 redirected field", old, injected, redirected_field(scan))
    check("0294 joined", old, bind(trial, "trial_joined"), joined_cases(scan),
          join=bind(oracle, "pr_u3bd_field_0350_fullstate", lookup=True))
