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
Optional physical record bindings are described in docs/readable/record_fields.md.
"""
import argparse
import csv
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
from model_sources import SOURCE_PREFIXES, is_source  # noqa: E402

CSV = ROOT / "docs/readable/names.csv"
COLUMNS = ("name kind id value confidence source quote source2 quote2 far_call "
           "near_call note type site same_as").split()
WORD = r"[0-9A-F]{4}"
ROUTINE = rf"(?:OVL|RES)_{WORD}_{WORD}"
OFFSET = r"(?:0|[1-9A-F][0-9A-F]{0,3})"
# Bounds on the demonstrated layout, not evidence of a pointer's origin.
EXTENTS = {"CHARACTER": 0x11D, "ITEM": 0x3F, "COMBAT_RUNTIME": 0x16,
           "SPELL_DEFINITION": 0x10, "LINE_STATE": 0x1A}
ADDRESS = {
    "ds_global": rf"DS:({WORD})(?::indexed)?",
    "field": rf"FIELD:(?:DS:{WORD}|{ROUTINE}:ARG:BP\+{OFFSET}):\+({OFFSET})",
    "record_field": rf"(?:{'|'.join(EXTENTS)})\+0x({OFFSET})",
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
    if kind in ("routine", "external_routine"):
        # External resident helpers retain documentary names and call evidence,
        # but consumers counting kind=routine must not count them.
        pattern = rf"RES_{WORD}_{WORD}" if kind == "external_routine" else rf"{ROUTINE}|{WORD}:{WORD}"
        if not re.fullmatch(r"[a-z][a-z0-9_]*", name):
            yield "invalid routine name"
        if row["value"] or not re.fullmatch(pattern, key):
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
    if (not source.startswith(("docs/re/", "docs/formats/") + SOURCE_PREFIXES)
            or Path(source).as_posix() != source or ".." in path.parts
            or path.resolve() != path or not path.is_file()):
        return f"not a local evidence file: {source}"
    if path not in cache:
        cache[path] = fold(path.read_text(encoding="utf-8"))
    if fold(quote) not in cache[path]:
        return f"quote not found in {source}"
    return None


SIZE = {"u8": 1, "s8": 1, "flag8": 1, "code8": 1, "signed_code8": 1,
        "u16": 2, "s16": 2, "far16:16": 4}
# Allowed refinements only on explicit, reviewed bindings. No text heuristics.
LEGACY = {"signed byte": "s8", "signed byte (table index)": "s8",
          "byte (code)": "code8",
          "yes/no (byte; nonzero true)": "flag8", "yes/no (byte)": "flag8"}
OPERAND = "origin_key site operand role bits displacement opcode form".split()
PROOF = (["record_key", "owner_kind", "owner_id"] + OPERAND +
         "storage part pair_id target_family link_quote base_witness base_quote "
         "source quote source2 quote2 note".split())
ANCHORS = ("source", "quote", "source2", "quote2")
SITE = rf"{ROUTINE}:{WORD}"
# Explicit memory operands only, indexed by one-based position.
ROLES = {"mov": ("w", "r"), "cmp": ("r", "r"), "test": ("r",),
         "les": (None, "r"), "inc": ("rw",), "dec": ("rw",),
         "add": ("rw", "r"), "sub": ("rw", "r")}


def read_table(path, columns):
    with path.open(encoding="utf-8", newline="") as fh:
        reader = csv.DictReader(fh, strict=True)
        if reader.fieldnames != columns:
            raise ValueError(f"{path.name}: unexpected columns")
        rows = list(reader)
    if any(None in row or None in row.values() for row in rows):
        raise ValueError(f"{path.name}: wrong column count")
    return rows


def load_proofs():
    path = CSV.with_name("record_sites.csv")
    if not path.exists() and not path.is_symlink():
        return []
    if path.resolve() != path or not path.is_file():
        raise ValueError("expected a local record_sites.csv")
    return read_table(path, PROOF)


def splice_lines(text):
    # CSV and JSON quotes can preserve line endings that read_text normalizes.
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    return text.replace("\\\n", "")


def check_operand(p, key, files, cache):
    site, operand = p["site"], p["operand"]
    routine = site.split(":")[0]
    if not re.fullmatch(SITE, site) or operand not in ("1", "2"):
        raise ValueError("invalid site or operand")
    roles = ROLES.get(p["opcode"], ())
    if p["form"] != "fixed" or int(operand) > len(roles) or roles[int(operand) - 1] != p["role"]:
        raise ValueError("expected fixed displacement and matching opcode/operand role")
    part = p["part"]
    offset = int(key.split("+")[1], 16) + (2 if part == "seg" else 0)
    if p["displacement"] != f"0x{offset:X}":
        raise ValueError("wrong displacement for part")
    origin = p["origin_key"]
    if origin != f"FIELD:UNKNOWN:{site}:{operand}":
        match = re.fullmatch(ADDRESS["field"], origin)
        if (not match or int(match[1], 16) != offset or
                (":ARG:" in origin and origin.split(":")[1] != routine)):
            raise ValueError("origin does not match this operand")

    if files.get(routine) != p["source"] or not is_source(p["source"]):
        raise ValueError("primary witness is not the credited file")
    if p["source"] == p["source2"] or not p["note"].strip():
        raise ValueError("need two distinct witnesses and a note")
    for source, quote in (("source", "quote"), ("source2", "quote2"),
                          ("base_witness", "base_quote")):
        issue = check_source(p[source], p[quote], cache)
        if issue:
            raise ValueError(issue)
        if re.search(r"\b(?:UNKNOWN|GUESS)\s*:", p[quote], re.I):
            raise ValueError("annotation is not proof")
    # Do not accept a statement quoted only inside a comment.
    path = ROOT / p["source"]
    if ("code", path) not in cache:
        # C splices continued lines before it recognizes // comments.
        code = splice_lines(path.read_text(encoding="utf-8"))
        code = re.sub(r"/\*.*?\*/|//[^\n]*", " ", code, flags=re.S)
        cache["code", path] = fold(code)
    quote = fold(splice_lines(p["quote"]))
    case = re.search(r"\bcase\s+0x([0-9a-f]+)[uU]?\s*:", quote, re.I)
    statement = re.search(r"\w[^;]*;", quote)
    if case:
        statement = int(case[1], 16) == int(site[-4:], 16)
    if not statement or quote not in cache["code", path]:
        raise ValueError("need a primary statement or matching machine case")
    if any(p["base_witness"] == p[s] and fold(p["base_quote"]) == fold(p[q])
           for s, q in (("source", "quote"), ("source2", "quote2"))):
        raise ValueError("base witness must be separate")

    if p["storage"] != "far16:16":
        if (part != "scalar" or p["pair_id"] or p["target_family"] or p["link_quote"]
                or p["opcode"] == "les" or p["bits"] != str(8 * SIZE[p["storage"]])):
            raise ValueError("invalid scalar width or pointer metadata")
        return

    if p["target_family"] not in (*EXTENTS, "EFFECT_NODE", "TARGET_REFERENCE"):
        raise ValueError("unrecognized far target contract")
    link = fold(p["link_quote"])
    if (check_source(p["source2"], link, cache) or link in (fold(p["quote2"]), fold(p["base_quote"]))
            or re.search(r"\b(?:UNKNOWN|GUESS)\s*:", link, re.I)):
        raise ValueError("missing independent far relationship")
    if part == "whole":
        if p["opcode"] != "les" or p["bits"] != "32" or p["pair_id"]:
            raise ValueError("whole pointer must be a single LES read")
    elif (part not in ("off", "seg") or not p["pair_id"].strip()
          or p["bits"] != "16" or p["opcode"] != "mov"):
        raise ValueError("invalid far word operation")


def check_records(rows, proofs, cache):
    """Check the reviewed relation, never infer membership from spelling."""
    owners = {(r["kind"], r["id"]): r for r in rows}
    primary = {r["site"]: r for r in rows if r["site"]}
    symbols = {r["name"] for r in rows}
    files = {}
    columns = "id kind credited_file credited_symbol basis".split()
    for r in read_table(ROOT / "docs/re/readable_c.csv", columns):
        if r["id"] in files:
            raise ValueError(f"duplicate credited routine {r['id']}")
        files[r["id"]] = r["credited_file"]

    bindings, origins, groups, seen, pairs = {}, {}, {}, {}, {}
    for p in proofs:
        key = p["record_key"]
        owner = (p["owner_kind"], p["owner_id"])
        site = p["site"]
        label = f"{key} {site}:{p['operand']}"
        # Every supported form has at most one explicit memory operand.
        if site in seen:
            raise ValueError(f"{label}: conflicts with memory claim {seen[site]}")
        seen[site] = label
        match = re.fullmatch(ADDRESS["record_field"], key)
        storage = p["storage"]
        if (not match or storage not in SIZE or
                int(match[1], 16) + SIZE[storage] > EXTENTS[key.split("+")[0]]):
            raise ValueError(f"{label}: invalid record key, type or extent")
        root = owners.get(owner)
        if not root or root["same_as"] or root["confidence"] != "proven":
            raise ValueError(f"{label}: missing or noncanonical owner {owner}")
        if root["kind"] == "record_field":
            if root["id"] != key or root["type"] != storage or root["value"] != "0x" + match[1]:
                raise ValueError(f"{label}: record owner mismatch")
        elif (root["kind"] != "field" or int(root["value"], 0) != int(match[1], 16)
              or LEGACY.get(root["type"]) != storage):
            raise ValueError(f"{label}: incompatible legacy owner")
        binding = (key, storage, p["target_family"])
        if bindings.setdefault(owner, binding) != binding:
            previous = groups[owner][0]
            raise ValueError(f"{label}: conflicts with {bindings[owner]} at {previous['site']}")
        origin = p["origin_key"]
        if origins.setdefault(origin, owner) != owner:
            raise ValueError(f"{label}: conflicting origin {origin}")
        old = owners.get(("field", origin))
        if old and (old["same_as"] or old["id"]) != root["id"]:
            raise ValueError(f"{label}: origin belongs to another field")
        anchor = primary.get(site)
        if anchor and not (anchor == root and root["kind"] == "record_field" or anchor == old):
            raise ValueError(f"{label}: site already owned by {anchor['id']}")
        try:
            check_operand(p, key, files, cache)
        except ValueError as exc:
            raise ValueError(f"{label}: {exc}") from exc
        groups.setdefault(owner, []).append(p)
        if p["pair_id"]:
            pairs.setdefault(p["pair_id"], []).append(p)

    for identifier, pair in pairs.items():
        same = ("record_key", "role", "base_witness", "base_quote", "source2", "link_quote")
        ordered = sorted(pair, key=lambda p: p["site"])
        if ([p["part"] for p in ordered] != ["off", "seg"] or
                ordered[0]["site"] >= ordered[1]["site"] or
                len({p["site"].split(":")[0] for p in pair}) != 1 or
                len({tuple(p[k] for k in same) for p in pair}) != 1):
            raise ValueError(f"unmatched far operation {identifier}: {[p['site'] for p in pair]}")

    occupied = {}
    for owner, root in owners.items():
        if owner not in groups:
            if root["kind"] == "record_field":
                raise ValueError(f"{root['id']}: no proofs")
            continue
        key, storage, _ = bindings[owner]
        family, value = key.split("+")
        start = int(value, 16)
        for offset in range(start, start + SIZE[storage]):
            previous = occupied.setdefault((family, offset), owner)
            if previous != owner:
                raise ValueError(f"{key}: overlapping owners {previous} and {owner}")
        if storage == "far16:16":
            if root["name"].endswith(("_OFF", "_SEG")):
                raise ValueError(f"{key}: expected an unexpanded far stem")
            for suffix in ("_OFF", "_SEG"):
                symbol = root["name"] + suffix
                if symbol in symbols:
                    raise ValueError(f"{key}: projection collision {symbol}")
                symbols.add(symbol)
        if root["kind"] == "record_field":
            representatives = [p for p in groups[owner] if p["site"] == root["site"]]
            if (len(representatives) != 1 or representatives[0]["part"] == "seg" or
                    any(representatives[0][k] != root[k] for k in ANCHORS)):
                raise ValueError(f"{key}: representative does not match a base proof")
        else:
            for r in rows:
                if r == root or r["same_as"] == root["id"]:
                    if sum(p["origin_key"] == r["id"] and p["site"] == r["site"]
                           for p in groups[owner]) != 1:
                        raise ValueError(f"{key}: missing scoped evidence for {r['id']}")


def problems(rows, proofs=()):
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
        identity_kind = "routine" if kind == "external_routine" else kind
        if (identity_kind, key) in keys:
            error(f"duplicate key {key}")
        keys.add((identity_kind, key))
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
        if site or row["type"] or kind in ("field", "record_field") or key.endswith(":indexed"):
            if (kind not in ("ds_global", "field", "record_field") or confidence != "proven"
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
    if not errors and (proofs or any(row["kind"] == "record_field" for row in rows)):
        try:
            check_records(rows, proofs, cache)
        except ValueError as exc:
            errors.append(f"record_sites.csv: {exc}")
    return errors


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument("--check", action="store_true", help="validate the catalogue (default)")
    parser.parse_args(argv)
    try:
        rows = load()
        errors = problems(rows, load_proofs())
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
