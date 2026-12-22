#!/usr/bin/env python3
"""Recompute the table in docs/re/U86_SPELL_IDENTITIES_2.md from GAME.OVR and START.EXE.

  u86_spell_table.py --game-dir DIR           print the generated block
  u86_spell_table.py --game-dir DIR --check   compare it with the document
  u86_spell_table.py --game-dir DIR --write   replace it in the document

Every value is decoded from the game files. Prints offsets, sizes and hashes only.
"""
import argparse
import hashlib
import sys
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz  # noqa: E402

DOC = Path(__file__).resolve().parents[2] / "docs/re/U86_SPELL_IDENTITIES_2.md"
BEGIN, END = "<!-- table: begin -->", "<!-- table: end -->"
PINS = {
    "GAME.OVR": "872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614",
    "START.EXE": "d825df2b",  # prefix
}
ROWS = [0x1162, 0x1499, 0x17E9, 0x1A16, 0x1A4F, 0x1ACC, 0x225D,
        0x234C, 0x2604, 0x263D, 0x2F99, 0x302A, 0x30A2]
UNIT, INSTALLER, WORKER, TABLE, SPELL_ID = 0x86, 0x3413, 0x08C3, 0x6B84, 0x681B
SHAPE = ("push mov sub mov push mov push mov push mov push mov push lea push push "
         "mov push push lcall push call mov pop retf").split()


def need(ok, text):
    if not ok:
        raise SystemExit("FAIL: " + text)


def decode(code, start):
    """Instructions from start up to and including the first far return."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)
    out = []
    for ins in md.disasm(code[start:], start):
        out.append(ins)
        if ins.mnemonic == "retf":
            return out
    raise SystemExit(f"FAIL: no far return after +{start:04X}h")


def word(raw, at):
    return raw[at] | raw[at + 1] << 8


def installed(code, unit):
    """{stub offset: [(cell, address of the offset-word store)]} from the installer."""
    table = {}
    body = decode(code, INSTALLER)
    for a, b, c, d in zip(body, body[1:], body[2:], body[3:]):
        # mov ax,offset / mov dx,segment / mov [cell],ax / mov [cell+2],dx
        if not (a.bytes[0] == 0xB8 and b.bytes[0] == 0xBA and c.bytes[0] == 0xA3
                and bytes(d.bytes[:2]) == b"\x89\x16"):
            continue
        cell = word(c.bytes, 1)
        if word(d.bytes, 2) != cell + 2:
            continue
        need(word(b.bytes, 1) == unit["memory_segment"], f"segment at +{b.address:04X}h")
        need(b.address + 1 in unit["fixups"], f"no relocation at +{b.address + 1:04X}h")
        table.setdefault(word(a.bytes, 1), []).append((cell, c.address))
    return table


def row(code, unit, table, start):
    name = f"+{start:04X}h"
    ins = decode(code, start)
    size = ins[-1].address + ins[-1].size - start
    body = code[start:start + size]
    need([i.mnemonic for i in ins] == SHAPE and size == 45, name + " has another shape")
    need(ins[3].bytes[0] == 0xA0 and word(ins[3].bytes, 1) == SPELL_ID, name + " spell ID load")
    options = []
    for k in (5, 7, 9, 11):
        need(ins[k].bytes[0] == 0xB0, name + " option load")
        options.append(ins[k].bytes[1])
    frame, dest = ins[2].bytes[2], 0x100 - ins[13].bytes[2]
    literal = word(ins[16].bytes, 1)
    pool = code[literal:start]
    need(len(pool) == pool[0] + 1, name + " literal does not end at the entry")
    copy, call = ins[19], ins[21]
    need(word(copy.bytes, 1) == 0x0B0B and word(copy.bytes, 3) == 0x0AF8, name + " copy target")
    need(copy.address + 3 in unit["fixups"], name + " copy segment is not relocated")
    need((call.address + 3 + word(call.bytes, 1)) & 0xFFFF == WORKER, name + " worker target")
    entries = [n for n, target in enumerate(unit["entries"]) if target == start]
    need(len(entries) == 1, name + " entry count")
    stub = 0x20 + 5 * entries[0]
    cells = sorted(table.get(stub, []))
    need(cells and all((c - TABLE) % 4 == 0 for c, _ in cells), name + " is not installed")
    ident = f"`OVL_0086_{start:04X}`"
    return (
        f"| {ident} | [{start:04X}h,{start + size:04X}h) | {unit['ovr_offset'] + start:05X}h "
        f"| `{hashlib.sha256(body).hexdigest()}` |",
        f"| {ident} | `{unit['memory_segment']:04X}:{stub:04X}` | {entries[0]} | "
        + ", ".join(f"{c:04X}h ({(c - TABLE) // 4})" for c, _ in cells) + " | "
        + ", ".join(f"+{s:04X}h" for _, s in cells) + " |",
        f"| {ident} | +{ins[3].address:04X}h | {', '.join(f'{v:02X}h' for v in options)} "
        f"| CS:{literal:04X}h | {len(pool)} | `{hashlib.sha256(pool).hexdigest()[:16]}` "
        f"| {frame:02X}h | [BP-{dest:02X}h] | +{copy.address:04X}h | +{call.address:04X}h |",
    )


def generate(game):
    raw = {}
    for name, pin in PINS.items():
        raw[name] = (game / name).read_bytes()
        need(hashlib.sha256(raw[name]).hexdigest().startswith(pin), name + " hash")
    exe, ovr = raw["START.EXE"], raw["GAME.OVR"]
    units = find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)
    unit = next(u for u in units if u["stub_para"] == UNIT)
    code = ovr[unit["ovr_offset"]:unit["ovr_offset"] + unit["code_size"]]
    table = installed(code, unit)
    rows = [row(code, unit, table, start) for start in ROWS]
    heads = (
        ("Bodies. Each is 45 bytes and 25 instructions.",
         "| Function | Span | File offset | SHA-256 |", 4),
        ("Installed pointers.",
         "| Function | Stub | Entry | Cells (spell IDs) | Offset-word stores in `OVL_0086_3413` |", 5),
        ("What each body does. Options are the low bytes of the four words pushed after the "
         "spell ID, in push order. Literal bytes include the length byte; the hash is the "
         "first 16 digits of its SHA-256.",
         "| Function | Load of `DS:681B` | Options | Literal | Literal bytes | Literal hash "
         "| Frame | Destination | Copy call | Worker call |", 10),
    )
    out = []
    for k, (title, head, columns) in enumerate(heads):
        out += [title, "", head, "|" + "---|" * columns] + [r[k] for r in rows] + [""]
    return "\n".join(out).rstrip() + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--game-dir", type=Path, required=True)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    block = generate(args.game_dir)
    if not (args.check or args.write):
        print(block, end="")
        return
    text = DOC.read_text()
    head, rest = text.split(BEGIN + "\n")
    old, tail = rest.split(END)
    if args.write:
        DOC.write_text(head + BEGIN + "\n" + block + END + tail)
    else:
        need(old == block, "the document does not match the game files")
        print(f"OK: {len(ROWS)} rows match the game files")


if __name__ == "__main__":
    main()
