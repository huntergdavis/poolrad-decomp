"""Check every premise of the closed 1EF8 proof; never install a list entry."""
import contextlib
from hashlib import sha256
import io
from pathlib import Path
import struct
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import check_dos16_handlers as C
import dos16_1ef8_unreachable as P
import dos16_unreachable as U


def row():
    return dict(id=P.ROW,unit=P.UNIT,start=P.START,end=P.END,sha256=P.BODY_SHA)


def graph():
    # Only these edges of the exact cut can lead to the final test. Non-cut
    # successors are retained so this negative exercises exits, too.
    return {0x21e2:(0x21e6,),0x21e6:(0x21ec,),0x21ec:(0x21fa,0x21ee),0x21ee:(0x21f2,),
            0x21f2:(0x21f8,),0x21f8:(0x2204,0x21fa),0x21fa:(0x21fe,),0x21fe:(0x2204,0x2200),
            0x2200:(0x2204,),0x2204:(0x2207,),0x2207:(0x2209,),0x2209:(0x220b,),0x220b:(0x220e,),
            0x220e:(0x2212,),0x2212:(0x2216,),0x2216:(0x2218,),0x2218:(0x2258,0x221a),
            0x2258:(0x225a,),0x225a:(0x225f,0x225c),0x225f:(0x2262,),0x2262:(0x2264,),
            0x2264:(0x2276,0x2266),0x2276:(0x2278,),0x2278:(0x22a9,0x227a),0x22a9:(0x22ab,),
            0x22ab:(0x22bd,0x22ad),0x22bd:(0x22bf,),0x22bf:(0x2322,0x22c1),0x22c1:(0x22c5,),
            0x22c5:(0x22cb,),0x22cb:(0x22f4,0x22cd)}


class Assumptions(unittest.TestCase):
    def test_pinned_layout_and_alias_layout(self):
        self.assertEqual(P.layout(0x0c7c,0x14f2),(0x11199,0x14f20))
        # SS:BP-043A at BP=4E10 now names DS:49D6.
        with self.assertRaisesRegex(AssertionError,'layout allows'):
            P.layout(0x0c7c,0x0c7c)

    def test_a_change_between_the_reads_makes_the_block_reachable(self):
        g=graph()
        self.assertEqual(P.evaluate(g,g)[P.DEAD],0)
        self.assertGreater(P.evaluate(g,g,asynchronous_write=True)[P.DEAD],0)

    def test_raw_offset_that_names_retf_refused(self):
        with self.assertRaisesRegex(AssertionError,'stored offset names'):
            P.boundary_target_checks(struct.pack('<H',P.PAIR),(),{})

    def test_relative_jump_that_names_retf_refused(self):
        with self.assertRaisesRegex(AssertionError,'near transfer names'):
            P.boundary_target_checks(struct.pack('<Bh',0xe9,P.PAIR-3),(),{})

    def test_fixup_touching_the_boundary_refused(self):
        with self.assertRaisesRegex(AssertionError,'fixup overlaps'):
            P.boundary_target_checks(b'',(P.PAIR,),{})

    def test_cs_indirect_call_or_jump_refused_even_without_literal_target(self):
        for bits in (0x15,0x25):  # CALL/JMP word ptr CS:[DI]
            with self.subTest(bits=bits), self.assertRaisesRegex(AssertionError,'CS-relative indirect'):
                P.boundary_target_checks(bytes((0x2e,0xff,bits)),(),{})

    def test_exact_closed_address_set(self):
        with self.assertRaisesRegex(AssertionError,'authorized 20'):
            C.never_run(row(),[{'address':'0x22f4'}])

    def test_each_missing_named_assumption_refused(self):
        for omit in range(1,4):
            reason=' '.join(f'Assumption {i}: {s}.' for i,s in enumerate(P.ASSUMPTIONS,1) if i!=omit)
            entries=[dict(routine=P.ROW,address=hex(a),bytes='90',routine_sha256=P.BODY_SHA,reason=reason) for a in P.EXCLUDED]
            with self.subTest(omit=omit), self.assertRaisesRegex(AssertionError,'all three assumptions'):
                C.never_run(row(),entries)


    def test_one_wrong_entry_instruction_byte_refused(self):
        # The media audit is tested separately; let only entry bytes disagree.
        decoded = {a: SimpleNamespace(bytes=b'\x90') for a in P.EXCLUDED}
        reason = ' '.join(f'Assumption {i}: {s}.' for i,s in enumerate(P.ASSUMPTIONS,1))
        entries = [dict(routine=P.ROW,address=hex(a),bytes='90',routine_sha256=P.BODY_SHA,reason=reason)
                   for a in sorted(P.EXCLUDED)]
        with patch.object(Path,'read_bytes',return_value=b''), patch.object(P,'audit',return_value=(decoded,[])):
            self.assertEqual(C.never_run(row(),entries),P.EXCLUDED)
            entries[0]['bytes'] = '91'
            with self.assertRaisesRegex(AssertionError,'entry instruction bytes changed'):
                C.never_run(row(),entries)


@unittest.skipUnless(all((C.DOS/f).is_file() for f in ('START.EXE','GAME.OVR')), 'owner DOS files not available')
class Pinned(unittest.TestCase):
    def test_checker_dispatch_with_exact_pinned_addresses_and_assumptions(self):
        data=row(); code=C.program(data)[0]; b=code[P.START:P.END]
        decoded={i.address:i for i in U.decoder().disasm(b,P.START)}
        reason=' '.join(f'Assumption {i}: {s}.' for i,s in enumerate(P.ASSUMPTIONS,1))
        entries=[dict(routine=P.ROW,address=hex(a),bytes=bytes(decoded[a].bytes).hex(),routine_sha256=P.BODY_SHA,
                      proof='guard-values',reason=reason) for a in sorted(P.EXCLUDED)]
        out=io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(C.never_run(data,entries),P.EXCLUDED)
        for marker in ('+11199','+14F20','+25A7/+25A8','Assumption 1','Assumption 2','Assumption 3'):
            self.assertIn(marker,out.getvalue())

    def test_pointer_alias_external_write_and_alternate_entry_run_the_block(self):
        from unicorn import Uc, UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_16
        from unicorn.x86_const import (UC_X86_REG_BP, UC_X86_REG_CS, UC_X86_REG_DS,
                                      UC_X86_REG_EFLAGS, UC_X86_REG_SS)
        code=C.program(row())[0]
        for premise in ('layout','asynchronous write','alternate entry'):
            with self.subTest(premise=premise):
                uc=Uc(UC_ARCH_X86,UC_MODE_16); uc.mem_map(0,1<<20)
                cs,ds,ss,bp=0x2000,0x3000,0x4000,0x8000
                if premise=='layout':
                    ds,bp=ss,0x49d6+0x43a  # +220E aliases the pointer's low byte
                uc.mem_write(16*cs,code)
                for reg,value in ((UC_X86_REG_CS,cs),(UC_X86_REG_DS,ds),(UC_X86_REG_SS,ss),
                                  (UC_X86_REG_BP,bp),(UC_X86_REG_EFLAGS,0x42 if premise=='alternate entry' else 2)):
                    uc.reg_write(reg,value)
                uc.mem_write(16*ds+0x49d6,struct.pack('<HH',0x1000,0x5000))
                uc.mem_write(16*ds+0x49d2,struct.pack('<HH',0x1000,0x6000))
                uc.mem_write(0x611cc,b'\x01\0'); uc.mem_write(0x51582,b'\x01\0')
                uc.mem_write(16*ss+bp-1,b'\x03'); uc.mem_write(16*ss+bp-3,b'\x01')
                seen=[]
                def hook(machine,address,size,_):
                    off=address-16*cs
                    seen.append(off)
                    if premise=='asynchronous write' and off==0x22c5:
                        machine.mem_write(0x51582,b'\0\0')
                    if off in (P.DEAD,0x22cd,0x2322):
                        machine.emu_stop()
                uc.hook_add(UC_HOOK_CODE,hook)
                first=P.LAST if premise=='alternate entry' else P.FIRST
                uc.emu_start(16*cs+first,16*cs+P.END,count=64)
                self.assertEqual(seen[-1],P.DEAD)

    def test_admissible_final_je_path_is_refused_before_edge_removal(self):
        evaluate = P.evaluate
        # Applying the existing countermodel forces a taken path in the evaluator.
        # Layout, bytes, roots and exact whole-row closure are all still pinned.
        with patch.object(P,'evaluate',side_effect=lambda edges,cut: evaluate(edges,cut,asynchronous_write=True)):
            with self.assertRaisesRegex(AssertionError,'some admissible path takes the final JE'):
                self.audit_pinned_files()

    def test_different_exclusion_set_is_refused(self):
        closure = P.closure
        def one_dead_start_still_reached(roots,edges,stop=()):
            reached = closure(roots,edges,stop)
            if not stop and P.DEAD not in edges[P.LAST]:  # only the final whole-row closure
                return reached | {P.DEAD}
            return reached
        with patch.object(P,'closure',side_effect=one_dead_start_still_reached):
            with self.assertRaisesRegex(AssertionError,'exclusion set is not exactly the authorized block'):
                self.audit_pinned_files()

    def audit_pinned_files(self):
        return P.audit((C.DOS/'START.EXE').read_bytes(),(C.DOS/'GAME.OVR').read_bytes(),C.ROOT)

    def test_pinned_word_scan_checks_expanded_image(self):
        C.program(row())  # use the checker's overlay-tool search path
        from resident_loader_map import unpack
        image, *rest = unpack((C.DOS/'START.EXE').read_bytes())
        changed = bytes(image) + P.PAIR.to_bytes(2,'little')
        with patch('resident_loader_map.unpack',return_value=(changed,*rest)):
            with self.assertRaisesRegex(AssertionError,r'pinned file word names \+25A7'):
                self.audit_pinned_files()

    def test_second_cross_boundary_root_refused(self):
        finditer = P.re.finditer
        def duplicate_pair(pattern,code,*args):
            hits = finditer(pattern,code,*args)
            if pattern==b'\xcb\x22':
                return iter([*hits,SimpleNamespace(start=lambda: P.PAIR+1)])
            return hits
        with patch.object(P.re,'finditer',side_effect=duplicate_pair):
            with self.assertRaisesRegex(AssertionError,r'another raw source names \+22CB'):
                self.audit_pinned_files()

    def test_incoming_edge_that_bypasses_cut_start_refused(self):
        code=C.program(row())[0]
        body={i.address:i for i in U.decoder().disasm(code[P.START:P.END],P.START)}
        edges={a:P.next_ips(i,body) for a,i in body.items()}
        edges[P.START] += (0x2204,)
        with self.assertRaisesRegex(AssertionError,'decoded path bypasses the cut start'):
            P.verify_cut(body,edges)

    def test_resident_far_collision_without_fixup_refused(self):
        code,fixups,stubs=C.program(row())
        _,body=U.walk(code[P.START:P.END],P.START)
        missing=P.RESIDENT_COLLISION[0]+3
        self.assertIn(missing,fixups)
        with self.assertRaisesRegex(AssertionError,'outside far offset enters the row'):
            P.decode_outside(code,stubs,set(fixups)-{missing},body)

    def test_additional_store_or_call_refused_even_with_matching_cut_digest(self):
        code=C.program(row())[0]
        # A same-size store, and a direct call outside the row whose fallthrough
        # is still on the cut. Neither changes the cut's address set/edges.
        for off,mutation in ((0x2207,b'\x88\x07'),(0x2204,struct.pack('<Bh',0xe8,0x1000-0x2207))):
            with self.subTest(off=hex(off)):
                mutant=bytearray(code); mutant[off:off+len(mutation)]=mutation
                body={i.address:i for i in U.decoder().disasm(bytes(mutant[P.START:P.END]),P.START)}
                edges={a:P.next_ips(i,body) for a,i in body.items()}
                digest=sha256(b''.join(bytes(body[a].bytes) for a in sorted(graph()))).hexdigest()
                with patch.object(P,'CUT_SHA',digest):
                    with self.assertRaisesRegex(AssertionError,'unexpected store, call or interrupt in the cut'):
                        P.verify_cut(body,edges)

    def test_additional_store_or_call_on_the_cut_refused(self):
        code=C.program(row())[0]
        for off,mutation in ((0x2207,b'\x88\x07'),(0x2204,struct.pack('<Bh',0xe8,P.FIRST-0x2207))):
            with self.subTest(off=off):
                mutant=bytearray(code); mutant[off:off+len(mutation)]=mutation
                body={i.address:i for i in U.decoder().disasm(bytes(mutant[P.START:P.END]),P.START)}
                edges={a:P.next_ips(i,body) for a,i in body.items()}
                with self.assertRaisesRegex(AssertionError,'exact path bytes changed'):
                    P.verify_cut(body,edges)


if __name__=='__main__':
    unittest.main()
