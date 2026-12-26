#!/usr/bin/env python3
"""Check one readable-C job: python3 job_check.py JOB_DIR

JOB_DIR holds original.c (never edited) and work/new.c (the model's version). The result
is decided by same_code.py, never by the model:
  SAME        the version is saved as best.c and the failure count starts again
  DIFFERENT   the first difference is printed; three DIFFERENT or ERROR in a row end the job:
              work/new.c is put back to best.c (or the original) and RESULT.txt says GAVE_UP
RESULT.txt always holds ONE line:  ROUTINE VERDICT checks=N best=changed|unchanged lines=K sha=...
"""
import difflib
import hashlib
import json
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402

MAX_FAILS = 3
MAX_CHECKS = 12


def read(path):
    with open(path, "rb") as fh:
        return fh.read()


def main(argv):
    if len(argv) != 1:
        print(__doc__)
        return 2
    job = os.path.abspath(argv[0])
    name = os.path.basename(job)
    old, new, best = (os.path.join(job, "original.c"), os.path.join(job, "work", "new.c"), os.path.join(job, "best.c"))
    state_path = os.path.join(job, ".state.json")
    state = json.load(open(state_path)) if os.path.exists(state_path) else {"checks": 0, "fails": 0, "over": False}
    result_path = os.path.join(job, "RESULT.txt")
    if state["over"]:
        print("The job is over:", open(result_path).read().strip())
        return 0
    state["checks"] += 1
    os.makedirs(os.path.join(job, "history"), exist_ok=True)
    shutil.copyfile(new, os.path.join(job, "history", "try_%02d.c" % state["checks"]))
    try:
        r = same_code.compare(os.environ.get("SAME_CODE_CC", "gcc"), old, new, also_o0=False)
        verdict, detail = r["result"], r["first_difference"] or ""
    except same_code.ToolError as exc:
        verdict, detail = "ERROR", "\n".join(str(exc).splitlines()[:12])
    if verdict == "SAME":
        shutil.copyfile(new, best)
        state["fails"] = 0
    else:
        state["fails"] += 1
    final = verdict
    if verdict != "SAME" and (state["fails"] >= MAX_FAILS or state["checks"] >= MAX_CHECKS):
        shutil.copyfile(best if os.path.exists(best) else old, new)
        state["over"] = True
        final = "GAVE_UP"
    elif state["checks"] >= MAX_CHECKS:
        state["over"] = True
    shown = best if os.path.exists(best) else old
    changed = sum(1 for l in difflib.unified_diff(read(old).decode("utf-8", "replace").splitlines(),
                                                  read(shown).decode("utf-8", "replace").splitlines(), lineterm="", n=0)
                  if l[:1] in "+-" and l[:3] not in ("+++", "---"))
    line = "%s %s checks=%d best=%s lines=%d sha=%s" % (name, final, state["checks"],
                                                         "changed" if changed else "unchanged", changed,
                                                         hashlib.sha256(read(shown)).hexdigest()[:12])
    with open(result_path, "w") as fh:
        fh.write(line + "\n")
    with open(state_path, "w") as fh:
        json.dump(state, fh)
    print(line)
    if verdict != "SAME":
        print("first difference / error:", detail)
        if final == "GAVE_UP":
            print("STOP. work/new.c was put back to the last SAME version (best.c). Do not edit any more.")
        else:
            print("Undo your LAST group of changes (copy the unchanged text back from best.c or the original), then check again. "
                  "Failures in a row: %d of %d." % (state["fails"], MAX_FAILS))
    return 0 if verdict == "SAME" else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
