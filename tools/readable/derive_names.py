#!/usr/bin/env python3
"""Derive names along the call graph from the anchors, and collect evidence for fields.

    derive_names.py --graph GRAPH.json [--write]

Input: docs/readable/anchors.tsv (anchors.py), the call graph (graph.json of draft #2373:
nodes, edges with from/to), docs/readable/names.csv (names that already exist) and the dos16
sources. Output with --write: docs/readable/derived_routines.csv, docs/readable/DERIVED.md and
docs/readable/FIELD_EVIDENCE.md.

Routines (A, B, D, E of the owner's rule)
  anchored     the routine has an anchor of its own: nothing is derived
  one anchor   its NEAREST anchored callers (going up, stopping at an anchor) are one routine:
               the name carries that anchor's context:  <context>_helper_<offset>
  several      only the words ALL nearest anchors have in common (cure_helper_<offset>, never
               cure_blindness_helper); with no common word the name is neutral
  everywhere   reached (transitively) from at least 25% of all anchors: neutral util_<offset>
  none         no anchor above it: unknown, the id stays the name
Every derived name is marked `derived`, lists the anchors it rests on and is never a fact.
A routine that names.csv already names is left alone.

Fields (C)
  Offsets accessed through ES:DI in the dos16 sources, with the anchored routines that touch
  them. A name for a field needs at least two independent anchors (different routines, different
  documents) or one existing document; a field that an existing document names differently is
  listed as a conflict and keeps its address.
"""
import collections
import csv
import glob
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import same_code  # noqa: E402

ROOT = same_code.ROOT
RD = os.path.join(ROOT, "docs", "readable")
STOP = set("a an the of at for to and or in on caller helper handler spell routine message item unit complete local is are be not any it its with from this that".split())
EVERYWHERE = 0.25


def slug(text):
    words = re.findall(r"[A-Za-z0-9]+", text.lower())
    return "_".join([w for w in words if w not in STOP][:3]) or "anchor"


def words(text):
    return set(w for w in re.findall(r"[a-z0-9]+", text.lower()) if w not in STOP and not w.isdigit())


def load_anchors():
    anchors = collections.defaultdict(list)
    with open(os.path.join(RD, "anchors.tsv"), newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            anchors[r["routine"]].append(r)
    return anchors


def anchor_name(rows):
    """The anchor's own words: prefer the document title, then a game text."""
    for kind in ("title", "text"):
        for r in rows:
            if r["kind"] == kind:
                return r["text"]
    return rows[0]["text"]


def load_graph(path):
    with open(path) as fh:
        g = json.load(fh)
    routines = [n for n, v in g["nodes"].items() if v.get("kind") == "routine"]
    callers = collections.defaultdict(set)
    for e in g["edges"]:
        callers[e["to"]].add(e["from"])
    return routines, callers


def nearest_anchors(r, callers, anchored):
    """Nearest anchored callers of r (stop at an anchor); and all transitive callers' anchors."""
    near, seen, stack = set(), {r}, [r]
    while stack:
        x = stack.pop()
        for p in callers.get(x, ()):
            if p in seen:
                continue
            seen.add(p)
            if p in anchored:
                near.add(p)
            else:
                stack.append(p)
    return near


def all_anchor_ancestors(r, callers, anchored):
    seen, stack, found = {r}, [r], set()
    while stack:
        x = stack.pop()
        for p in callers.get(x, ()):
            if p not in seen:
                seen.add(p)
                stack.append(p)
                if p in anchored:
                    found.add(p)
    return found


def derive(routines, callers, anchors):
    with open(os.path.join(RD, "names.csv"), newline="") as fh:
        named = set(r["id"] for r in csv.DictReader(fh) if r["kind"] == "routine")
    anchored = set(anchors)
    label = {a: anchor_name(rows) for a, rows in anchors.items()}
    out, stats = [], collections.Counter()
    for r in sorted(routines):
        if r in anchored or r in named:
            stats["anchored"] += 1
            continue
        near = nearest_anchors(r, callers, anchored)
        total = all_anchor_ancestors(r, callers, anchored)
        if not total:
            stats["unknown"] += 1
            continue
        off = r.split("_")[-1]
        if len(total) >= EVERYWHERE * len(anchored):
            name, rule = "util_" + off, "everywhere (%d of %d anchors reach it)" % (len(total), len(anchored))
            stats["everywhere"] += 1
        elif len(near) == 1:
            a = next(iter(near))
            name, rule = "%s_helper_%s" % (slug(label[a]), off), "one nearest anchor"
            stats["one"] += 1
        else:
            common = set.intersection(*[words(label[a]) for a in near]) if near else set()
            if common:
                name, rule = "%s_helper_%s" % ("_".join(sorted(common)), off), "several nearest anchors, common words"
                stats["several_common"] += 1
            else:
                name, rule = "util_" + off, "several nearest anchors, nothing in common"
                stats["several_neutral"] += 1
        out.append({"routine": r, "name": name, "confidence": "derived", "rule": rule,
                    "nearest_anchors": "; ".join("%s (%s)" % (a, label[a]) for a in sorted(near))[:900],
                    "anchors_above": len(total)})
    stats["total"] = len(routines)
    return out, stats


FIELD_RE = re.compile(r"\b(rd8|rd16|wr8|wr16)\(m, c->es, \(uint16_t\)\(c->di \+ (0x[0-9A-Fa-f]+|[A-Z][A-Z0-9_]*)\)")


def field_evidence(anchors):
    label = {a: anchor_name(rows) for a, rows in anchors.items()}
    docs = {a: rows[0]["source"] for a, rows in anchors.items()}
    fields = collections.defaultdict(lambda: collections.defaultdict(set))
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "recovered", "*_dos16.c"))):
        with open(path, encoding="utf-8", errors="replace") as fh:
            text = fh.read()
        m = re.search(r"\b(OVL|RES)_[0-9A-F]{4}_[0-9A-F]{4}\b", text[:600])
        if not m:
            continue
        rid = m.group(0)
        consts = dict((n, int(v, 16)) for n, v in re.findall(r"\b([A-Z][A-Z0-9_]*)\s*=\s*(0[xX][0-9A-Fa-f]+)", text))
        for op, off in FIELD_RE.findall(text):
            value = int(off, 16) if off.lower().startswith("0x") else consts.get(off)
            if value is not None and value >= 0x20:
                fields[value][rid].add("read" if op.startswith("rd") else "write")
    with open(os.path.join(RD, "names.csv"), newline="") as fh:
        existing = {int(r["value"], 0): r for r in csv.DictReader(fh) if r["kind"] == "char_field"}
    rows = []
    for off, users in sorted(fields.items()):
        anch = {r: a for r, a in ((r, label.get(r)) for r in users) if a}
        indep = len(set(docs[r] for r in anch))
        common = set.intersection(*[words(a) for a in anch.values()]) if len(anch) > 1 else set()
        ex = existing.get(off)
        status = "document: %s (%s)" % (ex["name"], ex["confidence"]) if ex else (
            ("candidate: %d independent anchors share the words '%s'" % (indep, " ".join(sorted(common))) if common else
                                                      "evidence only: %d independent anchors, nothing in common" % indep) if indep >= 2 else "unknown (fewer than 2 anchors)")
        rows.append((off, users, anch, common, status))
    return rows


def write_docs(derived, stats, fields, graph_note):
    with open(os.path.join(RD, "anchors.tsv"), newline="") as fh:
        arows = list(csv.DictReader(fh, delimiter="\t"))
    kinds = collections.Counter(r["kind"] for r in arows)
    anchor_note = "%d rows for %d routines (%s)" % (len(arows), len(set(r["routine"] for r in arows)), ", ".join("%d %s" % (v, k) for k, v in sorted(kinds.items())))
    with open(os.path.join(RD, "derived_routines.csv"), "w", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=["routine", "name", "confidence", "rule", "nearest_anchors", "anchors_above"], lineterminator="\n")
        w.writeheader()
        w.writerows(derived)
    n_derived = len(derived)
    out = ["# Derived names (naming by anchors along the call graph)", "",
           "**Generated** by `tools/readable/derive_names.py --write`; do not edit by hand. %s" % graph_note, "",
           "Every name here is **derived**: worked out from the anchors that call the routine, never fact. The rule is the owner's: a routine reached from ONE anchor takes that anchor's context; reached from SEVERAL, only the words they have in common; reached from almost everywhere, a neutral technical name; no anchor above it: unknown, the id stays the name. Names already in [NAMES.md](NAMES.md) are not touched.", "",
           "Anchors ([anchors.tsv](anchors.tsv), `tools/readable/anchors.py`): %s." % anchor_note, "",
           "## Coverage of the %d routines of the graph" % stats["total"], "",
           "| Group | Routines |", "|---|---:|",
           "| have an anchor of their own (or a proven name) | %d |" % stats["anchored"],
           "| derived, one nearest anchor | %d |" % stats["one"],
           "| derived, several anchors with common words | %d |" % stats["several_common"],
           "| derived, several anchors, nothing in common (neutral name) | %d |" % stats["several_neutral"],
           "| derived, reached from at least %d%% of all anchors (neutral name) | %d |" % (EVERYWHERE * 100, stats["everywhere"]),
           "| unknown (no anchor above them) | %d |" % stats["unknown"], "",
           "Derived total: %d (%d%%). The full list with the anchors each name rests on is [derived_routines.csv](derived_routines.csv)." % (
               n_derived, round(100 * n_derived / stats["total"])), "",
           "## A sample (first 25 by address)", "", "| Routine | Derived name | Rule | Nearest anchors |", "|---|---|---|---|"]
    for d in derived[:25]:
        out.append("| `%s` | `%s` | %s | %s |" % (d["routine"], d["name"], d["rule"], d["nearest_anchors"][:200].replace("|", "/")))
    with open(os.path.join(RD, "DERIVED.md"), "w") as fh:
        fh.write("\n".join(out) + "\n")
    f = ["# Evidence for record fields (the ES:DI accesses of the dos16 routines)", "",
         "**Generated** by `tools/readable/derive_names.py --write`; do not edit by hand. Offsets read or written through `ES:DI` in `src/recovered/*_dos16.c`, with the anchored routines that touch them. The record type behind ES:DI is not established by the code, so an offset here may belong to a character record or to another record.", "",
         "Rule: a name for a field needs at least TWO independent anchors (routines with different documents) or one existing document. A field that an existing document names differently stays a conflict and keeps its address. Nothing below is a name; `common words` is only what the anchors share.", "",
         "| Offset | Routines touching it | Anchored among them | Common words | Status |", "|---|---:|---|---|---|"]
    for off, users, anch, common, status in fields:
        if len(users) < 2:
            continue
        f.append("| +%03Xh | %d | %s | %s | %s |" % (off, len(users), "; ".join("%s: %s" % (r.split("_", 1)[1], a) for r, a in sorted(anch.items()))[:260].replace("|", "/"),
                                                     ", ".join(sorted(common)) or "-", status))
    with open(os.path.join(RD, "FIELD_EVIDENCE.md"), "w") as fh:
        fh.write("\n".join(f) + "\n")


def main(argv):
    if "--graph" not in argv:
        print(__doc__)
        return 2
    gpath = argv[argv.index("--graph") + 1]
    routines, callers = load_graph(gpath)
    anchors = load_anchors()
    derived, stats = derive(routines, callers, anchors)
    fields = field_evidence(anchors)
    print(dict(stats), "derived", len(derived), "fields", len(fields))
    if "--write" in argv:
        write_docs(derived, stats, fields,
                   "Graph: `graph.json` of draft #2373 (blob %s); %d anchored routines." % (
                       os.environ.get("GRAPH_BLOB", "unrecorded"), len(anchors)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
