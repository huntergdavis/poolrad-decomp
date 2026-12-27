#!/usr/bin/env python3
"""Tests of readable_count.py on small synthetic C, and the committed table against a fresh count."""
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
import readable_count as R
from model_sources import cmake_sources

DOS16 = '#include "dos16.h"\nstatic void row(machine *m, cpu *c)\n{\n%s\n}\nDOS16_HANDLER(pr_ovl_0001_0010, 0x0010u, row)\n'
OWN = ("int pr_u1_row_0010(uint8_t *ram, cpu *cpu)\n{\n    cpu->sp -= 2; cpu->bp = cpu->sp;\n"
       "    cpu->ax = ram[cpu->di];\n    cpu->ip = 5;\n    return 0;\n}\n")


class Count(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        for d in ("src/recovered", "docs/re"):
            (self.root / d).mkdir(parents=True)
        for cached in (R.parse, R.where):
            cached.cache_clear()

    def kind(self, text, symbol="pr_ovl_0001_0010", **more):
        (self.root / "src/recovered/a.c").write_text(text)
        for name, body in more.items():
            (self.root / f"src/recovered/{name}.c").write_text(body)
        return R.classify(self.root, "OVL_0001_0010", "src/recovered/a.c", symbol)[0]

    def test_dos16_form_with_conditions_on_values(self):
        self.assertEqual(self.kind(DOS16 % "    cmp8(c, n, 3);\n    if (n == 3)\n        push16(m, c, c->ax);"), "readable")

    def test_a_condition_on_flags(self):
        for test in ("flag_z(c)", "!flag_c(c) && n == 1", "(c->flags & 0x40) != 0", "c->flags & FLAG_ZF"):
            R.parse.cache_clear()
            with self.subTest(test):
                self.assertEqual(self.kind(DOS16 % f"    while ({test})\n        inc16(c, 1);"), "borderline")

    def test_a_condition_on_flags_with_its_reason(self):
        self.assertEqual(self.kind(DOS16 % "    if (/* FLAGS: carry of the 32-bit sum */ flag_c(c))\n        f(c);"), "readable")

    def test_a_reason_behind_the_read_or_before_another_statement_or_an_empty_one_does_not_count(self):
        for body in ("    if (flag_c(c) /* FLAGS: carry */) f(c);", "    /* FLAGS: carry */\n    g(c);\n    if (flag_c(c)) f(c);",
                     "    if (/* FLAGS: */ flag_c(c)) f(c);",
                     "    if (/* carry */ flag_c(c)) f(c);"):
            R.parse.cache_clear()
            with self.subTest(body):
                self.assertEqual(self.kind(DOS16 % body), "borderline")

    def test_flags_outside_a_condition(self):
        for body in ("    wr8(m, c->ss, 1, flag_c(c) ? 3 : 2);", "    bool negative = flag_c(c);\n    if (!negative) f(c);",
                     "    n = c->flags;", "    return flag_s(c) != flag_o(c);"):
            R.parse.cache_clear()
            with self.subTest(body):
                self.assertEqual(self.kind(DOS16 % body), "borderline")

    def test_a_reason_counts_for_its_own_expression_only(self):
        self.assertEqual(self.kind(DOS16 % "    n = /* FLAGS: carry returned by the call */ flag_c(c);"), "readable")
        R.parse.cache_clear()
        self.assertEqual(self.kind(DOS16 % "    n = /* FLAGS: carry */ flag_c(c);\n    k = flag_z(c);"), "borderline")

    def test_writing_flags_is_no_read(self):
        self.assertEqual(self.kind(DOS16 % "    c->flags = pop16(m, c);\n    c->flags &= 0xFFFE;"), "readable")
        R.parse.cache_clear()
        self.assertEqual(self.kind(DOS16 % "    if (c->flags == 0) f(c);"), "borderline")

    def test_flags_behind_a_macro_and_behind_a_header(self):
        self.assertEqual(self.kind("#define ZERO(c) flag_z(c)\n#define GO ZERO(c)\n" + DOS16 % "    if (GO) f(c);"), "borderline")
        (self.root / "src/recovered/own.h").write_text("#define NONE(c) flag_z(c)\nstatic inline bool low(cpu *c)\n{\n    return flag_c(c);\n}\n")
        for test in ("NONE(c)", "low(c)"):
            R.parse.cache_clear()
            with self.subTest(test):
                self.assertEqual(self.kind('#include "own.h"\n' + DOS16 % f"    if ({test}) f(c);"), "borderline")
        R.parse.cache_clear()
        self.assertEqual(self.kind('#include "own.h"\n' + DOS16 % "    f(c);"), "readable")

    def test_names_that_only_look_like_flags(self):
        helper = "static bool flag_check(machine *m, cpu *c)\n{\n    return rd8(m, c->ds, 0x4432) == 0;\n}\n"
        self.assertEqual(self.kind(helper + DOS16 % "    uint8_t flags = 3;\n    if (flag_check(m, c) || (flags & 1)) f(c);"), "readable")

    def test_a_table_indexed_by_ip(self):
        self.assertEqual(self.kind(DOS16 % "    table[c->ip - 0x10](m, c);"), "machine")

    def test_a_handoff_under_another_name(self):
        other = OWN.replace("pr_u1_row_0010", "pr_run")
        self.assertEqual(self.kind(DOS16 % "    pr_run(m->ram, c);", b=other), "machine")
        for cached in (R.parse, R.where):
            cached.cache_clear()
        with_prototype = "int pr_run(uint8_t *ram, cpu *cpu);\n" + DOS16 % "    pr_run(m->ram, c);"
        self.assertEqual(self.kind(with_prototype, b=other), "machine")

    def test_a_longer_routine_that_calls_another_one_is_judged_by_itself(self):
        other = OWN.replace("pr_u1_row_0010", "pr_u2_other_0200")
        body = "    f(c);\n    g(c);\n    h(c);\n    if (n == 1)\n        pr_u2_other_0200(m->ram, c);"
        self.assertEqual(self.kind(DOS16 % body, b=other), "readable")

    def test_flags_in_a_helper_of_the_same_file(self):
        text = "static bool zero(cpu *c)\n{\n    if (flag_z(c)) return true;\n    return false;\n}\n" + DOS16 % "    zero(c);"
        self.assertEqual(self.kind(text), "borderline")

    def test_a_flag_test_in_a_comment_and_a_value_named_flag(self):
        self.assertEqual(self.kind(DOS16 % "    /* if (flag_z(c)) */\n    if (flag_byte == 0) f(c);"), "readable")

    def test_a_register_machine_of_its_own(self):
        self.assertEqual(self.kind(OWN, "pr_u1_row_0010"), "machine")

    def test_one_case_per_instruction_also_in_the_dos16_form(self):
        cases = "".join(f"    case 0x{a:04X}u: f(c); break;\n" for a in (0x10, 0x13, 0x15))
        self.assertEqual(self.kind(DOS16 % ("    switch (at) {\n" + cases + "    }")), "machine")
        R.parse.cache_clear()
        self.assertEqual(self.kind(DOS16 % "    switch (c->ip) { default: f(c); }"), "machine")

    def test_a_wrapper_that_hands_over_to_a_register_machine(self):
        wrapper = "int pr_wrapper(state *s)\n{\n    return pr_u1_row_0010(s->ram, s->cpu);\n}\n"
        self.assertEqual(self.kind(wrapper, "pr_wrapper", b=OWN), "machine")

    def test_c_without_registers(self):
        self.assertEqual(self.kind("int pr_plain(int a)\n{\n    return a > 3 ? 1 : 0;\n}\n", "pr_plain"), "readable")

    def test_a_symbol_that_is_not_there(self):
        with self.assertRaisesRegex(ValueError, "not defined"):
            self.kind(OWN, "pr_missing")

    def tree(self, ids=("OVL_0001_0010",)):
        (self.root / "src/recovered/a.c").write_text(OWN)
        (self.root / R.STRICT).write_text("id,doc\nOVL_0001_0010,x.md\n")
        (self.root / R.TOPLINE).write_text('{"merged_c_callables": 1, "locked_denominator": 1}')
        (self.root / R.TABLE).write_text("id,kind,credited_file,credited_symbol,basis\n" + "".join(
            f"{i},readable,src/recovered/a.c,pr_u1_row_0010,\n" for i in ids))

    def run_main(self, action):
        with mock.patch.object(sys, "argv", ["x", action, "--root", str(self.root)]), contextlib.redirect_stdout(io.StringIO()):
            return R.main()

    def test_a_kind_written_by_hand_is_refused_and_rewritten(self):
        self.tree()
        self.assertEqual(self.run_main("--check"), 1)
        self.assertEqual(self.run_main("--write"), 0)
        self.assertEqual(self.run_main("--check"), 0)
        self.assertEqual(json.loads((self.root / R.PROGRESS).read_text()), {"readable_c_callables": 0, "locked_denominator": 1})

    def test_a_missing_and_an_extra_row(self):
        for ids in ((), ("OVL_0001_0010", "OVL_0001_0020"), ("OVL_0001_0010", "OVL_0001_0010")):
            self.tree(ids)
            self.assertEqual(self.run_main("--check"), 1)

    def write_named_scope(self, *, changes=None, omit=()):
        row = dict(id="OVL_0001_0020", disposition="A-LIMITED", group="unrun-instruction A-LIMITED",
                   exact_open_directions="0020:fallthrough", exact_unrun_starts="0022",
                   reader_ref="reading lines 8–9", ledger_unrun_starts="0022", ledger_unrun_reading="reading lines 8–9")
        row.update(changes or {})
        for key in omit:
            row.pop(key)
        with (self.root / "docs/re/readable_batch_6_gates.csv").open("w", newline="") as f:
            writer = csv.DictWriter(f, row)
            writer.writeheader()
            writer.writerow(row)

    def test_named_unrun_annotation_keeps_older_and_directions_only_scope_text(self):
        docs = self.root / "docs/re"
        (docs / "readable_batch_5_gates.csv").write_text(
            "id,disposition,group,exact_open_directions,exact_unrun_starts\n"
            "OVL_0001_0010,A-LIMITED,unrun-instruction A-LIMITED,0010:taken,0012\n")
        (docs / "readable_batch_7_gates.csv").write_text(
            "id,disposition,exact_open_directions\nOVL_0001_0030,A-LIMITED,0030:taken\n")
        self.write_named_scope()
        self.assertEqual(R.limited_scopes(self.root), {
            "OVL_0001_0010": "open directions: 0010:taken",
            "OVL_0001_0020": "open directions: 0020:fallthrough; unrun instruction starts: 0022; both outcomes: reading lines 8–9",
            "OVL_0001_0030": "open directions: 0030:taken",
        })

    def test_named_unrun_scope_cannot_disappear_or_lose_its_reading(self):
        cases = (
            ({}, ("ledger_unrun_starts", "ledger_unrun_reading")),
            ({"ledger_unrun_starts": "", "ledger_unrun_reading": ""}, ()),
            ({"ledger_unrun_starts": "", "ledger_unrun_reading": ""}, ("group",)),
            ({}, ("exact_unrun_starts",)),
            ({}, ("reader_ref",)),
            ({"ledger_unrun_starts": "0020"}, ()),
            ({"ledger_unrun_starts": " 0022", "exact_unrun_starts": " 0022"}, ()),
            ({"ledger_unrun_reading": ""}, ()),
            ({"ledger_unrun_reading": "   ", "reader_ref": "   "}, ()),
            ({"ledger_unrun_reading": "reading\tlines 8–9", "reader_ref": "reading\tlines 8–9"}, ()),
            ({"ledger_unrun_reading": "unrelated report"}, ()),
        )
        for changes, omit in cases:
            with self.subTest(changes=changes, omit=omit):
                self.write_named_scope(changes=changes, omit=omit)
                with self.assertRaisesRegex(ValueError, "invalid named-unrun ledger scope"):
                    R.limited_scopes(self.root)

    domain = ("15A1 161B: CX=0 (empty party or byte-count wrap); original raises the divide error, "
              "C continues to write the mean and attempts 13D7; not modelled, see dos16.h; #2449.")

    def write_candidate_scope(self, **changes):
        row = dict(id="OVL_0001_0010", disposition="A-LIMITED", exact_open_directions="none",
                   exact_unrun_starts="none", exact_open_refusals="none", domain_exclusion=self.domain,
                   reader_ref="independent reading lines 15–17")
        row.update(changes)
        path = self.root / "docs/re/readable_batch_9_gates.csv"
        with path.open("w", newline="") as f:
            writer = csv.DictWriter(f, row)
            writer.writeheader()
            writer.writerow(row)
        return path

    def test_domain_only_scope_is_retained_in_both_ledgers(self):
        self.tree()
        (self.root / "src/recovered/a.c").write_text(DOS16 % "    push16(m, c, c->ax);")
        ledger = self.root / R.TABLE
        ledger.write_text(ledger.read_text().replace("pr_u1_row_0010", "pr_ovl_0001_0010"))
        scope = self.write_candidate_scope()
        original = scope.read_bytes()
        self.assertEqual(self.run_main("--write"), 0)
        self.assertEqual(self.run_main("--check"), 0)
        self.assertEqual(scope.read_bytes(), original)
        with scope.open(newline="") as f:
            audit = next(csv.DictReader(f))
            self.assertEqual(audit["domain_exclusion"], self.domain)
            self.assertEqual(audit["exact_open_directions"], "none")
        with ledger.open(newline="") as f:
            generated = next(csv.DictReader(f))
            self.assertEqual(generated["basis"], "dos16 form, conditions on values; A-LIMITED domain exclusion: " + self.domain)
        self.assertEqual(json.loads((self.root / R.PROGRESS).read_text()), {"readable_c_callables": 1, "locked_denominator": 1})

    def test_a_limited_with_no_real_scope_fails(self):
        for changes in (dict(domain_exclusion=""), dict(exact_open_directions="", exact_unrun_starts="",
                        exact_open_refusals="", domain_exclusion=""), dict(domain_exclusion="   ")):
            with self.subTest(changes=changes):
                self.write_candidate_scope(**changes)
                with self.assertRaisesRegex(ValueError, "open gap or domain exclusion|invalid domain_exclusion"):
                    R.limited_scopes(self.root)

    def test_a_with_domain_exclusion_fails(self):
        self.write_candidate_scope(disposition="A")
        with self.assertRaisesRegex(ValueError, "domain_exclusion requires A-LIMITED"):
            R.limited_scopes(self.root)

    def test_domain_requires_ordered_addresses_condition_and_reader(self):
        for changes in (dict(domain_exclusion="CX=0"), dict(domain_exclusion="15A1 161B: "),
                        dict(domain_exclusion="15A1 15A1: CX=0"), dict(domain_exclusion="161B 15A1: CX=0"),
                        dict(domain_exclusion="15A1: ..."), dict(reader_ref="")):
            with self.subTest(changes=changes):
                self.write_candidate_scope(**changes)
                with self.assertRaisesRegex(ValueError, "invalid domain_exclusion"):
                    R.limited_scopes(self.root)

    def test_domain_does_not_hide_invalid_supplied_gaps(self):
        for changes in (dict(exact_open_directions="0010:sideways"), dict(exact_unrun_starts="not-an-ip"),
                        dict(exact_unrun_starts="0012"), dict(exact_open_refusals="0010 0010")):
            with self.subTest(changes=changes):
                self.write_candidate_scope(**changes)
                with self.assertRaisesRegex(ValueError, "invalid"):
                    R.limited_scopes(self.root)

    def test_refusal_only_and_start_only_scopes(self):
        self.write_candidate_scope(domain_exclusion="", exact_open_refusals="0010")
        self.assertEqual(R.limited_scopes(self.root), {"OVL_0001_0010": "unrun refusal sites: 0010"})
        self.write_candidate_scope(domain_exclusion="", exact_unrun_starts="0012", ledger_unrun_starts="0012",
                                   ledger_unrun_reading="independent reading lines 15–17")
        self.assertEqual(R.limited_scopes(self.root), {
            "OVL_0001_0010": "unrun instruction starts: 0012; both outcomes: independent reading lines 15–17",
        })

    def test_combined_scope_and_duplicate_rejection(self):
        p = self.write_candidate_scope(exact_open_directions="0010:taken", exact_unrun_starts="0012",
                                       ledger_unrun_starts="0012", ledger_unrun_reading="independent reading lines 15–17",
                                       exact_open_refusals="0014")
        self.assertEqual(R.limited_scopes(self.root), {"OVL_0001_0010":
            "open directions: 0010:taken; unrun instruction starts: 0012; both outcomes: independent reading lines 15–17; "
            "unrun refusal sites: 0014; domain exclusion: " + self.domain,
        })
        (p.parent / "readable_batch_10_gates.csv").write_bytes(p.read_bytes())
        with self.assertRaisesRegex(ValueError, "duplicate A-LIMITED scope"):
            R.limited_scopes(self.root)

    def test_one_actual_definition_across_roots(self):
        area = self.root / "src/game/a/b"
        area.mkdir(parents=True)
        target = area / "named.c"
        original = self.root / "src/recovered/a.c"
        rows = [dict(id="OVL_0001_0010", credited_symbol="pr_ovl_0001_0010",
                     credited_file="src/game/a/b/named.c")]
        unrelated = ("/* " + DOS16 % "" + " */\nvoid pr_ovl_0001_0010(void);\n"
                     'const char *s = "DOS16_HANDLER(pr_ovl_0001_0010, 1, body)";\n'
                     "int typed_copy(void) {return 0;}\n")
        target.write_text(unrelated)
        with self.assertRaisesRegex(ValueError, "found \\[\\]"):
            R.check_locations(self.root, rows)
        target.write_text(DOS16 % "")
        R.check_locations(self.root, rows)
        original.write_text("void pr_ovl_0001_0010(void) {}\n")
        with self.assertRaisesRegex(ValueError, "named.c.*a.c"):
            R.check_locations(self.root, rows)
        target.write_text(unrelated)
        with self.assertRaisesRegex(ValueError, "found .*src/recovered/a.c"):
            R.check_locations(self.root, rows)
        original.write_text("")
        target.write_text(2 * "void pr_ovl_0001_0010(void) {}\n")
        with self.assertRaisesRegex(ValueError, "named.c.*named.c.*named.c"):
            R.check_locations(self.root, rows)

    def test_the_committed_table(self):
        self.assertEqual(R.main.__globals__["ROOT"], R.ROOT)
        table, progress, counts = R.build(R.ROOT)
        self.assertEqual((R.ROOT / R.TABLE).read_text(), table)
        credited = {Path(row["credited_file"]) for row in csv.DictReader(io.StringIO(table))}
        self.assertFalse(credited - cmake_sources(R.ROOT))
        self.assertEqual((R.ROOT / R.PROGRESS).read_text(), progress)
        self.assertEqual(sum(counts.values()), json.loads((R.ROOT / R.TOPLINE).read_text())["merged_c_callables"])


if __name__ == "__main__":
    unittest.main()
