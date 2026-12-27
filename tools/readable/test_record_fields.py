#!/usr/bin/env python3
"""Synthetic catalogues and reviewed operand sets; no game inputs."""
import contextlib
import csv
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import names_tool as n
import preview_record_fields as preview


C = "src/recovered/fake.c"
DOC = "docs/re/mock.md"
READ = "inspect(slot->level);"
WRITE = "slot->level = 1;"
BASE = "Allocator returns a slot to the reader."
MEANING = "Level is a signed byte."
LINK = "The consumer follows both words without changing the receiver."
UNIT = "OVL_FFFF_0010"
PIN = "1" * 40


def table(path, columns, rows):
    with path.open("w", encoding="utf-8", newline="") as fh:
        writer = csv.DictWriter(fh, columns, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def proof(pc="0020", key="ITEM+0x5", storage="s8", part="scalar", **changes):
    site = f"{UNIT}:{pc}"
    bits = 16 if part in ("off", "seg") else 8 * n.SIZE[storage]
    offset = int(key.split("+")[1], 16) + (2 if part == "seg" else 0)
    p = dict(record_key=key, owner_kind="record_field", owner_id=key,
             site=site, operand="2", role="r", bits=str(bits), displacement=f"0x{offset:X}",
             opcode="les" if part == "whole" else "mov", form="fixed", storage=storage,
             part=part, pair_id="load" if part in ("off", "seg") else "",
             target_family="ITEM" if part != "scalar" else "",
             link_quote=LINK if part != "scalar" else "", base_witness=DOC, base_quote=BASE,
             source=C, quote=READ, source2=DOC, quote2=MEANING, note="via allocator,\nreader")
    p.update(changes)
    p.setdefault("origin_key", f"FIELD:UNKNOWN:{p['site']}:{p['operand']}")
    return p


def entry(p, name="SAMPLE_LEVEL", **changes):
    row = dict.fromkeys(n.COLUMNS, "")
    row.update(name=name, kind=p["owner_kind"], id=p["owner_id"], value=p["displacement"],
               confidence="proven", type=p["storage"])
    row.update({k: p[k] for k in (*n.ANCHORS, "site", "note")})
    row.update(changes)
    return row


def legacy():
    root = "FIELD:DS:EEEE:+5"
    alias = f"FIELD:{UNIT}:ARG:BP+6:+5"
    a = proof(owner_kind="field", owner_id=root, origin_key=root)
    b = proof("0025", owner_kind="field", owner_id=root, origin_key=alias)
    rows = [entry(a, type="signed byte"), entry(b, type="signed byte", id=alias, same_as=root)]
    return rows, [a, b]


def scope(p, **changes):
    row = dict(meaning="PROVEN", base="ESTABLISHED")
    row.update({k: p[k] for k in preview.SCOPE if k in p})
    row.update(changes)
    return row


def bind(p, name="SAMPLE_LEVEL"):
    return dict(p, action="bind", name=name)


def capture(func, *args):
    out, err = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        status = func(*args)
    return status, out.getvalue(), err.getvalue()


class Records(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for directory in ("docs/re", "src/recovered", "docs/readable"):
            (self.root / directory).mkdir(parents=True)
        patches = mock.patch.multiple(n, ROOT=self.root, CSV=self.root / "docs/readable/names.csv")
        patches.start()
        self.addCleanup(patches.stop)
        (self.root / C).write_text(f"{READ} {WRITE}\n/* fake(); UNKNOWN: view */\n", encoding="utf-8")
        (self.root / DOC).write_text(f"{BASE}\n{MEANING}\n{LINK}\nOther path.", encoding="utf-8")
        self.ledger = self.root / "docs/re/readable_c.csv"
        table(self.ledger, "id kind credited_file credited_symbol basis".split(),
              [dict(id=UNIT, kind="readable", credited_file=C, credited_symbol="fake", basis="")])
        self.basic = dict.fromkeys(n.COLUMNS, "")
        self.basic.update(name="FIXTURE", kind="constant", id="1h", value="1",
                          confidence="proven", source=DOC, quote=MEANING)
        table(n.CSV, n.COLUMNS, [self.basic])
        self.sites = n.CSV.with_name("record_sites.csv")

    def test_external_routine_requires_resident_identity_and_evidence(self):
        row = dict.fromkeys(n.COLUMNS, "")
        row.update(name="external_copy", kind="external_routine", id="RES_FFFE_0020",
                   confidence="proven", source=DOC, quote=MEANING, far_call="FFFE:0020")
        self.assertEqual(n.problems([row]), [])
        for changes, expected in (
            ({"quote": ""}, "missing source or quote"),
            ({"quote": "Not a witness."}, "quote not found"),
            ({"source2": C}, "missing source or quote"),
            ({"id": "FFFE:0020"}, "invalid routine id or value"),
            ({"id": "OVL_FFFE_0020"}, "invalid routine id or value"),
            ({"far_call": "FFFE:0021"}, "resident call does not match entry"),
            ({"near_call": "0021"}, "near call does not match entry"),
            ({"kind": "not_a_catalogue_kind"}, "unknown kind"),
        ):
            with self.subTest(changes=changes):
                self.assertTrue(any(expected in error for error in n.problems([dict(row, **changes)])))

    def test_external_routine_does_not_change_numeric_alias_or_allow_duplicate_id(self):
        row = dict.fromkeys(n.COLUMNS, "")
        row.update(name="external_copy", kind="external_routine", id="RES_FFFE_0020",
                   confidence="proven", source=DOC, quote=MEANING, far_call="FFFE:0020")
        alias = dict(row, name="roll_dice", kind="routine", id="00B0:0048", far_call="00B0:0048")
        self.assertEqual(n.problems([row, alias]), [])
        duplicate = dict(row, name="second_copy", kind="routine")
        self.assertTrue(any("duplicate key RES_FFFE_0020" in error
                            for error in n.problems([row, alias, duplicate])))

    def test_recursive_area_proof_must_be_local_and_match_the_ledger(self):
        source = "src/game/a/b/named.c"
        path = self.root / source
        path.parent.mkdir(parents=True)
        path.write_bytes((self.root / C).read_bytes())
        p = proof(source=source)
        self.assertTrue(n.problems([entry(p)], [p]))
        self.ledger.write_text(self.ledger.read_text().replace(C, source))
        self.assertEqual(n.problems([entry(p)], [p]), [])
        path.with_name("other.c").symlink_to(path)
        for name in ("../b/named.c", "./named.c", "other.c", "/named.c"):
            self.assertTrue(n.check_source("src/game/a/b/" + name, READ, {}), name)

    def test_legacy_unchanged(self):
        self.ledger.unlink()  # No new input required.
        self.assertEqual(capture(n.main, []), (0, "names OK: 1 rows, 1 names\n", ""))
        self.assertEqual(capture(n.main, ["--check"]), capture(n.main, []))
        for option in ("--write", "--ch"):
            with self.assertRaises(SystemExit) as result:
                capture(n.main, [option])
            self.assertEqual(result.exception.code, 2)
        rows, _ = legacy()
        self.assertEqual(n.problems(rows), [])
        for change in (dict(same_as=""), dict(same_as="wrong"), dict(id=rows[0]["id"]),
                       dict(quote="missing"), dict(source="../x"), dict(source2=C, quote2=READ),
                       dict(type="array byte"), dict(confidence="derived"), dict(site=rows[0]["site"])):
            self.assertTrue(n.problems([rows[0], dict(rows[1], **change)]), change)
        n.CSV.write_text("name,id\n", encoding="utf-8")
        self.assertEqual(capture(n.main, [])[0], 1)

    def test_companion_required_and_strict(self):
        p = proof()
        table(n.CSV, n.COLUMNS, [entry(p)])
        self.assertEqual(capture(n.main, [])[0], 1)
        table(self.sites, n.PROOF, [p])
        self.assertEqual(capture(n.main, ["--check"])[0], 0)
        self.assertEqual(n.load_proofs(), [p])
        for bad in ("junk\n", ",".join(n.PROOF) + "\nshort,row\n",
                    ",".join(n.PROOF) + "\n" + "," * len(n.PROOF) + "\n"):
            self.sites.write_text(bad, encoding="utf-8")
            self.assertEqual(capture(n.main, [])[0], 1)

    def test_storage_and_extent(self):
        for storage in n.SIZE.keys() - {"far16:16"}:
            p = proof(storage=storage)
            self.assertEqual(n.problems([entry(p)], [p]), [])
        for key in ("ITEM+0x0", "ITEM+0x3E", "CHARACTER+0x11C", "COMBAT_RUNTIME+0x15",
                    "SPELL_DEFINITION+0xF", "LINE_STATE+0x19"):
            p = proof(key=key)
            self.assertEqual(n.problems([entry(p)], [p]), [])
        for key in ("ITEM+0x05", "ITEM+0xa", "ITEM+0x3F", "ITEM+0xFFFF", "UNKNOWN+0x5",
                    "SPRITE_HEADER+0x5", "LINE_STATE+0x1A", "item+0x5"):
            p = proof(key=key)
            self.assertTrue(n.problems([entry(p)], [p]), key)
        wide = proof(key="ITEM+0x3E", storage="u16")
        self.assertTrue(n.problems([entry(wide)], [wide]))

    def test_ownership_and_overlap(self):
        a, b = proof(storage="s16"), proof("0025", "CHARACTER+0x5")
        rows = [entry(a), entry(b, "OTHER")]
        self.assertEqual(n.problems(rows, [a, b]), [])
        c = proof("0030", "ITEM+0x6")
        self.assertTrue(n.problems(rows + [entry(c, "OVERLAP")], [a, b, c]))
        self.assertTrue(n.problems(rows, [a, b, a]))
        self.assertTrue(n.problems(rows, [a, b, dict(a, owner_id=b["owner_id"])]))
        self.assertTrue(n.problems(rows, [a, b, proof("0025", storage="s16", operand="1",
                                                      role="w", quote=WRITE)]))
        self.assertTrue(n.problems([entry(a, quote=WRITE)], [a]))

    def test_operand_and_anchor_rejections(self):
        p = proof()
        (self.root / "docs/re/link.md").symlink_to(self.root / DOC)
        for change in (dict(origin_key=p["origin_key"][:-1] + "1"), dict(operand="1"),
                       dict(origin_key="FIELD:RES_FFFF_0010:ARG:BP+6:+5"), dict(operand="0"),
                       dict(role="w"), dict(bits="16"), dict(displacement="0x2"),
                       dict(storage="u8"), dict(storage="word"), dict(form="indexed"),
                       dict(pair_id="oops"), dict(target_family="ITEM"), dict(opcode="les"),
                       dict(source2=C), dict(quote="fake();"), dict(quote="UNKNOWN: view"),
                       dict(base_witness="docs/re/link.md"), dict(base_witness="docs/re/../re/mock.md"),
                       dict(base_quote=MEANING), dict(base_quote=""), dict(note=" "),
                       dict(quote2="missing"), dict(owner_id="ITEM+0x4")):
            bad = dict(p, **change)
            self.assertTrue(n.problems([entry(p)], [bad]), change)
        self.ledger.write_text(self.ledger.read_text().replace(C, "src/recovered/new.c"))
        self.assertTrue(n.problems([entry(p)], [p]))

    def test_machine_case_and_actual_ordinal(self):
        case = "case 0x0020u: inspect(slot->level);"
        (self.root / C).write_text(case, encoding="utf-8")
        p = proof(quote=case, opcode="cmp", operand="1")
        self.assertEqual(n.problems([entry(p)], [p]), [])
        moved = proof("0021", quote=case)
        self.assertTrue(n.problems([entry(moved)], [moved]))
        other = proof(quote=case, opcode="cmp", operand="2")
        self.assertTrue(n.problems([entry(p)], [p, other]))

    def test_scoped_alias_bridge(self):
        rows, group = legacy()
        self.assertEqual(n.problems(rows, group), [])
        self.assertTrue(n.problems(rows, group[:1]))
        rival = proof("0040")
        self.assertTrue(n.problems(rows + [entry(rival, "RIVAL")], group + [rival]))
        alias = proof("0040", "CHARACTER+0x5", origin_key=rows[1]["id"])
        self.assertTrue(n.problems(rows + [entry(alias, "RIVAL")], group + [alias]))
        for bad in (dict(group[1], owner_id=rows[1]["id"]), dict(group[1], record_key="CHARACTER+0x5"),
                    dict(group[1], storage="u8")):
            self.assertTrue(n.problems(rows, [group[0], bad]))
        for ambiguous in ("word", "byte", "far pointer half"):
            self.assertTrue(n.problems([dict(r, type=ambiguous) for r in rows], group))
        refs = {r["id"]: "separate review" for r in rows}
        args = (rows, [], list(map(scope, group)), list(map(bind, group)))
        self.assertEqual(preview.proposals(*args, refs)["names"], [])
        with self.assertRaises(ValueError):
            preview.proposals(*args, {})

    def test_one_whole_or_complete_pairs(self):
        def far(pc, part, **kw):
            return proof(pc, "ITEM+0x7", "far16:16", part, **kw)
        whole = far("0015", "whole")
        off, seg = far("0020", "off"), far("0025", "seg")
        rows = [entry(whole, "LINK")]
        self.assertEqual(n.problems(rows, [whole]), [])
        self.assertEqual(n.problems([entry(off)], [seg, off]), [])
        writes = [far(pc, part, operand="1", role="w", quote=WRITE, pair_id="store")
                  for pc, part in (("0030", "off"), ("0035", "seg"))]
        self.assertEqual(n.problems(rows, [whole, off, seg] + writes), [])
        for change in (dict(opcode="mov"), dict(role="w"), dict(bits="16"), dict(pair_id="load"),
                       dict(target_family=""), dict(link_quote="")):
            self.assertTrue(n.problems(rows, [dict(whole, **change)]), change)
        for rest in ([off], [seg], [off, dict(seg, pair_id="other")],
                     [off, far("0018", "seg")], [off, dict(seg, displacement="0x7")],
                     [off, dict(seg, base_quote="Other path.")], [off, dict(seg, opcode="add")],
                     [off, dict(seg, target_family="LINE_STATE")],
                     [off, far("0025", "seg", operand="1", role="w")]):
            self.assertTrue(n.problems(rows, [whole] + rest))
        for suffix in ("_OFF", "_SEG"):
            self.assertTrue(n.problems(rows + [dict(self.basic, name="LINK" + suffix)], [whole]))
            self.assertTrue(n.problems([entry(whole, "LINK" + suffix)], [whole]))
        overlap = proof("0040", "ITEM+0x9")
        self.assertTrue(n.problems(rows + [entry(overlap)], [whole, overlap]))

    def review(self, inventory, decisions):
        inv, path = self.root / "inventory.csv", self.root / "review.json"
        table(inv, preview.SCOPE, inventory)
        inputs = {f: preview.digest(self.root / f)
                  for f in ("docs/readable/names.csv", "docs/re/readable_c.csv", C, DOC)}
        manifest = dict(pin=PIN, inputs=inputs, inventory_sha256=preview.digest(inv),
                        author="A", reviewer="B", review_ref="review-2", legacy_refs={},
                        decisions=decisions)
        path.write_text(json.dumps(manifest), encoding="utf-8")
        return ["--pin", PIN, str(inv), str(path)], manifest

    def check_bindings(self, rows, proofs, error=None):
        names = {r["id"]: r["name"] for r in rows}
        decisions = [bind(p, names[p["owner_id"]]) for p in proofs]
        args, _ = self.review(list(map(scope, proofs)), decisions)
        issues = n.problems(rows, proofs)
        status, out, err = capture(preview.main, args)
        if error:
            self.assertIn(error, "\n".join(issues))
            self.assertEqual((status, out), (1, ""))
            self.assertIn(error, err)
        else:
            self.assertEqual(issues, [])
            self.assertEqual((status, err), (0, ""))
            self.assertCountEqual(json.loads(out)["sites"], proofs)

    def test_one_memory_claim_per_instruction(self):
        a, b = proof(), proof("0025", "CHARACTER+0x5")
        rows = [entry(a), entry(b, "OTHER")]
        # Neither representative is at the disputed instruction.
        write = proof("0040", operand="1", role="w", quote=WRITE)
        for opcode in ("mov", "cmp"):
            with self.subTest(opcode=opcode):
                read = proof("0040", b["record_key"], opcode=opcode)
                self.check_bindings(rows, [a, b, write, read], "memory claim")
                distinct = proof("0042", b["record_key"], opcode=opcode)
                self.check_bindings(rows, [a, b, write, distinct])
        self.check_bindings(rows, [a, b, write, proof("0040")], "memory claim")

    def test_memory_position_for_test(self):
        for storage in ("u8", "u16"):
            with self.subTest(storage=storage):
                first = proof(storage=storage, opcode="test", operand="1")
                second = proof(storage=storage, opcode="test", operand="2")
                self.check_bindings([entry(first)], [first])
                self.check_bindings([entry(second)], [second], "opcode/operand role")

    def test_spliced_line_comment_is_not_a_statement(self):
        for newline in ("\n", "\r\n"):
            with self.subTest(newline=newline):
                source = newline.join(("// example \\", READ, WRITE, ""))
                (self.root / C).write_bytes(source.encode("utf-8"))
                hidden = proof()
                self.check_bindings([entry(hidden)], [hidden], "primary statement")

    def test_exact_continued_statement_quotes(self):
        for newline in ("\n", "\r\n"):
            assignment = "slot->level = \\" + newline + "        1;"
            identifier = "le\\" + newline + "ft[6] = 9;"
            source = newline.join(("// example \\", READ, assignment, identifier, ""))
            (self.root / C).write_bytes(source.encode("utf-8"))
            for quote in (assignment, identifier):
                p = proof(operand="1", role="w", quote=quote)
                table(n.CSV, n.COLUMNS, [entry(p)])
                table(self.sites, n.PROOF, [p])
                with self.subTest(mode="check", quote=quote):
                    status, _, err = capture(n.main, ["--check"])
                    self.assertEqual(status, 0, err)

                self.sites.unlink()
                table(n.CSV, n.COLUMNS, [self.basic])
                args, _ = self.review([scope(p)], [bind(p)])
                with self.subTest(mode="preview", quote=quote):
                    status, out, err = capture(preview.main, args)
                    self.assertEqual(status, 0, err)
                    self.assertEqual(json.loads(out)["sites"], [p])

    def test_deterministic_preview_and_repeat(self):
        a, b = proof("0030"), proof("0020")
        c = proof("0040", role="w", operand="1", quote=WRITE)
        d = proof("0050", role="rw", operand="1", opcode="inc", key="ITEM+0x10")
        h = proof("0060", form="indexed")
        inv = [scope(p) for p in (a, b, c, d)] + [scope(h, meaning="LIKELY", base="UNBOUND")]
        decisions = [bind(a), bind(b), bind(c), bind(d, "OTHER"),
                     dict(action="hold", origin_key=h["origin_key"], site=h["site"],
                          operand=h["operand"], reason="indexed")]
        args, _ = self.review(inv, decisions)
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        status, out, err = capture(preview.main, args)
        self.assertEqual((status, err), (0, ""))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})
        args, _ = self.review(inv[::-1], decisions[::-1])
        self.assertEqual(capture(preview.main, args), (0, out, ""))
        result = json.loads(out)
        self.assertEqual(result["names"], [entry(b), entry(d, "OTHER")])
        self.assertEqual(result["sites"], [b, a, c, d])
        self.assertEqual(result["held_count"], 1)
        again = preview.proposals([self.basic] + result["names"], result["sites"], inv, decisions, {})
        self.assertEqual(again, dict(result, names=[], sites=[]))
        decisions[0]["note"] = "changed"
        with self.assertRaisesRegex(ValueError, "replace proof"):
            preview.proposals([self.basic] + result["names"], result["sites"], inv, decisions, {})

    def test_far_preview_uses_one_stem_and_keeps_companions(self):
        a = proof("0040", "ITEM+0x7", "far16:16", "off")
        b = proof("0045", "ITEM+0x7", "far16:16", "seg")
        w = proof("0050", "ITEM+0x7", "far16:16", "whole")
        args, _ = self.review(list(map(scope, [w, a, b])), list(map(bind, [b, a, w])))
        status, out, err = capture(preview.main, args)
        self.assertEqual((status, err), (0, ""))
        self.assertEqual(json.loads(out)["names"], [entry(a)])
        self.assertEqual(json.loads(out)["sites"], [a, b, w])
        for group in ([a], [b], [a, dict(b, pair_id="different")], [a, b, dict(w, bits="16")]):
            args, _ = self.review(list(map(scope, group)), list(map(bind, group)))
            self.assertEqual(capture(preview.main, args)[:2], (1, ""))

    def test_bad_decisions_emit_nothing(self):
        a, b = proof(), proof("0030", role="w", operand="1", quote=WRITE)
        normal = [bind(a), bind(b)]
        for invalid in (normal[:1], normal + [bind(a)], [bind(a), bind(b, "RIVAL")],
                        [bind(a), dict(bind(b), owner_id="ITEM+0x4")],
                        [bind(a), dict(bind(b), source2="not-local")],
                        [bind(a), dict(bind(b), action="hold")]):
            args, _ = self.review([scope(a), scope(b)], invalid)
            self.assertEqual(capture(preview.main, args)[:2], (1, ""))
        for change in (dict(site=UNIT + ":0031"), dict(operand="2"), dict(origin_key="other"),
                       dict(role="rw"), dict(bits="16"), dict(displacement="0x7"),
                       dict(meaning="LIKELY"), dict(base="UNBOUND"), dict(storage="u8"),
                       dict(form="indexed"), dict(pair_id="other"), dict(record_key="CHARACTER+0x5")):
            args, _ = self.review([scope(a), scope(b, **change)], normal)
            self.assertEqual(capture(preview.main, args)[:2], (1, ""), change)

    def test_drift_and_independent_signoff(self):
        a = proof()
        args, good = self.review([scope(a)], [bind(a)])
        review = Path(args[-1])
        for change in (dict(pin="f" * 40), dict(reviewer=" a "), dict(review_ref=""),
                       dict(inventory_sha256=""), dict(inputs={}), dict(decisions=None)):
            review.write_text(json.dumps(dict(good, **change)))
            self.assertEqual(capture(preview.main, args)[:2], (1, ""), change)
        review.write_text(json.dumps(good))
        (self.root / C).write_text(READ + "\n/* moved */")
        self.assertEqual(capture(preview.main, args)[:2], (1, ""))
        review.unlink()
        self.assertEqual(capture(preview.main, args)[:2], (1, ""))


if __name__ == "__main__":
    unittest.main()
