"""Refusal cases for the closed RES_0464_2632 proof; no entry is installed."""
import contextlib
import io
import struct
import sys
import unittest
from unittest.mock import patch

import check_dos16_handlers as C
import dos16_resident_unreachable as R


def row(**changed):
    return dict(id=R.ROW,segment=R.SEG,start=R.START,end=R.END,sha256=R.BODY_SHA) | changed


class Ingress(unittest.TestCase):
    def test_added_near_jump_into_cut(self):
        code = bytearray(R.BASE+R.END)
        at, target = R.BASE+R.START-3,R.BASE+0x2805
        struct.pack_into('<Bh',code,at,0xe9,target-(at+3))
        with self.assertRaisesRegex(AssertionError,'new near transfer'):
            R.near_ingress(bytes(code))

    def test_added_far_call_into_middle_including_alias(self):
        for seg, off in ((R.SEG,0x2806),(R.SEG+1,0x2806-16)):
            with self.subTest(seg=seg,off=off), self.assertRaisesRegex(AssertionError,'new far transfer'):
                R.far_ingress('006C',struct.pack('<BHH',0x9a,off,seg),(3,))

    def test_other_file_hash_refused(self):
        with self.assertRaisesRegex(AssertionError,'START.EXE or GAME.OVR hash changed'):
            R.audit(b'not START.EXE',b'not GAME.OVR',C.ROOT)

    def test_unclassified_word_refused(self):
        with self.assertRaisesRegex(AssertionError,'new or changed stored offset'):
            R.stored_words('any new site',struct.pack('<H',0x2958))

    def test_another_resident_row_does_not_use_this_proof(self):
        with self.assertRaisesRegex(AssertionError,'no resident proof'):
            C.never_run(row(id='RES_0464_0000'),[{}])

    def test_exact_closed_offset_set(self):
        with self.assertRaisesRegex(AssertionError,'requires exactly'):
            C.never_run(row(),[{'address':'280A'}])


@unittest.skipUnless(all((C.DOS/f).is_file() for f in ('START.EXE','GAME.OVR')), 'owner DOS files not available')
class Pinned(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        sys.path.insert(0,str(C.ROOT/'tools/overlay'))
        from resident_loader_map import unpack
        from overlay_inventory import find_units, parse_mz
        cls.exe,cls.ovr = ((C.DOS/f).read_bytes() for f in ('START.EXE','GAME.OVR'))
        cls.image = bytes(unpack(cls.exe)[0])
        cls.body = cls.image[R.BASE+R.START:R.BASE+R.END]
        cls.units = {}
        for u in find_units(cls.exe[parse_mz(cls.exe)['header_bytes']:],cls.ovr):
            a = u['ovr_offset']
            cls.units[u['stub_para']] = cls.ovr[a:a+u['code_size']]

    def entries(self):
        decoded = R.body_proof(self.body)
        return [dict(routine=R.ROW,address=f'{p:04x}',bytes=bytes(decoded[p].bytes).hex(),
                     routine_sha256=R.BODY_SHA,proof='guard-values',reason=f'Assumption: {R.ASSUMPTION}.')
                for p in sorted(R.DEAD)]

    def test_changed_body_byte_refused_after_file_pin(self):
        body = bytearray(self.body)
        body[0x2804-R.START] ^= 1
        with self.assertRaisesRegex(AssertionError,'body hash changed'):
            R.body_proof(bytes(body))

    def test_changed_ovr_hash_even_when_start_is_real(self):
        ovr = bytearray(self.ovr)
        ovr[-1] ^= 1
        with self.assertRaisesRegex(AssertionError,'START.EXE or GAME.OVR hash changed'):
            R.audit(self.exe,bytes(ovr),C.ROOT)

    def test_mov_di_literal_repurposed_as_jump_table(self):
        code = bytearray(self.units[0x6c])
        # The named word and its owning MOV remain exactly where they were.
        # Only its use is changed: JMP WORD PTR CS:[DI] instead of passing data.
        code[0x2d6f:0x2d72] = b'\x2e\xff\x25'
        self.assertEqual(R.stored_words('006C',bytes(code)),R.WORDS['006C'])
        self.assertEqual(next(R.decoder().disasm(bytes(code[0x2d6f:0x2d72]),0x2d6f)).mnemonic,'jmp')
        with self.assertRaisesRegex(AssertionError,'not (solely a StrLoad source|decode)'):
            R.explain_words(self.image,bytes(code),self.units[0x77],self.units[0x86])

    def test_exact_pinned_checker_dispatch_without_committed_entry(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(C.never_run(row(),self.entries()),R.DEAD)
        for text in ('35 units','START +1578','START +9A58','U006C +2D6D','CMP +2805','IVT +9E7E',R.ASSUMPTION):
            self.assertIn(text,out.getvalue())

    def test_missing_assumption_refused(self):
        entries = self.entries()
        entries[0]['reason'] = 'Unsatisfiable guard.'
        decoded = R.body_proof(self.body)
        with patch.object(R,'audit',return_value=(decoded,[])), self.assertRaisesRegex(AssertionError,'exact bytes and assumption'):
            C.never_run(row(),entries)


if __name__ == '__main__':
    unittest.main()
