#!/usr/bin/env python3
"""Compute or verify the Desk topline from docs/re/strict_full_c_addresses.csv."""

import argparse
import csv
import json
import re
import sys
from pathlib import Path

from overlay import owner_countable, start_unit_rows

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "docs/re/progress.json"
STRICT_CSV = ROOT / "docs/re/strict_full_c_addresses.csv"
BACKLOG_CSV = ROOT / "docs/re/function_backlog_reconciliation.csv"
EMPTY_CSV = ROOT / "docs/re/empty_unit_init.csv"
CENSUS_CSV = ROOT / "docs/re/function_backlog_census_only.csv"
# Strict credits without a game identity, by name (docs/re/CREDIT_WITHOUT_IDENTITY.md).
WITHOUT_CSV = ROOT / "docs/re/credited_without_identity.csv"
# The owner's closed list of driver and runtime-helper routines (2026-12-25, tools/overlay/owner_countable.py). Five of
# them are census-only: they have no backlog row, and their strict credit is found by name in the census table.
COUNTABLE_CSV = owner_countable.PATH
IDENTITY_CSVS = (ROOT / "docs/re/reviewed_function_identities.csv",
                 ROOT / "docs/re/reviewed_resident_identities.csv")
PAGE = ROOT / "docs/re/PROGRESS.md"
CHECKPOINT = ROOT / "docs/re/function_accounting_checkpoint.json"
CARD = ROOT / "docs/BATTLE_CARD.md"
CARD_RE = re.compile(r"\*\*(\d+) strict full-C game routines\*\* of the (\d+) counted \([^)]*\), (\d+) of them without a game identity")
TOPLINE_RE = re.compile(r"^\*\*Topline: .*\*\*$", re.M)
# The owner decided on 2026-12-23 that the 44 empty unit initializations leave the total
# (docs/re/STARTUP_UNITS.md), and on 2026-12-24 that the total is the number of named routines: the callable rows
# of the backlog and the routines that only the census has, without those 44. `named_routines` counts the names;
# a total that differs from them is refused. No empty initialization can be credited.
EMPTY_UNIT_INITS = 44
LOCKED_DENOMINATOR = 771
OVL_RE = re.compile(r"^OVL_([0-9A-F]{4})_([0-9A-F]{4})$")


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key: {key}")
        result[key] = value
    return result


def load_manifest(path=MANIFEST):
    try:
        progress = json.loads(
            path.read_text(encoding="utf-8"),
            object_pairs_hook=unique_object,
        )
    except (OSError, ValueError) as exc:
        raise ValueError(f"cannot read callable progress: {exc}") from exc
    if not isinstance(progress, dict) or set(progress) != {
        "merged_c_callables",
        "locked_denominator",
    }:
        raise ValueError("invalid callable progress fields")
    current = progress["merged_c_callables"]
    denominator = progress["locked_denominator"]
    if (
        type(current) is not int
        or type(denominator) is not int
        or denominator != LOCKED_DENOMINATOR
        or not 0 <= current <= denominator
    ):
        raise ValueError("invalid callable progress manifest")
    return progress


def load_backlog_index(path=BACKLOG_CSV):
    by_id = {}
    by_alias = {}
    with path.open(encoding="utf-8", newline="") as handle:
        reader = csv.DictReader(handle)
        if not reader.fieldnames or not {"id", "aliases", "kind"}.issubset(
            reader.fieldnames
        ):
            raise ValueError(f"missing required columns in {path}")
        for row in reader:
            row_id = row["id"].strip()
            if not row_id:
                continue
            by_id[row_id] = row
            aliases = row["aliases"].strip()
            if aliases:
                for alias in aliases.split(";"):
                    alias = alias.strip()
                    if alias and alias not in by_alias:
                        by_alias[alias] = row
    return by_id, by_alias


def resolve_id(item_id, by_id, by_alias):
    if item_id in by_id:
        return by_id[item_id]
    if item_id in by_alias:
        return by_alias[item_id]
    start = owner_countable.image_start(item_id)
    if start is not None:
        image_id = f"RES_IMAGE_{start:05X}"
        if image_id in by_id:
            return by_id[image_id]
        if image_id in by_alias:
            return by_alias[image_id]
    return None


def load_empty_inits(by_id, path=EMPTY_CSV):
    """The IDs that left the total: 44 different callable rows of the backlog."""
    ids = set()
    with path.open(encoding="utf-8", newline="") as handle:
        for row in csv.DictReader(handle):
            item_id = row["id"].strip()
            if row["class"].strip() != "empty_unit_init":
                raise ValueError(f"{item_id} in {path.name} has another class")
            if item_id in ids:
                raise ValueError(f"duplicate ID in {path.name}: {item_id}")
            if item_id not in by_id or by_id[item_id]["kind"].strip() != "callable":
                raise ValueError(f"{item_id} in {path.name} is not a callable backlog row")
            ids.add(item_id)
    if len(ids) != EMPTY_UNIT_INITS:
        raise ValueError(f"{path.name} has {len(ids)} rows, expected {EMPTY_UNIT_INITS}")
    return ids


def address(item_id):
    """Where the routine is: one address however the ID is spelled. An ID without an address names nothing."""
    if match := OVL_RE.match(item_id):
        return "overlay", int(match[1], 16), int(match[2], 16)
    start = owner_countable.image_start(item_id)
    if start is not None:
        return "resident", start
    raise ValueError(f"{item_id!r} is not the name of a routine")


def named_routines(backlog_csv=BACKLOG_CSV, empty_csv=EMPTY_CSV, census_csv=CENSUS_CSV):
    """The ID of every routine in the total, each routine once."""
    by_id, by_alias = load_backlog_index(backlog_csv)
    names = {i for i, row in by_id.items() if row["kind"].strip() == "callable"} - load_empty_inits(by_id, empty_csv)
    seen = {}
    for item_id in sorted(names):
        if address(item_id) in seen:
            raise ValueError(f"{item_id} and {seen[address(item_id)]} in {backlog_csv.name}: one routine is named twice")
        seen[address(item_id)] = item_id
    with census_csv.open(encoding="utf-8", newline="") as handle:
        for row in csv.DictReader(handle):
            item_id = row["id"].strip()
            if row["kind"].strip() != "callable":
                raise ValueError(f"{item_id} in {census_csv.name} is not callable")
            if address(item_id) in seen or resolve_id(item_id, by_id, by_alias) is not None:
                raise ValueError(f"{item_id} in {census_csv.name} is named twice")
            seen[address(item_id)] = item_id
            names.add(item_id)
    if len(names) != LOCKED_DENOMINATOR:
        raise ValueError(f"the tables name {len(names)} routines, the locked total is {LOCKED_DENOMINATOR}")
    return names


def load_without_identity(path, listed, members):
    reasons = {}
    with path.open(encoding="utf-8", newline="") as handle:
        for row in start_unit_rows.check_spelling(list(csv.DictReader(handle)), "credited_without_identity.csv"):
            item_id = row["id"].strip()
            if item_id in reasons:
                raise ValueError(f"duplicate ID in {path.name}: {item_id}")
            if not (row["reason"] or "").strip() or not (row["ruling"] or "").strip():
                raise ValueError(f"{item_id} in {path.name} lacks its reason or ruling")
            owner_countable.check([item_id], row["reason"], listed=listed, members=members)
            reasons[item_id] = row["reason"]
    return reasons


def compute_strict_count(strict_csv=STRICT_CSV, backlog_csv=BACKLOG_CSV, empty_csv=EMPTY_CSV,
                         census_csv=CENSUS_CSV, countable_csv=COUNTABLE_CSV,
                         without_csv=WITHOUT_CSV, identity_csvs=IDENTITY_CSVS):
    by_id, by_alias = load_backlog_index(backlog_csv)
    empty_inits = load_empty_inits(by_id, empty_csv)
    listed = owner_countable.load(countable_csv)
    members = owner_countable.class_members()
    reasons = load_without_identity(without_csv, listed, members)
    for path in identity_csvs:
        with path.open(encoding="utf-8", newline="") as handle:
            for row in csv.DictReader(handle):
                owner_countable.check([row["id"].strip()], identity=True, listed=listed, members=members)
                if start_unit_rows.routine(row["id"].strip()):
                    raise ValueError(f"{row['id'].strip()} is credited by name only, never with an identity")
    with census_csv.open(encoding="utf-8", newline="") as handle:
        census_only = {row["id"].strip(): row for row in csv.DictReader(handle)}
    seen_ids = set()
    seen_routines = {}
    count = 0

    with strict_csv.open(encoding="utf-8", newline="") as handle:
        reader = csv.DictReader(handle)
        if not reader.fieldnames or "id" not in reader.fieldnames:
            raise ValueError(f"missing 'id' column in {strict_csv}")
        for row in reader:
            start_unit_rows.check_spelling([row], "strict_full_c_addresses.csv")
            item_id = row["id"].strip()
            if not item_id:
                raise ValueError(f"empty ID in {strict_csv}")
            if item_id in seen_ids:
                raise ValueError(f"duplicate ID in CSV: {item_id}")
            seen_ids.add(item_id)

            target = resolve_id(item_id, by_id, by_alias)
            names = [item_id] if target is None else [item_id, target["id"].strip()]
            mark = owner_countable.check(names, reasons.get(item_id), listed=listed, members=members)
            if target is None and (mark is not None or item_id in start_unit_rows.OFFSETS):
                target = census_only.get(item_id)
            if target is None:
                raise ValueError(f"ID does not resolve in backlog CSV: {item_id}")
            if target["kind"].strip() != "callable":
                raise ValueError(
                    f"ID {item_id} resolves to {target['id']} with kind "
                    f"{target['kind']!r}, expected 'callable'"
                )
            routine_id = target["id"].strip()
            # The two of unit 16h, wherever they stand (census table or backlog): canonical id and by name.
            if routine_id in start_unit_rows.OFFSETS:
                if item_id != routine_id:
                    raise ValueError(f"{item_id}: {routine_id} is credited only under its canonical id")
                if item_id not in reasons:
                    raise ValueError(f"{item_id} is credited by name only: it needs its row without identity")
            if routine_id in empty_inits:
                raise ValueError(
                    f"{item_id} is an empty unit initialization ({routine_id}); "
                    "it is not in the total and cannot be credited"
                )
            if routine_id in seen_routines:
                raise ValueError(
                    f"two IDs name the same routine ({routine_id}): "
                    f"{seen_routines[routine_id]} and {item_id}"
                )
            seen_routines[routine_id] = item_id
            count += 1

    if count > LOCKED_DENOMINATOR:
        raise ValueError(
            f"strict count {count} exceeds locked denominator {LOCKED_DENOMINATOR}"
        )
    return count


def count_without_identity(path=WITHOUT_CSV, strict_csv=STRICT_CSV, countable_csv=COUNTABLE_CSV):
    """Rows of the list: each complete, named once, and strictly credited."""
    with strict_csv.open(encoding="utf-8", newline="") as handle:
        strict = {row["id"].strip() for row in start_unit_rows.check_spelling(list(csv.DictReader(handle)), "strict_full_c_addresses.csv")}
    reasons = load_without_identity(path, owner_countable.load(countable_csv), owner_countable.class_members())
    for item_id in reasons:
        if item_id not in strict:
            raise ValueError(f"{item_id} in {path.name} has no strict credit")
    return len(reasons)


def with_topline(text, count, without):
    if len(TOPLINE_RE.findall(text)) != 1:
        raise ValueError(f"{PAGE.name} needs exactly one topline")
    return TOPLINE_RE.sub(f"**Topline: {count} of {LOCKED_DENOMINATOR}, {without} of them without a game identity.**", text)


def check_other_pages(count, without, checkpoint=CHECKPOINT, card=CARD):
    """The checkpoint and the battle card are written by the accounting tool; both must carry the same two numbers."""
    record = json.loads(checkpoint.read_text(encoding="utf-8"))
    found = (record.get("strict_full_c_originals"), record.get("credited_without_identity"))
    if found != (count, without):
        raise ValueError(f"{checkpoint.name} has {found}, the tables give {(count, without)}")
    found = [tuple(map(int, match)) for match in CARD_RE.findall(card.read_text(encoding="utf-8"))]
    if found != [(count, LOCKED_DENOMINATOR, without)]:
        raise ValueError(f"{card.name} has {found}, the tables give {(count, LOCKED_DENOMINATOR, without)}")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--check",
        action="store_true",
        help="verify progress.json without modifying it",
    )
    args = parser.parse_args(argv)

    try:
        progress = load_manifest(MANIFEST)
        named_routines()
        expected = compute_strict_count(STRICT_CSV, BACKLOG_CSV)
        page = PAGE.read_text(encoding="utf-8")
        without = count_without_identity()
        new_page = with_topline(page, expected, without)
        if args.check:
            check_other_pages(expected, without)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1

    if args.check:
        current = progress["merged_c_callables"]
        if current != expected:
            print(
                f"error: progress.json has merged_c_callables={current}, "
                f"expected {expected} from {STRICT_CSV.name}",
                file=sys.stderr,
            )
            return 1
        if page != new_page:
            print(f"error: the topline of {PAGE.name} differs from the tables", file=sys.stderr)
            return 1
        return 0

    progress["merged_c_callables"] = expected
    MANIFEST.write_text(json.dumps(progress, indent=2) + "\n", encoding="utf-8")
    PAGE.write_text(new_page, encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
