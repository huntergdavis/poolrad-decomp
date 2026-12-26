#!/usr/bin/env python3
"""The closed queue rows of overlay unit 16h and the name of the program entry (start_unit_rows.py).

Synthetic tests need no media; the last class runs on the owner media and skips without it.
"""

import contextlib
import copy
import csv
import hashlib
import io
import re
from pathlib import Path
import struct
import sys
import tempfile
import types
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "readable"))
import check_boundary_credits
import check_evidence_docs
import credit_evidence_kind
import credited_without_identity as cwi
import function_accounting_refresh as ar
import function_alias_audit as aa
import function_backlog_reconciliation as backlog
import function_candidate_queue as cq
import function_credit_delta_audit as da
import function_queue as fq
import readable_count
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
            with self.subTest(name), self.assertRaisesRegex(ValueError, "only under its canonical id"):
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


CENSUS_ONLY, BACKLOG = "census-only", "backlog"


class Tables(unittest.TestCase):
    """Copies of the published tables, with the two routines put where a test wants them: census-only or in the
    backlog, with or without their credit and row without identity, whatever the published tables hold today."""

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

    def places(self, where):
        """(backlog, census) with each of the two in exactly the given place."""
        two = set(su.OFFSETS)
        census = [dict(id=name, kind="callable") for name in (HOOK, INIT)] if where == CENSUS_ONLY else []
        backlog = ([dict(id=name, kind="callable", aliases=su.address(name)) for name in (HOOK, INIT)]
                   if where == BACKLOG else [])
        return (self.table("backlog.csv", DOCS / "function_backlog_reconciliation.csv", backlog, drop=two),
                self.table("census.csv", DOCS / "function_backlog_census_only.csv", census, drop=two))

    def progress_numbers(self, where, credits=(), listed=(), identities=()):
        """(strict count, count without identity) as tools/update_c_callable_progress.py computes them."""
        two = set(su.OFFSETS)
        backlog, census = self.places(where)
        strict = self.table("strict.csv", DOCS / "strict_full_c_addresses.csv", [credit(n) for n in credits], drop=two)
        without = self.table("without.csv", DOCS / "credited_without_identity.csv", [entry(n) for n in listed], drop=two)
        identity = self.table("identities.csv", DOCS / "reviewed_function_identities.csv",
                              [dict(id=n) for n in identities], drop=two)
        return (progress.compute_strict_count(strict_csv=strict, backlog_csv=backlog, census_csv=census,
                                              without_csv=without, identity_csvs=(identity,)),
                progress.count_without_identity(without, strict))


class TotalTest(Tables):
    def test_the_two_count_by_name_wherever_they_stand(self):
        for where in (CENSUS_ONLY, BACKLOG):
            with self.subTest(where):
                strict, without = self.progress_numbers(where)
                self.assertEqual(self.progress_numbers(where, [HOOK, INIT], [HOOK, INIT]), (strict + 2, without + 2))
                for name in (HOOK, INIT):
                    with self.assertRaises(ValueError):
                        self.progress_numbers(where, [name])
                with self.assertRaisesRegex(ValueError, "does not resolve"):
                    self.progress_numbers(where, ["OVL_0016_0100"], ["OVL_0016_0100"])

    def test_another_spelling_is_refused_wherever_they_stand(self):
        for where in (CENSUS_ONLY, BACKLOG):
            for name in (HOOK, INIT):
                alias = su.address(name)
                with self.subTest(where, name=name):
                    for listed in ([name], [alias], [name, alias], []):
                        with self.assertRaises(ValueError):
                            self.progress_numbers(where, [alias], listed)
                    for spelling in (name, alias):
                        with self.assertRaisesRegex(ValueError, "never with an identity"):
                            self.progress_numbers(where, [name], [name], identities=[spelling])

    def test_the_total_stays_771_wherever_they_stand(self):
        self.assertEqual(len(progress.named_routines()), 771)
        for where in (CENSUS_ONLY, BACKLOG):
            backlog, census = self.places(where)
            with self.subTest(where):
                self.assertEqual(len(progress.named_routines(backlog_csv=backlog, census_csv=census)), 771)
        grown = self.places(BACKLOG)[0].rename(self.folder / "grown.csv")
        with self.assertRaisesRegex(ValueError, "named twice"):
            progress.named_routines(backlog_csv=grown, census_csv=self.places(CENSUS_ONLY)[1])


class FourStatesTest(Tables):
    """Every place that treats the two ids, in the four states of (row without identity, strict credit), with the
    routine census-only and in the backlog. Neither or both is in order; one without the other is refused. The
    approval run is the exception: it adds both at once, so it takes only the state with neither."""
    ORDER = {(False, False): True, (True, True): True, (False, True): False, (True, False): False}
    APPROVAL = {(False, False): True, (True, True): False, (False, True): False, (True, False): False}

    def queue_of(self, listed, credited):
        """The queue the other readers are given: the exporter's own where it makes one; the two half states are
        its full row with one half taken away, as an edited or faulty export would show them."""
        if not listed and not credited:
            return export(["OVL_0019_0010"])
        queue = export(["OVL_0019_0010", HOOK], [HOOK])
        row = next(r for r in queue["rows"] if r["id"] == HOOK)
        if not credited:
            row["strict_full_c"] = 0
            del row["strict_full_c_evidence"]
            queue["summary"]["strict_full_c_originals"] -= 1
        if not listed:
            del row["credited_without_identity"]
        return queue

    @staticmethod
    def credits(credited):
        return [credit("OVL_0019_0010")] + ([credit(HOOK)] if credited else [])

    def exporter(self, listed, credited, where):
        queue = export([c["id"] for c in self.credits(credited)], [HOOK] if listed else [])
        self.assertEqual(sum(r["id"] == HOOK for r in queue["rows"]), int(listed and credited))

    def progress_tool(self, listed, credited, where):
        before = self.progress_numbers(where)
        after = self.progress_numbers(where, [HOOK] if credited else [], [HOOK] if listed else [])
        self.assertEqual(after, (before[0] + credited, before[1] + listed))

    def strict_queue(self, listed, credited, where):
        scq.load_queue(*scq_tests.fixture(), self.credits(credited), None,
                       without_identity=[entry(HOOK)] if listed else [])

    def alias_audit(self, listed, credited, where):
        aa.audit_aliases(self.queue_of(listed, credited), fixture()[0], residents())

    def candidate_queue(self, listed, credited, where):
        cq.rank_candidates(self.queue_of(listed, credited), self.credits(credited),
                           [dict(row, bound="8", decoded="8", calls="0") for row in fixture()[2]])

    def leaf_ranking(self, listed, credited, where):
        features = [dict(id=row["id"], classification=row["classification"], bound="8", calls="1", doc_globals="")
                    for row in fixture()[2]]
        aa.rank_leaves(self.queue_of(listed, credited), features, [], fixture()[0], bytes(0x200))

    def reconciliation(self, listed, credited, where):
        """reconcile() on the published documents and a synthetic queue of the right size; the scan of checker
        sources is left out (it is not what is under test, and it reads far more than the two lines)."""
        filler = residents(*[resident_row("RPRO_%05X" % (0x20000 + 16 * k), 0x20000 + 16 * k) for k in range(808)])
        listed_rows = [entry(HOOK), entry(INIT)] if listed else []
        both = [credit(HOOK), credit(INIT)]
        empty = dict(inputs=fq.DIGESTS.copy(), units=[])
        queue = fq.export_queue(empty, [], [], both if listed and credited else [], filler, None,
                                listed_rows if listed and credited else [])
        if listed != credited:
            queue = fq.export_queue(empty, [], [], both, filler, None, [entry(HOOK), entry(INIT)])
            for row in (r for r in queue["rows"] if r["id"] in su.OFFSETS):
                if not credited:
                    row["strict_full_c"] = 0
                if not listed:
                    del row["credited_without_identity"]
        with mock.patch.object(backlog.checker_contracts, "discover", lambda root: {}), \
                mock.patch.object(backlog.checker_execution, "source_map", lambda *_: {}):
            summary, products, _ = backlog.reconcile(queue, ROOT)
        census = {line.split(b",")[0].decode() for line in products["function_backlog_census_only.csv"].splitlines()}
        self.assertEqual({HOOK, INIT} & census, set() if credited else {HOOK, INIT})
        self.assertEqual(summary["kinds"]["callable"] + summary["census_only_starts"], 815)

    def approval_run(self, listed, credited, where):
        names = [HOOK] if listed else []
        before = export(["OVL_0019_0010", HOOK], [HOOK]) if listed and credited else export(["OVL_0019_0010"])
        ar.plan_change(before, self.credits(credited), [], approval(HOOK), [], [entry(n) for n in names])

    def test_the_table(self):
        readers = [(self.exporter, self.ORDER), (self.progress_tool, self.ORDER), (self.strict_queue, self.ORDER),
                   (self.alias_audit, self.ORDER), (self.candidate_queue, self.ORDER), (self.leaf_ranking, self.ORDER),
                   (self.reconciliation, self.ORDER), (self.approval_run, self.APPROVAL)]
        for reader, expected in readers:
            for (listed, credited), accepted in expected.items():
                for where in (CENSUS_ONLY, BACKLOG):
                    with self.subTest(reader.__name__, list_row=listed, credit=credited, routine=where):
                        if accepted:
                            reader(listed, credited, where)
                        else:
                            with self.assertRaises(ValueError):
                                reader(listed, credited, where)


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


CALLS, LOADER = "calls it", "through credited_without_identity.load/parse, which calls it"
# Every file outside the tests that names strict_full_c_addresses.csv or credited_without_identity.csv (or the
# arguments that stand for them): it calls start_unit_rows.check_spelling on the rows it reads, or why not.
READERS = {
    "tools/overlay/credited_without_identity.py": CALLS,
    "tools/overlay/function_queue.py": CALLS,
    "tools/overlay/function_accounting_refresh.py": CALLS,
    "tools/overlay/function_candidate_queue.py": CALLS,
    "tools/overlay/function_credit_delta_audit.py": CALLS,
    "tools/overlay/strict_candidate_queue.py": CALLS,
    "tools/update_c_callable_progress.py": CALLS,
    "tools/overlay/check_boundary_credits.py": CALLS,
    "tools/overlay/check_evidence_docs.py": CALLS,
    "tools/overlay/credit_evidence_kind.py": CALLS,
    "tools/readable/readable_count.py": CALLS,
    "tools/overlay/identity_sweep_class_a.py": CALLS,
    "tools/overlay/review_facts.py": CALLS,
    "tools/overlay/price_row_closures.py": CALLS,
    "tools/overlay/resident_target_list.py": CALLS,
    "tools/overlay/scan_credited_io.py": CALLS,
    "tools/hybrid/hybrid_registry.py": CALLS,
    "tools/hybrid/r3_report.py": CALLS,
    "tools/hybrid/stage_b_report.py": CALLS,
    "tools/hybrid/stub_census.py": CALLS,
    "tools/overlay/resident_callable_coverage.py": LOADER,
    "tools/overlay/function_queue_audit.py": "reads the list through the loader; only passes the strict table's path on",
    "tools/overlay/start_unit_rows.py": "holds the check",
    "tools/overlay/check_body_doc_pairing.py": "only the tables' file names, to see whether a change touches one",
    "tools/overlay/check_record_shas.py": "scans the files for 40-digit ids; reads no row id",
    "tools/overlay/function_alias_audit.py": "reads the queue's rows only, never the tables",
    "tools/overlay/function_backlog_reconciliation.py": "only hashes the strict table; takes the rows from the queue",
    "tools/overlay/measure_ready_helpers.py": "counts the rows and checks the file is unchanged; its exports run "
                                              "strict_candidate_queue.py, which calls it",
    "tools/overlay/owner_countable.py": "names the list in messages; its callers read it",
    "tools/overlay/price_candidates.py": "names the table in its description; reads the queue export",
    "tools/overlay/u9e_dispatch_0000_audit.py": "looks up the handler ids of its own dispatch table, never unit 16h; "
                                                "a row checker, changed only with its document",
    "tools/overlay/u9e_dispatch_table_audit.py": "the same as u9e_dispatch_0000_audit.py",
    "tools/dashboard/dashboard.py": "reads the count in the checkpoint, not the list",
    "docs/re/render_function_backlog_step0.py": "names the table in the text it writes",
}
DAMAGED = ("0x16:0x0042", "0x16:0x42", "ovl_0016_0042", " OVL_0016_0042", "RES_0016_0025", "STUB_0016_0025",
           "RES_IMAGE_00185", "0x16:0x00AC", "RES_0016_0020")


class SpellingTest(Tables):
    """One rule for how the two routines are written in the two tables, and every reader of the tables."""

    def test_the_rule(self):
        for name in DAMAGED:
            with self.subTest(name), self.assertRaisesRegex(ValueError, "only under its canonical id"):
                su.check_spelling([credit(name)], "a table")
        others = [credit(name) for name in (HOOK, INIT, "OVL_0016_0025", "RES_0016_0100", "RES_0000_00F6",
                                            "OVL_0019_0042", "0x19:0x0042")]
        self.assertEqual(su.check_spelling(others, "a table"), others)
        for name in ("strict_full_c_addresses.csv", "credited_without_identity.csv"):
            with self.subTest(name), (DOCS / name).open(newline="") as handle:
                su.check_spelling(list(csv.DictReader(handle)), name)                # today's tables pass

    def test_every_file_that_names_a_table_is_listed(self):
        pattern = re.compile(r"strict_full_c_addresses|credited_without_identity|full[-_]c[-_]map|strict[-_]map|"
                             r"DEFAULT_CREDIT|DEFAULT_STRICT")
        found = {path.relative_to(ROOT).as_posix()
                 for folder in ("tools", "docs") for path in (ROOT / folder).rglob("*.py")
                 if not path.name.startswith("test_") and pattern.search(path.read_text(errors="ignore"))}
        self.assertEqual(found, set(READERS))
        for name, how in READERS.items():
            source = (ROOT / name).read_text()
            with self.subTest(name):
                if how == CALLS:
                    self.assertIn("start_unit_rows.check_spelling", source)
                elif how == LOADER:
                    self.assertRegex(source, r"credited_without_identity\.(load|parse)\(")

    def root_with(self, strict=(), listed=()):
        """A repository root that holds only the two tables, with these rows."""
        docs = self.folder / "root/docs/re"
        docs.mkdir(parents=True, exist_ok=True)
        (docs / "strict_full_c_addresses.csv").write_text(text(*[credit(n) for n in strict], fields=("id", "evidence_doc")))
        (docs / "credited_without_identity.csv").write_text(text(*[entry(n) for n in listed]))
        return self.folder / "root"

    def readers(self, name):
        """Each reader that runs without game files, given a damaged table with the spelling `name`."""
        strict, listed = [credit("OVL_0019_0010"), credit(name)], [entry(HOOK)]
        # the planner and the readers of a finished queue: the queue and the list are sound, the strict table is not
        queue = export(["OVL_0019_0010", HOOK], [HOOK])
        classes = [dict(row, bound="8", decoded="8", calls="0") for row in fixture()[2]]
        root = self.root_with([name], [HOOK])
        yield "the list's loader", lambda: cwi.parse(text(entry(name)))
        yield "exporter, strict table", lambda: export(["OVL_0019_0010", name], [HOOK])
        yield "exporter, list", lambda: fq.export_queue(*fixture(), [credit("OVL_0019_0010")], None, None,
                                                        [dict(entry(HOOK), id=name)])
        yield "planner", lambda: ar.plan_change(queue, strict, [], approval(INIT), [], listed)
        yield "candidate queue", lambda: cq.rank_candidates(queue, strict, classes)
        yield "credit delta audit", lambda: da.snapshot(queue, strict)
        yield "strict candidate queue", lambda: scq.load_queue(*scq_tests.fixture(), strict, None,
                                                               without_identity=listed)
        yield "ready helpers", lambda: scq.load_ready_helpers([], strict, [])
        yield "progress count", lambda: progress.compute_strict_count(strict_csv=root / "docs/re/strict_full_c_addresses.csv")
        yield "progress, list count", lambda: progress.count_without_identity(
            root / "docs/re/credited_without_identity.csv", root / "docs/re/strict_full_c_addresses.csv")
        yield "boundary gate", lambda: check_boundary_credits.offences(root)
        yield "evidence gate", lambda: check_evidence_docs.problems(root)
        yield "evidence kinds", lambda: credit_evidence_kind.classify(root)
        (root / readable_count.TABLE).write_text("id,kind,credited_file,credited_symbol,basis\n")
        yield "readable count", lambda: readable_count.build(root)

    def test_a_damaged_table_is_refused_by_every_reader_that_runs_without_game_files(self):
        for name in DAMAGED:
            for reader, call in self.readers(name):
                with self.subTest(reader, name=name), self.assertRaisesRegex(ValueError, "only under its canonical id"):
                    call()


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
