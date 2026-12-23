#!/usr/bin/env python3
"""startup_units.py on a made-up image: it accepts what matches and refuses what does not. No media."""
import unittest

import startup_units as su


class StartupUnitsTest(unittest.TestCase):
    def setUp(self):
        self.table = su.rows(su.SOURCE.read_text())
        self.image, self.overlay = bytearray(0x100000), bytearray(b"\x90" * 8)
        for at, seg, off, name, empty in self.table:
            self.image[at:at + 5] = b"\x9a" + off.to_bytes(2, "little") + seg.to_bytes(2, "little")
            body = su.EMPTY if empty else b"\x55\x89\xe5\xb8\x00\x00\x5d\xcb"
            if off != 0x20:
                self.image[seg * 16 + off:seg * 16 + off + len(body)] = body
                continue
            entry, start, stub = int(name[-4:], 16), len(self.overlay), seg * 16
            self.overlay += b"\x90" * entry + body
            self.image[stub:stub + 2] = b"\xcd\x3f"
            self.image[stub + 4:stub + 8] = start.to_bytes(4, "little")
            self.image[stub + 8:stub + 10] = (entry + len(body)).to_bytes(2, "little")
            self.image[stub + 34:stub + 36] = entry.to_bytes(2, "little")

    def found(self, table=None):
        return su.problems(table or self.table, bytes(self.image), bytes(self.overlay))

    def test_counts(self):
        self.assertEqual(self.found(), [])
        self.assertEqual((len(self.table), sum(r[4] for r in self.table)), (48, 44))
        self.assertNotIn("OVL_0086_3092", {r[3] for r in self.table})

    def test_refusals(self):
        swapped = [self.table[1], self.table[0]] + self.table[2:]
        self.assertTrue(any("another call" in x for x in self.found(swapped)))
        self.assertTrue(any("47 rows" in x for x in self.found(self.table[:-1])))
        first = next(i for i, r in enumerate(self.table) if r[4])
        at, seg, off, name, _ = self.table[first]
        claimed_real = self.table[:first] + [(at, seg, off, name, False)] + self.table[first + 1:]
        self.assertTrue(any("original is empty" in x for x in self.found(claimed_real)))
        self.image[seg * 16 + off + 3] ^= 1
        self.assertTrue(any("not empty" in x for x in self.found()))

    def test_an_overlay_body_must_end_its_unit(self):
        seg = next(r[1] for r in self.table if r[4] and r[2] == 0x20)
        size = int.from_bytes(self.image[seg * 16 + 8:seg * 16 + 10], "little")
        self.image[seg * 16 + 8:seg * 16 + 10] = (size + 1).to_bytes(2, "little")
        self.assertTrue(any("not empty" in x for x in self.found()))


if __name__ == "__main__":
    unittest.main()
