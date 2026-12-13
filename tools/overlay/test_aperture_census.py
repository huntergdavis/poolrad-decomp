#!/usr/bin/env python3
"""The aperture census: the committed CSVs must equal what the sources say, and the classification must be complete."""
import csv
import re
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import aperture_census as ac


class ApertureCensusTest(unittest.TestCase):
    def test_the_committed_csvs_equal_the_sources(self):
        rows = ac.models()
        for path, want in ((ac.OBSERVABILITY, ac.observability(rows)), (ac.PAIRS, ac.pairs(rows))):
            with path.open() as handle:
                have = list(csv.DictReader(handle))
            self.assertEqual(ac.compare(have, want), "current",
                             f"{path.name} differs from its sources: run aperture_census.py --write")

    def test_ram_only_bus_marker_marks_source_flat(self):
        self.assertTrue(ac.is_ram_only_bus("/* aperture: ram-only-bus */\nint x;\n"))
        self.assertFalse(ac.is_ram_only_bus("/* aperture: something else */\nint x;\n"))
        self.assertFalse(ac.is_ram_only_bus("int x;\n"))

    def test_source_delta_requires_generated_rows_in_the_same_change(self):
        old = [dict(model="existing_cpu.c", kind="flat", declared_exclusion="no", callees=[])]
        added = dict(model="resident_0709_time_0c3f_cpu.c", kind="bus",
                     declared_exclusion="yes", callees=["pr_dos_gettime_00a2"])
        for generate in (ac.observability, ac.pairs):
            with self.subTest(table=generate.__name__):
                committed = generate(old)
                updated = generate([*old, added])
                self.assertEqual(ac.compare(committed, updated), "stale")
                self.assertEqual(ac.compare(updated, updated), "current")
                wrong = [dict(row) for row in updated]
                wrong[-1][next(iter(wrong[-1]))] = "wrong"
                self.assertEqual(ac.compare(wrong, updated), "stale")

    def test_every_flat_model_is_marked_not_observable_and_every_bus_model_is_not(self):
        rows = list(csv.DictReader(ac.OBSERVABILITY.open()))
        self.assertTrue(rows)
        for row in rows:
            self.assertEqual(row["aperture_observable"], "yes-with-ega-oracle" if row["kind"] == "bus" else "no", row["model"])

    def test_the_two_undeclared_reachable_pairs_are_exactly_the_two_found(self):
        rows = [r for r in csv.DictReader(ac.PAIRS.open())
                if r["reach"] == "can-reach-under-a-corrupt-pointer" and r["caller_declares_exclusion"] == "no"]
        self.assertEqual({(r["caller"], r["flat_callee"]) for r in rows},
                         {("overlay_u7f_number_0294_cpu.c", "pr_system_strstore_0b25"), ("resident_0709_printer_0768_cpu.c", "pr_system_strstore_0b25")})

    def test_word_formatter_pointer_sources_are_distinct(self):
        models = [dict(model="resident_00ba_word_string_1073_cpu.c", kind="bus", declared_exclusion="yes",
                       callees=["pr_system_str_1366", "pr_system_strstore_0b25"])]
        rows = {r["flat_callee"]: r for r in ac.pairs(models)}
        self.assertEqual(rows["pr_system_str_1366"]["pointer_source"], "code-literal+local")
        self.assertEqual(rows["pr_system_strstore_0b25"]["pointer_source"], "caller-argument+local")
        self.assertTrue(all(r["caller_declares_exclusion"] == "yes" for r in rows.values()))

    def test_gettime_clock_locals_are_classified_and_excluded(self):
        callers = ("resident_0709_time_0c3f_cpu.c", "resident_08ae_time_0000_cpu.c")
        models = [dict(model=caller, kind="bus", declared_exclusion="yes", callees=["pr_dos_gettime_00a2"])
                  for caller in callers]
        rows = {(r["caller"], r["flat_callee"]): r for r in ac.pairs(models)}
        for caller in callers:
            row = rows[(caller, "pr_dos_gettime_00a2")]
            self.assertEqual(row["callee_takes_pointer"], "yes")
            self.assertEqual(row["pointer_source"], "local")
            self.assertEqual(row["caller_declares_exclusion"], "yes")

    def test_an_unclassified_pointer_pair_fails_closed(self):
        rows = [dict(model="new_caller_cpu.c", kind="bus", declared_exclusion="yes", callees=["pr_system_strload_0b0b"])]
        with self.assertRaises(SystemExit):
            ac.pairs(rows)



class FlatCalleesScanEquivalenceTest(unittest.TestCase):
    r"""Old per-name re.search vs the single CALLEE_SCAN: identical results on every input.

    The reference reimplements the ORIGINAL expression inline:
        sorted(fn for fn in flat_functions if re.search(rf"\b{fn}\s*\(", code) and not fn.endswith("_bus_16a8")) if uses_bus else []
    and the implementation under test is ac.flat_callees(code, flat_functions, uses_bus).

    Why one non-overlapping scan cannot miss a match the per-name search would find:
    every match ends at '(', and identifiers cannot contain '('. So once the scan reports
    pr_x( at some position, the next possible match starts after that '(' -- the scan never
    consumes the first character of another name. The \b semantics agree too:
    re.search(r"\bpr_a\s*\(", "pr_ab(") does NOT match, because \s*\( requires '(' immediately
    after the name and there is no word boundary (nor '(') between 'a' and 'b'. The new scan
    captures the whole identifier pr_ab there, which is a different key and is kept only if it
    is itself in flat_functions.
    """

    def _old(self, code, flat_functions, uses_bus=True):
        return sorted(fn for fn in flat_functions
                      if re.search(rf"\b{fn}\s*\(", code) and not fn.endswith("_bus_16a8")) if uses_bus else []

    def _new(self, code, flat_functions, uses_bus=True):
        return ac.flat_callees(code, flat_functions, uses_bus)

    def _same(self, code, flat_functions, uses_bus=True):
        self.assertEqual(self._old(code, flat_functions, uses_bus),
                         self._new(code, flat_functions, uses_bus))

    def test_nested_and_duplicate_calls(self):
        code = "pr_a(pr_b(1)); pr_a(2); pr_c(pr_d(pr_e()))"
        flat = {"pr_a": "h", "pr_b": "h", "pr_c": "h", "pr_d": "h", "pr_e": "h"}
        self._same(code, flat)
        self.assertEqual(self._new(code, flat),
                         ["pr_a", "pr_b", "pr_c", "pr_d", "pr_e"])

    def test_prefix_names(self):
        flat = {"pr_a": "h", "pr_ab": "h"}
        self._same("pr_a(1); pr_ab(2);", flat)
        # pr_ab( alone must not be reported as pr_a by either implementation.
        self._same("pr_ab(1);", {"pr_a": "h"})
        self.assertEqual(self._new("pr_ab(1);", {"pr_a": "h"}), [])

    def test_known_name_followed_by_more_identifier_chars(self):
        # pr_a_x( where only pr_a is known: \s*\( needs '(' right after the name.
        self._same("pr_a_x(1);", {"pr_a": "h"})
        self.assertEqual(self._new("pr_a_x(1);", {"pr_a": "h"}), [])
        # but pr_a_x( is found when pr_a_x itself is known.
        self._same("pr_a_x(1);", {"pr_a_x": "h", "pr_a": "h"})

    def test_digits_and_underscores(self):
        self._same("pr_a1_b2_(1); pr_c_9(2);", {"pr_a1_b2": "h", "pr_c_9": "h"})

    def test_mixed_case_does_not_match(self):
        flat = {"pr_a": "h"}
        self._same("PR_A(1); Pr_A(1); pr_A(1);", flat)
        self.assertEqual(self._new("PR_A(1);", flat), [])

    def test_newline_or_spaces_before_paren(self):
        flat = {"pr_a": "h"}
        self._same("pr_a\n(1);", flat)
        self._same("pr_a   (1);", flat)
        self._same("pr_a\t(\n1);", flat)

    def test_name_without_paren_is_not_a_call(self):
        flat = {"pr_a": "h"}
        self._same("pr_a; int pr_a; pr_a = 1; extern pr_a;", flat)

    def test_call_in_macro_argument(self):
        flat = {"pr_a": "h", "pr_b": "h"}
        self._same("#define M(x) x\nM(pr_a(1), pr_b(2));", flat)
        self._same("bar(pr_a(1), 2);", flat)

    def test_bus_16a8_excluded(self):
        flat = {"pr_a": "h", "pr_io_bus_16a8": "h"}
        self._same("pr_a(1); pr_io_bus_16a8(2);", flat)
        self.assertEqual(self._new("pr_a(1); pr_io_bus_16a8(2);", flat), ["pr_a"])

    def test_empty_flat_functions(self):
        self._same("pr_a(1); pr_b(2);", {})

    def test_name_not_in_map(self):
        flat = {"pr_z": "h"}
        self._same("pr_a(1); pr_z(2); pr_q(3);", flat)
        self.assertEqual(self._new("pr_a(1); pr_z(2); pr_q(3);", flat), ["pr_z"])

    def test_uses_bus_false_returns_empty(self):
        flat = {"pr_a": "h"}
        self.assertEqual(self._new("pr_a(1);", flat, uses_bus=False), [])
        self.assertEqual(self._old("pr_a(1);", flat, uses_bus=False), [])

if __name__ == "__main__":
    unittest.main()
