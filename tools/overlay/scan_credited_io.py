#!/usr/bin/env python3
"""Which credited rows run IN, OUT, INS, OUTS, INT, INT3 or INTO?

    scan_credited_io.py [MORE_ROWS.json ...]

Rows: every id of docs/re/strict_full_c_addresses.csv, plus the ids of each JSON list given. Each is decoded
from its entry by control flow (jumps followed, calls assumed to come back except the library's Halt), never by
searching for bytes. A row whose flow leaves what this script can follow is listed, so that "none" is not read
more widely than it was checked. Where a dos16 case file gives the body's end, bytes that the flow did not
reach are decoded in line as well and reported apart. Needs the game files; prints ids and offsets only.

Exit status 1 when a row has IN, OUT, INS or OUTS or could not be followed, else 0.
"""
import csv
import json
import os
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
from overlay_inventory import find_units, parse_mz          # noqa: E402
from resident_loader_map import unpack                      # noqa: E402
import start_unit_rows                                      # noqa: E402

DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
PORT = ("in", "out", "insb", "insw", "insd", "outsb", "outsw", "outsd")
TRAPS = ("int", "int1", "int3", "into")
HALT = {(0x0AF8, off) for off in (0x00DF, 0x00E2, 0x00E6, 0x00E9)}      # check_callee_bp.HALT


def programs():
    """(unit or segment id) -> code bytes."""
    exe, ovr = (DOS / "START.EXE").read_bytes(), (DOS / "GAME.OVR").read_bytes()
    units = {u["stub_para"]: ovr[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]
             for u in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)}
    image = bytes(unpack(exe)[0])

    def code(kind, number):
        if kind == "RES":
            return image[number * 16:number * 16 + 0x10000]
        if number in units:
            return units[number]
        d = number * 16                              # a unit header in the expanded START.EXE
        assert image[d:d + 4] == b"\xcd\x3f\x00\x00", ("no such unit", hex(number))
        offset, size = struct.unpack_from("<IH", image, d + 4)
        return ovr[offset:offset + size]
    return code


def flow(cs, code, start):
    """({offset: instruction}, [what could not be followed])."""
    out, todo, lost = {}, [start], []
    while todo:
        a = todo.pop()
        while a not in out:
            i = next(cs.disasm(code[a:a + 16], a, 1), None) if 0 <= a < len(code) else None
            if i is None:
                lost.append("nothing decodes at %04X" % a)
                break
            out[a] = i
            m, op = i.mnemonic.split()[-1], i.op_str
            direct = re.fullmatch(r"(0x)?[0-9a-f]+", op)
            if m in ("ret", "retf", "iret"):
                break
            if m == "ljmp":
                lost.append("far jump at %04X" % a)
                break
            if m == "lcall":
                pair = re.fullmatch(r"(0x[0-9a-f]+|\d+), (0x[0-9a-f]+|\d+)", op)
                if pair and (int(pair[1], 0), int(pair[2], 0)) in HALT:
                    break
            if m.startswith("j") or m.startswith("loop"):
                if not direct:
                    lost.append("indirect jump at %04X" % a)
                    break
                todo.append(int(op, 0) & 0xFFFF)
                if m == "jmp":
                    break
            a += i.size
    return out, lost


def main(arguments):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    cs = Cs(CS_ARCH_X86, CS_MODE_16)
    with (ROOT / "docs/re/strict_full_c_addresses.csv").open() as handle:
        rows = [r["id"] for r in start_unit_rows.check_spelling(list(csv.DictReader(handle)), "strict_full_c_addresses.csv")]
    credited = len(rows)
    for name in arguments:
        rows += json.loads(Path(name).read_text())
    assert len(rows) == len(set(rows)), "a row is listed twice"
    code_of, ports, traps, unfollowed, beyond = programs(), [], [], [], []
    for row in rows:
        kind, number, start = re.fullmatch(r"(OVL|RES)_([0-9A-F]{4})_([0-9A-F]{4})", row).groups()
        code, start = code_of(kind, int(number, 16)), int(start, 16)
        ins, lost = flow(cs, code, start)
        unfollowed += ["%s %s" % (row, w) for w in lost]
        for a, i in sorted(ins.items()):
            word = i.mnemonic.split()[-1]
            (ports if word in PORT else traps if word in TRAPS else []).append(
                "%s +%04X %s %s" % (row, a, i.mnemonic, i.op_str))
        case = ROOT / "tests/recovered/dos16_cases" / (row + ".json")
        if case.is_file():
            end = json.loads(case.read_text())["end"]
            if any(a >= end or a < start for a in ins):
                unfollowed.append("%s flow leaves the case file's body" % row)
            reached = {b for a, i in ins.items() for b in range(a, a + i.size)}
            a = start
            while a < end:
                i = next(cs.disasm(code[a:a + 16], a, 1), None) if a not in reached else None
                if i is not None and i.mnemonic.split()[-1] in PORT + TRAPS:
                    beyond.append("%s +%04X %s %s (no path reaches it)" % (row, a, i.mnemonic, i.op_str))
                a += i.size if i is not None else 1
    print("rows: %d credited + %d given = %d" % (credited, len(rows) - credited, len(rows)))
    for title, found in (("IN, OUT, INS, OUTS", ports), ("INT, INT3, INTO", traps),
                         ("not followed", unfollowed), ("in bytes no path reaches", beyond)):
        print("%s: %d" % (title, len(found)))
        for line in found:
            print("  " + line)
    return 1 if ports or unfollowed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
