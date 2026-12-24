#!/usr/bin/env python3
"""check_dos16_handlers.py must refuse a row whose cases do not run the whole routine to its end. Needs no game files."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dos16_handlers as C          # noqa: E402


class Coverage(unittest.TestCase):
    BODY = {0x10, 0x11, 0x13}

    def test_complete(self):
        C.require_coverage("row", self.BODY, 1, set(self.BODY))

    def test_only_stopped_cases(self):
        with self.assertRaisesRegex(AssertionError, "no case runs to the end"):
            C.require_coverage("row", self.BODY, 0, set())

    def test_instruction_missed(self):
        with self.assertRaisesRegex(AssertionError, "0x13"):
            C.require_coverage("row", self.BODY, 2, {0x10, 0x11})


if __name__ == "__main__":
    unittest.main()
