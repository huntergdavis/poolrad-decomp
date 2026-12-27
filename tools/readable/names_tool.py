#!/usr/bin/env python3
"""Check docs/readable/names.csv without generating files or editing names.h.

Adapted from the #2382 pilot (40677fad4). Run names_tool.py --check.
An id identifies a key, not just an offset: indexed DS bases differ from
fixed cells, and fields include the pointer source or routine and argument.
A site is the routine:instruction of a reviewed operand. Each such row has
a type, two local witnesses and a note. Quotes are whitespace-folded source
anchors, not a mechanical proof of the interpretation.

A repeated field name needs an explicit same_as link to the first key for
that name. This shares terminology, not pointer identity. Legacy C+ and N+
rows describe generic layouts, not substitutes for scoped field keys.
Effect aliases are derived interpretations, separate from numeric keys.
"""
import argparse
import csv
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
CSV = ROOT / "docs/readable/names.csv"
COLUMNS = ("name kind id value confidence source quote source2 quote2 far_call "
           "near_call note type site same_as").split()
WORD = r"[0-9A-F]{4}"
ROUTINE = rf"(?:OVL|RES)_{WORD}_{WORD}"
OFFSET = r"(?:0|[1-9A-F][0-9A-F]{0,3})"
ADDRESS = {
    "ds_global": rf"DS:({WORD})(?::indexed)?",
    "field": rf"FIELD:(?:DS:{WORD}|{ROUTINE}:ARG:BP\+{OFFSET}):\+({OFFSET})",
    "char_field": rf"C\+({OFFSET})h",
    "node_field": rf"N\+({OFFSET})",
    "effect_number": r"([0-9A-F]{2})h",
    "effect_alias": r"([0-9A-F]{2})h",
    "constant": r"([0-9A-F]{1,4})h",
    "code_literal": rf"CS:({WORD})h \(unit [0-9A-F]{{1,4}}h\)",
}
NEUTRAL = {"ds_global": "DS_{}", "char_field": "CHAR_FIELD_{}h",
           "node_field": "NODE_FIELD_{}", "code_literal": "LITERAL_{}h"}


def fold(text):
    return " ".join(text.split())


def load():
    with CSV.open(encoding="utf-8", newline="") as fh:
        reader = csv.DictReader(fh, strict=True)
        if reader.fieldnames != COLUMNS:
            raise ValueError("unexpected catalogue columns")
        return list(reader)


def check_identity(row):
    name, kind, key = row["name"], row["kind"], row["id"]
    if kind == "routine":
        if not re.fullmatch(r"[a-z][a-z0-9_]*", name):
            yield "invalid routine name"
        if row["value"] or not re.fullmatch(rf"{ROUTINE}|{WORD}:{WORD}", key):
            yield "invalid routine id or value"
        if row["near_call"] and row["near_call"] != key[-4:]:
            yield "near call does not match entry"
        far = row["far_call"]
        if far and not re.fullmatch(rf"{WORD}:{WORD}", far):
            yield "invalid far call"
        if key.startswith("RES_") and far and far != key[4:].replace("_", ":"):
            yield "resident call does not match entry"
        return

    if row["near_call"] or row["far_call"]:
        yield "call alias on a non-routine"
    if kind not in ADDRESS:
        yield "unknown kind"
        return
    match = re.fullmatch(ADDRESS[kind], key)
    if not match:
        yield "invalid or unscoped id"
        return
    number = match[1]
    if (not re.fullmatch(r"0x[0-9A-F]+|0|[1-9][0-9]*", row["value"])
            or int(row["value"], 0) != int(number, 16)):
        yield "value does not match id"
    if row["confidence"] in ("unknown", "conflict") or kind == "code_literal":
        if name != NEUTRAL.get(kind, "").format(number):
            yield "expected an address-only name"
    elif not re.fullmatch(r"[A-Z][A-Z0-9_]*", name):
        yield "invalid constant name"


def check_source(source, quote, cache):
    if not source or not fold(quote):
        return "missing source or quote"
    path = ROOT / source
    if (not source.startswith(("docs/re/", "docs/formats/", "src/recovered/"))
            or Path(source).as_posix() != source or ".." in path.parts
            or path.resolve() != path or not path.is_file()):
        return f"not a local evidence file: {source}"
    if path not in cache:
        cache[path] = fold(path.read_text(encoding="utf-8"))
    if fold(quote) not in cache[path]:
        return f"quote not found in {source}"
    return None


def problems(rows):
    if not rows:
        return ["empty catalogue"]
    errors, keys, names, cache = [], set(), {}, {}
    sites = set()
    for i, row in enumerate(rows, 2):
        if None in row or None in row.values():
            errors.append(f"row {i}: wrong column count")
            continue
        name, kind, key = row["name"], row["kind"], row["id"]
        confidence, site = row["confidence"], row["site"]

        def error(message):
            errors.append(f"row {i} ({name}): {message}")

        for message in check_identity(row):
            error(message)
        if (kind, key) in keys:
            error(f"duplicate key {key}")
        keys.add((kind, key))
        if row["same_as"]:
            first = names.get(name)
            if (kind != "field" or not first or first["kind"] != "field"
                    or first["id"] != row["same_as"] or first["value"] != row["value"]
                    or first["type"] != row["type"]):
                error("same_as must reference a matching canonical field")
        elif name in names:
            error("duplicate name without an explicit field link")
        else:
            names[name] = row

        if confidence not in ("proven", "derived", "unknown", "conflict"):
            error("invalid confidence")
        if confidence == "derived" and "derived from" not in row["note"]:
            error("derived name needs a derivation")
        if kind == "effect_alias" and confidence != "derived":
            error("effect alias must stay derived")
        if site in sites:
            error(f"duplicate operand site {site}")
        if site:
            sites.add(site)
        if site or row["type"] or kind == "field" or key.endswith(":indexed"):
            if (kind not in ("ds_global", "field") or confidence != "proven"
                    or not row["type"].strip() or not row["note"].strip()
                    or not re.fullmatch(rf"{ROUTINE}:{WORD}", site)):
                error("reviewed operand needs a proven key, type, site and note")
            if ":ARG:" in key and key.split(":")[1] != site.split(":")[0]:
                error("argument belongs to another routine")
            if key.endswith(":indexed") != row["type"].startswith("array "):
                error("indexed scope and array type disagree")

        issue = check_source(row["source"], row["quote"], cache)
        if issue:
            error(issue)
        if site or confidence in ("derived", "conflict") or row["source2"] or row["quote2"]:
            issue = check_source(row["source2"], row["quote2"], cache)
            if issue:
                error(issue)
            if row["source"] == row["source2"]:
                error("second source must be distinct")
    for kind, key in keys:
        if kind == "effect_alias" and ("effect_number", key) not in keys:
            errors.append(f"effect alias without numeric key {key}")
    return errors


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument("--check", action="store_true", help="validate the catalogue (default)")
    parser.parse_args(argv)
    try:
        rows = load()
        errors = problems(rows)
    except (OSError, ValueError, csv.Error) as exc:
        print(f"names.csv: {exc}", file=sys.stderr)
        return 1
    if errors:
        print(*errors, sep="\n", file=sys.stderr)
        return 1
    print(f"names OK: {len(rows)} rows, {len({r['name'] for r in rows})} names")
    return 0


if __name__ == "__main__":
    sys.exit(main())
