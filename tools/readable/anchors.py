#!/usr/bin/env python3
"""Collect ANCHORS: routines whose meaning the project's own documents state.

    anchors.py [--write]    print the count; --write writes docs/readable/anchors.tsv

An anchor is a row: routine id, kind, text, source file, line. Kinds:
  title    the title of a merged document about that routine ("# U86 +2217 Cure Blindness"):
           the document's own name for it
  text     an identity row whose second column is a game text the routine shows or is named
           by (`| `OVL_0086_2217` | "can see" | ...`)
  literal  a row that says which Pascal literal sits at which address of the routine
           (`| `OVL_009E_1081` | 1078h | `is Cured` |`)
  spell    "spell ID n" in a document whose title names the routine
Only short texts already in the repository are quoted, and only as found. Nothing is guessed:
a document without a recognisable title or row gives no anchor.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402

ROOT = same_code.ROOT
OUT = os.path.join(ROOT, "docs", "readable", "anchors.tsv")
TITLE_A = re.compile(r"^# U([0-9A-F]{2,3}) \+([0-9A-F]{3,4})\b:?\s*(.*)$")
TITLE_B = re.compile(r"^# U([0-9A-F]{2,3}) (.+?) at \+([0-9A-F]{3,4})\b\s*$")
TITLE_C = re.compile(r"^# U([0-9A-F]{2,3}) (.+?) \+([0-9A-F]{3,4})\s*$")
VAGUE = re.compile(r"local body|source gate|complete|bounded|entry|census|whole|first|second|third|prefix|window|bound|"
                   r"tail|loop|record|helper$|^caller$|callee|contract|exit|stub|fixture|recon", re.I)
ROW_TEXT = re.compile(r"^\| `((?:OVL|RES)_[0-9A-F]{4}_[0-9A-F]{4})` \| \"([^\"|]{2,60})\"(?: or \"([^\"|]{2,60})\")? \|")
ROW_LITERAL = re.compile(r"^\| `((?:OVL|RES)_[0-9A-F]{4}_[0-9A-F]{4})` \| ([0-9A-F]{3,4})h \| `([^`|]{2,60})` \|")
SPELL = re.compile(r"[Ss]pell ID (\d+)")


def unit4(u):
    return "%04X" % int(u, 16)


def collect():
    rows = []
    for path in sorted(glob.glob(os.path.join(ROOT, "docs", "re", "*.md"))):
        base = os.path.basename(path)
        with open(path, encoding="utf-8", errors="replace") as fh:
            lines = fh.read().splitlines()
        title_id = None
        if lines:
            t = lines[0]
            m = TITLE_A.match(t)
            if m and m.group(3).strip() and not VAGUE.search(m.group(3)):
                title_id = "OVL_%s_%s" % (unit4(m.group(1)), m.group(2).zfill(4))
                rows.append((title_id, "title", m.group(3).strip(), base, 1, ""))
            else:
                for rx, idx in ((TITLE_B, (1, 3, 2)), (TITLE_C, (1, 3, 2))):
                    m = rx.match(t)
                    if m and not VAGUE.search(m.group(idx[2])):
                        title_id = "OVL_%s_%s" % (unit4(m.group(idx[0])), m.group(idx[1]).zfill(4))
                        rows.append((title_id, "title", m.group(idx[2]).strip(), base, 1, ""))
                        break
        for n, line in enumerate(lines, 1):
            m = ROW_TEXT.match(line)
            if m:
                rows.append((m.group(1), "text", m.group(2) + ((" / " + m.group(3)) if m.group(3) else ""), base, n, ""))
                continue
            m = ROW_LITERAL.match(line)
            if m:
                rows.append((m.group(1), "literal", m.group(3), base, n, "literal at %sh" % m.group(2)))
        if title_id:
            for n, line in enumerate(lines[:40], 1):
                m = SPELL.search(line)
                if m:
                    rows.append((title_id, "spell", "spell ID " + m.group(1), base, n, ""))
                    break
    seen, out = set(), []
    for r in rows:
        if r not in seen:
            seen.add(r)
            out.append(r)
    return out


def main(argv):
    rows = collect()
    ids = sorted(set(r[0] for r in rows))
    kinds = {}
    for r in rows:
        kinds.setdefault(r[1], set()).add(r[0])
    print("%d anchor rows for %d routines (%s)" % (len(rows), len(ids), ", ".join("%s %d" % (k, len(v)) for k, v in sorted(kinds.items()))))
    if "--write" in argv:
        with open(OUT, "w") as fh:
            fh.write("routine\tkind\ttext\tdetail\tsource\tline\n")
            for r in sorted(rows):
                fh.write("%s\t%s\t%s\t%s\tdocs/re/%s\t%d\n" % (r[0], r[1], r[2].replace("\t", " "), r[5], r[3], r[4]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
