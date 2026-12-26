#!/usr/bin/env python3
"""Credit without a game identity: by name only, and START.EXE rows in the accounting tool.

Synthetic tests need no media; the last class runs on the owner media and skips without it.
"""

import contextlib
import copy
import csv
import hashlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import credited_without_identity as cwi
import function_accounting_refresh as ar
import function_alias_audit as aa
import function_backlog_reconciliation as backlog
import function_candidate_queue as cq
import function_credit_delta_audit as da
import function_queue as fq
import function_queue_audit as qa
import identity_sweep_class_a as sweep
import resident_callable_coverage as rc
import resident_inventory as ri
import review_facts
import strict_candidate_queue as scq
import test_function_backlog_reconciliation as backlog_tests
import test_function_candidate_queue as cq_tests
import test_function_credit_delta_audit as da_tests
from test_function_queue import fixture, resident_row
import test_strict_candidate_queue as scq_tests

ROOT = Path(__file__).resolve().parents[2]
EXE, OVR = ROOT / "resources/DOS/POOLRAD/START.EXE", ROOT / "resources/DOS/POOLRAD/GAME.OVR"
REASON = "Works only on its arguments; no documented game state was found."
RULING = "VP 2026-12-24, by name"


def entry(name="OVL_0019_0020", **changes):
    return dict(dict(id=name, reason=REASON, ruling=RULING, review_pr="11", reviewed_commit="a" * 40,
                     body_sha256="b" * 64, body_bytes="5"), **changes)


def text(*rows, fields=cwi.FIELDS):
    stream = io.StringIO(newline="")
    writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
    return stream.getvalue()


def credit(name):
    return dict(id=name, evidence_doc="docs/re/synthetic.md")


def residents(*rows):
    return dict(inputs=fq.DIGESTS.copy(), rows=list(rows), runtime_rows=[])


class ListTest(unittest.TestCase):
    def test_the_published_list_is_valid(self):
        cwi.load()

    def test_complete_rows_only_and_no_pattern(self):
        self.assertEqual(len(cwi.parse(text(entry(), entry("RES_0802_0212")))), 2)
        for changes in (dict(id="OVL_0019_*"), dict(id="RES_0802"), dict(id=""), dict(reason=""), dict(reason="none"),
                        dict(ruling=""), dict(ruling="VP"), dict(ruling="reviewer 2026-12-24"), dict(review_pr="0"),
                        dict(reviewed_commit="abc"), dict(body_sha256="bad"), dict(body_bytes="0")):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                cwi.parse(text(entry(**changes)))
        with self.assertRaisesRegex(ValueError, "twice"):
            cwi.parse(text(entry(), entry()))
        with self.assertRaisesRegex(ValueError, "columns"):
            cwi.parse("id,reason,ruling\n")


class QueueTest(unittest.TestCase):
    def queue(self, credits=(), listed=(), resident=None):
        return fq.export_queue(*fixture(), [credit(c) for c in credits], resident, None, [entry(n) for n in listed])

    def test_an_empty_list_changes_nothing(self):
        plain = fq.export_queue(*fixture(), [credit("OVL_0019_0010")])
        self.assertEqual(plain, self.queue(["OVL_0019_0010"]))
        self.assertNotIn("strict_without_identity", plain["summary"])

    def test_a_listed_row_is_credited_and_gets_no_identity(self):
        result = self.queue(["OVL_0019_0010", "OVL_0019_0020"], ["OVL_0019_0020"])
        self.assertEqual(result["summary"]["strict_full_c_originals"], 2)
        self.assertEqual(result["summary"]["strict_without_identity"], 1)
        self.assertEqual(result["summary"]["ownership"], {"game_verified": 1, "unknown": 2})
        row = next(r for r in result["rows"] if r["id"] == "OVL_0019_0020")
        self.assertEqual(row["credited_without_identity"], dict(reason=REASON, ruling=RULING))

    def test_a_row_not_in_the_list_is_refused(self):
        with self.assertRaisesRegex(ValueError, "lacks verified game identity"):
            self.queue(["OVL_0019_0020", "OVL_0019_0030"], ["OVL_0019_0020"])

    def test_listed_but_verified_or_not_credited_or_unknown_name_is_refused(self):
        with self.assertRaisesRegex(ValueError, "has a game identity"):
            self.queue(["OVL_0019_0010"], ["OVL_0019_0010"])
        with self.assertRaisesRegex(ValueError, "not credited: OVL_0019_0020"):
            self.queue(["OVL_0019_0010"], ["OVL_0019_0020"])
        with self.assertRaisesRegex(ValueError, "absent from queue"):
            self.queue([], ["OVL_0019_9999"])

    def test_library_code_and_two_names_for_one_row_are_refused(self):
        library = residents(resident_row("RES_0001_0020", 0x30, "linked_crt_inferred"))
        with self.assertRaisesRegex(ValueError, "library code"):
            self.queue(["RES_0001_0020"], ["RES_0001_0020"], library)
        twice = residents(resident_row("RES_0001_0020", 0x30), resident_row("RES_0002_0010", 0x30))
        with self.assertRaisesRegex(ValueError, "two names"):
            self.queue(["RES_0001_0020"], ["RES_0001_0020", "RES_0002_0010"], twice)

    def test_credit_allowed(self):
        listed = dict(reason=REASON, ruling=RULING)
        for ownership, row, want in (("game_verified", None, True), ("unknown", None, False), ("unknown", listed, True),
                                     ("library_inferred", listed, False), ("game_verified", listed, False),
                                     ("unknown", dict(reason="", ruling=RULING), False)):
            with self.subTest(ownership=ownership, row=row):
                self.assertEqual(cwi.credit_allowed(dict(game_or_library=ownership, credited_without_identity=row)), want)

    def test_the_alias_audit_accepts_the_list_and_nothing_else(self):
        inventory, resident = fixture()[0], residents(resident_row("RES_0001_0020", 0x30))
        queue = self.queue(["RES_0001_0020"], ["RES_0001_0020"], resident)
        self.assertEqual(aa.audit_aliases(queue, inventory, resident)["strict_full_c_originals"], 1)
        row = next(r for r in queue["rows"] if r["id"] == "RES_IMAGE_00030")
        row["strict_full_c"] = 0
        with self.assertRaisesRegex(ValueError, "invalid row in the list"):
            aa.audit_aliases(queue, inventory, resident)
        row["strict_full_c"] = 1
        del row["credited_without_identity"]
        with self.assertRaisesRegex(ValueError, "strict credit on unknown"):
            aa.audit_aliases(queue, inventory, resident)


class ReaderTest(unittest.TestCase):
    """Each other tool that joins credit to ownership takes a listed row and refuses the same row unlisted."""
    LISTED = dict(reason=REASON, ruling=RULING)

    def both(self, call, message):
        call(True)
        with self.assertRaisesRegex(ValueError, message):
            call(False)

    def test_candidate_queue(self):
        def call(listed):
            queue, credits, features = cq_tests.fixture()
            row = next(r for r in queue["rows"] if r["id"] == "OVL_0001_0020")
            row["strict_full_c"] = 1
            queue["summary"]["strict_full_c_originals"] = 2
            if listed:
                row["credited_without_identity"] = self.LISTED
            result = cq.rank_candidates(queue, credits + [credit("OVL_0001_0020")], features)
            self.assertNotIn("OVL_0001_0020", [r["id"] for r in result["rows"]])
        self.both(call, "lacks verified identity")

    def test_credit_delta_audit(self):
        def call(listed):
            before = da_tests.fixture()
            after = da_tests.promote(before, 2)
            if listed:
                after["rows"][2]["credited_without_identity"] = self.LISTED
            self.assertTrue(da_tests.audit(before, after, da_tests.expectation(da_tests.change("OVL_0001_0020")))["passed"])
        self.both(call, "lacks verified game identity")

    def test_backlog_reconciliation(self):
        def queue(listed):
            result = backlog_tests.fixture()
            result["rows"][0]["strict_full_c"] = 1
            if listed:
                result["rows"][0]["credited_without_identity"] = self.LISTED
            return result

        def call(listed):
            blob, checkpoint = backlog_tests.pin(queue(listed))
            backlog.validate_queue(blob, dict(checkpoint, credited_without_identity=int(listed)), {})
        self.both(call, "lacks game identity")
        blob, checkpoint = backlog_tests.pin(queue(True))
        with self.assertRaisesRegex(ValueError, "count without identity differs"):
            backlog.validate_queue(blob, checkpoint, {})

    def test_strict_candidate_queue(self):
        def call(listed, name="OVL_0019_0020"):
            state = scq.load_queue(*scq_tests.fixture(), [credit("OVL_0019_0010"), credit("OVL_0019_0020")], None,
                                   without_identity=[entry(name)] if listed else [])
            self.assertEqual(state["strict_overlay"], {"OVL_0019_0010", "OVL_0019_0020"})
        self.both(call, "lacks verified game identity")
        with self.assertRaisesRegex(ValueError, "absent from the overlay queue"):
            call(True, "OVL_0019_9999")

    def test_an_empty_manifest_is_not_bound_and_its_first_row_is(self):
        inventory, ledger, classes = fixture()
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "inventory.json").write_text(json.dumps(inventory))
            for name, rows in (("ledger", ledger), ("classes", classes)):
                (root / f"{name}.csv").write_text(text(*rows, fields=list(rows[0])))

            def run(credits, listed):
                (root / "credits.csv").write_text(text(*[dict(id=c, evidence_doc="docs/re/PROGRESS.md") for c in credits],
                                                       fields=("id", "evidence_doc")))
                (root / "listed.csv").write_text(text(*listed))
                arguments = ["function_queue.py", "--inventory", root / "inventory.json", "--ledger", root / "ledger.csv",
                             "--classification", root / "classes.csv", "--full-c-map", root / "credits.csv",
                             "--credited-without-identity", root / "listed.csv", "--json", root / "queue.json"]
                with mock.patch.object(sys, "argv", list(map(str, arguments))), contextlib.redirect_stdout(io.StringIO()):
                    fq.main()
                return json.loads((root / "queue.json").read_text())["artifacts_sha256"]
            self.assertNotIn("credited_without_identity", run([], []))
            bound = run(["OVL_0019_0020"], [entry()])
            self.assertEqual(bound["credited_without_identity"], ar.digest((root / "listed.csv").read_bytes()))


class AccountingTest(unittest.TestCase):
    """plan_change and verify_transition on real queue exports of the synthetic fixture."""

    def setUp(self):
        # 0x30 has a RES_ name, 0x12 and 0x40 are raw prologues, 0x50 is library code; segment 2 is known by 0x50.
        self.resident = residents(resident_row("RES_0001_0020", 0x30), resident_row("RPRO_00012", 0x12),
                                  resident_row("RPRO_00040", 0x40), resident_row("RES_0002_0030", 0x50, "linked_crt_inferred"))
        self.credits, self.listed = [credit("OVL_0019_0010")], []
        self.before = self.export(self.credits, self.listed)

    def export(self, credits, listed, granted=()):
        resident = copy.deepcopy(self.resident)
        for row in resident["rows"]:
            for name in list(granted) + [r["id"] for r in listed]:
                if name.startswith("RES_") and cwi.resident_start(name) == row["image_offset"] and row["id"] != name:
                    row.update(id=name, discovery_id=row["id"])
            if row["id"] in granted:
                row["classification"] = "game_verified"
        return fq.export_queue(*fixture(), credits, resident, None, listed)

    def approval(self, name, without=True, **changes):
        result = dict(status="approved", approved_by="VP", review_pr=11, reviewed_commit="a" * 40, original_id=name,
                      evidence_doc="docs/re/new.md", body_sha256="b" * 64, body_bytes=5, game_identity=not without,
                      strict_full_c=True)
        if without:
            result["without_identity"] = dict(reason=REASON, ruling=RULING)
        return dict(result, **changes)

    def plan(self, approval, **kwargs):
        return ar.plan_change(kwargs.get("before", self.before), kwargs.get("credits", self.credits), [], approval,
                              kwargs.get("identities", []), kwargs.get("listed", self.listed))

    def test_overlay_row_without_identity(self):
        plan = self.plan(self.approval("OVL_0019_0020"))
        cwi.parse(text(*[{k: r[k] for k in cwi.FIELDS} for r in plan["without_identity"]]))
        after = self.export(plan["credits"], plan["without_identity"])
        self.assertEqual(ar.verify_transition(self.before, after, plan), (2, 1))
        after["artifacts_sha256"] = {}
        checkpoint = ar.make_checkpoint(after, b"q", plan["approval"])
        self.assertEqual(checkpoint["credited_without_identity"], 1)
        card = ar.render_battle_card(f"{ar.BEGIN}\n{ar.END}", checkpoint)
        self.assertIn("(2 overlay, 0 resident), 1 of them without a game identity, and **1 verified", card)

    def test_resident_row_with_identity_goes_to_its_own_manifest(self):
        plan = self.plan(self.approval("RES_0001_0020", without=False))
        self.assertEqual([r["id"] for r in plan["resident_identities"]], ["RES_0001_0020"])
        self.assertEqual((plan["identities"], plan["without_identity"]), ([], []))
        self.assertEqual(plan["credits"][-1]["id"], "RES_0001_0020")
        after = self.export(plan["credits"], [], ["RES_0001_0020"])
        self.assertEqual(ar.verify_transition(self.before, after, plan), (2, 2))

    def test_a_raw_prologue_gets_the_name_of_its_own_segment_only(self):
        plan = self.plan(self.approval("RES_0002_0020"))
        self.assertEqual(plan["target"]["id"], "RES_IMAGE_00040")
        self.assertEqual(plan["without_identity"][0]["id"], "RES_0002_0020")
        after = self.export(plan["credits"], plan["without_identity"])
        self.assertEqual(ar.verify_transition(self.before, after, plan), (2, 1))
        with self.assertRaisesRegex(ValueError, "segment of the routine"):
            self.plan(self.approval("RES_0001_0030"))                       # the same address in another segment
        with self.assertRaisesRegex(ValueError, "absent from queue"):
            self.plan(self.approval("RES_0002_0024"))                       # no routine starts there
        with self.assertRaisesRegex(ValueError, "no single RES_ name"):
            self.plan(self.approval("RPRO_00040"))

    def test_segment_042b_is_known_without_a_row_that_names_it(self):
        def queue(*starts):
            return dict(rows=[dict(id=f"RES_IMAGE_{s:05X}", original_address=f"image:0x{s:05X}", domain="resident",
                                   aliases=[alias] if alias else []) for s, alias in starts])
        rows = queue((0x03F10, "RES_03F1_0000"), (0x04354, None), (0x04640, "RES_0464_0000"))
        self.assertEqual(ar.resident_target(rows, "RES_042B_00A4")["id"], "RES_IMAGE_04354")
        with self.assertRaisesRegex(ValueError, "segment of the routine"):
            ar.resident_target(rows, "RES_03F1_0444")                       # the same address in the segment before
        with self.assertRaisesRegex(ValueError, "segment of the routine"):
            ar.resident_target(rows, "RES_042B_0390")                       # 04640h lies in segment 0464h
        with mock.patch.object(ar, "RESIDENT_SEGMENTS", set()), self.assertRaisesRegex(ValueError, "segment of the routine"):
            ar.resident_target(rows, "RES_042B_00A4")

    def test_refused_approvals(self):
        for approval, message in (
                (self.approval("OVL_0019_0020", without_identity=None), "lacks approved game identity"),
                (self.approval("OVL_0019_0020", without_identity=dict(reason="", ruling=RULING)), "needs a reason"),
                (self.approval("OVL_0019_0020", without_identity=dict(reason=REASON, ruling="fine")), "needs the ruling"),
                (self.approval("OVL_0019_0020", without_identity=dict(reason=REASON)), "nothing else"),
                (self.approval("OVL_0019_0020", game_identity=True), "only for strict credit"),
                (self.approval("OVL_0019_0020", strict_full_c=False), "only for strict credit"),
                (self.approval("RES_0002_0030"), "unknown ownership"),
                (self.approval("RES_0002_0030", without=False), "ownership conflict")):
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                self.plan(approval)

    def test_a_second_changed_row_is_refused(self):
        plan = self.plan(self.approval("OVL_0019_0020"))
        after = self.export(plan["credits"] + [credit("OVL_0019_0030")], plan["without_identity"] + [entry("OVL_0019_0030")])
        with self.assertRaisesRegex(ValueError, "unapproved strict-credit"):
            ar.verify_transition(self.before, after, plan)
        after = self.export(plan["credits"], plan["without_identity"])
        next(r for r in after["rows"] if r["id"] == "OVL_0019_0030")["credited_without_identity"] = dict(reason="x", ruling="y")
        with self.assertRaisesRegex(ValueError, "unapproved change of the list"):
            ar.verify_transition(self.before, after, plan)
        after = self.export(plan["credits"], plan["without_identity"])
        next(r for r in after["rows"] if r["id"] == "OVL_0019_0010")["strict_full_c_evidence"] = "docs/re/other.md"
        with self.assertRaisesRegex(ValueError, "unapproved change of an evidence document"):
            ar.verify_transition(self.before, after, plan)

    def test_an_identity_found_later_takes_the_row_out_of_the_list(self):
        first = self.plan(self.approval("RES_0001_0020"))
        before = self.export(first["credits"], first["without_identity"])
        plan = self.plan(self.approval("RES_0001_0020", without=False, strict_full_c=False), before=before,
                         credits=first["credits"], listed=first["without_identity"])
        self.assertEqual((plan["without_identity"], plan["strict_delta"], plan["identity_delta"]), ([], 0, 1))
        after = self.export(plan["credits"], [], ["RES_0001_0020"])
        self.assertEqual(ar.verify_transition(before, after, plan), (2, 2))

    def test_a_list_that_differs_from_the_baseline_is_refused(self):
        with self.assertRaisesRegex(ValueError, "list without identity differs"):
            self.plan(self.approval("OVL_0019_0020"), listed=[entry("OVL_0019_0010")])

    def test_only_the_approved_ledger_row_may_change(self):
        row = lambda start, **c: dict(dict(id=f"RPRO_{start}", image_offset=f"0x{start}", classification="unresolved",
                                           confidence="candidate", overlay_far_sites="0"), **c)
        target = dict(domain="resident", original_address="image:0x00040")
        before = [row("00012"), row("00040")]
        ar.check_resident_ledger(before, [row("00012"), row("00040", id="RES_0002_0020")], target)
        for after in ([row("00012", id="RES_0001_0002"), row("00040")], [row("00012"), row("00040", overlay_far_sites="1")],
                      [row("00012")], [row("00012", extra="1"), row("00040")]):
            with self.subTest(after=after), self.assertRaises(ValueError):
                ar.check_resident_ledger(before, after, target)
        with self.assertRaises(ValueError):
            ar.check_resident_ledger(before, [row("00012"), row("00040", id="RES_0002_0020")], dict(domain="overlay"))


class ResidentIdentityFileTest(unittest.TestCase):
    def load(self, *rows):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "docs/re").mkdir(parents=True)
            (root / "docs/re/a.md").write_text("synthetic")
            (root / "list.csv").write_text(text(*rows, fields=ri.IDENTITY_FIELDS))
            return ri.load_reviewed_identities(root / "list.csv", root)

    def test_rows(self):
        good = dict(id="RES_00BA_08EF", evidence_doc="docs/re/a.md", review_pr="1", reviewed_commit="a" * 40,
                    body_sha256="b" * 64, body_bytes="9")
        self.assertEqual(set(self.load(good)), {(0xBA, 0x8EF)})
        self.assertIn((0xBA, 0x0B73), ri.BASE_GAME_SPECIFIC_TARGETS)
        for rows in ([good, good], [dict(good, id="RES_00BA_0B73")], [dict(good, id="RPRO_0148F")],
                     [dict(good, reviewed_commit="x")], [dict(good, body_sha256="x")], [dict(good, evidence_doc="docs/re/b.md")]):
            with self.subTest(rows=rows), self.assertRaises(SystemExit):
                self.load(*rows)


@unittest.skipUnless(EXE.is_file() and OVR.is_file(), "owner media absent")
class MediaTest(unittest.TestCase):
    """RES_00BA_08EF is called by an overlay; RES_0802_0212 (far) and RES_0464_007B (near) are called inside START.EXE."""

    @classmethod
    def setUpClass(cls):
        cls.exe, cls.ovr = EXE.read_bytes(), OVR.read_bytes()
        cls.image = bytes(rc.unpack(cls.exe)[0])
        cls.rows = {r["image_offset"]: r for r in rc.audit_coverage(cls.exe, cls.ovr, {}, [])["rows"]}

    def body(self, name, size=20):
        start = cwi.resident_start(name)
        return dict(id=name, body_bytes=str(size), body_sha256=hashlib.sha256(self.image[start:start + size]).hexdigest())

    def test_identity_and_names_change_only_their_own_rows(self):
        identities = {(0xBA, 0x08EF): self.body("RES_00BA_08EF")}
        result = rc.audit_coverage(self.exe, self.ovr, identities, [self.body("RES_0802_0212"), self.body("RES_0464_007B")])
        changed = {r["image_offset"]: {k: r[k] for k in r if r[k] != self.rows[r["image_offset"]].get(k)}
                   for r in result["rows"] if r != self.rows[r["image_offset"]]}
        self.assertEqual(changed, {
            0x0148F: dict(classification="game_verified", confidence="verified"),
            0x08232: dict(id="RES_0802_0212", discovery_id="RPRO_08232"),
            0x046BB: dict(id="RES_0464_007B", discovery_id="RPRO_046BB")})

    def test_wrong_body_wrong_name_and_no_routine_are_refused(self):
        for row, message in ((dict(self.body("RES_0802_0212"), body_sha256="0" * 64), "body hash differs"),
                             (self.body("RES_00BB_08DF"), "already has the name"),
                             (self.body("RES_0802_0213"), "not among the raw prologues"),
                             (self.body("RES_0A40_0620"), "has no caller")):
            with self.subTest(message=message), self.assertRaises(SystemExit) as caught:
                rc.audit_coverage(self.exe, self.ovr, {}, [row])
            self.assertIn(message, str(caught.exception))
        with self.assertRaises(SystemExit) as caught:                       # an identity that grants no row
            rc.audit_coverage(self.exe, self.ovr, {(0x802, 0x213): self.body("RES_0802_0212")}, [])
        self.assertIn("partition changed", str(caught.exception))

    def test_the_accounting_tool_reads_the_original_body(self):
        row = self.body("RES_0802_0212", 75)
        target = dict(domain="resident", original_address="image:0x08232")
        self.assertEqual(ar.digest(ar.original_body(target, 75, self.exe, self.ovr)), row["body_sha256"])
        self.assertNotEqual(ar.digest(ar.original_body(target, 74, self.exe, self.ovr)), row["body_sha256"])
        with self.assertRaisesRegex(ValueError, "exceeds the START.EXE image"):
            ar.original_body(target, len(self.image), self.exe, self.ovr)
        with (ROOT / "docs/re/reviewed_function_identities.csv").open() as handle:
            known = next(csv.DictReader(handle))
        unit, offset = (int(x, 16) for x in known["id"].split("_")[1:])
        target = dict(domain="overlay", original_address=f"{unit:#x}:{offset:#06x}")
        self.assertEqual(ar.digest(ar.original_body(target, int(known["body_bytes"]), self.exe, self.ovr)), known["body_sha256"])


    def test_the_queue_audit_checks_every_listed_body(self):
        with (ROOT / "docs/re/reviewed_function_identities.csv").open() as handle:
            known = next(csv.DictReader(handle))
        good = [self.body("RES_0802_0212", 75), {k: known[k] for k in ("id", "body_sha256", "body_bytes")}]
        qa.check_listed_bodies(good, self.exe, self.ovr)
        for index in (0, 1):
            rows = [dict(row) for row in good]
            rows[index]["body_sha256"] = "0" * 64
            with self.subTest(index=index), self.assertRaisesRegex(ValueError, "body hash differs"):
                qa.check_listed_bodies(rows, self.exe, self.ovr)



class CallerStatusTest(unittest.TestCase):
    def test_a_listed_caller_is_named_as_such_and_proves_no_ownership(self):
        A, B = "OVL_0019_0010", "OVL_0019_0020"
        status = review_facts.caller_status({A: "helper_candidate", B: "game_verified"}, [A, B], {A})
        for claim in ("game_evidenced", "game_verified", "strict credit"):
            self.assertFalse(review_facts.holds(claim, status[A]), claim)
            self.assertTrue(review_facts.holds(claim, status[B]), claim)
        self.assertTrue(review_facts.holds(review_facts.WITHOUT_IDENTITY, status[A]))
        self.assertFalse(review_facts.holds(review_facts.WITHOUT_IDENTITY, status[B]))
        self.assertEqual(review_facts.claimed(review_facts.WITHOUT_IDENTITY), ([review_facts.WITHOUT_IDENTITY], False))

    def test_the_identity_sweep_takes_no_listed_caller_as_identity_evidence(self):
        A, B, C = "OVL_0019_0010", "OVL_0019_0020", "OVL_0019_0030"
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "docs/re").mkdir(parents=True)
            def table(name, fields, *rows):
                with open(root / "docs/re" / name, "w", newline="") as f:
                    w = csv.writer(f)
                    w.writerows([fields, *rows])
            table("strict_full_c_addresses.csv", ("id",), (A,), (B,))
            table("credited_without_identity.csv", cwi.FIELDS, (A, REASON, RULING, "1", "a" * 40, "b" * 64, "10"))
            table("overlay_classification.csv", ("unit", "offset", "classification"), ("0x19", "0x10", "helper_candidate"),
                  ("0x19", "0x20", "game_verified"), ("0x19", "0x30", "game_evidenced"))
            table("overlay_function_ledger.csv", ("id", "unit", "offset"))
            strict, classes, _ = sweep.load(root)
        self.assertEqual([sweep.tests_met(x, strict, classes) for x in (A, B, C, "unknown")],
                         [(False, False), (True, True), (False, True), (False, False)])


if __name__ == "__main__":
    unittest.main()
