#!/usr/bin/env python3
"""The queue rows that no walk can see: two routines of overlay unit 16h, and the name of the program entry.

The header of unit 16h is in the expanded START.EXE, so overlay_inventory.find_units, the function ledger and the
classifier do not list its two routines (docs/re/FUNCTION_CEILING_CENSUS.md, "Missed overlay unit"). The VP ruled
both "by name" (docs/re/CREDIT_WITHOUT_IDENTITY.md). The accounting adds a row only for these two, only when the
list without identity names it; the readers that expect a ledger or classifier line for every overlay row skip
exactly these two. The table is closed: another id is another ruling.

The main program's entry RES_0000_00F6 has its row and a verified identity already, under the alias of the raw
prologue only. The queue gives the row that name when it is credited, so that today's queue does not change.
"""
# NOT_A_ROW_CHECKER: names two queue rows and reads their unit's code; it compares no body with C

import struct


UNIT = 0x16                                     # the header's paragraph in the expanded START.EXE
OFFSETS = {"OVL_0016_0042": 0x42, "OVL_0016_00AC": 0xAC}
SLOTS = {"OVL_0016_00AC": 0, "OVL_0016_0042": 1}     # the header's two stub words, in order
CODE = (8, 190)                                 # offset in GAME.OVR, size
PROGRAM_ENTRY = "RES_0000_00F6"
PROGRAM_ENTRY_ROW = "RES_IMAGE_000F6"


def address(name):
    return f"{UNIT:#x}:{OFFSETS[name]:#06x}"


def routine(name):
    """Which of the two a spelling means, its id or its numeric address; None for any other name."""
    return next((known for known in OFFSETS if name in (known, address(known))), None)


def credited(row):
    """Whether a queue row is one of the two with both its credit and its row without identity. The readers
    make their exceptions for such a row only."""
    return row["id"] in OFFSETS and row.get("strict_full_c") == 1 and bool(row.get("credited_without_identity"))


def row(name):
    """The queue row of one of the two: a start the unit's header names, of unknown ownership."""
    offset = OFFSETS[name]
    return dict(id=name, domain="overlay", original_address=address(name), aliases=[address(name)], grade="A",
                evidence=dict(entry=1, entry_alias=0, far_called=0, near_called=0, procptr=0),
                entry_slots=[dict(slot=SLOTS[name], raw_offset=offset, normalized_offset=offset)],
                classification="game_or_other_library_unresolved", start_evidence=["unit_header_entry"],
                game_or_library="unknown", near_call_evidence="raw_unvalidated", strict_full_c=0)


def unit_code(exe, ovr):
    """The code of unit 16h, found through its header; the header must be the one described above."""
    from resident_loader_map import unpack
    image = bytes(unpack(exe)[0])
    at = UNIT * 16
    offset, size, _, count = struct.unpack_from("<IHHH", image, at + 4)
    entries = [struct.unpack_from("<H", image, at + 32 + 5 * k + 2)[0] for k in range(min(count, len(SLOTS)))]
    if (image[at:at + 4] != b"\xcd\x3f\x00\x00" or (offset, size) != CODE or count != len(SLOTS)
            or entries != [OFFSETS[name] for name in sorted(SLOTS, key=SLOTS.get)] or offset + size > len(ovr)):
        raise ValueError("the header of overlay unit 16h is not the described one")
    return ovr[offset:offset + size]
