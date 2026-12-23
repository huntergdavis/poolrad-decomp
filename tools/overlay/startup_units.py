#!/usr/bin/env python3
"""Checks src/recovered/startup_units.c against START.EXE and GAME.OVR.

The table must be the 48 far calls at the start of the main program, in order. A unit marked empty
must reach exactly 55 89 E5 5D CB, for an overlay unit as the last bytes of the unit; a unit marked
as real code must not. Media: POOLRAD_DOS_DIR or resources/DOS/POOLRAD.
"""
import os
import re
import sys
from pathlib import Path

import resident_loader_map

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "src/recovered/startup_units.c"
EMPTY = bytes.fromhex("5589e55dcb")
ROW = re.compile(r'\{0x(\w{4}), 0x(\w{4}), 0x(\w{4}), (?:"(\w+)"|NULL), (\w+)\},')


def rows(text):
    """(call offset, segment, offset, ID or None, is it empty) for every line of the table."""
    out = []
    for at, seg, off, name, stub in ROW.findall(text):
        if stub != "NULL" and stub != name.lower():
            raise SystemExit("REFUSED: %s has the stub %s" % (name, stub))
        out.append((int(at, 16), int(seg, 16), int(off, 16), name or None, stub != "NULL"))
    return out


def problems(table, image, overlay):
    """What does not agree with the unpacked image and GAME.OVR."""
    found = []
    if len(table) != 48:
        found.append("%d rows, not 48" % len(table))
    for number, (at, seg, off, name, empty) in enumerate(table):
        where = "row %d, %04Xh -> %04X:%04X" % (number, at, seg, off)
        call = b"\x9a" + off.to_bytes(2, "little") + seg.to_bytes(2, "little")
        if at != 6 + 5 * number or image[at:at + 5] != call:
            found.append(where + ": START.EXE has another call there")
            continue
        stub = seg * 16
        if image[stub:stub + 2] == b"\xcd\x3f":  # an overlay unit: file offset, code size, entry 0
            start = int.from_bytes(image[stub + 4:stub + 8], "little")
            size = int.from_bytes(image[stub + 8:stub + 10], "little")
            entry = int.from_bytes(image[stub + 34:stub + 36], "little")
            body = overlay[start + entry:start + size]
            address = entry
        else:
            body = image[stub + off:stub + off + 5]
            address = stub + off
        if (body == EMPTY) != empty:
            found.append(where + (": the original is not empty" if empty else ": the original is empty"))
        if name and int(name.rsplit("_", 1)[1], 16) != address:
            found.append(where + ": %s is not at that address" % name)
    if image[6 + 5 * 48] == 0x9A:
        found.append("a 49th call follows")
    return found


def main():
    media = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
    exe, overlay = (media / "START.EXE").read_bytes(), (media / "GAME.OVR").read_bytes()
    image = resident_loader_map.unpack(exe)
    table = rows(SOURCE.read_text())
    found = problems(table, bytes(image if isinstance(image, (bytes, bytearray)) else image[0]), overlay)
    for line in found:
        print("REFUSED: " + line)
    if not found:
        print("OK: 48 calls in order, %d empty initializations, %d with real code"
              % (sum(r[4] for r in table), sum(not r[4] for r in table)))
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
