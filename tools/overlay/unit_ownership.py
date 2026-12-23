#!/usr/bin/env python3
"""Checks docs/re/unit_ownership.csv: routines whose code belongs to a compiled unit of the game.

The value game_unit says who owns the code and nothing else. It is not an identity, gives no
credit and does not make a caller valid for factor 1 (docs/re/UNIT_OWNERSHIP.md). No accounting
tool reads this table. A routine that turns out to be library code is removed from it.
"""
import collections
import csv
import hashlib
import sys
from pathlib import Path

RE = Path(__file__).resolve().parents[2] / "docs/re"
# SHA-256 of the sorted IDs, one per line: the VP ruled on exactly these rows. The backlog is a snapshot, so a row
# verified since then still looks open there; only this pin keeps it out. A new set needs a new ruling, except that
# a routine found to be library code is removed. A listed row that gets verified later stays: its unit is the same.
RULED = "d39bb08c98d6f82a2ec90641de10ddf72c993497fce23f1feaa503dd20238946"
MINIMUM = 3  # verified game routines a unit must hold
# first paragraph of each resident unit, from the start-up list of START.EXE; 0 is the main program
RESIDENT = (0x000, 0x0BA, 0x3DA, 0x3ED, 0x3F1, 0x42B, 0x464, 0x709, 0x802, 0x899, 0x8AE, 0xA31, 0xA40, 0xAF8)
# where the start-up list enters the resident units: their initializations, never in the table
RESIDENT_START = (0x03C3E, 0x03DA0, 0x03ED0, 0x04277, 0x04354, 0x0708A, 0x08012, 0x08988, 0x08ACC, 0x08CB2,
                  0x0A310, 0x0A400, 0x0AF80)
OPEN = ("unresolved", "helper_candidate", "game_or_other_library_unresolved")


def table(name):
    with open(RE / name, newline="") as handle:
        return list(csv.DictReader(handle))


def unit_of(row):
    """'overlay 0038' or 'resident 00BA' for a row of function_backlog_reconciliation.csv."""
    if row["domain"] == "overlay":
        return "overlay " + row["id"][4:8]
    address = int(row["original_address"].removeprefix("image:"), 16)
    return "resident %04X" % max(p for p in RESIDENT if p * 16 <= address)


def initialization(row):
    """The unit's initialization: stub entry 0 (offset 20h) of an overlay unit, or a resident start-up target."""
    if row["domain"] == "overlay":
        return any(a.startswith("STUB_") and a.endswith("_0020") for a in row["aliases"].split(";"))
    return int(row["original_address"].removeprefix("image:"), 16) in RESIDENT_START


def problems(owned, backlog, overlay, identities):
    """What is wrong, as a list of sentences. All arguments are lists of dicts."""
    rows = {r["id"]: r for r in backlog}
    verified = {r["id"] for r in identities}
    verified |= {r["id"] for r in backlog if r["domain"] == "resident" and r["queue_classification"] == "game_verified"}
    for r in overlay:
        if r["classification"] == "game_verified":
            verified.add("OVL_%04X_%04X" % tuple(int(x, 16) for x in r["id"].split(":")))
    per_unit = collections.Counter(unit_of(rows[i]) for i in verified if i in rows)
    found = []
    if hashlib.sha256("\n".join(sorted(r["id"] for r in owned)).encode()).hexdigest() != RULED:
        found.append("the rows are not the ones the VP ruled on (RULED)")
    for name, count in collections.Counter(r["id"] for r in owned).items():
        if count > 1:
            found.append(name + " is listed twice")
    for r in owned:
        row = rows.get(r["id"])
        if row is None:
            found.append(r["id"] + " is not in the backlog")
            continue
        if r["ownership"] != "game_unit":
            found.append("%s has the value %s, not game_unit" % (r["id"], r["ownership"]))
        if row["kind"] != "callable":
            found.append("%s is %s in the backlog, not callable" % (r["id"], row["kind"]))
        if row["queue_classification"] not in OPEN:
            found.append("%s is %s in the backlog, so its owner was never open" % (r["id"], row["queue_classification"]))
        if initialization(row):
            found.append(r["id"] + " is the initialization of its unit")
        if r["evidence_doc"] != "docs/re/UNIT_OWNERSHIP.md":
            found.append(r["id"] + " names another document")
        if r["unit"] != unit_of(row):
            found.append("%s is in %s, not %s" % (r["id"], unit_of(row), r["unit"]))
        elif per_unit[r["unit"]] < MINIMUM:
            found.append("%s: %s has %d verified routines, below %d" % (r["id"], r["unit"], per_unit[r["unit"]], MINIMUM))
    return found


def main():
    owned = table("unit_ownership.csv")
    found = problems(owned, table("function_backlog_reconciliation.csv"), table("overlay_classification.csv"),
                     table("reviewed_function_identities.csv"))
    for line in found:
        print("REFUSED: " + line)
    if not found:
        print("OK: %d routines in %d units; no identity, no credit" % (len(owned), len({r["unit"] for r in owned})))
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
