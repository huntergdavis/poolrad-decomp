#!/usr/bin/env python3
"""unit_ownership.py: the committed table passes, and each rule refuses what it should."""
import copy
import unittest

import unit_ownership as uo


class UnitOwnershipTest(unittest.TestCase):
    def setUp(self):
        self.owned = uo.table("unit_ownership.csv")
        self.rest = (uo.table("function_backlog_reconciliation.csv"), uo.table("overlay_classification.csv"),
                     uo.table("reviewed_function_identities.csv"))

    def refused(self, change, words):
        owned = copy.deepcopy(self.owned)
        change(owned)
        found = uo.problems(owned, *self.rest)
        self.assertTrue(any(words in line for line in found), found[:3])

    def test_committed_table(self):
        self.assertEqual(uo.problems(self.owned, *self.rest), [])
        self.assertEqual(len(self.owned), 78)

    def test_refusals(self):
        add = lambda name, unit: lambda t: t.append(dict(id=name, unit=unit, ownership="game_unit",
                                                             evidence_doc="docs/re/UNIT_OWNERSHIP.md"))
        self.refused(lambda t: t.append(dict(t[0])), "listed twice")
        self.refused(add("OVL_0038_FFFF", "overlay 0038"), "not in the backlog")
        self.refused(lambda t: t[0].update(ownership="game_verified"), "not game_unit")
        self.refused(lambda t: t[0].update(unit="overlay 0017"), "not overlay 0017")
        self.refused(add("OVL_0017_0000", "overlay 0017"), "0 verified routines, below 3")
        self.refused(add("OVL_03B6_0207", "overlay 03B6"), "below 3")
        library = next(r for r in self.rest[0] if r["kind"] != "callable")
        self.refused(add(library["id"], uo.unit_of(library)), "not callable")

    def test_a_swapped_row_is_refused(self):
        rows = {r["id"]: r for r in self.rest[0]}
        for name, words in (("OVL_0025_2215", "initialization"), ("RES_IMAGE_08012", "initialization"),
                            ("OVL_001C_13D7", "never open"), ("OVL_0038_19D9", "never open")):
            self.refused(lambda t: t[0].update(id=name, unit=uo.unit_of(rows[name])), words)
        self.refused(lambda t: t[0].update(evidence_doc="docs/re/OTHER.md"), "another document")

    def test_only_the_ruled_rows_pass(self):
        rows = {r["id"]: r for r in self.rest[0]}
        for name in ("OVL_0025_0411", "OVL_0025_0511"):  # verified or evidenced since the snapshot
            self.refused(lambda t: t[0].update(id=name, unit=uo.unit_of(rows[name])), "not the ones the VP ruled on")
        self.refused(lambda t: t.pop(), "not the ones the VP ruled on")
        order = list(reversed(self.owned))
        self.assertEqual(uo.problems(order, *self.rest), [])

    def test_no_accounting_tool_reads_the_table(self):
        tools = uo.RE.parents[1] / "tools"
        readers = {p.name for p in tools.rglob("*.py") if "unit_ownership" in p.read_text(errors="replace")}
        self.assertEqual(readers, {"unit_ownership.py", "test_unit_ownership.py"})


if __name__ == "__main__":
    unittest.main()
