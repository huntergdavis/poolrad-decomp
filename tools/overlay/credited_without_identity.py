#!/usr/bin/env python3
"""Strict credits that have no game identity: a list by name, never a pattern.

The rule is docs/re/CREDIT_WITHOUT_IDENTITY.md. A strict credit needs a verified game identity, or a row here.
Every tool that joins credits to ownership uses this one reader and `credit_allowed`.
"""
# NOT_A_ROW_CHECKER: reads the list of credits without a game identity; it compares no body with the original

import csv
from pathlib import Path
import re


PATH = Path(__file__).resolve().parents[2] / "docs/re/credited_without_identity.csv"
FIELDS = ("id", "reason", "ruling", "review_pr", "reviewed_commit", "body_sha256", "body_bytes")
ROW_ID = re.compile(r"(OVL|RES)_([0-9A-F]{4})_([0-9A-F]{4})")

import start_unit_rows


def require(condition, message):
    if not condition:
        raise ValueError(message)


def check_text(name, reason, ruling):
    require(isinstance(reason, str) and len(reason.strip()) >= 20,
            f"{name}: credit without a game identity needs a reason: what was looked for and why nothing documented is used")
    require(isinstance(ruling, str) and re.search(r"\bVP\b|\bOwner\b", ruling) and re.search(r"\d{4}-\d\d-\d\d", ruling),
            f"{name}: credit without a game identity needs the ruling that names it, with its date")


def parse(text):
    """The rows of the list, each complete and each naming exactly one routine."""
    reader = csv.DictReader(text.splitlines())
    start_unit_rows.check_spelling(list(csv.DictReader(text.splitlines())), "credited_without_identity.csv")
    require(tuple(reader.fieldnames or ()) == FIELDS, "credited_without_identity.csv columns differ")
    rows, seen = [], set()
    for row in reader:
        name = row["id"] or ""
        require(None not in row and None not in row.values(), f"{name}: incomplete row in the list without identity")
        require(ROW_ID.fullmatch(name), f"{name}: the list without identity takes one full address per row, no pattern")
        require(name not in seen, f"{name}: twice in the list without identity")
        seen.add(name)
        check_text(name, row["reason"], row["ruling"])
        require(re.fullmatch(r"[0-9a-f]{40}", row["reviewed_commit"]) and re.fullmatch(r"[1-9]\d*", row["review_pr"])
                and re.fullmatch(r"[0-9a-f]{64}", row["body_sha256"]) and re.fullmatch(r"[1-9]\d*", row["body_bytes"]),
                f"{name}: the list without identity lacks review provenance or the body hash")
        rows.append(row)
    return rows


def load(path=PATH):
    return parse(Path(path).read_text())


def resident_start(name):
    """Image offset of a RES_ name."""
    _, segment, offset = ROW_ID.fullmatch(name).groups()
    return 16 * int(segment, 16) + int(offset, 16)


def credit_allowed(row):
    """May this queue row hold strict credit? Library code never may, listed or not."""
    listed = row.get("credited_without_identity")
    if row["game_or_library"] == "game_verified":
        return listed is None
    return row["game_or_library"] == "unknown" and bool(listed and listed["reason"] and listed["ruling"])
