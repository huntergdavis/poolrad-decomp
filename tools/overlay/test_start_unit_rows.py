#!/usr/bin/env python3
"""The closed queue rows of overlay unit 16h and the name of the program entry (start_unit_rows.py).

Synthetic tests need no media; the last class runs on the owner media and skips without it.
"""

import copy
import csv
import hashlib
from pathlib import Path
import struct
import sys
import tempfile
import types
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import credited_without_identity as cwi
import function_accounting_refresh as ar
import function_alias_audit as aa
import function_candidate_queue as cq
import function_credit_delta_audit as da
import function_queue as fq
import start_unit_rows as su
import strict_candidate_queue as scq
from test_credited_without_identity import REASON, RULING, credit, entry, residents, text
from test_function_queue import fixture, resident_row
import test_strict_candidate_queue as scq_tests
import update_c_callable_progress as progress

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / "docs/re"
EXE, OVR = ROOT / "resources/DOS/POOLRAD/START.EXE", ROOT / "resources/DOS/POOLRAD/GAME.OVR"
HOOK, INIT = "OVL_0016_0042", "OVL_0016_00AC"
ALIASES = ("0x16:0x0042", "0x16:0x00ac", "STUB_0016_0025", "RES_0016_0025", "OVL_0016_0025", "ovl_0016_0042")
OTHERS = ("OVL_0016_0100", "OVL_0016_0044", "OVL_0017_0042", "OVL_0019_0042")


def approval(name, without=True, **changes):
    result = dict(status="approved", approved_by="VP", review_pr=11, reviewed_commit="a" * 40, original_id=name,
                  evidence_doc="docs/re/new.md", body_sha256="b" * 64, body_bytes=5, game_identity=False,
                  strict_full_c=True)
    if without:
        result["without_identity"] = dict(reason=REASON, ruling=RULING)
    return dict(result, **changes)


def export(credits=(), listed=(), resident=None):
    return fq.export_queue(*fixture(), [credit(c) for c in credits], copy.deepcopy(resident), None,
                           [entry(n) for n in listed])


class TableTest(unittest.TestCase):
    def test_the_table_is_these_two_and_no_other(self):
        self.assertEqual(su.OFFSETS, {HOOK: 0x42, INIT: 0xAC})
        self.assertEqual(su.SLOTS, {INIT: 0, HOOK: 1})
        self.assertEqual((su.UNIT, su.CODE), (0x16, (8, 190)))
        self.assertEqual((su.PROGRAM_ENTRY, su.PROGRAM_ENTRY_ROW), ("RES_0000_00F6", "RES_IMAGE_000F6"))


class QueueTest(unittest.TestCase):
    def test_nothing_changes_while_neither_is_listed(self):
        before = export(["OVL_0019_0010"])
        self.assertFalse([r for r in before["rows"] if r["id"].startswith("OVL_0016")])

    def test_each_listed_id_adds_exactly_its_row(self):
        before = export(["OVL_0019_0010"])
        after = export(["OVL_0019_0010", HOOK, INIT], [HOOK, INIT])
        old = {r["id"] for r in before["rows"]}
        added = {r["id"]: r for r in after["rows"] if r["id"] not in old}
        self.assertEqual(set(added), {HOOK, INIT})
        for name, row in added.items():
            self.assertEqual((row["domain"], row["game_or_library"], row["strict_full_c"]), ("overlay", "unknown", 1))
            self.assertEqual(row["original_address"], su.address(name))
        self.assertEqual(after["summary"]["strict_without_identity"], 2)

    def test_a_third_id_is_refused_and_so_is_a_credit_without_the_listing(self):
        for name in OTHERS:
            with self.subTest(name), self.assertRaisesRegex(ValueError, "absent from queue"):
                export(["OVL_0019_0010", name], [name])
        with self.assertRaisesRegex(ValueError, "absent from queue"):
            export(["OVL_0019_0010", HOOK])

    def test_the_credit_of_a_row_counts_only_under_its_canonical_id(self):
        for name, alias in ((HOOK, "0x16:0x0042"), (INIT, "0x16:0x00ac")):
            with self.subTest(alias), self.assertRaisesRegex(ValueError, "only under its canonical id"):
                export(["OVL_0019_0010", alias], [name])

    def test_the_list_takes_no_alias(self):
        for name in ("0x16:0x0042", "STUB_0016_0025"):
            row = entry(name)
            with self.subTest(name), self.assertRaisesRegex(ValueError, "one full address per row"):
                cwi.parse(text(row))


class ApprovalTest(unittest.TestCase):
    """function_accounting_refresh.plan_change and verify_transition on queue exports of the synthetic fixture."""

    def setUp(self):
        self.credits = [credit("OVL_0019_0010")]
        self.before = export(["OVL_0019_0010"])

    def plan(self, request, before=None, credits=None, listed=(), identities=()):
        return ar.plan_change(before or self.before, credits or self.credits, list(identities), request, [], list(listed))

    def test_the_approved_run_adds_exactly_the_one_row(self):
        for name in (HOOK, INIT):
            with self.subTest(name):
                plan = self.plan(approval(name))
                self.assertEqual(plan["new_original"], name)
                cwi.parse(text(*[{k: r[k] for k in cwi.FIELDS} for r in plan["without_identity"]]))
                after = export([c["id"] for c in plan["credits"]], [r["id"] for r in plan["without_identity"]])
                self.assertEqual(ar.verify_transition(self.before, after, plan), (2, 1))

    def test_the_second_after_the_first(self):
        first = self.plan(approval(INIT))
        before = export(["OVL_0019_0010", INIT], [INIT])
        plan = self.plan(approval(HOOK), before, first["credits"], first["without_identity"])
        after = export(["OVL_0019_0010", INIT, HOOK], [INIT, HOOK])
        self.assertEqual(ar.verify_transition(before, after, plan), (3, 1))

    def test_a_third_id_and_an_alias_are_refused(self):
        for name in OTHERS + ALIASES:
            with self.subTest(name), self.assertRaisesRegex(
                    ValueError, "absent from queue|segment of the routine|full address"):
                self.plan(approval(name))

    def test_an_identity_is_refused(self):
        for request in (approval(HOOK, without=False, game_identity=True), approval(HOOK, without=False),
                        approval(INIT, without=False, game_identity=True, strict_full_c=False)):
            with self.subTest(request["original_id"]), self.assertRaisesRegex(ValueError, "by name only"):
                self.plan(request)
        with self.assertRaisesRegex(ValueError, "by name only"):
            self.plan(approval(HOOK), identities=[dict(id=HOOK)])

    def test_an_identity_for_a_row_that_exists_is_refused(self):
        first = self.plan(approval(HOOK))
        before = export(["OVL_0019_0010", HOOK], [HOOK])
        for name in (HOOK, "0x16:0x0042"):
            with self.subTest(name), self.assertRaisesRegex(ValueError, "by name only"):
                self.plan(approval(name, without=False, game_identity=True, strict_full_c=False), before,
                          first["credits"], first["without_identity"])


    def test_listed_without_credit_and_credit_without_provenance_are_refused_by_the_strict_queue(self):
        def call(strict):
            return scq.load_queue(*scq_tests.fixture(), strict, None, without_identity=[entry(HOOK)])
        with self.assertRaisesRegex(ValueError, "but not credited"):
            call([])
        for doc in ("bogus", "docs/re/../x.md"):
            with self.subTest(doc), self.assertRaisesRegex(ValueError, "missing strict full-C provenance"):
                call([dict(id=HOOK, evidence_doc=doc)])


class ReaderTest(unittest.TestCase):
    """Each other tool that reads the queue takes the two rows, and no third one of the kind."""

    def setUp(self):
        self.credits = ["OVL_0019_0010", HOOK, INIT]
        self.queue = export(self.credits, [HOOK, INIT])

    def stranger(self):
        queue = copy.deepcopy(self.queue)
        row = copy.deepcopy(next(r for r in queue["rows"] if r["id"] == HOOK))
        row.update(id="OVL_0016_0100", original_address="0x16:0x0100", aliases=["0x16:0x0100"], strict_full_c=0)
        del row["credited_without_identity"], row["strict_full_c_evidence"]
        queue["rows"].append(row)
        return queue

    def test_alias_audit(self):
        inventory, resident = fixture()[0], residents()
        queue = fq.export_queue(*fixture(), [credit(c) for c in self.credits], copy.deepcopy(resident), None,
                                [entry(HOOK), entry(INIT)])
        self.assertEqual(aa.audit_aliases(queue, inventory, resident)["strict_full_c_originals"], 3)
        with self.assertRaisesRegex(ValueError, "absent from independent registry"):
            aa.audit_aliases(self.stranger(), inventory, resident)

    def classification(self):
        return [dict(row, bound="8", decoded="8", calls="0") for row in fixture()[2]]

    def uncredited(self):
        """One of the two rows as if it stood in the queue without its credit and its row without identity."""
        queue = copy.deepcopy(self.queue)
        row = next(r for r in queue["rows"] if r["id"] == HOOK)
        row["strict_full_c"] = 0
        del row["credited_without_identity"], row["strict_full_c_evidence"]
        return queue

    def test_a_row_without_its_credit_is_accepted_nowhere(self):
        inventory, resident = fixture()[0], residents()
        queue = self.uncredited()
        with self.assertRaisesRegex(ValueError, "absent from independent registry"):
            aa.audit_aliases(queue, inventory, resident)
        queue["summary"].update(strict_full_c_originals=2)
        with self.assertRaisesRegex(ValueError, "candidate sets differ"):
            cq.rank_candidates(queue, [credit("OVL_0019_0010"), credit(INIT)], self.classification())

    def test_candidate_queue(self):
        credits = [credit(c) for c in self.credits]
        result = cq.rank_candidates(self.queue, credits, self.classification())
        self.assertFalse({HOOK, INIT} & {r["id"] for r in result["rows"]})
        queue = self.stranger()
        queue["summary"].update(queue_originals=len(queue["rows"]))
        queue["summary"]["ownership"]["unknown"] += 1
        with self.assertRaisesRegex(ValueError, "candidate sets differ"):
            cq.rank_candidates(queue, credits, self.classification())

    def test_credit_delta_audit(self):
        rows, _, credited = da.snapshot(self.queue, [credit(c) for c in self.credits])
        self.assertLessEqual({HOOK, INIT}, set(credited))
        self.assertEqual(rows[HOOK]["domain"], "overlay")

    def test_strict_candidate_queue(self):
        def call(names, listed):
            return scq.load_queue(*scq_tests.fixture(), [credit("OVL_0019_0010")] + [credit(n) for n in names], None,
                                  without_identity=[entry(n) for n in listed])
        self.assertEqual(call([HOOK, INIT], [HOOK, INIT])["strict_overlay"], {"OVL_0019_0010"})
        with self.assertRaisesRegex(ValueError, "verified game identity"):
            call([HOOK], [])
        with self.assertRaisesRegex(ValueError, "absent from the overlay queue"):
            call(["OVL_0016_0100"], ["OVL_0016_0100"])
        with self.assertRaisesRegex(ValueError, "OVL_0016_0100: in the list without identity, absent"):
            call([], ["OVL_0016_0100"])

    def test_strict_candidate_queue_takes_no_identity_for_the_two(self):
        for name in (HOOK, INIT):
            with self.subTest(name), self.assertRaisesRegex(ValueError, "never with an identity"):
                scq.load_queue(*scq_tests.fixture(), [credit("OVL_0019_0010"), credit(name)], None,
                               identity_rows=[dict(id=name)], without_identity=[entry(name)])


class TotalTest(unittest.TestCase):
    """tools/update_c_callable_progress.py on copies of the published tables: each routine once, 771 in all."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)

    def table(self, name, source, add=(), drop=()):
        with source.open(newline="") as handle:
            reader = csv.DictReader(handle)
            fields, rows = reader.fieldnames, [r for r in reader if r["id"] not in drop]
        rows += [{field: row.get(field, "") for field in fields} for row in add]
        path = self.folder / name
        with path.open("w", newline="") as handle:
            writer = csv.DictWriter(handle, fieldnames=fields, lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
        return path

    def count(self, credits, listed, identities=()):
        """The published tables with the two rows as given here, whether the tables hold their credits or not."""
        two = set(su.OFFSETS)
        return progress.compute_strict_count(
            strict_csv=self.table("strict.csv", DOCS / "strict_full_c_addresses.csv",
                                  [credit(n) for n in credits], drop=two),
            without_csv=self.table("without.csv", DOCS / "credited_without_identity.csv",
                                   [entry(n) for n in listed], drop=two),
            identity_csvs=(self.table("identities.csv", DOCS / "reviewed_function_identities.csv",
                                      [dict(id=n) for n in identities], drop=two),))

    def test_the_two_count_by_name_through_the_census_table(self):
        without_them = self.count([], [])
        self.assertEqual(self.count([HOOK, INIT], [HOOK, INIT]), without_them + 2)
        with self.assertRaisesRegex(ValueError, "does not resolve"):
            self.count([HOOK], [])
        with self.assertRaisesRegex(ValueError, "never with an identity"):
            self.count([HOOK], [HOOK], identities=[HOOK])
        with self.assertRaisesRegex(ValueError, "does not resolve"):
            self.count(["OVL_0016_0100"], ["OVL_0016_0100"])

    def test_the_total_stays_771_when_the_rows_move_from_the_census_to_the_backlog(self):
        """Both states are built here, so it does not matter which of them the published tables are in."""
        two = set(su.OFFSETS)
        backlog = DOCS / "function_backlog_reconciliation.csv"
        census = DOCS / "function_backlog_census_only.csv"
        self.assertEqual(len(progress.named_routines()), 771)
        as_census = [dict(id=name, kind="callable") for name in (HOOK, INIT)]
        as_backlog = [dict(id=name, kind="callable", aliases=su.address(name)) for name in (HOOK, INIT)]
        without = self.table("backlog-without.csv", backlog, drop=two)
        listed = self.table("census-with.csv", census, as_census, drop=two)
        self.assertEqual(len(progress.named_routines(backlog_csv=without, census_csv=listed)), 771)
        grown = self.table("backlog-with.csv", backlog, as_backlog, drop=two)
        shrunk = self.table("census-without.csv", census, drop=two)
        self.assertEqual(len(progress.named_routines(backlog_csv=grown, census_csv=shrunk)), 771)
        with self.assertRaisesRegex(ValueError, "named twice"):
            progress.named_routines(backlog_csv=grown, census_csv=listed)


class UnitCodeTest(unittest.TestCase):
    def image(self, offset=8, size=190, entries=(0xAC, 0x42), mark=b"\xcd\x3f\x00\x00"):
        image = bytearray(0x200)
        image[0x160:0x160 + 14] = mark + struct.pack("<IHHH", offset, size, 14, len(entries))
        for k, word in enumerate(entries):
            image[0x180 + 5 * k:0x185 + 5 * k] = b"\xcd\x3f" + struct.pack("<H", word) + b"\0"
        return bytes(image)

    def code(self, **header):
        fake = types.SimpleNamespace(unpack=lambda _: (self.image(**header),))
        with mock.patch.dict(sys.modules, {"resident_loader_map": fake}):
            return su.unit_code(b"", bytes(range(256)) * 2)

    def test_the_code_is_read_through_the_header(self):
        self.assertEqual(self.code(), (bytes(range(256)) * 2)[8:198])

    def test_another_header_is_refused(self):
        for change in (dict(offset=9), dict(size=191), dict(entries=(0x42, 0xAC)), dict(entries=(0xAC, 0x42, 0x50)),
                       dict(mark=b"\0\0\0\0")):
            with self.subTest(change), self.assertRaisesRegex(ValueError, "not the described one"):
                self.code(**change)

    def test_the_accounting_tool_reads_only_the_two_starts(self):
        exe = bytearray(0x200)
        with mock.patch.object(su, "unit_code", lambda *_: bytes(190)), mock.patch.dict(sys.modules, {
                "overlay_inventory": types.SimpleNamespace(find_units=lambda *_: [],
                                                           parse_mz=lambda _: {"header_bytes": 0})}):
            for offset in ("0x0042", "0x00ac"):
                self.assertEqual(ar.original_body(dict(domain="overlay", original_address="0x16:" + offset), 4,
                                                  bytes(exe), b""), bytes(4))
            with self.assertRaisesRegex(ValueError, "no accounting row"):
                ar.original_body(dict(domain="overlay", original_address="0x16:0x0100"), 4, bytes(exe), b"")


class ProgramEntryTest(unittest.TestCase):
    """RES_0000_00F6: the row exists and is verified; only its own name is let through."""

    def setUp(self):
        # the entry as the raw prologue, and one routine that makes segment 0010h the next known one
        self.resident = residents(resident_row("RPRO_000F6", 0xF6, "game_verified"),
                                  resident_row("RES_0010_0008", 0x108))
        self.credits = [credit("OVL_0019_0010")]
        self.before = export(["OVL_0019_0010"], resident=self.resident)

    def plan(self, name):
        return ar.plan_change(self.before, self.credits, [], approval(name, without=False))

    def test_credit_with_the_existing_identity(self):
        self.assertNotIn(su.PROGRAM_ENTRY, str(self.before))
        plan = self.plan(su.PROGRAM_ENTRY)
        self.assertEqual((plan["target"]["id"], plan["credits"][-1]["id"]), (su.PROGRAM_ENTRY_ROW, su.PROGRAM_ENTRY))
        self.assertEqual((plan["identity_delta"], plan["without_delta"], plan["new_original"]), (0, 0, None))
        after = export([c["id"] for c in plan["credits"]], resident=self.resident)
        self.assertEqual(ar.verify_transition(self.before, after, plan), (2, 2))
        row = next(r for r in after["rows"] if r["id"] == su.PROGRAM_ENTRY_ROW)
        self.assertEqual(row["aliases"], ["RES_0000_00F6", "RPRO_000F6"])
        aa.audit_aliases(after, fixture()[0], copy.deepcopy(self.resident))
        cq.validate_queue(after, plan["credits"])

    def test_wrong_segments_are_still_refused(self):
        for name in ("RES_0001_00E6", "RES_000F_0006", "RES_0010_0000", "RES_0000_0108"):
            with self.subTest(name), self.assertRaisesRegex(ValueError, "segment of the routine|absent from queue"):
                self.plan(name)
        for name in ("RES_0001_00E6", "RES_000F_0006"):
            with self.subTest(name), self.assertRaisesRegex(ValueError, "segment of the routine"):
                self.plan(name)

    def test_segment_0000_is_known_for_the_main_entry_alone(self):
        """A verified routine with no name below the next known segment, before and after the entry has credit."""
        resident = residents(resident_row("RPRO_000F0", 0xF0, "game_verified"),
                             *self.resident["rows"])
        before = export(["OVL_0019_0010"], resident=resident)
        credited = export(["OVL_0019_0010", su.PROGRAM_ENTRY], resident=resident)
        for queue, credits in ((before, self.credits), (credited, self.credits + [credit(su.PROGRAM_ENTRY)])):
            for name in ("RES_0000_00F0", "RES_0000_0108"):
                with self.subTest(name, credited=len(credits)), self.assertRaisesRegex(
                        ValueError, "segment of the routine"):
                    ar.plan_change(queue, credits, [], approval(name, without=False))

    def test_no_other_name_of_segment_0000_is_given_to_a_row(self):
        with self.assertRaisesRegex(ValueError, "absent from queue"):
            export(["RES_0000_0108"], resident=self.resident)


class AuditedAliasTest(unittest.TestCase):
    def test_the_entry_name_on_a_row_without_credit_is_refused(self):
        resident = residents(resident_row("RPRO_000F6", 0xF6, "game_verified"))
        queue = export(["OVL_0019_0010", su.PROGRAM_ENTRY], resident=resident)
        row = next(r for r in queue["rows"] if r["id"] == su.PROGRAM_ENTRY_ROW)
        row["strict_full_c"] = 0
        with self.assertRaisesRegex(ValueError, "queue alias resolves to another original"):
            aa.audit_aliases(queue, fixture()[0], copy.deepcopy(resident))


@unittest.skipUnless(EXE.is_file() and OVR.is_file(), "needs the owner media")
class MediaTest(unittest.TestCase):
    def test_the_two_bodies_of_unit_16h(self):
        exe, ovr = EXE.read_bytes(), OVR.read_bytes()
        code = su.unit_code(exe, ovr)
        self.assertEqual(hashlib.sha256(code).hexdigest(),
                         "9f97cdd0064229e47e7686386e21db93b17d6cb017c3736d7b12c29462657ec5")
        for name, offset in su.OFFSETS.items():
            self.assertEqual(code[offset:offset + 3], b"\x55\x89\xe5", name)
        target = dict(domain="overlay", original_address=su.address(HOOK))
        self.assertEqual(ar.original_body(target, 20, exe, ovr), code[0x42:0x42 + 20])


if __name__ == "__main__":
    unittest.main()
