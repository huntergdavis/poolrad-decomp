#!/usr/bin/env python3
"""Preview reviewed record bindings as a JSON delta. Never write a catalogue."""
import argparse
import csv
import hashlib
import json
import re
import sys
from pathlib import Path

if __package__:
    from . import names_tool as names
else:
    import names_tool as names


SCOPE = names.OPERAND + "record_key storage part pair_id target_family meaning base".split()
SIGNOFF = "pin inputs inventory_sha256 author reviewer review_ref legacy_refs decisions".split()


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def unique(items):
    result = {}
    for key, value in items:
        if key in result:
            raise ValueError(f"duplicate JSON key {key}")
        result[key] = value
    return result


def validate(rows, proofs):
    errors = names.problems(rows, proofs)
    if errors:
        raise ValueError("\n".join(errors))


def ordering(p):
    if not re.fullmatch(names.ADDRESS["record_field"], p["record_key"]):
        raise ValueError(f"{p['site']}: invalid record key {p['record_key']}")
    family, offset = p["record_key"].split("+")
    return family, int(offset, 16), p["site"], int(p["operand"]), p["origin_key"]


def proposals(rows, proofs, scope, decisions, legacy_refs):
    """Keep all prior rows and witnesses, including out-of-scope evidence."""
    validate(rows, proofs)
    available = {(r["kind"], r["id"]): r["name"] for r in rows}
    existing = set(available)
    old = {(p["site"], p["operand"]): p for p in proofs}
    inventory = {(r["site"], r["operand"]): r for r in scope}
    if not inventory or len(inventory) != len(scope):
        raise ValueError("empty or duplicate inventory")
    pending, added, held = {}, [], []
    for d in decisions:
        if not isinstance(d, dict) or not all(isinstance(v, str) for v in d.values()):
            raise ValueError("expected a decision with string fields")
        where = d.get("site"), d.get("operand")
        row = inventory.pop(where, None)
        if row is None:
            raise ValueError(f"duplicate or unlisted decision {where}")
        if not row["origin_key"].strip() or d.get("origin_key") != row["origin_key"]:
            raise ValueError(f"{where}: changed origin")
        if not re.fullmatch(names.SITE, where[0]) or not re.fullmatch("[1-9][0-9]*", where[1]):
            raise ValueError(f"{where}: invalid inventory identity")
        if d.get("action") == "hold":
            fields = {"action", "origin_key", "site", "operand", "reason"}
            if set(d) != fields or not d["reason"].strip():
                raise ValueError(f"invalid hold {where}")
            if where in old:
                raise ValueError(f"hold contradicts existing proof {where}")
            held.append(d)
            continue
        if d.get("action") != "bind" or set(d) != set(names.PROOF) | {"action", "name"}:
            raise ValueError(f"invalid binding decision {where}")
        if row["meaning"] != "PROVEN" or row["base"] != "ESTABLISHED":
            raise ValueError(f"unproven interpretation or receiver {where}")
        p = {field: d[field] for field in names.PROOF}
        for field in SCOPE:
            if field in p and p[field] != row[field]:
                raise ValueError(f"{where}: inventory disagrees on {field}")
        owner = p["owner_kind"], p["owner_id"]
        if owner not in available and owner != ("record_field", p["record_key"]):
            raise ValueError(f"{where}: no such legacy owner {owner}")
        if available.setdefault(owner, d["name"]) != d["name"]:
            raise ValueError(f"{where}: conflicting names for {owner}")
        if where in old:
            if old[where] != p:
                raise ValueError(f"cannot replace proof {where}")
            continue
        added.append(p)
        if owner not in existing:
            pending.setdefault(owner, []).append(p)
    if inventory:
        raise ValueError(f"missing decision for {min(inventory)}")

    # A shared legacy spelling does not review the other scoped users.
    bridged = {d["owner_id"] for d in decisions
               if d["action"] == "bind" and d["owner_kind"] == "field"}
    need = {r["id"] for r in rows if r["kind"] == "field" and
            (r["same_as"] or r["id"]) in bridged}
    if (not isinstance(legacy_refs, dict) or set(legacy_refs) != need or
            not all(isinstance(v, str) and v.strip() for v in legacy_refs.values())):
        raise ValueError("need exact review references for legacy owners and aliases")

    additions = []
    for owner, group in pending.items():
        candidates = [p for p in group if p["part"] in ("scalar", "whole", "off")]
        if not candidates:
            raise ValueError(f"{owner}: no representative at base")
        first = min(candidates, key=ordering)
        entry = dict.fromkeys(names.COLUMNS, "")
        entry.update(name=available[owner], kind=owner[0], id=owner[1],
                     value=first["displacement"], confidence="proven", type=first["storage"])
        for k in (*names.ANCHORS, "site", "note"):
            entry[k] = first[k]
        additions.append(entry)
    validate(rows + additions, proofs + added)
    additions.sort(key=lambda r: (r["id"].split("+")[0], int(r["value"], 16)))
    added.sort(key=ordering)
    return {"names": additions, "sites": added, "held_count": len(held), "conflicts": 0,
            "holds": sorted(held, key=lambda d: (d["site"], int(d["operand"])))}


def preview(pin, inventory, review):
    manifest = json.loads(review.read_text(encoding="utf-8"), object_pairs_hook=unique)
    if not isinstance(manifest, dict) or set(manifest) != set(SIGNOFF):
        raise ValueError("unexpected review schema")
    for k in ("author", "reviewer", "review_ref"):
        if not isinstance(manifest[k], str) or not manifest[k].strip():
            raise ValueError(f"missing {k}")
    if manifest["author"].strip().casefold() == manifest["reviewer"].strip().casefold():
        raise ValueError("independent review required")
    if not re.fullmatch("[0-9a-f]{40}", pin) or manifest["pin"] != pin:
        raise ValueError("pin mismatch")
    if not isinstance(manifest["decisions"], list) or digest(inventory) != manifest["inventory_sha256"]:
        raise ValueError("invalid decisions or inventory digest")

    scope = names.read_table(inventory, SCOPE)
    proofs = names.load_proofs()
    rows = names.load()
    result = proposals(rows, proofs, scope, manifest["decisions"], manifest["legacy_refs"])

    # Derive the file set from the validated bindings, not arbitrary JSON paths.
    paths = {"docs/readable/names.csv", "docs/re/readable_c.csv"}
    if names.CSV.with_name("record_sites.csv").exists():
        paths.add("docs/readable/record_sites.csv")
    for p in proofs + result["sites"]:
        paths.update(p[k] for k in ("source", "source2", "base_witness"))
    for r in rows:
        if r["kind"] == "field" and r["id"] in manifest["legacy_refs"]:
            paths.update((r["source"], r["source2"]))
    if manifest["inputs"] != {p: digest(names.ROOT / p) for p in paths}:
        raise ValueError("reviewed input files or hashes changed")
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument("--pin", required=True, help="expected full revision of the source export")
    parser.add_argument("inventory", type=Path)
    parser.add_argument("review", type=Path)
    args = parser.parse_args(argv)
    try:
        result = preview(args.pin, args.inventory, args.review)
    except (OSError, ValueError, csv.Error) as exc:
        print(f"record preview: {exc}", file=sys.stderr)
        return 1
    print(json.dumps(result, sort_keys=True, indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
