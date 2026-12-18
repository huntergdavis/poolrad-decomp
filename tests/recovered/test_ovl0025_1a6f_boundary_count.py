#!/usr/bin/env python3
"""Negative control for the 1A6F differential; run with owner media present."""

from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "overlay"))
import ovl0025_1a6f_readable_audit as audit


class BoundaryCountTest(unittest.TestCase):
    def test_duplicate_fixture_fails_even_with_all_call_sites_covered(self):
        fixture = audit.CASES["append-no-auxiliary"]
        expected = audit.EXPECTED_BOUNDARY_VISITS
        # The duplicate takes six calls without adding a new site.
        error = rf"^boundary visit count: expected {expected}, observed {expected + 6}$"
        with patch.dict(audit.CASES, {"duplicate-append-no-auxiliary": fixture}):
            with self.assertRaisesRegex(ValueError, error):
                audit.verify(obj_cache=None)


if __name__ == "__main__":
    unittest.main()
