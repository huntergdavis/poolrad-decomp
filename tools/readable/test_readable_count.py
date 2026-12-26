#!/usr/bin/env python3
"""Tests of readable_count.py on small synthetic C, and the committed table against a fresh count."""
import contextlib
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import readable_count as R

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

    def test_a_reason_outside_the_condition_or_an_empty_one_does_not_count(self):
        for body in ("    /* FLAGS: carry */\n    if (flag_c(c)) f(c);", "    if (/* FLAGS: */ flag_c(c)) f(c);",
                     "    if (/* carry */ flag_c(c)) f(c);"):
            R.parse.cache_clear()
            with self.subTest(body):
                self.assertEqual(self.kind(DOS16 % body), "borderline")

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

    def test_the_committed_table(self):
        self.assertEqual(R.main.__globals__["ROOT"], R.ROOT)
        table, progress, counts = R.build(R.ROOT)
        self.assertEqual((R.ROOT / R.TABLE).read_text(), table)
        self.assertEqual((R.ROOT / R.PROGRESS).read_text(), progress)
        self.assertEqual(sum(counts.values()), json.loads((R.ROOT / R.TOPLINE).read_text())["merged_c_callables"])


if __name__ == "__main__":
    unittest.main()
