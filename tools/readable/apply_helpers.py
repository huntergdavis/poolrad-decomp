#!/usr/bin/env python3
"""Replace the local copies of the repeated helpers by the shared ones, and prove it.

    apply_helpers.py --census            only count helpers and shapes (no compiles)
    apply_helpers.py --apply [--limit N] for each of the dos16 routines: rewrite, run
                                         same_code.py, keep the result only if SAME
    apply_helpers.py --write-doc         rewrite docs/readable/HELPERS.md from the last run

A helper is recognised by its SHAPE: its text with comments removed, white space folded,
its own name and its parameter names replaced. Results go to src/readable/shared_helpers/
under the original file name; a failed rewrite leaves no file. The last run is kept in
tools/readable/helpers_run.json (the file list, the verdicts and the compiler).
"""
import collections
import glob
import hashlib
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402

ROOT = same_code.ROOT
OUT_DIR = os.path.join(ROOT, "src", "readable", "shared_helpers")
RUN_JSON = os.path.join(HERE, "helpers_run.json")
DOC = os.path.join(ROOT, "docs", "readable", "HELPERS.md")
FN_RE = re.compile(r"^(static\s+(?:inline\s+)?[\w\s\*]+?\b(\w+)\(([^)]*)\))\s*\n\{", re.M)
# shape hash (first 6 hex of md5) -> shared name in include/poolrad/readable/dos_helpers.h
CANON = {
    "7196c9": "push_al", "f2e8e1": "push_frame_far_pointer", "209a9e": "frame_address", "bb8098": "push_cs_pointer",
    "16d2a1": "push_local_address", "fe4e38": "frame_below", "610209": "push_far_pointer", "2e5fd5": "push_frame_address",
    "dafa89": "push_far_pointer_at", "c9a17a": "push_local_address_below", "fab2a7": "push_frame_word", "4e6425": "clear_ah",
    "b8179b": "push_ax", "db5c3b": "clear_ah_after_xor", "1932ed": "frame_byte", "e29d6c": "frame_store8",
    "bce95b": "push_frame_address16", "af70ee": "push_live_member", "b8b7da": "frame_word", "c8abb8": "push_target",
    "f58ba8": "load_live_member", "5358a5": "push_far_pointer_at_ss", "0bc51f": "push_ds_pointer_6826", "bdcdc1": "frame_store16",
}
SKIP = re.compile(r"^(body|ovl_|call_|spell|routine|handler|pr_)")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def shape(sig, body, name):
    sig, body = strip_comments(sig), strip_comments(body)
    params = [p.strip().split()[-1].strip("*") for p in re.search(r"\(([^)]*)\)", sig).group(1).split(",") if p.strip()]
    text = sig + body
    for i, p in enumerate(params):
        if p not in ("m", "c"):
            text = re.sub(r"\b%s\b" % re.escape(p), "P%d" % i, text)
    return hashlib.md5(re.sub(r"\s+", " ", text).replace(name, "FN").encode()).hexdigest()[:6]


def functions(text):
    """Yield (name, shape_hash, start, end) of the static helper functions, with the span
    widened over the comment block directly above."""
    for m in FN_RE.finditer(text):
        i = m.end() - 1
        depth = 0
        for j in range(i, len(text)):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
        start, end = m.start(), j + 1
        above = text[:start].rstrip("\n")
        if above.endswith("*/"):
            k = above.rfind("/*")
            if k >= 0 and "\n\n" not in above[k:]:
                start = k
        while text[end:end + 1] == "\n":
            end += 1
            if text[end - 2:end] == "\n\n":
                break
        yield m.group(2), shape(m.group(1), text[i:j + 1], m.group(2)), start, end


def dos16_files():
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "recovered", "*.c"))):
        with open(path, encoding="utf-8", errors="replace") as fh:
            text = fh.read()
        if '#include "dos16.h"' in text:
            out.append((path, text))
    return out


def rewrite(text):
    """Returns (new_text, {old_name: shared_name}) or (text, {}) if nothing matches."""
    found = [(n, h, s, e) for n, h, s, e in functions(text) if h in CANON and not SKIP.match(n)]
    if not found:
        return text, {}
    mapping = {n: CANON[h] for n, h, s, e in found}
    out, pos = [], 0
    for n, h, s, e in found:
        out.append(text[pos:s])
        pos = e
    out.append(text[pos:])
    new = "".join(out)
    for old, canon in sorted(mapping.items()):
        if old != canon:
            new = re.sub(r"(?<![\w.>])%s(?=\()" % re.escape(old), canon, new)
    new = new.replace('#include "dos16.h"\n', '#include "dos16.h"\n#include "poolrad/readable/dos_helpers.h"\n', 1)
    return new, mapping


def census():
    shapes, total = collections.Counter(), 0
    names = collections.defaultdict(collections.Counter)
    for path, text in dos16_files():
        for n, h, s, e in functions(text):
            if SKIP.match(n):
                continue
            total += 1
            shapes[h] += 1
            names[h][n] += 1
    covered = sum(c for h, c in shapes.items() if h in CANON)
    return total, shapes, names, covered


def apply(limit=0):
    os.makedirs(OUT_DIR, exist_ok=True)
    results, comp = [], None
    for k, (path, text) in enumerate(dos16_files()):
        if limit and k >= limit:
            break
        name = os.path.basename(path)
        new, mapping = rewrite(text)
        target = os.path.join(OUT_DIR, name)
        if not mapping:
            results.append({"file": name, "verdict": "no shared helper", "helpers": {}})
            continue
        with open(target, "w") as fh:
            fh.write(new)
        try:
            r = same_code.compare("gcc", path, target, also_o0=False)
            comp = r["compiler"]
            verdict = r["result"]
            detail = r["first_difference"] or ""
        except same_code.ToolError as exc:
            verdict, detail = "ERROR", str(exc).splitlines()[1] if len(str(exc).splitlines()) > 1 else str(exc)
        if verdict != "SAME":
            os.remove(target)
        results.append({"file": name, "verdict": verdict, "helpers": mapping, "detail": detail[:160]})
        print("%-48s %s" % (name, verdict), flush=True)
    with open(RUN_JSON, "w") as fh:
        json.dump({"compiler": comp, "results": results}, fh, indent=1)
    return results


def write_doc():
    total, shapes, names, covered = census()
    with open(RUN_JSON) as fh:
        run = json.load(fh)
    res = run["results"]
    same = [r for r in res if r["verdict"] == "SAME"]
    failed = [r for r in res if r["verdict"] not in ("SAME", "no shared helper")]
    uses = collections.Counter(n for r in same for n in set(r["helpers"].values()))
    out = ["# Shared helpers: census and proof", "",
           "**Generated** by `tools/readable/apply_helpers.py --write-doc` from the last `--apply` run; do not edit by hand.",
           "The helpers are in `include/poolrad/readable/dos_helpers.h`; the rewritten routines are in `src/readable/shared_helpers/`.", "",
           "## Census over the %d routines that include `dos16.h`" % len(res), "",
           "- %d local helper functions (not counting `body` and the routine's own functions) with %d different shapes." % (total, len(shapes)),
           "- %d of them (%d%%) have one of the %d shapes with a shared name (every shape that occurs at least three times, except the ones whose text uses a file's own enum names)." % (covered, round(100 * covered / total), len(CANON)),
           "- A shape is the text without comments, with the function's name and its parameter names replaced.", "",
           "## Proof (`same_code.py`, -std=c11 -O2, %s)" % (run["compiler"]["version"] if run["compiler"] else "-"), "",
           "- %d routines rewritten to use the shared helpers: **%d SAME** (kept), %d not SAME (dropped, no file), %d without a shared helper." % (
               len(same) + len(failed), len(same), len(failed), len(res) - len(same) - len(failed)), "",
           "| Shared helper | Shape (md5) | Original names | Copies | Routines kept SAME |", "|---|---|---|---:|---:|"]
    for h, canon in sorted(CANON.items(), key=lambda kv: -shapes.get(kv[0], 0)):
        out.append("| `%s` | %s | %s | %d | %d |" % (canon, h, ", ".join("`%s`" % n for n, _ in names[h].most_common(4)), shapes.get(h, 0), uses.get(canon, 0)))
    if failed:
        out += ["", "## Not SAME (dropped)", "", "| File | Verdict | First difference |", "|---|---|---|"]
        for r in failed:
            out.append("| `%s` | %s | %s |" % (r["file"], r["verdict"], re.sub(r".*/unit\.c:", "unit.c:", r["detail"]).replace("|", "/")))
    with open(DOC, "w") as fh:
        fh.write("\n".join(out) + "\n")


def main(argv):
    if "--census" in argv:
        total, shapes, names, covered = census()
        print("%d helpers, %d shapes, %d covered by %d shared names" % (total, len(shapes), covered, len(CANON)))
        for h, c in shapes.most_common(30):
            print(c, h, CANON.get(h, "-"), names[h].most_common(2))
        return 0
    if "--apply" in argv:
        limit = int(argv[argv.index("--limit") + 1]) if "--limit" in argv else 0
        apply(limit)
        return 0
    if "--write-doc" in argv:
        write_doc()
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
