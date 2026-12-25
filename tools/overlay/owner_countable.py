#!/usr/bin/env python3
"""The owner's closed list of driver and runtime-helper routines that may be credited without a game identity.

Owner, 2026-12-25, asked "Should the 18 driver and helper functions count toward the 771?": "Yes."

The list is docs/re/owner_countable_driver_helpers.csv and nothing else. A routine on it may get strict credit only by
name (credited_without_identity.csv), with its mark at the start of the reason, and never with a game identity. The mark
says what the code is, "driver" or "runtime helper": these routines are not game logic. Every other driver_internal or
resident_runtime member, every other routine of the 08AE driver segment, SYSTEM, CRT and the declared boundaries stay
never a credit. The class tables are unchanged: a member stays a ready dependency of its callers, credited or not.
"""
# NOT_A_ROW_CHECKER: reads the owner's list and refuses credits; it compares no body with the original

import csv
import hashlib
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[2]
PATH = ROOT / "docs/re/owner_countable_driver_helpers.csv"
FIELDS = ("id", "mark", "decision")
LISTED_ID = re.compile(r"RES_(08AE|0802)_[0-9A-F]{4}")
MARKS = {"08AE": "driver", "0802": "runtime helper"}
LIST_SIZE = 18
# The pin: SHA-256 of the sorted ids, one per line. Another set of ids is another decision of the owner, and this
# value and the pinned set of test_owner_countable.py change with it.
LIST_SHA256 = "f79f24bb317cf68527813c0668c4efc8758dfe81db9bfcb15abd29994a5e0e60"
DRIVER_SEGMENT = range(0x8AE0, 0xA310)          # image addresses of segment 08AE, up to segment 0A31
LIBRARY_SEGMENTS = {"0AF8": "SYSTEM code", "0A40": "CRT code"}
CLASS_TABLES = {"driver_internal": "docs/re/driver_internal_models.csv",
                "resident_runtime": "docs/re/resident_runtime_models.csv"}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def image_start(name):
    """Image offset of any START.EXE spelling of a routine; None for a name without one (an overlay routine)."""
    match = re.fullmatch(r"(?:RES|SYS)_([0-9A-F]{4})_([0-9A-F]{4})", name)
    if match:
        return 16 * int(match[1], 16) + int(match[2], 16)
    match = re.fullmatch(r"(?:RES_IMAGE_|RPRO_|RNEAR_|SYSNEAR_|image:0x)([0-9A-F]{5})", name)
    return int(match[1], 16) if match else None


def never_a_credit(name):
    """Why `name` is never a credit, list or no list; None when the name alone does not say so."""
    from strict_candidate_queue import DECLARED_BOUNDARY_ENDPOINTS          # late: that module imports this one
    start = image_start(name)
    if name in DECLARED_BOUNDARY_ENDPOINTS or \
            (start is not None and start in {image_start(n) for n in DECLARED_BOUNDARY_ENDPOINTS}):
        return "a declared boundary"
    if name.startswith(("SYS_", "SYSNEAR_")):
        return "SYSTEM code"
    match = re.fullmatch(r"RES_([0-9A-F]{4})_[0-9A-F]{4}", name)
    return LIBRARY_SEGMENTS.get(match[1]) if match else None


def parse(text):
    """{id: mark} of the list: exactly the pinned ids, each with the mark of its segment."""
    reader = csv.DictReader(text.splitlines())
    require(tuple(reader.fieldnames or ()) == FIELDS, "owner_countable_driver_helpers.csv columns differ")
    listed = {}
    for row in reader:
        name = row["id"] or ""
        require(None not in row and None not in row.values(), f"{name}: incomplete row in the owner's list")
        why = never_a_credit(name)
        require(why is None, f"{name}: {why} is never a credit and cannot be in the owner's list")
        match = LISTED_ID.fullmatch(name)
        require(match, f"{name}: the owner's list takes full 08AE and 0802 addresses only")
        require(name not in listed, f"{name}: twice in the owner's list")
        require(row["mark"] == MARKS[match[1]], f"{name}: the mark of segment {match[1]} is '{MARKS[match[1]]}'")
        require(re.search(r"\bOwner\b", row["decision"]) and re.search(r"\d{4}-\d\d-\d\d", row["decision"]),
                f"{name}: the owner's list needs the decision, with its date")
        listed[name] = row["mark"]
    require(len(listed) == LIST_SIZE, f"the owner's list has {len(listed)} ids, the decision names {LIST_SIZE}")
    require(hashlib.sha256("\n".join(sorted(listed)).encode()).hexdigest() == LIST_SHA256,
            "the ids of the owner's list differ from the decided set")
    return listed


def load(path=PATH):
    return parse(Path(path).read_text())


def class_members(root=ROOT):
    """{image offset: class} of the two never-credit class tables. Their own loaders validate the rows."""
    members = {}
    for name, relative in CLASS_TABLES.items():
        for row in csv.DictReader((Path(root) / relative).read_text().splitlines()):
            members[image_start(row["id"])] = name
    return members


def check(names, reason=None, identity=False, listed=None, members=None):
    """One routine that is to be credited, or has a game identity. Return its mark when it is on the owner's list,
    None when these rules do not concern it, and raise when the credit or the identity is refused.

    `names`: every name and alias of the one original, the name it is credited by first. `reason`: the reason of its row
    in credited_without_identity.csv, None without a row. `identity`: whether it has or is given a game identity.
    """
    names = list(names)
    for name in names:
        why = never_a_credit(name)
        require(why is None, f"{name}: {why} is never a credit")
    listed = load() if listed is None else listed
    members = class_members() if members is None else members
    starts = {image_start(name) for name in names} - {None}
    hits = [name for name in sorted(listed) if image_start(name) in starts]
    if not hits:
        classes = sorted({members[start] for start in starts if start in members})
        why = (f"a {classes[0]} member" if classes else
               "08AE driver code" if any(start in DRIVER_SEGMENT for start in starts) else None)
        require(why is None, f"{names[0]}: never a credit: {why} that is not on the owner's list of {LIST_SIZE} "
                             "(owner_countable_driver_helpers.csv)")
        return None
    name, mark = hits[0], listed[hits[0]]
    require(name in names, f"{names[0]}: on the owner's list as {name}; it is credited by that name")
    require(not identity, f"{name}: on the owner's list as {mark} code: credit by name only, never with a game identity")
    require(reason is not None, f"{name}: on the owner's list as {mark} code: it needs its row in "
                                "credited_without_identity.csv")
    require(reason.startswith(mark + ": "), f"{name}: the reason of its row must begin with the mark '{mark}: '")
    return mark
