#!/usr/bin/env python3
"""Run same_code.py on every pair in src/readable/ (the pilot) and write docs/readable/PILOT.md.

    check_pilot.py            check only: exit 1 if a pair is not SAME or PILOT.md is stale
    check_pilot.py --write    rewrite docs/readable/PILOT.md
A readable file src/readable/X.c is compared with src/recovered/X.c.
"""
import glob
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402

ROOT = same_code.ROOT


def run():
    rows, comp = [], None
    new_files = sorted(glob.glob(os.path.join(ROOT, "src", "readable", "*.c"))) + sorted(
        glob.glob(os.path.join(ROOT, "src", "readable", "families", "*.c")))
    for new in new_files:
        old = os.path.join(ROOT, "src", "recovered", os.path.basename(new))
        r = same_code.compare("gcc", old, new, also_o0=True)
        comp = r["compiler"]
        rows.append((os.path.relpath(new, os.path.join(ROOT, "src", "readable")), r))
    return rows, comp


def render(rows, comp):
    out = ["# Pilot and family members: readable versions that compile to the same machine code", "",
           "**Generated** by `tools/readable/check_pilot.py --write`; do not edit by hand. Each `src/readable/X.c` and `src/readable/families/X.c` is compared with `src/recovered/X.c` by `tools/readable/same_code.py`.", "",
           "- Compiler: `%s` (%s)" % (comp["version"], comp["target"]),
           "- Flags: `gcc %s`" % rows[0][1]["flags"],
           "- SAME means: `.text`, `.rodata`, `.data`, `.bss` size, relocations and exported symbols are equal; debug info, names of local symbols and file names are ignored.", "",
           "| File | -O2 (the proof) | -O0 (information) | `.text` bytes | `.text` SHA-256 | old SHA-256 | new SHA-256 |", "|---|---|---|---:|---|---|---|"]
    for name, r in rows:
        out.append("| `%s` | %s | %s | %d | `%s` | `%s` | `%s` |" % (name, r["result"], r["info_O0"]["result"], r["text_bytes"],
                                                                 r["text_sha256"][:16], r["old_sha256"][:16], r["new_sha256"][:16]))
    return "\n".join(out) + "\n"


def main(argv):
    rows, comp = run()
    text = render(rows, comp)
    path = os.path.join(ROOT, "docs", "readable", "PILOT.md")
    if "--write" in argv:
        with open(path, "w") as fh:
            fh.write(text)
    bad = [n for n, r in rows if r["result"] != "SAME"]
    for n, r in rows:
        print("%-44s %s  (-O0: %s)" % (n, r["result"], r["info_O0"]["result"]))
    if bad:
        print("NOT SAME:", ", ".join(bad), file=sys.stderr)
        return 1
    if "--write" not in argv and (not os.path.exists(path) or open(path).read() != text):
        print("docs/readable/PILOT.md is stale: run check_pilot.py --write", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
