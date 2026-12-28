"""Directed synthetic inputs are separate from the stored 0989/0D6D cases."""
from copy import deepcopy
import sys

from map_events import check, dos, put


def base(mode, *, sp=0x8000, seed=100, stop=None, counter=0):
    case = dict(seed=seed, layout=0, layout_tuple=(0x3000, 0xe000, sp),
                pokes=[], al={}, stop=stop, targets={}, final={})
    put(case, 0x349fa, mode)
    put(case, 0x349f9, 2)
    put(case, 0x349d6, 0x50000000, 4)
    put(case, 0x50592, counter, 2)
    put(case, 0x384e4, 1)
    put(case, 0x36dde, 0, 3)
    put(case, 0x36b00, 0x12)
    put(case, 0x36b05, 0x34)
    return case


def local(case, below, value, when=0):
    _, ss, sp = case["layout_tuple"]
    put(case, dos.linear(ss, sp - 2 - below), value, when=when)


def witness(label, case, trace):
    _, events, state, memory = trace
    if "result" in case:
        assert dos.Cpu.from_buffer_copy(state).ax & 255 == case["result"], label
    if "count" in case:
        assert len(events) == case["count"], label
    for n, target in case["targets"].items():
        assert events[n-1][:2] == target, (label, n)
    for address, value in case["final"].items():
        assert memory[address] == value, (label, hex(address))
    if "resume" in case:
        cpu = dos.Cpu.from_buffer_copy(events[-1][2])
        assert dos.word(events[-1][3], cpu.ss, cpu.sp) == case["resume"], label
    if "compare" in case:
        # The event following the string comparison still carries its ZF.
        z = dos.Cpu.from_buffer_copy(events[5][2]).flags & 0x40
        assert bool(z) == case["compare"], label


def boundaries(keys):
    for sp in (1, 0xfffc, 0xfffd, 0xfffe, 0xffff):
        case = base(0, sp=sp)
        if keys:
            local(case, 3, 0x97)
            case["result"] = 0x97
        yield f"SP {sp:04x}", case, sp != 0xfffc
    # Stop before the stub tries to consume the crossing argument/frame.
    pushed = 12 if keys else 10  # two pointers vs three bytes, then far return
    for distance in range(1, pushed + 2, 2):
        sp = (0x3e if keys else 0x12e) + distance
        case = base(1, sp=sp, stop=1)
        put(case, 0xe0000, 0xa5)
        put(case, 0xf0000, 0x5a)
        yield f"first call SP {sp:04x}", case, distance < pushed
    case = base(1 if not keys else 0)
    put(case, 0x349d6, 0x5000fa6d, 4)  # window +0592 starts at FFFF
    put(case, 0x5ffff, 0)
    put(case, 0x60000, 1)
    put(case, 0x50000, 0)
    case["final"] = {0x60000: 0}
    if not keys:
        case["al"]["1"] = 1
        case["targets"][1] = (0x3d0, 0x2f)
    yield "window word crosses", case, True


def keys_cases():
    up = base(1, counter=0x1234)
    up["al"]["2"] = 0xc048
    local(up, 4, 1, 2)
    put(up, 0x349fa, 4, when=4)
    put(up, 0x384e4, 0, when=4)
    local(up, 3, 0x63, 5)
    up.update(targets={3: (0, 0x68d), 4: (0xba, 0x290b), 5: (0x3f1, 0x137)},
              count=5, result=0x63, final={0x349f9: 4, 0x384e4: 1, 0x50592: 0, 0x50593: 0})
    yield "Up, live mode and saved key", up, False

    for mode in (0, 5, 0xff):
        for clear in (0, 1):
            case = base(mode, counter=0xbeef)
            local(case, 3, 0xa7)
            put(case, 0x384e4, clear)
            if not clear:
                local(case, 3, 0x6b, 1)
            case.update(result=0xa7 if clear else 0x6b, count=1-clear,
                        final={0x349f9: mode, 0x50592: 0, 0x50593: 0, 0x384e4: 1})
            yield f"no input {mode} clear {clear}", case, False

    # The counter clear precedes even the no-prompt path. Its two bytes
    # can include the saved key; the disjoint neighbor must not clear it.
    for offset in (0x7ff9, 0x7ffa, 0x7ffb):
        case = base(5)
        local(case, 3, 0xa7)
        put(case, 0x349d6, 0xe0000000 + offset - 0x592, 4)
        case.update(count=0, result=0xa7 if offset == 0x7ff9 else 0)
        yield f"counter vs saved key {offset:04x}", case, False

    again = base(1)
    again["al"].update({"2": ord("E"), "5": ord("E")})
    local(again, 4, 0, 2)
    local(again, 2, 0, 3)  # display reopens the same loop
    put(again, 0x349fa, 3, when=3)
    again.update(result=ord("E"), count=6, final={0x349f9: 3})
    yield "repeat after display changes done", again, False

    for key, delta in (("P", 4), ("K", 6), ("M", 2)):
        case = base(1)
        put(case, 0x36aaf, 255)
        local(case, 4, 0x80, 2)
        wall = 3 if key == "P" else 4
        case["al"].update({"2": ord(key), str(wall): 0x9876})
        local(case, 2, 1, wall+2)
        case.update(targets={wall: (0x3d5, 0x2a), wall+1: (0x3d5, 0x39)},
                    count=wall+2, result=ord(key), final={0x36aaf: (255+delta) % 8, 0x36ab0: 0x76})
        yield f"wide turn {key}", case, False

    for mode in (1, 2):
        for stop in (None, 6):
            case = base(mode, stop=stop)
            put(case, 0x50594, 0x8081, 2)
            put(case, 0x349ed, 0x1234, 2)
            case["al"].update({"2": ord("S"), "5": ord("L")})
            local(case, 4, 0, 2)
            put(case, 0x349e5, 0x9876, 2, when=6)
            case.update(targets={6: (0x8c, 0x25)}, count=6 if stop else 7,
                        final={0x50594: 0x82, 0x50595: 0x80, 0x349ed: 0x34 if stop else 0x76,
                               0x349ee: 0x12 if stop else 0x98})
            yield f"mode {mode} search then look stop {stop}", case, False

    tile = base(4)
    put(tile, 0x349f9, 1)
    tile["al"]["9"] = ord("K")
    local(tile, 4, 1, 9)
    tile.update(count=10, result=ord("K"), final={0x36aaf: 6})
    yield "three banners then tile left", tile, False
    yield from boundaries(True)


def move_cases():
    # With options off, the comparator is call 5. Its stub's flags are
    # seeded independently of AX. P has different effects in the two menus.
    for field in (2, 3):
        case = base(1)
        case["al"].update({"1": field, "5": 0, "7": ord("P"), "8": 0x1201})
        put(case, 0x36ddf, 0x7e, when=5)
        case.update(compare=False, targets={5: (0xaf8, 0xc10), 7: (0x3c5, 0x2a)},
                    final={0x36ddf: 0x7e if field == 2 else 0, 0x36b00: 255, 0x36b05: 255})
        if field == 2:
            case["targets"].update({8: (0, 0x4df), 9: (0, 0x73b)})
        else:
            case["targets"][8] = (0x8ae, 0xdc)
        yield f"field {field} P despite AX zero", deepcopy(case), False
        case["al"]["5"] = 0xaaaa
        yield f"field {field} P with AX nonzero", case, False

        case = base(1, seed=101)
        case["al"].update({"1": field, "5": 0xaaaa})
        local(case, 1, 0x80, 6)
        case.update(compare=True, targets={6: (0, 0), 7: (0, 0x73b)})
        yield f"field {field} equality and changed move flag", deepcopy(case), False
        case["al"]["5"] = 0
        yield f"field {field} equality with AX zero", case, False

    case = base(1, stop=3)
    put(case, 0x36de0, 1, when=1)
    case["al"].update({"1": 2, "2": 0})
    case["targets"] = {2: (0, 0x5ee), 3: (0xaf8, 0xb0b)}
    case["resume"] = 0xe2f
    yield "list result in DX only", case, False

    for mode in (1, 2, 4):
        for word in (0xfe, 0xff, 0x8000):
            case = base(mode, counter=word)
            case["al"]["1"] = 1
            first = (0x3d5, 0x2f) if mode == 1 else (0, 0x818)
            case.update(targets={1: first if word < 255 else (0x3d0, 0x2f)},
                        final={0x50592: 0xfe if word < 255 else 0, 0x50593: 0})
            yield f"mode {mode} counter {word}", case, False
    # At 7FFE the saved BP replaces a zero counter before the compare.
    for offset in (0x7ff8, 0x7ffe):
        case = base(1)
        put(case, 0x349d6, 0xe0000000 + offset - 0x592, 4)
        put(case, 0xe0000 + offset, 0, 2)
        if offset == 0x7ffe:
            case.update(targets={1: (0x3d0, 0x2f)}, count=3, final={0xe7ffe: 0, 0xe7fff: 0})
        else:
            case["al"]["1"] = 1
            case.update(targets={1: (0x3d5, 0x2f), 2: (0, 0x73b)}, count=6)
        yield f"counter vs saved BP {offset:04x}", case, False

    for stop in (1, 2, 3):
        case = base(5, stop=stop)
        case["final"] = {0x36b00: 0x12, 0x36b05: 0x34}
        yield f"refuse cleanup {stop}", case, False
    yield from boundaries(False)


if __name__ == "__main__":
    if sys.argv[2] == "keys":
        check("keys", "0068_0989", keys_cases, witness)
    elif sys.argv[2] == "move":
        check("move", "0068_0D6D", move_cases, witness)
    else:
        raise ValueError("expected keys or move")
