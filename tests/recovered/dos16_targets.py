"""Argument bytes of far calls through a pointer: read them from the callee's RETF n.

A case file says how many argument bytes an outside routine removes. For an LCALL
through memory nothing in the call names the routine, so this reads the targets
from the program itself: every place that stores a fixed far pointer into the
cell the call reads,

    mov ax,off / mov dx,seg / mov [cell],ax / mov [cell+2],dx

which is what the compiler writes for "p := @routine". Every target must end in
RETF with exactly the case file's "args". For a table [reg+address] the slots are
read four bytes apart up to the first one without such a store; a slot behind a
gap is not seen. Slot 0 is left out when a direct LCALL uses that cell (cells_of).

What this does not see: a pointer that reaches the cell another way (a block
move, a load from a file, a store through a register). A call whose cell has no
such store, or whose target cannot be followed, is reported as not known and
rests on the case file.

    dos16_targets.py CASEFILE...     report the indirect calls of these case files
"""
import re
import struct

if not __debug__:
    raise SystemExit("dos16_targets.py needs assertions: run Python without -O")     # -O strips every assert, and so every check

STORE = re.compile(rb"\xb8(..)\xba(..)\xa3(..)\x89\x16(..)", re.S)
PROLOGUE = b"\x55\x89\xe5"
HALT = (0x0AF8, 0x00E9)


def decoder():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    cs = Cs(CS_ARCH_X86, CS_MODE_16)
    cs.detail = True
    return cs


def returns_of(code, start, tables=None, seen=None):
    """({(mnemonic, n)}, complete) along the paths from start.

    tables {site: targets} says where a jump through memory goes; without it such a
    jump leaves the answer incomplete. seen, if given, gets the addresses walked.
    """
    cs, todo, found, complete = decoder(), [start], set(), True
    tables, seen = tables or {}, set() if seen is None else seen
    while todo:
        a = todo.pop()
        if a in seen:
            continue
        seen.add(a)
        i = next(cs.disasm(code[a:a + 16], a, 1), None) if 0 <= a < len(code) else None
        if i is None:
            complete = False
            continue
        m = i.mnemonic
        if m in ("ret", "retf", "iret"):
            found.add((m, int(i.op_str or "0", 0)))
            continue
        direct = i.op_str[:1].isdigit() and "[" not in i.op_str
        if m == "jmp" and a in tables:
            todo += tables[a]
            continue
        if m == "ljmp" or m == "jmp" and not direct:
            complete = False
            continue
        if m == "lcall" and direct and tuple(int(x, 16) for x in i.op_str.split(", ")) == HALT:
            continue
        if m.startswith("j") or m.startswith("loop"):
            todo.append(int(i.op_str, 0) & 0xFFFF)
        if m != "jmp":
            todo.append(a + i.size)
    return found, complete


def stores(program):
    """{cell: {(segment, offset)}}: every fixed far pointer the program's code stores."""
    out = {}
    for code in (program["resident"], program["ovr"]):
        for match in STORE.finditer(code):
            off, seg, low, high = (struct.unpack("<H", g)[0] for g in match.groups())
            if high == low + 2:
                out.setdefault(low, set()).add((seg, off))
    return out


def follow(program, seg, off):
    """({(mnemonic, n)} of the routine at seg:off, where it starts), or (None, why not)."""
    image, ovr = program["resident"], program["ovr"]
    at, origin = seg * 16 + off, 0
    if image[at:at + 2] != b"\xcd\x3f":       # a resident routine, walked inside its own segment
        code, start, origin = image[seg * 16:seg * 16 + 0x10000], off, seg * 16
    else:                                     # an overlay stub: the unit's header is at seg:0
        head = seg * 16
        if image[head:head + 4] != b"\xcd\x3f\x00\x00" or off < 32 or (off - 32) % 5:
            return None, "not a stub of a unit"
        offset, size = struct.unpack_from("<IH", image, head + 4)
        code, start = ovr[offset:offset + size], struct.unpack_from("<H", image, at + 2)[0]
        if code[start:start + 3] != PROLOGUE and start >= 0x800 and code[start - 0x800:start - 0x800 + 3] == PROLOGUE:
            start -= 0x800                    # some stub words hold the start plus 800h
    if code[start:start + 3] != PROLOGUE:
        return None, "no Pascal prologue at the target"
    found, complete = returns_of(code, start)
    if not complete or not found:
        return None, "its returns cannot all be followed"
    return found, origin + start


def called_directly(program, at):
    """Whether some LCALL [at] names the cell without an index: then it is its own variable."""
    needle = b"\xff\x1e" + struct.pack("<H", at)
    return needle in program["resident"] or needle in program["ovr"]


def cells_of(insn, stored, program):
    """(the cells an LCALL [mem] may read, a note): one cell, or for [reg+table] the filled slots.

    The compiler addresses an array that starts at 1 from four bytes before it, so
    slot 0 of a table is left out when a direct LCALL uses that cell.
    """
    from capstone import x86
    m = insn.operands[0].mem
    at = m.disp & 0xFFFF
    if m.segment or m.index:
        return [], ""
    if not m.base:
        return ([at] if at in stored else []), ""
    cells, note = [], ""
    if at in stored and called_directly(program, at):
        note = "; slot 0 (%04Xh) is left out, a direct call uses it" % at
    elif at in stored:
        cells = [at]
    k = at + 4
    while k in stored:
        cells.append(k)
        k += 4
    return cells, note


def check(row_id, sites, program):
    """sites: [(instruction, args)]. Report lines; raises when a followed target differs."""
    stored, lines = stores(program), []
    for insn, args in sites:
        where = "%s +%04X %s %s" % (row_id, insn.address, insn.mnemonic, insn.op_str)
        cells, note = cells_of(insn, stored, program)
        targets = sorted({t for c in cells for t in stored[c]})
        good, unknown = [], []
        for seg, off in targets:
            found, detail = follow(program, seg, off)
            if found is None:
                unknown.append("%04X:%04X (%s)" % (seg, off, detail))
                continue
            if found != {("retf", args)}:
                raise AssertionError((row_id, "the callee does not end in RETF %d" % args, hex(insn.address),
                                      "%04X:%04X" % (seg, off), sorted(found)))
            good.append("%04X:%04X" % (seg, off))
        if good:
            lines.append("%s: args %d = RETF n of %d stored target(s) %s%s" % (
                where, args, len(good), " ".join(good), note))
        if unknown or not targets:
            lines.append("%s: args %d NOT KNOWN, from the case file: %s%s" % (
                where, args, ", ".join(unknown) or "no fixed pointer is stored in the cell", note))
    return lines


def load_program(dos, ovr_sha, exe_sha):
    """START.EXE as its loader expands it, and GAME.OVR, from the original files."""
    from hashlib import sha256
    from pathlib import Path
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/overlay"))
    from resident_loader_map import unpack
    ovr, exe = (dos / "GAME.OVR").read_bytes(), (dos / "START.EXE").read_bytes()
    assert sha256(ovr).hexdigest() == ovr_sha and sha256(exe).hexdigest() == exe_sha
    return dict(resident=bytes(unpack(exe)[0]), ovr=ovr)


def main():
    import json
    import sys
    from pathlib import Path
    import check_dos16_handlers as C
    for name in sys.argv[1:]:
        row = json.loads(Path(name).read_text())
        C.check_numbers(row)
        if any("indirect" in c for c in row["calls"]):
            C.indirect_args(row, list(decoder().disasm(C.program(row)[0][row["start"]:row["end"]], row["start"])))


if __name__ == "__main__":
    main()
