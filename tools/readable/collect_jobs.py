#!/usr/bin/env python3
"""Collect finished jobs: python3 collect_jobs.py OUT_DIR [--copy-to DIR]

Trusts no RESULT.txt: best.c of every job is checked again against its original.c with
same_code.py, and only a still-SAME file that differs from the original counts as done.
Writes OUT_DIR/results.tsv. --copy-to puts the accepted files, under the original file
names, into DIR (for example src/readable/ in a checkout).
"""
import csv
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402


def main(argv):
    out = argv[0]
    copy_to = argv[argv.index("--copy-to") + 1] if "--copy-to" in argv else None
    rows = [["number", "routine", "lines", "folder", "source", "verdict", "accepted"]]
    with open(os.path.join(out, "jobs.tsv")) as fh:
        jobs = list(csv.DictReader(fh, delimiter="\t"))
    accepted = 0
    for j in jobs:
        job = os.path.join(out, "jobs", j["folder"])
        best, orig = os.path.join(job, "best.c"), os.path.join(job, "original.c")
        verdict, ok = "not started", 0
        if os.path.exists(best):
            with open(best, "rb") as a, open(orig, "rb") as b:
                changed = a.read() != b.read()
            try:
                verdict = same_code.compare("gcc", orig, best, also_o0=False)["result"]
            except same_code.ToolError:
                verdict = "ERROR"
            ok = int(verdict == "SAME" and changed)
            if verdict == "SAME" and not changed:
                verdict = "SAME (unchanged)"
        if ok and copy_to:
            os.makedirs(copy_to, exist_ok=True)
            shutil.copyfile(best, os.path.join(copy_to, os.path.basename(j["source"])))
        accepted += ok
        rows.append([j["number"], j["routine"], j["lines"], j["folder"], j["source"], verdict, ok])
    with open(os.path.join(out, "results.tsv"), "w") as fh:
        fh.write("\n".join("\t".join(str(c) for c in r) for r in rows) + "\n")
    print("%d of %d jobs accepted (re-checked SAME and improved)" % (accepted, len(jobs)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
