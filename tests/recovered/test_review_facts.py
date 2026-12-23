#!/usr/bin/env python3
"""Shows that review_facts.py notices wrong claims and wrong bytes. Needs the game files."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
import review_facts as F   # noqa: E402

DOC = (ROOT / "docs/re/U_MIXED_HELIUM_1_IDENTITIES.md").read_text()


def changed(old, new, part=None):
    """The document with old changed to new, once, in the first line that holds part."""
    lines = DOC.splitlines()
    n = next(n for n, line in enumerate(lines) if line.startswith("|") and old in line and (part or "") in line)
    lines[n] = lines[n].replace(old, new, 1)
    return "\n".join(lines)


def main():
    game = F.Game()
    failures = 0

    def report(what, bad, want):
        nonlocal failures
        ok = any(want in line for line in bad) if want else not bad
        failures += not ok
        print("%-4s %-34s %s" % ("ok" if ok else "MISS", what, bad[0] if bad else "no failure"))

    report("document as written", F.check(DOC, game)[1], None)
    for what, old, new, part, want in (
            ("wrong SHA-256", "797107cf", "797107ce", None, "SHA-256"),
            ("wrong file offset", "| E402h |", "| E403h |", None, "file offset"),
            ("wrong span end", "1F8Dh)", "1F8Ch)", None, "size"),
            ("wrong instruction count", "| 118 |", "| 117 |", None, "instruction count"),
            ("wrong caller", "OVL_001C_2F2D", "OVL_001C_2775", "Call", None),
            ("wrong call site", "+307Eh", "+307Fh", None, "no relocated or near call"),
            ("caller status too high", "| `game_evidenced` |", "| `game_verified` |", "+0092h", "caller status"),
            ("caller status without credit", "| `game_verified` |", "| strict credit |", "+307Eh", "caller status"),
            ("unknown caller status", "| `game_evidenced` |", "| `game_evident` |", "+0092h", "caller status"),
            ("one status too few", ", both |", " |", "+043", "caller status"),
            ("caller called credited", "`OVL_002F_007A`", "credited `OVL_002F_007A`", "+0092h", "is not credited"),
            ("wrong number of sites", "9 near sites", "8 near sites", None, "number of near sites"),
            ("wrong stub", "003B:0025", "003B:002A", None, "stub"),
            ("wrong store site", "+3690h", "+3696h", None, "no store"),
            ("wrong table cell", "DS:6C40h", "DS:6C44h", None, "no store"),
            ("wrong entry number", "| 48 |", "| 47 |", None, "stub or entry"),
            ("offset inside an instruction", "+1F84h", "+1F85h", None, "not an instruction"),
            ("wrong text offset", "1E1Eh", "1E1Fh", None, "text at"),
            ("wrong text", "A battle begins", "A bottle begins", "1E1Eh", "text at"),
            ("wrong quote in the argument", "A battle begins", "A bottle begins", "Starts a battle", "quoted text"),
            ("text the body does not load", "| `OVL_0033_1E31` | 1E1Eh | `A battle begins...` |",
             "| `OVL_0033_1E31` | 1234h | `X` |", None, "text at")):
        if what == "wrong caller":
            text, want = DOC.replace("`OVL_001C_2F2D` +307Eh", "`OVL_001C_2775` +307Eh"), "no relocated or near call"
            assert text != DOC
        else:
            text = changed(old, new, part)
        report(what, F.check(text, game)[1], want)

    folder = ROOT / "docs/re"
    report("citations as written", F.uncited(DOC, folder)[1], None)
    cell = "`DS:681B` with 40h ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md))"
    for what, old, new, want in (
            ("document without the cell, table", cell, "`DS:681B` ([U86_PROCVARS_3413.md](RESIDENT_PARTY_COUNT.md))", "DS:681B is not in"),
            ("cell the document does not name", cell, "`DS:6C95/6C97` ([a](U86_CURE_LIGHT_WOUNDS_106B_CPU.md))", "DS:6C95/6C97 is not in"),
            ("cited document is missing", cell, "`DS:681B` ([a](NO_SUCH_FILE.md))", "DS:681B is not in"),
            ("cited document is missing, field C+00h", cell, "`C+00h` ([a](NO_SUCH_FILE.md))", "there is no document NO_SUCH_FILE.md"),
            ("field C+00h the document does not name", cell, "`C+00h` ([a](DS_681B_SPELL_ID.md))", "C+00h is not in"),
            ("wrong field in the introduction", "C+104h, the next pointer,", "C+105h, the next pointer,", "C+105h is not in")):
        assert DOC.count(old) == 1, what
        report(what, F.uncited(DOC.replace(old, new), folder)[1], want)

    body = re.search(r"\| `OVL_0033_1E31` \| \S+ \| (\w+)h", DOC)
    at = int(body[1], 16)
    ovr = bytearray(game.ovr)
    ovr[at + 0x60] ^= 1
    report("one changed byte in GAME.OVR", F.check(DOC, F.Game(bytes(ovr), pinned=False))[1], "SHA-256")
    try:
        F.Game(bytes(ovr))
        report("changed GAME.OVR is refused", [], "refused")
    except AssertionError as e:
        report("changed GAME.OVR is refused", [str(e)], "not the pinned file")

    fixups = game.units[0x2F]["fixups"]          # OVL_002F_007A +0092h calls OVL_0033_1E31
    game.units[0x2F]["fixups"] = type(fixups)(x for x in fixups if x != 0x95)
    assert len(game.units[0x2F]["fixups"]) == len(fixups) - 1
    game.scan()
    report("removed relocation of a call", F.check(DOC, game)[1], "no relocated or near call at OVL_002F_007A")
    game.units[0x2F]["fixups"] = fixups
    fixups = game.units[0x86]["fixups"]          # OVL_0086_3413 +3690h stores OVL_0086_266B
    game.units[0x86]["fixups"] = type(fixups)(x for x in fixups if x != 0x3694)
    game.scan()
    report("removed relocation of a store", F.check(DOC, game)[1], "no store at +3690h")
    print("%d not noticed" % failures)
    return int(failures != 0)


if __name__ == "__main__":
    sys.exit(main())
