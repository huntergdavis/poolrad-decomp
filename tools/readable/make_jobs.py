#!/usr/bin/env python3
"""Write one job folder per recovered dos16 routine, smallest first.

    make_jobs.py --out /path/to/readable [--limit N] [--refresh-kit]

Output (outside the repository):
    OUT/kit/                   same_code.py, job_check.py, headers, NAMES.md, STYLE.md: all a job needs
    OUT/jobs/NNN_<ROUTINE>/    TASK.md  CONTEXT.md  NAMES_FOR_THIS_JOB.md  original.c  work/new.c  check.sh
    OUT/jobs.tsv               number, routine, lines, folder (the job list, smallest first)
    OUT/JOB-TEMPLATE.md        the one page every TASK.md is made from
--refresh-kit rewrites only kit/, NAMES_FOR_THIS_JOB.md and TASK.md (after names.h grew), and keeps the
work and results of every job. No game bytes are read or written: the inputs are tracked C and documents.
"""
import argparse
import csv
import glob
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TEMPLATE = os.path.join(ROOT, "docs", "readable", "JOB-TEMPLATE.md")
KIT_FILES = [
    ("tools/readable/same_code.py", "tools/readable/same_code.py"),
    ("tools/readable/job_check.py", "tools/readable/job_check.py"),
    ("tools/readable/shim/assert.h", "tools/readable/shim/assert.h"),
    ("include/poolrad/recovered/dos16_handlers.h", "include/poolrad/recovered/dos16_handlers.h"),
    ("include/poolrad/recovered/names.h", "include/poolrad/recovered/names.h"),
    ("include/poolrad/readable/dos_helpers.h", "include/poolrad/readable/dos_helpers.h"),
    ("src/recovered/dos16.h", "src/recovered/dos16.h"),
    ("docs/readable/NAMES.md", "NAMES.md"),
    ("docs/readable/names.csv", "names.csv"),
    ("docs/readable/STYLE.md", "STYLE.md"),
]
ID_RE = re.compile(r"\b(OVL|RES)_([0-9A-F]{4})_([0-9A-F]{4})\b")


def routine_id(path, text):
    m = ID_RE.search(text[:600])
    if m:
        return m.group(0)
    base = os.path.basename(path)
    m = re.match(r"overlay_u([0-9a-f]+)_handler_([0-9a-f]+)_dos16\.c", base)
    if m:
        return "OVL_%04X_%04X" % (int(m.group(1), 16), int(m.group(2), 16))
    m = re.match(r"resident_([0-9a-f]+)_([0-9a-f]+)_dos16\.c", base)
    return "RES_%s_%s" % (m.group(1).upper(), m.group(2).upper()) if m else base


def names_rows():
    with open(os.path.join(ROOT, "docs", "readable", "names.csv"), newline="") as fh:
        return list(csv.DictReader(fh))


def names_for(text, rid, rows):
    calls = set(m.group(1).upper() + ":" + m.group(2).upper() for m in re.finditer(r"DOS16_CALL_FAR\((\w+),\s*(\w+)\)", text))
    nears = set(m.group(1).upper() for m in re.finditer(r"DOS16_CALL_NEAR\((\w+)\)", text))
    hexes = set(int(h, 16) for h in re.findall(r"\b0[xX]([0-9A-Fa-f]{2,4})\b", text))
    out = []
    for r in rows:
        why = None
        if r["far_call"] and r["far_call"].upper() in calls:
            why = "the file calls %s (DOS16_CALL_FAR)" % r["far_call"]
        elif r["near_call"] and r["near_call"].upper() in nears:
            why = "the file calls near %s (DOS16_CALL_NEAR)" % r["near_call"]
        elif r["id"] == rid:
            why = "this is the routine itself"
        elif r["value"] and r["kind"] in ("ds_global", "char_field", "effect_number", "constant", "code_literal"):
            try:
                v = int(r["value"], 0)
            except ValueError:
                continue
            if v >= 0x20 and v in hexes:
                why = "the number %s appears in the file: use the name ONLY if it is used as that kind of thing (%s)" % (r["value"], r["kind"])
        if why:
            out.append((r, why))
    return out


_DOC_INDEX = None


def doc_index():
    """One pass over docs/re: routine id -> table rows that mention it; and the file names."""
    global _DOC_INDEX
    if _DOC_INDEX is None:
        rows, names = {}, []
        for path in sorted(glob.glob(os.path.join(ROOT, "docs", "re", "*.md"))):
            base = os.path.basename(path)
            names.append(base)
            with open(path, encoding="utf-8", errors="replace") as fh:
                for line in fh:
                    if "|" in line and "`" in line:
                        for m in re.finditer(r"`((?:OVL|RES)_[0-9A-F]{4}_[0-9A-F]{4})`", line):
                            rows.setdefault(m.group(1), []).append("- %s: %s" % (base, re.sub(r"\s+", " ", line.strip())[:700]))
        _DOC_INDEX = (rows, names)
    return _DOC_INDEX


def context_for(rid, rows):
    """Short lines from merged documents that mention the routine."""
    index, names = doc_index()
    lines = index.get(rid, [])[:6]
    key = rid.split("_", 1)[1].replace("_", "").lower()
    files = [n for n in names if key in n.lower().replace("_", "")][:6]
    return lines, files


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as fh:
        fh.write(text)


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--refresh-kit", action="store_true")
    args = ap.parse_args(argv)
    out = os.path.abspath(args.out)
    if os.path.commonpath([out, ROOT]) == ROOT:
        print("refusing to write inside the repository", file=sys.stderr)
        return 2
    kit = os.path.join(out, "kit")
    for src, dst in KIT_FILES:
        os.makedirs(os.path.dirname(os.path.join(kit, dst)), exist_ok=True)
        shutil.copyfile(os.path.join(ROOT, src), os.path.join(kit, dst))
    template = open(TEMPLATE).read()
    write(os.path.join(out, "JOB-TEMPLATE.md"), template)

    sources = []
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "recovered", "*.c"))):
        text = open(path, encoding="utf-8", errors="replace").read()
        if '#include "dos16.h"' in text:
            sources.append((len(text.splitlines()), path, text))
    sources.sort(key=lambda t: (t[0], t[1]))
    if args.limit:
        sources = sources[:args.limit]
    rows = names_rows()
    tsv = ["number\troutine\tlines\tfolder\tsource"]
    for n, (lines, path, text) in enumerate(sources, 1):
        rid = routine_id(path, text)
        folder = "%03d_%s" % (n, rid)
        job = os.path.join(out, "jobs", folder)
        rel = os.path.relpath(path, ROOT)
        matches = names_for(text, rid, rows)
        ctx_lines, ctx_files = context_for(rid, rows)
        task = (template.replace("{ROUTINE}", rid).replace("{FOLDER}", folder).replace("{LINES}", str(lines))
                .replace("{SOURCE}", rel))
        write(os.path.join(job, "TASK.md"), task)
        nm = ["# Names that may apply to %s" % rid, "",
              "From NAMES.md (see ../../kit/NAMES.md). proven/derived/unknown/conflict as there. Use only what fits.", ""]
        for r, why in matches:
            nm.append("- `%s` (%s, %s): %s%s" % (("PR_" + r["name"]) if r["kind"] not in ("routine",) else r["name"],
                                                r["id"], r["confidence"], why,
                                                "; call alias `call_%s`" % r["name"] if r["kind"] == "routine" and (r["far_call"] or r["near_call"]) else ""))
        if not matches:
            nm.append("(none: keep addresses as names)")
        write(os.path.join(job, "NAMES_FOR_THIS_JOB.md"), "\n".join(nm) + "\n")
        c = ["# What the merged documents say about %s" % rid, ""]
        c += ctx_lines or ["(no document row mentions this routine by id)"]
        c += ["", "Documents whose file name carries the address (read them in the repository `docs/re/`, not here): " +
              (", ".join(ctx_files) or "none")]
        write(os.path.join(job, "CONTEXT.md"), "\n".join(c) + "\n")
        if not args.refresh_kit or not os.path.exists(os.path.join(job, "original.c")):
            shutil.copyfile(path, os.path.join(job, "original.c"))
            if not os.path.exists(os.path.join(job, "work", "new.c")):
                os.makedirs(os.path.join(job, "work"), exist_ok=True)
                shutil.copyfile(path, os.path.join(job, "work", "new.c"))
        write(os.path.join(job, "check.sh"), "#!/bin/sh\ncd \"$(dirname \"$0\")\" && python3 ../../kit/tools/readable/job_check.py .\n")
        os.chmod(os.path.join(job, "check.sh"), 0o755)
        tsv.append("%d\t%s\t%d\t%s\t%s" % (n, rid, lines, folder, rel))
    write(os.path.join(out, "jobs.tsv"), "\n".join(tsv) + "\n")
    print("%d jobs in %s (smallest %d lines, largest %d lines)" % (len(sources), os.path.join(out, "jobs"), sources[0][0], sources[-1][0]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
