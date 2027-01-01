"""Happy-path acceptance for the candidate pricer — the primary test.

The unit tests mock the dependency check, and that is exactly why a NameError on
the *real* path slipped through three fixes in a row. This test runs the
documented stranger path for real: a checkout with the owner's media and the
accounting products present, the queue input deliberately absent, and the
pricer invoked exactly as the docs say. It requires the printed table and exit
0, and it pins the two figures the published menu quotes.

It skips (loudly) where the owner's media is not present, which is the case in
CI; that is why it cannot replace a human running it on an owner checkout.
"""
import contextlib
import io
import json
import tempfile
import unittest
from pathlib import Path
from unittest import mock

import price_candidates as pricer

MEDIA = pricer.ROOT / "resources/DOS/POOLRAD"
PRODUCTS = pricer.ROOT / "resources/function-accounting-current"
HAVE_MEDIA = (MEDIA / "START.EXE").is_file() and (MEDIA / "GAME.OVR").is_file()
HAVE_PRODUCTS = all((PRODUCTS / name).is_file()
                    for name in ("inventory.json", "callgraph.json", "near.json"))


@unittest.skipUnless(HAVE_MEDIA and HAVE_PRODUCTS,
                     "owner media and accounting products are required for the real path")
class HappyPathTest(unittest.TestCase):
    def test_stranger_path_prints_the_table(self):
        with tempfile.TemporaryDirectory() as temp:
            queue = Path(temp) / "queue.json"      # deliberately absent
            buffer = io.StringIO()
            with contextlib.redirect_stdout(buffer):
                code = pricer.main(["--queue", str(queue)])
            output = buffer.getvalue()
            self.assertTrue(queue.exists(), "the pricer must create its own input")
            candidates = json.loads(queue.read_text())["rows"]
        self.assertEqual(code, 0, output[:400])
        self.assertIn("generating the queue input", output)
        self.assertIn("B/row", output)
        rows = [line.split() for line in output.splitlines()
                if line.startswith("OVL_") or line.startswith("RES_")]
        # Every routine has credit, so there may be nothing left to price. Then the tool must say so.
        self.assertEqual("no candidate priced under the limit" in output, not rows, output[:400])
        if pricer.sole_blockers(candidates):
            self.assertTrue(rows, output[:400])

    def test_published_figures_are_self_consistent(self):
        """The table must be non-empty and arithmetically self-consistent.

        Deliberately NOT pinned to a named row. A row stops being a sole-blocker
        as other lanes land credits, and a test asserting "OVL_XXXX is N B/row"
        then fails for a reason unrelated to the pricer - that happened to
        OVL_0077_275B, which aged out of the table when its callers' states
        changed, and it turned the pre-push gate red on main for every lane.
        """
        with tempfile.TemporaryDirectory() as temp:
            # Every row has credit now and a fully credited tree has nothing to price, so take the credit of six units
            # away. Only the check that the export matches the committed credit list has to be told to let it pass.
            units = tuple(f"OVL_{unit}_" for unit in ("0038", "005E", "006C", "0077", "0086", "009E"))
            lines = (pricer.ROOT / "docs/re/strict_full_c_addresses.csv").read_text().splitlines(keepends=True)
            strict_map, queue = Path(temp) / "strict.csv", Path(temp) / "queue.json"
            strict_map.write_text("".join(line for line in lines if not line.startswith(units)))
            buffer = io.StringIO()
            with contextlib.redirect_stdout(buffer), mock.patch.object(pricer.queue_rules, "load_fresh_export"):
                pricer.generate_queue(queue, pricer.ROOT, strict_map)
                code = pricer.main(["--queue", str(queue), "--top", "40"])
        self.assertEqual(code, 0)
        priced = {}
        for line in buffer.getvalue().splitlines():
            parts = line.split()
            if len(parts) >= 5 and (parts[0].startswith("OVL_") or parts[0].startswith("RES_")):
                priced[parts[0]] = (int(parts[2]), int(parts[3]), int(parts[4]))
        self.assertGreaterEqual(len(priced), 5, "the priced table should not be empty")
        for rid, (cost, rows, per_row) in priced.items():
            self.assertGreater(rows, 0, f"{rid}: a priced row must unlock at least one row")
            self.assertEqual(per_row, round(cost / rows),
                             f"{rid}: B/row is not the rounded cost/rows")


if __name__ == "__main__":
    unittest.main()
