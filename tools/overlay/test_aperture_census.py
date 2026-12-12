#!/usr/bin/env python3
"""The aperture census: the committed CSVs must equal what the sources say, and the classification must be complete."""
import csv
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


if __name__ == "__main__":
    unittest.main()
