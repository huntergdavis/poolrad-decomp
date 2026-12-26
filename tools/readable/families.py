#!/usr/bin/env python3
"""Group the recovered dos16 routines by shape, to do the readable work once per family.

    families.py [--write]     print the summary; --write rewrites docs/readable/FAMILIES.md

Shape of a routine = the token stream of its file (after the shared helpers of apply_helpers.py replace the local copies) with comments, #include lines, the
DOS16_CALL_* declarations and the macro uses removed, numbers replaced by N, call targets
(call_XXXX_YYYY, call_near_XXXX) by CALL, names written in capitals (enum constants) by K, and
every other name that is not part of the dos16 vocabulary (rd8, push16, set_al, cmp8 ...) by ID.
So operations, their order and the control flow count; constants, call targets and names do not.

  exact family   identical token streams
  near family    3-gram Dice similarity >= 0.90 to the family's first (smallest) member
Only the proven count is claimed: this says which routines LOOK alike, not that they are alike
in meaning, and nothing here changes a routine.
"""
import collections
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402
import apply_helpers  # noqa: E402

ROOT = same_code.ROOT
DOC = os.path.join(ROOT, "docs", "readable", "FAMILIES.md")
THRESHOLD = 0.90
TOKEN = re.compile(r"[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+|\d+|->|==|!=|<=|>=|&&|\|\||<<|>>|\S")


def vocabulary():
    with open(os.path.join(ROOT, "src", "recovered", "dos16.h"), encoding="utf-8") as fh:
        text = fh.read()
    names = set(re.findall(r"\b(?:static inline|static)\s+[\w\s\*]+?\b(\w+)\(", text))
    names |= {"machine", "cpu", "bool", "true", "false", "return", "if", "else", "static", "void", "for", "while",
              "uint8_t", "uint16_t", "uint32_t", "int16_t", "int", "unsigned", "const", "sizeof", "enum",
              "c", "m", "ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ds", "es", "ss", "ip", "flags"}
    return names


def tokens(text, vocab):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    text = "\n".join(l for l in text.splitlines() if not l.lstrip().startswith("#") and not l.startswith("DOS16_CALL_") and not l.startswith("DOS16_HANDLER"))
    out = []
    for t in TOKEN.findall(text):
        if re.match(r"0[xX]|\d", t):
            out.append("N")
        elif re.match(r"call_(near_)?\w+$", t):
            out.append("CALL")
        elif re.match(r"[A-Z][A-Z0-9_]*$", t) and t not in vocab:
            out.append("K")
        elif re.match(r"[A-Za-z_]", t) and t not in vocab:
            out.append("ID")
        else:
            out.append(t)
    return out


def grams(toks):
    return collections.Counter(tuple(toks[i:i + 3]) for i in range(len(toks) - 2))


def dice(a, b):
    inter = sum((a & b).values())
    return 2.0 * inter / (sum(a.values()) + sum(b.values())) if a and b else 0.0


def routine_id(path, text):
    m = re.search(r"\b(OVL|RES)_[0-9A-F]{4}_[0-9A-F]{4}\b", text[:600])
    return m.group(0) if m else os.path.basename(path)


def analyse(threshold=None):
    threshold = threshold or THRESHOLD
    vocab = vocabulary()
    items = []
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "recovered", "*.c"))):
        with open(path, encoding="utf-8", errors="replace") as fh:
            text = fh.read()
        if '#include "dos16.h"' not in text:
            continue
        toks = tokens(apply_helpers.rewrite(text)[0], vocab)  # the shared helper names unify the styles
        items.append({"id": routine_id(path, text), "file": os.path.basename(path), "toks": toks,
                      "key": " ".join(toks), "grams": grams(toks), "lines": len(text.splitlines())})
    items.sort(key=lambda i: (len(i["toks"]), i["id"]))
    exact = collections.defaultdict(list)
    for it in items:
        exact[it["key"]].append(it)
    groups = sorted(exact.values(), key=lambda g: (-len(g), len(g[0]["toks"])))
    # near families: greedy over the exact groups, smallest first, against the representative
    reps = []
    near = []
    for g in sorted(exact.values(), key=lambda g: len(g[0]["toks"])):
        placed = False
        for fam in reps:
            rep = fam[0][0]
            if abs(len(rep["toks"]) - len(g[0]["toks"])) > 0.25 * max(len(rep["toks"]), 1):
                continue
            s = dice(rep["grams"], g[0]["grams"])
            if s >= threshold:
                fam.append(g)
                fam_sims = near[reps.index(fam)]
                fam_sims.append(s)
                placed = True
                break
        if not placed:
            reps.append([g])
            near.append([1.0])
    return items, groups, reps, near


def render(items, groups, reps, near, looser):
    exact_multi = [g for g in groups if len(g) > 1]
    in_exact = sum(len(g) for g in exact_multi)
    fams = sorted(zip(reps, near), key=lambda rn: -sum(len(g) for g in rn[0]))
    near_multi = [(f, s) for f, s in fams if sum(len(g) for g in f) > 1]
    in_near = sum(sum(len(g) for g in f) for f, s in near_multi)
    out = ["# Families of recovered routines", "",
           "**Generated** by `tools/readable/families.py --write`; do not edit by hand. Which routines look alike, so that the readable work can be done once per family. It does not say the routines mean the same.", "",
           "Shape = the token stream of the file with comments, includes and call declarations removed, numbers -> N, call targets -> CALL, capital names -> K, other names -> ID. See the script for the exact rule.", "",
           "- **%d** routines (every file that includes `dos16.h`)." % len(items),
           "- **Exact families** (identical shape, 2 or more members): **%d** families holding **%d** routines (%d%%); the largest has %d members." % (
               len(exact_multi), in_exact, round(100 * in_exact / len(items)), len(exact_multi[0]) if exact_multi else 0),
           "- **Near families** (3-gram Dice >= %.2f to the smallest member, 2 or more routines): **%d** families holding **%d** routines (%d%%)." % (
               THRESHOLD, len(near_multi), in_near, round(100 * in_near / len(items))),
           "- Routines in a family of their own (no look-alike): **%d**." % (len(items) - in_near),
           "- For information, with a looser rule: %s." % "; ".join(
               "Dice >= %.2f: %d routines in %d families" % (t, n, f) for t, (n, f) in sorted(looser.items(), reverse=True)), "",
           "## Exact families", "", "| Members | Tokens | Routines |", "|---:|---:|---|"]
    for g in exact_multi:
        out.append("| %d | %d | %s |" % (len(g), len(g[0]["toks"]), ", ".join("`%s`" % i["id"] for i in g)))
    out += ["", "## Near families (shape alike by at least %.0f%%)" % (THRESHOLD * 100), "",
            "| Routines | Tokens (smallest) | Lowest similarity | Members |", "|---:|---:|---:|---|"]
    for f, s in near_multi:
        members = [i for g in f for i in g]
        out.append("| %d | %d | %.2f | %s |" % (len(members), len(f[0][0]["toks"]), min(s),
                                                 ", ".join("`%s`" % i["id"] for i in members)))
    return "\n".join(out) + "\n"


def main(argv):
    items, groups, reps, near = analyse()
    looser = {}
    for t in (0.80, 0.70):
        _, _, r2, n2 = analyse(t)
        multi = [f for f in r2 if sum(len(g) for g in f) > 1]
        looser[t] = (sum(sum(len(g) for g in f) for f in multi), len(multi))
    text = render(items, groups, reps, near, looser)
    if "--write" in argv:
        with open(DOC, "w") as fh:
            fh.write(text)
    print("\n".join(text.splitlines()[5:12]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
