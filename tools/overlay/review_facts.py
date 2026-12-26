#!/usr/bin/env python3
"""Checks the byte claims of an identity document against GAME.OVR and START.EXE.

    review_facts.py docs/re/U_MIXED_HELIUM_1_IDENTITIES.md [--facts] [--checker]

It reads four kinds of tables, found by their header row:
  bodies       | Function | Span |          span, file offset, sizes, SHA-256
  stores       | Function | `MOV AX` |      the installer's store of a stub pointer
  call sites   | Function | Call sites |    every `CALLER` +site, far stubs, "N near sites",
                                         and that no caller has less than the status claimed
  behaviour    | Function | What it is |    every +offset is an instruction of the body,
                                         every "quote" is in the text table
  citations    in the section "## Factor 2"    each state cell or record field is named in the document
                                         cited for it: `X` ([DOC](path)), or a clause
                                         "X, Y and Z in [DOC](path)" of a paragraph
  texts        | Function | Text offset |   the Pascal string, and that the body loads its offset
Every function in the bodies table needs a call site or a store.
--facts prints all call sites, stores and accesses that the bytes hold.
--checker also runs check_dos16_handlers.py. Exit status 1 if any claim fails.
It says nothing about meaning: whether the C or the argument is right is the reviewer's work.
"""
import collections
import csv
import hashlib
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
import credited_without_identity                     # noqa: E402
import start_unit_rows                               # noqa: E402
from overlay_inventory import find_units, parse_mz   # noqa: E402

DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
OVR_SHA = "872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614"
EXE_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
NAME = r"OVL_[0-9A-F]{4}_[0-9A-F]{4}"


def key(name):
    return int(name[4:8], 16), int(name[9:], 16)


class Game:
    def __init__(self, ovr=None, exe=None, pinned=True):
        from capstone import Cs, CS_ARCH_X86, CS_MODE_16
        self.ovr = ovr or (DOS / "GAME.OVR").read_bytes()
        exe = exe or (DOS / "START.EXE").read_bytes()
        if pinned:
            assert hashlib.sha256(self.ovr).hexdigest() == OVR_SHA, "GAME.OVR is not the pinned file"
            assert hashlib.sha256(exe).hexdigest() == EXE_SHA, "START.EXE is not the pinned file"
        self.units = {u["stub_para"]: u for u in find_units(exe[parse_mz(exe)["header_bytes"]:], self.ovr)}
        self.segments = {u["memory_segment"]: k for k, u in self.units.items()}
        # Five stubs hold the start plus 800h (OVERLAY_FUNCTION_LEDGER.md); no other start lacks PUSH BP / MOV BP,SP.
        for u in self.units.values():
            code = self.ovr[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]
            u["entries"] = [e if code[e:e + 3] == b"\x55\x89\xe5" else e - 0x800 for e in u["entries"]]
            assert all(code[e:e + 3] == b"\x55\x89\xe5" for e in u["entries"]), "a stub leads to no routine"
        self.code = {k: self.ovr[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]] for k, u in self.units.items()}
        self.md = Cs(CS_ARCH_X86, CS_MODE_16)
        self.md.detail = True
        with open(ROOT / "docs/re/function_backlog_reconciliation.csv") as f:
            classes = {r["id"]: r["queue_classification"] for r in csv.DictReader(f)}
        with open(ROOT / "docs/re/strict_full_c_addresses.csv") as f:
            strict = [r["id"] for r in start_unit_rows.check_spelling(list(csv.DictReader(f)), "strict_full_c_addresses.csv")]
        self.status = caller_status(classes, strict, {r["id"] for r in credited_without_identity.load()})
        self.scan()

    def walk(self, unit, entry):
        """Instructions reached from entry without entering calls."""
        code, seen, todo = self.code[unit], {}, [entry]
        while todo:
            at = todo.pop()
            while at not in seen and 0 <= at < len(code):
                i = next(self.md.disasm(code[at:at + 16], at), None)
                if i is None:
                    break
                seen[at] = i
                if i.mnemonic.startswith("ret") or i.mnemonic == "iret":
                    break
                if i.mnemonic[0] == "j" or i.mnemonic.startswith("loop"):
                    if i.operands and i.operands[0].type == 2:
                        todo.append(i.operands[0].imm & 0xFFFF)
                    if i.mnemonic == "jmp":
                        break
                at += i.size
        return seen

    def target(self, segment, offset):
        """(unit, start) behind a stub address, or None."""
        unit = self.segments.get(segment)
        if unit is None or offset < 0x20 or (offset - 0x20) % 5:
            return None
        n = (offset - 0x20) // 5
        entries = self.units[unit]["entries"]
        return (unit, entries[n]) if n < len(entries) else None

    def scan(self):
        self.calls, self.stores = collections.defaultdict(set), collections.defaultdict(set)
        for name in self.status:
            if not re.fullmatch(NAME, name) or key(name)[0] not in self.units:
                continue
            unit, start = key(name)
            fixups, w = self.units[unit]["fixups"], self.walk(unit, start)
            for at, i in w.items():
                if i.mnemonic == "call" and i.operands[0].type == 2:
                    self.calls[unit, i.operands[0].imm & 0xFFFF].add((name, at, None))
                elif i.mnemonic == "lcall" and len(i.operands) == 2 and at + 3 in fixups:
                    seg, off = (o.imm & 0xFFFF for o in i.operands)
                    self.calls[self.target(seg, off)].add((name, at, "%04X:%04X" % (seg, off)))
                elif i.mnemonic == "mov" and i.op_str.startswith("dx, 0x") and at + 1 in fixups:
                    a, b = w.get(at - 3), w.get(at + 3)
                    c = w.get(at + 3 + b.size) if b else None
                    if not (a and b and c and a.op_str.startswith("ax, ")):
                        continue
                    cell, high = (re.fullmatch(r"word ptr \[(0x\w+)\], " + r, x.op_str) for x, r in ((b, "ax"), (c, "dx")))
                    if cell and high and int(high[1], 16) == int(cell[1], 16) + 2:
                        seg, off = int(i.op_str[4:], 16), int(a.op_str[4:], 0)
                        self.stores[self.target(seg, off)].add((name, at - 3, int(cell[1], 16), "%04X:%04X" % (seg, off)))


RANK = ("game_evidenced", "game_verified", "strict credit")
WITHOUT_IDENTITY = "strict credit without a game identity"   # outside RANK: it says nothing about game ownership


def caller_status(classes, strict, listed):
    """"class" or "class, credit" of every routine; `listed` are the credits without a game identity."""
    status = dict(classes)
    for name in strict:
        status[name] = status.get(name, "") + ", " + (WITHOUT_IDENTITY if name in listed else "strict credit")
    return status


def claimed(cell):
    """One status per caller from "`game_verified`; strict credit, both". None: unreadable. "all" gives one for every caller."""
    out = []
    for part in cell.split(";"):
        m = re.fullmatch(r"\s*`?([\w ]+?)`?(?:, (both|all))?\s*", part)
        if not m:
            return None, False
        if m[2] == "all":
            return ([m[1]], True) if ";" not in cell else (None, False)
        out += [m[1]] * (2 if m[2] else 1)
    return out, False


def holds(claim, status):
    """True if the tables give a caller at least the status claimed. Any other word must be its exact class."""
    kind, _, credit = status.partition(", ")
    if claim == WITHOUT_IDENTITY:
        return credit == WITHOUT_IDENTITY
    if claim not in RANK:
        return claim == kind and not credit
    have = max([RANK.index(x) for x in (kind, credit) if x in RANK], default=-1)
    return have >= RANK.index(claim)


def tables(text):
    """(heading of the second column, cells) of every table row that starts with a function name."""
    kind = None
    for line in text.splitlines():
        cells = [c.strip() for c in line.strip().strip("|").split("|")] if line.startswith("|") else []
        if not cells:
            kind = None
        elif cells[0] == "Function":
            kind = cells[1].strip("`")
        elif kind and re.fullmatch("`%s`" % NAME, cells[0]):
            yield kind, cells[0].strip("`"), cells[1:]


LINK = r"\[[^\]]+\]\(([^)#]+)\)"
STATE = r"DS:([0-9A-F]{4})(?:/([0-9A-F]{4}))?|C\+([0-9A-F]{2,3})h|\[(4[0-9A-F]{3})\]"


def citations(text):
    """(what is cited, the documents cited for it) in the section on factor 2."""
    section = re.split(r"(?m)^## ", text.partition("\n## Factor 2")[2])[0]
    for line in section.splitlines():
        if line.startswith("|"):
            for m in re.finditer(r"((?:`[^`]+`[ ,/]*(?:and )?)+)\(((?:%s(?:, | / | and )?)+)\)" % LINK, line):
                yield m[1], re.findall(LINK, m[2])
        else:
            start = 0
            for m in re.finditer(LINK, line):
                yield re.split(r"[;.] ", line[start:m.start()])[-1], [m[1]]
                start = m.end()


def uncited(text, folder):
    """Returns (number of citations checked, those whose document does not name the cell or field)."""
    count, bad = 0, []
    for what, links in citations(text):
        for x in links:
            count += 1
            if not (folder / x).is_file():
                bad.append("there is no document " + x)
        known = "\n".join((folder / x).read_text(errors="replace") for x in links if (folder / x).is_file())
        chunks = re.findall(r"`([^`]+)`", what) or [what]
        if what.rstrip().endswith("`"):   # `an expression` ([DOC](path)): the document is for its last cell
            chunks = [m[-1][0] for m in ([x for x in re.finditer(STATE, c)] for c in chunks) if m]
        else:
            chunks = [m[0] for m in re.finditer(STATE, what)]
        for cell in chunks:
            numbers = [x for x in re.fullmatch(STATE, cell).groups() if x]
            if len(numbers) == 2 and int(numbers[1], 16) == int(numbers[0], 16) + 2:
                numbers.pop()             # the segment word of a pointer that is named by its offset word
            for number in numbers:
                count += 1
                name = number.lstrip("0")
                found = (re.search(r"(?<![0-9A-F])0*%s(?![0-9A-F])" % name, known.replace("0x", " "), re.I) if name
                         else re.search(r"(?:0x0{2,3}|\+0{1,3}h)(?![0-9A-F])", known, re.I))   # offset 0 must be written as an offset
                if not found:
                    bad.append("%s is not in %s" % (cell, ", ".join(links)))
    return count, bad


def check(text, game):
    """Returns (claims checked, list of failures)."""
    bad, count, bodies, reached = [], 0, {}, set()

    def expect(ok, name, what):
        nonlocal count
        count += 1
        if not ok:
            bad.append("%s: %s" % (name, what))

    rows = list(tables(text))
    texts = collections.defaultdict(str)
    for kind, name, c in rows:
        if kind == "Text offset":
            texts[name] += c[1].strip("`") + "\n"
    for kind, name, c in rows:
        unit, start = key(name)
        code = game.code[unit]
        if kind == "Span":
            low, high = (int(x, 16) for x in re.fullmatch(r"\[(\w{4})h,(\w{4})h\)", c[0]).groups())
            body = code[low:high]
            ins = list(game.md.disasm(body, low))
            bodies[name] = body
            expect(low == start, name, "span start")
            expect(int(c[1].rstrip("h"), 16) == game.units[unit]["ovr_offset"] + low, name, "file offset")
            expect(int(c[2]) == len(body) == sum(i.size for i in ins), name, "size")
            expect(int(c[3]) == len(ins) and ins[-1].mnemonic == "retf", name, "instruction count or end")
            expect(set(game.walk(unit, start)) == {i.address for i in ins}, name, "reachable code is not the span")
            expect(c[4].strip("`") == hashlib.sha256(body).hexdigest(), name, "SHA-256")
        elif kind == "MOV AX":
            site, cell, stub = int(c[0][1:5], 16), int(re.search(r"DS:(\w{4})h", c[1])[1], 16), c[3].strip("`")
            found = [s for s in game.stores[key(name)] if s[1:] == (site, cell, stub)]
            expect(bool(found), name, "no store at %s to %s of %s" % (c[0], c[1], c[3]))
            seg, off = (int(x, 16) for x in stub.split(":"))
            expect(game.target(seg, off) == key(name) and int(c[4]) == (off - 0x20) // 5, name, "stub or entry")
            if found:
                reached.add(name)
        elif kind == "Call sites":
            caller = None
            known = game.calls[key(name)]
            for m in re.finditer(r"`(%s)`|\+(\w{4})h|stub `(\w{4}:\w{4})`" % NAME, c[0]):
                if m[1]:
                    caller = m[1]
                elif m[2]:
                    ok = any((a, b) == (caller, int(m[2], 16)) for a, b, _ in known)
                    expect(ok, name, "no relocated or near call at %s +%sh" % (caller, m[2]))
                    if ok:
                        reached.add(name)
                else:
                    seg, off = (int(x, 16) for x in m[3].split(":"))
                    expect(game.target(seg, off) == key(name) and any(s == m[3] for _, _, s in known), name, "stub " + m[3])
            for n, how in re.findall(r"(\d+) (near|far) sites", c[0]):
                expect(int(n) == sum((s is None) == (how == "near") for _, _, s in known), name, "number of %s sites" % how)
            callers = list(dict.fromkeys(re.findall("`(%s)`" % NAME, c[0])))
            statuses, every = claimed(c[1]) if len(c) == 2 else (None, False)
            if every:
                statuses *= len(callers)
            expect(statuses is not None and len(statuses) == len(callers) > 0, name, "caller status is missing or unreadable")
            for who, claim in zip(callers, statuses or []):
                expect(holds(claim, game.status.get(who, "")), name, "caller status: %s is not %s" % (who, claim))
            for who in re.findall("credited `(%s)`" % NAME, c[0]):
                expect(any(holds(x, game.status.get(who, "")) for x in ("strict credit", WITHOUT_IDENTITY)), name,
                       "%s is not credited" % who)
        elif kind == "What it is":
            w = game.walk(unit, start)
            for m in re.finditer(r"\+(\w{4})h", c[2]):
                expect(int(m[1], 16) in w, name, "+%sh is not an instruction of the body" % m[1])
            for quote in (q for q in c[1].split('"')[1::2] if len(q) > 1):
                for part in filter(None, (x.strip() for x in quote.split("..."))):
                    expect(part in texts[name], name, "quoted text is not in the text table: " + part)
        elif kind == "Text offset":
            at, want = int(c[0][:4], 16), c[1].strip("`").encode()
            expect(code[at:at + 1 + len(want)] == bytes([len(want)]) + want, name, "text at %04Xh" % at)
            loads = any(i.mnemonic == "mov" and i.op_str in ("di, 0x%x" % at, "di, %d" % at) for i in game.walk(unit, start).values())
            expect(loads, name, "the body does not load %04Xh" % at)
        else:
            expect(False, name, "unknown table: " + kind)
    expect(bool(bodies), "document", "no bodies table")
    for name in bodies:
        expect(name in reached, name, "no verified call site or store")
    for name in {n for _, n, _ in rows} - set(bodies):
        expect(False, name, "not in the bodies table")
    return count, bad


def facts(name, game):
    unit, start = key(name)
    print("\n## %s, %s" % (name, game.status.get(name, "not in the table")))
    for caller, at, stub in sorted(game.calls[key(name)], key=lambda x: (x[0], x[1])):
        print("  call  %s +%04X %s (%s)" % (caller, at, "far " + stub if stub else "near", game.status[caller]))
    for caller, at, cell, stub in sorted(game.stores[key(name)]):
        print("  store %s +%04X DS:%04X = %s (%s)" % (caller, at, cell, stub, game.status[caller]))
    for at, i in sorted(game.walk(unit, start).items()):
        print("  +%04X %-20s %s %s" % (at, i.bytes.hex(), i.mnemonic, i.op_str))


def main(arguments):
    text = Path(arguments[0]).read_text()
    game = Game()
    names = [n for k, n, _ in tables(text) if k == "Span"]
    if "--facts" in arguments:
        for name in names:
            facts(name, game)
    count, bad = check(text, game)
    cited, wrong = uncited(text, Path(arguments[0]).resolve().parent)
    count, bad = count + cited, bad + ["citation: " + x for x in wrong]
    for line in bad:
        print("FAIL", line)
    print("%d functions, %d claims checked, %d failed" % (len(names), count, len(bad)))
    failed = bool(bad)
    if "--checker" in arguments:
        for name in names:
            r = subprocess.run([sys.executable, str(ROOT / "tests/recovered/check_dos16_handlers.py"), name],
                               capture_output=True, text=True)
            print((r.stdout or r.stderr).strip().splitlines()[-1])
            failed |= r.returncode != 0
    return int(failed)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
