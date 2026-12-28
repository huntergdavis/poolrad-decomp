"""Media-free local escape checks; no area or service IDs in the rules."""
import unittest

import boundary_liveness as live
import boundary_locals as loc


class Code:
    def __init__(self, body):
        self.code = bytes.fromhex(body)
        self.md = live.decoder()

    def insn(self, k):
        off = k[2]
        return next(self.md.disasm(self.code[off:],off,1),None)

    def resolve(self, k, i):
        d = live.direct(i)
        return (*k[:2],d[0]) if len(d)==1 else None

    def flow(self):
        return loc.Flow(self, ('U',1,0))


class LocalTests(unittest.TestCase):
    def test_leaf_gap_and_width(self):
        flow = Code('55 89 e5 83 ec 04 88 46 ff 89 ec 5d cb').flow()
        rows = list(loc.analyze(flow,None))
        self.assertEqual(rows[0][3],'private-leaf')
        self.assertEqual(rows[1][3],'unclassified')
        flow = Code('55 89 e5 83 ec 04 c4 7e fc 89 ec 5d cb').flow()
        rows = list(loc.analyze(flow,None))
        self.assertTrue(all(r[4] for r in rows[:4]))

    def test_pair_and_alias(self):
        f = Code('55 89 e5 83 ec 06 8d 7e fc 89 fb 16 53 89 ec 5d cb').flow()
        escaped,why = loc.escapes(f)
        self.assertTrue(any('far-push' in x for x in escaped[4]))
        self.assertIn('ss-argument',why)
        self.assertNotIn('private-leaf',[r[3] for r in loc.analyze(f,None)])

    def test_link_and_explicit_parent(self):
        f = Code('55 89 e5 8b 7e 00 89 eb 53 0e e8 00 00 5d cb').flow()
        self.assertTrue(any('saved-link' in x for x in loc.incoming_links(f)))
        self.assertEqual(loc.parent_parameters(f,10),{6})
        f = Code('55 89 e5 0e e8 00 00 5d cb').flow()
        self.assertEqual(loc.parent_parameters(f,4),set())

    def test_byte_pair(self):
        start = dict(loc.pair_candidates(88,-143,2,1,60))
        end = dict(loc.pair_candidates(88,-142,2,1,60))
        self.assertEqual(start[3],114)
        self.assertNotIn(2,start)
        self.assertEqual(end[2],114)
        self.assertNotIn(3,end)

    def test_dynamic_is_not_private(self):
        f = Code('55 89 e5 83 ec 04 88 46 ff 8a 43 fe 89 ec 5d cb').flow()
        self.assertEqual(list(loc.analyze(f,None))[0][3],'protected')


if __name__=='__main__':
    unittest.main()
