"""Synthetic 16-bit snippets, no media. Exercise kill, joins and call composition."""
import unittest

import boundary_liveness as live


def scan(hex_string):
    buf = bytes.fromhex(hex_string)
    md = live.decoder()
    def fetch(k):
        ip = k[-1]
        return next(md.disasm(buf[ip:], ip, 1), None)

    def lookup(k):
        i = fetch(k)
        target = live.direct(i) if i and i.mnemonic == 'call' else None
        return live.node_for(i, k, target, fetch)
    return live.solve([(0,)], lookup)[0,]


class Boundaries(unittest.TestCase):
    def test_partial(self):
        s = scan('b0 07 50 cb')  # mov al,7; push ax; retf
        self.assertEqual(s.use, live.REG['ah'])
        self.assertFalse(s.through & live.REG['al'])
        self.assertEqual(live.masks(s.use)['ax'], 0xff00)

    def test_flags(self):
        # INC preserves carry but defines Z. Joined path also reads AL.
        s = scan('43 72 02 74 01 aa cb')
        self.assertTrue(s.use & live.BITS['C'])
        self.assertFalse(s.use & live.BITS['Z'])
        self.assertTrue(s.use & live.REG['al'])
        self.assertTrue(s.use & live.BITS['D'])
        self.assertTrue(s.use & live.REG['es'])
        self.assertTrue(scan('d3 e0 72 00 cb').use & live.BITS['C'])
        self.assertTrue(scan('9f cb').use & live.BITS['A'])
        self.assertEqual(scan('9c cb').use, live.flags(live.FLAGS))

    def test_implicit(self):
        self.assertTrue(scan('98 cb').use & live.REG['al'])  # CBW
        self.assertFalse(scan('98 cb').through & live.REG['ah'])
        self.assertEqual(scan('99 cb').use, live.REG['ax'])
        self.assertEqual(scan('66 98 cb').unknown, live.ALL)
        self.assertTrue(scan('f3 ac cb').through & live.REG['al'])
        self.assertFalse(scan('ac cb').through & live.REG['al'])
        self.assertTrue(scan('26 c4 3f cb').use & live.REG['es'])
        self.assertFalse(scan('c4 3f 06 cb').use & live.REG['es'])
        self.assertTrue(scan('89 00 cb').use & live.REG['si'])
        self.assertTrue(scan('f7 e3 cb').use & live.REG['ax'])

    def test_join(self):
        # Conditional overwrite on only one arm, then push.
        self.assertTrue(scan('74 03 b8 00 00 50 cb').use & live.REG['ax'])
        self.assertFalse(scan('74 00 b8 00 00 50 cb').use & live.REG['ax'])
        self.assertTrue(scan('75 fe 56 cb').use & live.REG['si'])

    def test_callees(self):
        # caller pushes AX after a call; inner routine sets AL only.
        s = scan('e8 02 00 50 cb b0 00 c3')
        self.assertEqual(s.use, live.REG['ah'])
        # two calls down, the leaf reads BX; SI survives both returns.
        s = scan('e8 02 00 56 cb e8 01 00 c3 53 c3')
        self.assertEqual(s.use, live.REG['bx'] | live.REG['si'])
        # one callee return path preserves ES
        self.assertTrue(scan('e8 02 00 06 cb 74 02 c4 3f c3').use & live.REG['es'])

    def test_transport(self):
        es = live.REG['es']
        self.assertTrue(scan('06 07 cb').through & es)
        self.assertTrue(scan('06 90 07 06 cb').use & es)  # read after restore
        s = scan('06 8e c0 07 c4 3f cb')  # overwrite ES temporarily, restore, kill
        self.assertEqual(s.use & es, 0)
        self.assertTrue(s.use & live.REG['ax'])
        self.assertFalse(s.through & es)
        self.assertTrue(scan('50 b0 05 58 50 cb').use & live.REG['ax'])
        for seq in ('06 58', '06 8c c0 07', '06 89 e3 07', '06 89 dc 07',
                    '06 8b 07 07', '06 89 07 07', '06 26 8b 07 07',
                    '06 cd 21 07', '06 e8 02 00 07 cb c3', '06 74 00 07',
                    '06 50 58 07', '06 8e d0 07', '06 66 07', '06 07 06'):
            self.assertTrue(scan(seq+' cb').use & es, seq)
        self.assertTrue(scan('50 88 e3 58 cb').use & live.REG['ah'])
        self.assertTrue(scan('06 cd 21 07 cb').unknown & es)

    def test_signed_division(self):
        for load, div in [('b9 08 00','f7 f9'), ('bb fe ff','f7 fb'),
                          ('be 00 80','f7 fe'), ('bf 02 00','f7 ff')]:
            s = scan(f'99 {load} {div} c4 3f cb')
            self.assertFalse(s.unknown)
            self.assertTrue(s.use & live.REG['ax'])
            self.assertFalse(s.use & live.REG['dx'])
            self.assertTrue(s.through & live.flags('CPAZSO'))
            self.assertFalse(s.through & live.REG['es'])
        # Zero, -1 overflow, no sign extension, changed source, clobbering
        # AX/DX, unsigned divide, width override, and branches into the middle.
        for code in ('99 b9 00 00 f7 f9', '99 b9 ff ff f7 f9', 'b9 08 00 f7 f9',
                     '99 b9 08 00 f7 fb', '99 b8 08 00 f7 f8', '99 ba 08 00 f7 fa',
                     '99 b9 08 00 f7 f1', '66 99 b9 08 00 f7 f9',
                     '74 01 99 b9 08 00 f7 f9', '74 04 99 b9 08 00 f7 f9'):
            self.assertTrue(scan(code+' cb').unknown & live.REG['es'], code)
        self.assertTrue(scan('99 b9 08 00 f7 f9 06 cb').use & live.REG['es'])

    def test_unknown(self):
        for code in ('ff d0', 'ff e3', 'cd 21', 'e8 34 12', '74 0f cb', '0f'):
            self.assertEqual(scan(code).unknown, live.ALL, code)
        self.assertEqual(scan('b0 54 ff d0').unknown, live.ALL & ~live.REG['al'])

    def test_dead_requires_both(self):
        site = ('U', 3, 0)
        result = live.row('out', site, site, site, scan('50 cb'),
                          scan('53 cb'), 'synthetic')
        self.assertIn('bl', result['dead_in'])
        self.assertNotIn('bl', result['dead_both'])
        self.assertNotIn('ah', result['dead_both'])
        self.assertFalse(live.masks(live.ALL)['flags'] & 0x300)


if __name__ == '__main__':
    unittest.main()
