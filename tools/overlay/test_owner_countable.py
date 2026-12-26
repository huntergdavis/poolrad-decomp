#!/usr/bin/env python3
"""The owner's closed list of driver and runtime-helper routines (2026-12-25): 18 by name, everything else refused.

The records are synthetic. No real credit row is written; the last class runs on the owner media and skips without it.
"""

import copy
import csv
import io
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import credited_without_identity as cwi
import function_accounting_refresh as ar
import function_backlog_reconciliation as backlog
import function_queue as fq
import owner_countable as oc
import resident_callable_coverage as rc
import strict_candidate_queue as scq
import test_function_backlog_reconciliation as backlog_tests
from test_function_queue import fixture, resident_row
import test_strict_candidate_queue as scq_tests

ROOT = Path(__file__).resolve().parents[2]
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
EXE, OVR = DOS / "START.EXE", DOS / "GAME.OVR"

# The pin. A change of the list without a change here fails: it is a decision of the owner, not an edit.
DRIVER = tuple(f"RES_08AE_{o}" for o in
               "0000 006C 00DC 017B 01A5 137C 13B1 13EA 1477 14EC 157A 160B 1742 17AE 181A".split())
HELPER = tuple(f"RES_0802_{o}" for o in "0000 0020 0175".split())
DECIDED = {**{name: "driver" for name in DRIVER}, **{name: "runtime helper" for name in HELPER}}
# How the queue knows each one today: an overlay-called name, a raw prologue, a near-only start, or not at all.
NAMED = ("RES_08AE_00DC", "RES_08AE_01A5")
CENSUS_ONLY = tuple(f"RES_08AE_{o}" for o in "13EA 1477 14EC 157A 160B".split())
NEAR_ONLY = tuple(f"RES_08AE_{o}" for o in "137C 13B1 1742 17AE 181A".split())
# 13EA label on an unlisted start, on the listed 1477 start and on starts with more than six hex digits.
CONFLICT, BEHIND = "conflicting image addresses", "SYSTEM code is never a credit"
MISLABELLED_STARTS = {0x09ECB: CONFLICT, 0x09F57: CONFLICT, 0x1000000: BEHIND, 0x109ECA0: BEHIND}
SYSTEM_ID, CRT_ID, BOUNDARY_ID = "RES_0AF8_0254", "RES_0A40_029C", "RES_0AF8_00E9"
FORBIDDEN = ((SYSTEM_ID, "SYSTEM code"), (CRT_ID, "CRT code"), (BOUNDARY_ID, "declared boundary"),
             ("RES_08AE_01D2", "08AE driver code"), ("RES_0802_0300", "resident_runtime"))
MEMBERS = {0x8320: "resident_runtime"}
TAIL = " code, not game logic. No documented game state was found."
RULING = "Owner 2026-12-25, by name"


def reason(name, mark=None):
    mark = DECIDED.get(name, "driver") if mark is None else mark
    return f"{mark}: {mark}" + TAIL


def entry(name, **changes):
    return dict(dict(id=name, reason=reason(name), ruling=RULING, review_pr="11", reviewed_commit="a" * 40,
                     body_sha256="b" * 64, body_bytes="5"), **changes)


def credit(name):
    return dict(id=name, evidence_doc="docs/re/synthetic.md")


def table(rows):
    stream = io.StringIO(newline="")
    writer = csv.DictWriter(stream, fieldnames=oc.FIELDS, lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
    return stream.getvalue()


def list_rows():
    return list(csv.DictReader(oc.PATH.read_text().splitlines()))


def spellings(name):
    start = cwi.resident_start(name)
    segment, offset = (int(i, 16) for i in name.split("_")[1:])
    return (f"RES_{segment - 1:04X}_{offset + 16:04X}", f"RPRO_{start:05X}", f"RES_IMAGE_{start:05X}")


def walked(name):
    """The id of the routine in the candidate walk before any credit names it."""
    if name in NAMED:
        return name
    prefix = "RNEAR" if name in NEAR_ONLY else "RPRO"
    return f"{prefix}_{cwi.resident_start(name):05X}"


def residents(credited=()):
    """The synthetic resident audit: what the walk sees, plus what resident_callable_coverage adds for `credited`."""
    rows = [resident_row(walked(name), cwi.resident_start(name)) for name in DECIDED if name not in CENSUS_ONLY]
    rows += [resident_row("RES_0802_0040", cwi.resident_start("RES_0802_0040"))]   # makes segment 0802 known
    for row in rows:
        for name in credited:
            if cwi.resident_start(name) == row["image_offset"] and row["id"] != name:
                row.update(id=name, discovery_id=row["id"])
    rows += [resident_row(name, cwi.resident_start(name), far=0) for name in credited if name in CENSUS_ONLY]
    return dict(inputs=fq.DIGESTS.copy(), rows=rows, runtime_rows=[])


def export(names=(), listed=None, audit=None, **kwargs):
    listed = [entry(name) for name in names] if listed is None else listed
    audit = residents([row["id"] for row in listed]) if audit is None else audit
    return fq.export_queue(*fixture(), [credit("OVL_0019_0010")] + [credit(n) for n in names], audit, None,
                           listed, **kwargs)


def approval(name, **changes):
    result = dict(status="approved", approved_by="VP", review_pr=11, reviewed_commit="a" * 40, original_id=name,
                  evidence_doc="docs/re/new.md", body_sha256="b" * 64, body_bytes=5, game_identity=False,
                  strict_full_c=True, without_identity=dict(reason=reason(name), ruling=RULING))
    return dict(result, **changes)


def plan(request, before=None, **kwargs):
    before = export() if before is None else before
    return ar.plan_change(before, [credit("OVL_0019_0010")], [], request, [], [], **kwargs)


class ListTest(unittest.TestCase):
    def test_the_committed_list_is_exactly_the_decided_one(self):
        self.assertEqual(oc.load(), DECIDED)
        self.assertEqual(len(DECIDED), 18)
        self.assertEqual((len(DRIVER), len(HELPER)), (15, 3))
        for row in list_rows():
            self.assertIn('Owner 2026-12-25: "Yes."', row["decision"])
            self.assertIn("Should the 18 driver and helper functions count toward the 771?", row["decision"])

    def test_every_class_member_of_today_is_on_the_list(self):
        members = oc.class_members()
        self.assertEqual(len(members), 12)
        self.assertLessEqual(set(members), {cwi.resident_start(name) for name in DECIDED})

    def test_seventeen_or_nineteen_ids_are_refused(self):
        rows = list_rows()
        with self.assertRaisesRegex(ValueError, "has 17 ids"):
            oc.parse(table(rows[:-1]))
        with self.assertRaisesRegex(ValueError, "has 19 ids"):
            oc.parse(table(rows + [dict(rows[-1], id="RES_08AE_01D2")]))
        with self.assertRaisesRegex(ValueError, "twice"):
            oc.parse(table(rows + [rows[-1]]))

    def test_list_header_and_row_shape_are_checked(self):
        lines = table(list_rows()).splitlines()
        with self.assertRaisesRegex(ValueError, "columns differ"):
            oc.parse("\n".join(line + ",extra" for line in lines))
        lines[1] += ",extra"
        with self.assertRaisesRegex(ValueError, "incomplete row"):
            oc.parse("\n".join(lines))

    def test_a_changed_list_is_refused(self):
        rows = list_rows()
        for name, mark, message in (
                ("RES_08AE_01D2", "driver", "differ from the decided set"),
                ("RES_0802_0040", "runtime helper", "differ from the decided set"),
                (SYSTEM_ID, "runtime helper", "SYSTEM code is never a credit"),
                ("SYS_0AF8_0254", "runtime helper", "SYSTEM code is never a credit"),
                (CRT_ID, "runtime helper", "CRT code is never a credit"),
                (BOUNDARY_ID, "runtime helper", "a declared boundary is never a credit"),
                ("RES_0A40_02FD", "driver", "a declared boundary is never a credit"),
                ("RES_0464_2A0D", "driver", "08AE and 0802 addresses only"),
                ("RES_08AE_181A", "runtime helper", "mark of segment 08AE is 'driver'")):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, message):
                changed = [row for row in rows if row["id"] != name][:17]
                oc.parse(table(changed + [dict(rows[-1], id=name, mark=mark)]))
        with self.assertRaisesRegex(ValueError, "needs the decision"):
            oc.parse(table(rows[:-1] + [dict(rows[-1], decision="agreed")]))


class CheckTest(unittest.TestCase):
    def test_all_18_by_name_with_the_mark(self):
        for name, mark in DECIDED.items():
            with self.subTest(name=name):
                self.assertEqual(oc.check([name], reason(name)), mark)

    def test_without_row_without_mark_or_with_identity(self):
        for name, mark in DECIDED.items():
            other = "driver" if mark == "runtime helper" else "runtime helper"
            for text, identity, message in ((None, False, "needs its row"),
                                            ("No documented game state was found.", False, "begin with the mark"),
                                            (reason(name, other), False, "begin with the mark"),
                                            (reason(name), True, "never with a game identity"),
                                            (None, True, "never with a game identity")):
                with self.subTest(name=name, text=text, identity=identity), self.assertRaisesRegex(ValueError, message):
                    oc.check([name], text, identity)

    def test_a_member_or_driver_routine_outside_the_list(self):
        members = dict(oc.class_members())
        members.update({cwi.resident_start("RES_08AE_0200"): "driver_internal",
                        cwi.resident_start("RES_0802_0300"): "resident_runtime"})
        for name, message in (("RES_08AE_0200", "a driver_internal member"),
                              ("RES_0802_0300", "a resident_runtime member"),
                              ("RES_08AE_01D2", "08AE driver code")):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, message):
                oc.check([name], reason(name), members=members)
        self.assertIsNone(oc.check(["RES_0802_0040"], "An ordinary reason without any mark."))
        self.assertIsNone(oc.check(["OVL_0019_0010"], None, True))

    def test_another_spelling_of_a_listed_body_is_no_way_around(self):
        with self.assertRaisesRegex(ValueError, "credited by that name"):
            oc.check(["RES_0802_0AC0"], reason("RES_08AE_0000"))                 # the body of RES_08AE_0000
        with self.assertRaisesRegex(ValueError, "needs its row"):
            oc.check(["RES_08AE_0000", "RES_IMAGE_08AE0", "image:0x08AE0"])

    def test_listed_name_cannot_claim_a_start_outside_its_unit(self):
        for name, mark in (("RES_0802_0AC0", "runtime helper"), ("RES_08AE_1830", "driver")):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "outside its resident unit"):
                oc.check([name], reason(name, mark), listed={name: mark})
        name = "RES_08AE_0000"
        self.assertEqual(oc.check([name, *spellings(name)], reason(name)), "driver")

    def test_a_name_whose_address_cannot_be_read_is_refused(self):
        name = "RES_08AE_13EA"
        for other in ("image:0x9ECA", "image:-0x09ECA", "RES_IMAGE_", "RPRO_09ECG", "RNEAR_9ECA", "SYSNEAR_x", "RES_08AE_013EA"):
            with self.subTest(other=other), self.assertRaisesRegex(ValueError, "image address that cannot be read"):
                oc.check([name, other], reason(name))

    def test_every_resident_spelling_has_the_same_refusal(self):
        for canonical, message in FORBIDDEN:
            for name in (canonical, *spellings(canonical)):
                with self.subTest(name=name), self.assertRaisesRegex(ValueError, message):
                    oc.check([name], reason(canonical), members=MEMBERS)

    def test_driver_ends_at_the_next_startup_unit(self):
        for name in ("RES_08AE_182F", "RPRO_0A30F"):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "08AE driver code"):
                oc.check([name])
        for name in ("RES_08AE_1830", "RES_0A31_0000", "RES_IMAGE_0A310", "RES_08AE_1840"):
            with self.subTest(name=name):
                self.assertIsNone(oc.check([name]))

    def test_library_and_boundaries_stay_refused_even_in_a_changed_list(self):
        for name, message in ((SYSTEM_ID, "SYSTEM code"), ("SYS_0AF8_0254", "SYSTEM code"),
                              ("SYSNEAR_0B1D4", "SYSTEM code"), (CRT_ID, "CRT code"),
                              (BOUNDARY_ID, "a declared boundary"), ("image:0x0A6FD", "a declared boundary")):
            changed = dict(DECIDED, **{name: "runtime helper"})
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, message + " is never a credit"):
                oc.check([name], reason(name, "runtime helper"), listed=changed)


class ExportTest(unittest.TestCase):
    def test_all_18_are_credited_without_identity(self):
        result = export(list(DECIDED))
        self.assertEqual(result["summary"]["strict_without_identity"], 18)
        rows = [r for r in result["rows"] if r["domain"] == "resident" and r["strict_full_c"]]
        self.assertEqual(len(rows), 18)
        for row in rows:
            name = next(a for a in row["aliases"] if a in DECIDED)
            self.assertEqual(row["game_or_library"], "unknown")
            self.assertTrue(row["credited_without_identity"]["reason"].startswith(DECIDED[name] + ": "))

    def test_refusals(self):
        with self.assertRaisesRegex(ValueError, "begin with the mark"):
            export(["RES_08AE_00DC"], [entry("RES_08AE_00DC", reason="No documented game state was found.")])
        with self.assertRaisesRegex(ValueError, "lacks verified game identity"):
            export(["RES_08AE_00DC"], [])
        verified = residents()
        next(r for r in verified["rows"] if r["id"] == "RES_08AE_00DC")["classification"] = "game_verified"
        with self.assertRaisesRegex(ValueError, "never with a game identity"):
            export(["RES_08AE_00DC"], [], verified)                              # credited through an identity
        with self.assertRaisesRegex(ValueError, "never with a game identity"):
            export([], [], verified)                                             # an identity alone
        outside = residents()
        outside["rows"].append(resident_row("RES_08AE_01D2", cwi.resident_start("RES_08AE_01D2")))
        with self.assertRaisesRegex(ValueError, "08AE driver code"):
            export(["RES_08AE_01D2"], [entry("RES_08AE_01D2")], outside)
        members = {cwi.resident_start("RES_0802_0040"): "resident_runtime"}
        with self.assertRaisesRegex(ValueError, "a resident_runtime member"):
            export(["RES_0802_0040"], [entry("RES_0802_0040")], residents(), members=members)

    def test_credit_and_by_name_row_each_need_the_canonical_name(self):
        name = "RES_08AE_0000"
        for alias in spellings(name):
            audit = residents([name])
            if alias.startswith("RES_") and not alias.startswith("RES_IMAGE_"):
                audit["rows"].append(resident_row(alias, cwi.resident_start(name)))
            for credit_id, by_name_id in ((alias, name), (name, alias)):
                with self.subTest(credit_id=credit_id, by_name_id=by_name_id), \
                        self.assertRaisesRegex(ValueError, "credited by that name"):
                    export([credit_id], [entry(by_name_id, reason=reason(name))], audit)

    def test_library_and_boundary_ids_in_a_changed_list(self):
        for name in (SYSTEM_ID, CRT_ID, BOUNDARY_ID):
            audit = residents()
            audit["rows"].append(resident_row(name, cwi.resident_start(name)))
            changed = dict(DECIDED, **{name: "runtime helper"})
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "is never a credit"):
                export([name], [entry(name, reason=reason(name, "runtime helper"))], audit, countable=changed)


class RefreshTest(unittest.TestCase):
    """plan_change, the queue export, verify_transition and the ledger check, one routine at a time."""

    def test_each_of_the_18_goes_through(self):
        before = export()
        ledger = lambda audit: [{k: (f"0x{v:05X}" if k == "image_offset" else v) for k, v in r.items()
                                 if k != "discovery_id"} for r in audit["rows"]]
        for name in DECIDED:
            with self.subTest(name=name):
                made = plan(approval(name), before)
                self.assertEqual(made["new_original"] is not None, name in CENSUS_ONLY)
                self.assertEqual((made["credits"][-1]["id"], made["without_identity"][-1]["id"]), (name, name))
                self.assertEqual((made["identities"], made["resident_identities"]), ([], []))
                after = export([name])
                self.assertEqual(ar.verify_transition(before, after, made), (2, 1))
                ar.check_resident_ledger(ledger(residents()), ledger(residents([name])), made["target"],
                                         made["new_original"] is not None)

    def test_refused_approvals(self):
        for name in ("RES_08AE_00DC", "RES_08AE_13EA", "RES_08AE_137C", "RES_0802_0000"):
            for changes, message in (
                    (dict(without_identity=dict(reason="No documented game state was found.", ruling=RULING)),
                     "begin with the mark"),
                    (dict(without_identity=None, game_identity=True), "never with a game identity"),
                    (dict(game_identity=True), "only for strict credit"),
                    (dict(without_identity=None), "needs its row")):
                with self.subTest(name=name, message=message), self.assertRaisesRegex(ValueError, message):
                    plan(approval(name, **changes))
        outside = residents()
        outside["rows"].append(resident_row("RES_08AE_01D2", cwi.resident_start("RES_08AE_01D2")))
        with self.assertRaisesRegex(ValueError, "08AE driver code"):
            plan(approval("RES_08AE_01D2"), export([], [], outside))
        members = {cwi.resident_start("RES_0802_0040"): "resident_runtime"}
        with self.assertRaisesRegex(ValueError, "a resident_runtime member"):
            plan(approval("RES_0802_0040"), members=members)
        with self.assertRaisesRegex(ValueError, "absent from queue"):
            plan(approval("RES_08AE_01D2"))                                      # no row is added for an unlisted name
        for name in (SYSTEM_ID, CRT_ID, BOUNDARY_ID):
            audit = residents()
            audit["rows"].append(resident_row(name, cwi.resident_start(name)))
            changed = dict(DECIDED, **{name: "runtime helper"})
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "is never a credit"):
                plan(approval(name), export([], [], audit), countable=changed)

    def test_address_refusals_in_export_and_refresh(self):
        for canonical, message in FORBIDDEN:
            segment_alias, prologue, image = spellings(canonical)
            audit = dict(inputs=fq.DIGESTS.copy(),
                         rows=[resident_row(segment_alias, cwi.resident_start(canonical)),
                               resident_row(prologue, cwi.resident_start(canonical))])
            before = export([], [], audit)
            for name in (segment_alias, prologue, image):
                with self.subTest(name=name, gate="export"), self.assertRaisesRegex(ValueError, message):
                    export([name], [entry(segment_alias)], audit, members=MEMBERS)
                with self.subTest(name=name, gate="refresh"), self.assertRaisesRegex(ValueError, message):
                    plan(approval(name), before, members=MEMBERS)

    def test_a_listed_name_cannot_credit_a_different_original(self):
        name = "RES_08AE_13EA"
        for start, message in MISLABELLED_STARTS.items():
            audit = residents()
            audit["rows"].append(resident_row(name, start))
            before = export(audit=audit)
            with self.subTest(start=start, gate="export"), self.assertRaisesRegex(ValueError, message):
                export([name], audit=audit)
            with self.subTest(start=start, gate="refresh"), self.assertRaisesRegex(ValueError, message):
                plan(approval(name), before)

    def test_a_discovery_alias_cannot_disagree_with_a_listed_original(self):
        name = "RES_08AE_13EA"
        audit = residents()
        audit["rows"].append(dict(resident_row(name, 0x09ECA), discovery_id="RPRO_09ECB"))
        before = export(audit=audit)
        with self.subTest(gate="export"), self.assertRaisesRegex(ValueError, "conflicting image addresses"):
            export([name], audit=audit)
        with self.subTest(gate="refresh"), self.assertRaisesRegex(ValueError, "conflicting image addresses"):
            plan(approval(name), before)

    def test_baseline_identities_cannot_name_a_listed_address(self):
        before = export()
        for table in ("identities", "resident_identities"):
            with self.subTest(table=table), self.assertRaisesRegex(ValueError, "never with a game identity"):
                inputs = dict(identities=[], resident_identities=[], approval=approval("RES_08AE_13EA"))
                inputs[table] = [dict(id="RNEAR_09E5C")]  # 137C, not the approved target.
                ar.plan_change(before, [credit("OVL_0019_0010")], **inputs)

    def test_baseline_manifests_cannot_hide_a_noncanonical_name(self):
        name = "RES_08AE_0000"
        before = export([name])
        for alias in ("RPRO_08AE0", "RES_IMAGE_08AE0"):
            for credit_id, by_name_id in ((alias, name), (name, alias)):
                with self.subTest(credit_id=credit_id, by_name_id=by_name_id), \
                        self.assertRaisesRegex(ValueError, "credited by that name"):
                    ar.plan_change(before, [credit("OVL_0019_0010"), credit(credit_id)], [],
                                   approval("RES_08AE_13EA"), without_identity=[entry(by_name_id, reason=reason(name))])

    def test_only_the_approved_row_may_appear(self):
        before, made = export(), plan(approval("RES_08AE_13EA"))
        with self.assertRaisesRegex(ValueError, "candidate originals changed"):
            ar.verify_transition(before, export(["RES_08AE_13EA", "RES_08AE_1477"]), made)
        with self.assertRaisesRegex(ValueError, "added original is not the approved one"):
            ar.verify_transition(before, export(), made)
        row = lambda start, **c: dict(dict(id=f"RPRO_{start}", image_offset=f"0x{start}",
                                           classification="unresolved", confidence="candidate"), **c)
        added = row("09ECA", id="RES_08AE_13EA")
        old = [row("00012")]
        ar.check_resident_ledger(old, old + [added], made["target"], True)
        for new, is_added in ((old + [added], False), (old, True), (old + [added, row("00040")], True),
                              (old + [dict(added, id="RPRO_09ECA")], True),
                              (old + [dict(added, classification="game_verified")], True)):
            with self.subTest(new=new, added=is_added), self.assertRaises(ValueError):
                ar.check_resident_ledger(old, new, made["target"], is_added)


class CandidateQueueTest(unittest.TestCase):
    """A credited member stays in its class: callers read the same readiness, and it is no candidate."""

    def classes(self):
        read = lambda path: list(csv.DictReader((ROOT / path).read_text().splitlines()))
        return (frozenset(r["id"] for r in read("docs/re/driver_internal_models.csv")),
                frozenset(r["id"] for r in read("docs/re/resident_runtime_models.csv")))

    def load(self, credits, listed, identities=(), resident_identities=(), **kwargs):
        driver, runtime = self.classes()
        return scq.load_queue(*scq_tests.fixture(), [credit("OVL_0019_0010")] + [credit(n) for n in credits], None,
                              driver_internal=driver, identity_rows=list(identities), resident_runtime=runtime,
                              without_identity=listed,
                              resident_identity_rows=resident_identities, **kwargs)

    def test_a_credited_member_is_still_a_ready_dependency(self):
        driver, runtime = self.classes()
        state = self.load(DECIDED, [entry(name) for name in DECIDED])
        self.assertEqual(state["strict_resident_ids"], set(DECIDED))
        self.assertEqual((state["driver_internal"], state["resident_runtime"]), (driver, runtime))
        self.assertLessEqual(driver | runtime, set(DECIDED))
        self.assertFalse(set(state["candidates"].values()) & set(DECIDED))
        for name, readiness in (("RES_08AE_00DC", "driver_internal"), ("RES_0802_0020", "resident_runtime")):
            segment, offset = (int(x, 16) for x in name.split("_")[1:])
            edges = {(0x19, 0x20): [dict(kind="far_fixup_confirmed", resolution="resident", seg=segment, off=offset)]}
            callees = scq.callee_evidence((0x19, 0x20), edges, set(), {}, {}, set(), set(), set(), set(), set(),
                                          driver, runtime)
            self.assertEqual([t["readiness"] for t in callees["targets"]], [readiness])
            self.assertEqual((callees["ready"], callees["unready"]), (1, 0))
            self.assertTrue(scq.resident_target_ready(name, set(), driver, runtime))

    def test_identities_are_refused_at_the_address_even_without_credit(self):
        for name in ("RES_08AE_0000", "RES_08AE_13EA", "RES_0802_0020"):
            for alias in spellings(name):
                for credits in ([], [name]):
                    for table in ("identities", "resident_identities"):
                        with self.subTest(name=name, alias=alias, credits=credits, table=table), \
                                self.assertRaisesRegex(ValueError, "never with a game identity"):
                            self.load(credits, [entry(n) for n in credits], **{table: [dict(id=alias)]})

    def test_resident_ledger_must_match_the_listed_address(self):
        name = "RES_08AE_13EA"
        ledger = lambda start: [dict(id=name, image_offset=f"0x{start:05X}")]
        valid = self.load([name], [entry(name)], resident_rows=ledger(0x09ECA))
        self.assertIn(name, valid["strict_resident_ids"])
        for start, message in MISLABELLED_STARTS.items():
            for rows in (ledger(start), [dict(id="RPRO_09ECA", image_offset=f"0x{start:05X}")],
                         [dict(id=f"RPRO_{start:05X}", image_offset="0x09ECA")]):
                with self.subTest(rows=rows), self.assertRaisesRegex(ValueError, message):
                    self.load([name], [entry(name)], resident_rows=rows)

    def test_partial_models_cannot_alias_class_members(self):
        for name, cls in (("RES_08AE_0000", "driver_internal"), ("RES_0802_0020", "resident_runtime")):
            for alias in spellings(name):
                with self.subTest(alias=alias), self.assertRaisesRegex(
                        ValueError, f"{cls} members can never appear in partial_callee_models"):
                    self.load([], [], partial_rows=[dict(credit(alias), status="full")])

    def test_credit_and_by_name_aliases_are_refused(self):
        name = "RES_08AE_0000"
        for alias in spellings(name):
            for credits, listed in (([alias], [entry(name)]), ([name], [entry(name), entry(alias)])):
                with self.subTest(alias=alias, credits=credits), self.assertRaisesRegex(ValueError, "credited by that name"):
                    self.load(credits, listed)

    def test_library_alias_credits_are_refused(self):
        for canonical, message in FORBIDDEN[:3]:
            for alias in spellings(canonical):
                with self.subTest(alias=alias), self.assertRaisesRegex(ValueError, message):
                    self.load([alias], [entry(alias)])

    def test_refusals(self):
        with self.assertRaisesRegex(ValueError, "needs its row"):
            self.load(["RES_08AE_00DC"], [])                                      # no row without identity
        with self.assertRaisesRegex(ValueError, "needs its row"):
            self.load(["RES_08AE_13EA"], [])                                      # in no class table
        with self.assertRaisesRegex(ValueError, "begin with the mark"):
            self.load(["RES_0802_0020"], [entry("RES_0802_0020", reason="No documented game state was found.")])
        for name in ("RES_08AE_00DC", "RES_08AE_13EA"):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "never"):
                self.load([name], [entry(name)], [dict(id=name)])
        with self.assertRaisesRegex(ValueError, "08AE driver code"):
            self.load(["RES_08AE_01D2"], [entry("RES_08AE_01D2")])
        with self.assertRaisesRegex(ValueError, "a resident_runtime member"):
            scq.load_queue({}, [], [], [credit("RES_0802_0300")], None, None, frozenset(), (),
                           frozenset({"RES_0802_0300"}), without_identity=[entry("RES_0802_0300")])
        for name, message in ((SYSTEM_ID, "SYSTEM code"), (CRT_ID, "CRT code"), (BOUNDARY_ID, "declared boundary")):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, message):
                self.load([name], [entry(name, reason=reason(name, "runtime helper"))])


class BacklogTest(unittest.TestCase):
    def test_a_credited_census_only_routine_leaves_the_census_only_list(self):
        def reconcile(credited):
            helper = backlog_tests.BacklogRefusalTest("test_alias_collision_cannot_be_reported_as_two_functions")
            with backlog_tests.tempfile.TemporaryDirectory() as folder:
                root = Path(folder)
                queue = helper.stdin_fixture(root)
                queue["rows"].append(dict(backlog_tests.fixture()["rows"][0], id="RES_IMAGE_09ECA", domain="resident",
                                          original_address="image:0x09ECA", aliases=["RES_08AE_13EA"], grade="U",
                                          strict_full_c=int(credited), strict_full_c_evidence="docs/re/synthetic.md"))
                _, products, _ = backlog.reconcile(queue, root)
                return products["function_backlog_census_only.csv"].decode()
        self.assertNotIn("RES_08AE_13EA", reconcile(True))
        with self.assertRaisesRegex(ValueError, "now queued"):
            reconcile(False)


class CommittedTableTest(unittest.TestCase):
    """The committed credit and identity tables obey the rule, without media."""

    def test_committed_tables(self):
        read = lambda name: list(csv.DictReader((ROOT / "docs/re" / name).read_text().splitlines()))
        listed = {row["id"]: row["reason"] for row in cwi.load()}
        for row in read("strict_full_c_addresses.csv"):
            oc.check([row["id"]], listed.get(row["id"]))
        for name in ("reviewed_function_identities.csv", "reviewed_resident_identities.csv"):
            for row in read(name):
                oc.check([row["id"]], identity=True)


@unittest.skipUnless(EXE.is_file() and OVR.is_file(), "owner media absent")
class MediaTest(unittest.TestCase):
    """The walk of the original names all 18, adds only the five it does not see, and names no other near-only start."""

    @classmethod
    def setUpClass(cls):
        cls.exe, cls.ovr = EXE.read_bytes(), OVR.read_bytes()
        cls.image = bytes(rc.unpack(cls.exe)[0])
        cls.base = {r["image_offset"]: r for r in rc.audit_coverage(cls.exe, cls.ovr, {}, [])["rows"]}

    def body(self, name, size=4):
        start = cwi.resident_start(name)
        return entry(name, body_bytes=str(size),
                     body_sha256=rc.hashlib.sha256(self.image[start:start + size]).hexdigest())

    def test_all_18(self):
        result = rc.audit_coverage(self.exe, self.ovr, {}, [self.body(name) for name in DECIDED])
        rows = {r["image_offset"]: r for r in result["rows"]}
        self.assertEqual(len(result["rows"]), len(rows))
        self.assertEqual({rows[cwi.resident_start(name)]["id"] for name in DECIDED}, set(DECIDED))
        added = set(rows) - set(self.base)
        self.assertEqual(added, {cwi.resident_start(name) for name in CENSUS_ONLY})
        for start in added:
            self.assertEqual((rows[start]["kind"], rows[start]["classification"]), ("owner_listed_start", "unresolved"))
        for start, old in self.base.items():
            changed = {k for k in set(old) | set(rows[start]) if old.get(k) != rows[start].get(k)}
            self.assertLessEqual(changed, {"id", "discovery_id"})
            self.assertEqual(bool(changed), old["id"] not in DECIDED and start in {cwi.resident_start(n) for n in DECIDED})

    def test_no_other_near_only_start_is_named(self):
        """A near-only start outside the list (here the six of the CRT) is still refused a name."""
        taken = {cwi.resident_start(name) for name in DECIDED}
        others = [r for r in self.base.values() if r["kind"] == "near_only_start" and r["image_offset"] not in taken]
        self.assertEqual(len(others), 6)
        for row in others:
            with self.subTest(start=row["id"]), self.assertRaises(SystemExit) as caught:
                rc.audit_coverage(self.exe, self.ovr, {}, [self.body(f"RES_0000_{row['image_offset']:04X}")])
            self.assertIn("not among the raw prologues", str(caught.exception))


if __name__ == "__main__":
    unittest.main()
