#!/usr/bin/env python3
"""Every INT 3Fh stub route of the pr_vm runtime against the callable backlog. Needs no game media.

The backlog gives each overlay routine the names of the stubs that lead to it (STUB_ssss_oooo).
Five stub words hold the start plus 800h (OVERLAY_FUNCTION_LEDGER.md); a route that keeps the
800h leads into the middle of another routine or behind the unit.
"""
import csv
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "src/vm/pr_borland_rtl.c"
BACKLOG = ROOT / "docs/re/function_backlog_reconciliation.csv"
PLUS_800H = {
    (0x001C, 0x0025): (0x0019, 0x00FD), (0x0035, 0x0025): (0x002F, 0x007A),
    (0x0038, 0x0025): (0x0031, 0x000F), (0x003E, 0x0025): (0x0036, 0x002D),
    (0x03EE, 0x0025): (0x03D2, 0x0004),
}


def routes(text):
    """(stub segment, stub offset) -> [(unit, routine offset), ...] of g_overlay_stubs."""
    table = re.search(r"g_overlay_stubs\[\] = \{(.*?)\n\};", text, re.S)[1]
    out = {}
    for line in table.strip().splitlines():
        row = re.fullmatch(r"\s*\{ 0x(\w{4})u, 0x(\w{4})u, 0x(\w{4})u, 0x(\w{4})u \},?", line)
        if not row:
            raise ValueError(f"route line in another form: {line!r}")
        a, b, c, d = (int(x, 16) for x in row.groups())
        out.setdefault((a, b), []).append((c, d))
    return out


def backlog():
    """The same from the backlog."""
    out = {}
    with BACKLOG.open(newline="") as f:
        for row in csv.reader(f):
            m = re.fullmatch(r"OVL_(\w{4})_(\w{4})", row[0])
            if m:
                for a, b in re.findall(r"STUB_(\w{4})_(\w{4})", ",".join(row)):
                    out.setdefault((int(a, 16), int(b, 16)), []).append((int(m[1], 16), int(m[2], 16)))
    return out


class OverlayStubRoutes(unittest.TestCase):
    def test_all_404_routes_equal_the_backlog(self):
        have, want = routes(SOURCE.read_text()), backlog()
        self.assertEqual(len(want), 404)
        self.assertTrue(all(len(v) == 1 for v in want.values()))
        self.assertEqual(have, want)

    def test_the_five_plus_800h_stubs(self):
        have = routes(SOURCE.read_text())
        for stub, target in PLUS_800H.items():
            self.assertEqual(have[stub], [target], "%04X:%04X" % stub)

    def test_a_kept_800h_is_noticed(self):
        good = "{ 0x0035u, 0x0025u, 0x002Fu, 0x007Au }"
        text = SOURCE.read_text()
        self.assertEqual(text.count(good), 1)
        self.assertNotEqual(routes(text.replace(good, "{ 0x0035u, 0x0025u, 0x002Fu, 0x087Au }")), backlog())

    def test_a_line_in_another_form_is_refused(self):
        good = "{ 0x0035u, 0x0025u, 0x002Fu, 0x007Au }"
        text = SOURCE.read_text().replace(good, "{0x35, 0x25, 0x2F, 0x87A},\n    " + good)
        with self.assertRaises(ValueError):
            routes(text)


if __name__ == "__main__":
    unittest.main()
