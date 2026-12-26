"""Pinned, single-row certificate for OVL_001C_1EF8; not an overlay walk extension.

The only edge into the proposed block needs menu choice 3 and a zero word.
On the exact cut, zero rewrites 3 to 4; a later nonzero scratch-byte store
cannot make a directly aliased word zero. This argument is conditional on
all three assumptions named in the entry and checked/disclosed below.
"""
from collections import Counter, defaultdict
from hashlib import sha256
from itertools import product
import re
import sys

import dos16_unreachable as U
from dos16_targets import STORE

ROW = 'OVL_001C_1EF8'
UNIT, START, END = 0x1c, 0x1ef8, 0x25a8
BODY_SHA = '60025e0b4f0f53cf3ed94d979275296f247a83ed6958f88cbb98cf5bb41fc4e6'
UNIT_SHA = '56c6135af78c125823c0d8066fcfeefc7cfd1121d752ca398fed5c37fa17182a'
CUT_SHA = '8082f8bddd5b7e289ed59fc7dddfa1ea98eed15c8156109b745a8b3d7e9c2867'
FIRST, REWRITE, LAST, DEAD, PAIR = 0x21e2, 0x2200, 0x22cb, 0x22f4, 0x25a7
EXCLUDED = frozenset((0x22f4,0x22f6,0x22f7,0x22f9,0x22fa,0x22fc,0x22fd,0x22ff,0x2300,0x2302,
                      0x2303,0x2305,0x2306,0x230a,0x230b,0x230c,0x230f,0x2310,0x2311,0x2316))
ASSUMPTIONS = (
    'DS=load+0C7Ch and SS=load+14F2h keep the pointer DS:49D6h outside the stack',
    'no interrupt handler or device writes the word ES:[DI+582h] or its pointer between the two reads',
    'no code reads the cross-boundary pair at CS:25A7h as a target word',
)
# The only main-walk far-offset collision, a relocation-backed resident call, not a U001C stub.
RESIDENT_COLLISION = (0x14f9,0x00ba,0x2199)
CS_INDIRECT = re.compile(rb'\x2e[\x26\x2e\x36\x3e\x64\x65\x66\x67\xf0\xf2\xf3]{0,12}\xff[\x10-\x2f\x50-\x6f\x90-\xaf]')


def layout(ds, ss):
    last_pointer_byte = 16*ds + 0x49d9
    stack_first = 16*ss
    U.need(0 <= last_pointer_byte < stack_first and stack_first + 0xffff < 0x100000,
           'layout allows the stack to alias DS:49D6', hex(last_pointer_byte), hex(stack_first))
    # Common relocation shifts both ranges equally (including A20 wrap), never their separation.
    return last_pointer_byte, stack_first


def closure(roots, edges, stop=()):
    todo, seen = list(roots), set()
    while todo:
        a = todo.pop()
        if a not in seen:
            seen.add(a)
            if a not in stop:
                todo.extend(edges.get(a, ()))
    return seen


def next_ips(i, body):
    a, m, after = i.address, i.mnemonic, i.address+i.size
    if m in U.RETURNS:
        return ()
    if m == 'jmp':
        return (int(i.op_str,0),)
    if m in U.JCC + U.LOOPS:
        return (int(i.op_str,0),after)
    if m == 'call' and int(i.op_str,0) in body:
        return (int(i.op_str,0),after)
    return (after,)


def verify_cut(insns, edges):
    # Preserve all internal entry edges to the slice, not merely the fallthroughs.
    preds=defaultdict(set)
    for p,targets in edges.items():
        for t in targets:
            U.need(t in insns,'row edge leaves the decode',p,t)
            preds[t].add(p)
    cut=closure((FIRST,),edges,(LAST,)) & closure((LAST,),preds,(FIRST,))
    U.need(len(cut)==31 and sha256(b''.join(bytes(insns[a].bytes) for a in sorted(cut))).hexdigest()==CUT_SHA,
           'exact path bytes changed (loads, compares, branches or stores)')
    from capstone import CS_AC_WRITE
    from capstone.x86 import X86_OP_MEM
    stores={a for a in cut for op in insns[a].operands if op.type==X86_OP_MEM and op.access&CS_AC_WRITE}
    U.need(stores=={REWRITE,0x220e} and all(not insns[a].mnemonic.startswith(('call','lcall','int')) for a in cut),
           'unexpected store, call or interrupt in the cut',sorted(stores))
    U.need([(insns[a].mnemonic,insns[a].op_str) for a in (REWRITE,0x220e)]==
           [('mov','byte ptr [bp - 1], 4'),('mov','byte ptr [bp - 0x43a], al')], 'cut store address/width/value changed')
    U.need(all(preds[a]<=cut for a in cut-{FIRST}),'decoded path bypasses the cut start')
    U.need({(p,t) for t in EXCLUDED for p in preds[t]-EXCLUDED}=={(LAST,DEAD)},'another edge enters the block')
    return cut


def evaluate(edges, cut, *, asynchronous_write=False):
    """Finite path proof. The switch is exact-byte-bound by verify_cut().

    Only zero/nonzero matters for each record word, while all 256 menu
    choices matter. The table byte is read arbitrarily, partitioned by
    comparisons with 0 and 1. A directly aliasing nonzero byte store
    cannot clear the record, independent of which byte it hits.
    """
    exits=Counter()
    for root,w,other,choice,table,write_choice_alias,write_scratch_alias in product(
            (FIRST,REWRITE),(False,True),(False,True),range(256),(0,1,2),(False,True),(False,True)):
        z=al=scratch=None
        a=root
        for _ in range(len(cut)+1):
            if a not in cut:
                exits[a]+=1
                break
            out=edges[a]
            if a in (0x21e2,0x21ee,0x2209,0x22c1):
                pass  # the two LES [49D6], LES of the other pointer, MOV DI,AX for the table
            elif a==0x21e6: z=w
            elif a==0x21f2: z=other
            elif a==0x21fa: z=choice==3
            elif a==REWRITE:
                choice=4
                if write_choice_alias: w=False
            elif a in (0x2204,0x225f): al=choice
            elif a==0x2207: z=None  # XOR AH,AH; no branch uses these flags
            elif a==0x220b: al=table
            elif a==0x220e:
                scratch=al
                if write_scratch_alias and scratch: w=False
            elif a==0x2212: al=scratch
            elif a in (0x2216,0x2258,0x2262,0x2276,0x22a9,0x22bd):
                z=al=={0x2216:0,0x2258:1,0x2262:0,0x2276:1,0x22a9:2,0x22bd:3}[a]
            elif a==0x22c5:
                U.need(scratch not in (None,0),'zero scratch store reaches second read')
                z=w or asynchronous_write
            else:
                U.need(a in (0x21ec,0x21f8,0x21fe,0x2218,0x225a,0x2264,0x2278,0x22ab,0x22bf,LAST)
                       and z is not None and len(out)==2,'unestablished compare on cut',a)
                a=out[0] if (a in (0x21ec,0x225a,LAST))==z else out[1]
                continue
            U.need(len(out)==1,'nonbranch instruction has alternate edge',a)
            a,=out
        else:
            U.need(False,'cycle in cut')
    return exits


def decode_outside(code, stubs, fixups, body):
    """Exact-unit outside walk; refuse unsafe successors and unknown indirect transfers."""
    roots={U.routine_start(code,w) for w in stubs}
    U.need(not any(START<=w<END for w in roots|set(stubs)) and not any(
        code[w:w+3]!=U.PROLOGUE and START<=w-0x800<END for w in stubs),'stub enters the row')
    todo=list(roots|{m.start() for m in re.finditer(U.PROLOGUE,code)}|
              {int(i.op_str,0) for i in body.values() if i.mnemonic=='call'})
    todo=[a for a in todo if not START<=a<END]
    cs,found=U.decoder(),{}
    collisions=set()
    while todo:
        a=todo.pop()
        if a in found:
            continue
        U.need(0<=a<len(code) and not START<a<END,'outside overlay edge enters row or leaves unit',a)
        if a==START:
            continue
        i=next(cs.disasm(code[a:a+15],a,1),None)
        U.need(i is not None,'undecoded outside path',a)
        found[a]=i; m=i.mnemonic.split()[-1]
        if m in U.RETURNS:
            continue
        if m in ('lcall','ljmp'):
            U.need(re.fullmatch(r'(?:0x[\da-f]+|\d+), (?:0x[\da-f]+|\d+)',i.op_str),
                   'indirect far transfer outside row',a)
            seg,off=(int(x,0) for x in i.op_str.split(', '))
            if START<off<END:
                U.need((a,seg,off)==RESIDENT_COLLISION and a+3 in fixups and m=='lcall','outside far offset enters the row',a,seg,off)
                collisions.add((a,seg,off))
        elif m.startswith('j') or m in U.LOOPS or m=='call':
            U.need(re.fullmatch(r'0x[\da-f]+|\d+',i.op_str),'indirect near transfer outside row',a)
            todo.append(int(i.op_str,0)&0xffff)
        if m not in ('jmp','ljmp'):
            todo.append(a+i.size)
    U.need(collisions=={RESIDENT_COLLISION},'expected resident far collision changed')
    return found | body


def cross_boundary(code, fixups, decoded, resident):
    """Check both owners and that the unit cannot read this pair as a control target."""
    U.need(decoded[PAIR].mnemonic=='retf' and decoded[PAIR].size==1 and code[PAIR:PAIR+2]==b'\xcb\x22',
           'cross-boundary RETF or literal length changed')
    end=PAIR+2+code[PAIR+1]
    U.need(end==0x25cb and code[end:end+3]==U.PROLOGUE and all(32<=b<=126 for b in code[PAIR+2:end]),
           'cross-boundary literal extent changed')
    U.need([(decoded[a].mnemonic,decoded[a].op_str) for a in (0x261a,0x261d,0x261e,0x261f)] ==
           [('mov','di, 0x25a8'),('push','cs'),('push','di'),('lcall','0xaf8, 0xb0b')], 'literal consumer changed')
    U.need(sha256(resident[0xba8b:0xbaa5]).hexdigest()==STRLOAD_SHA,'literal consumer no longer pinned to the forward copier')
    boundary_target_checks(code,fixups,decoded)


def boundary_target_checks(code,fixups,decoded):
    # Scan all byte positions, including dead code. A naked word is enough to refuse.
    U.need(PAIR.to_bytes(2,'little') not in code,'stored offset names +25A7')
    U.need(not any(t==PAIR for _,t in U.jumped_to(code,0,0)), 'near transfer names +25A7')
    U.need(not {PAIR-1,PAIR,PAIR+1}&set(fixups),'segment fixup overlaps +25A7/+25A8')
    U.need(not CS_INDIRECT.search(code),'CS-relative indirect CALL/JMP encoding in U001C')
    from capstone.x86 import X86_OP_MEM,X86_REG_CS
    for a,i in decoded.items():
        for op in i.operands:
            if op.type==X86_OP_MEM and op.mem.segment==X86_REG_CS:
                U.need(not (op.mem.base or op.mem.index or op.mem.disp in (PAIR-1,PAIR,PAIR+1)),
                       'decoded CS reference may read +25A7',a)
        U.need(not (i.mnemonic in ('lcall','ljmp') and i.op_str.endswith(f', {PAIR:#x}')),
               'decoded far transfer names +25A7',a)
        U.need(not (i.mnemonic=='mov' and i.op_str.endswith(', cs')), 'decoded instruction copies the code segment',a)
        if i.mnemonic=='push' and i.op_str=='cs':
            after=decoded.get(a+i.size)
            U.need(after is not None and (after.mnemonic=='call' or (after.mnemonic,after.op_str)==('push','di')),
                   'unclassified use of a pushed code segment',a)


# Only a digest of the runtime instructions is stored, not any game data.
STRLOAD_SHA='4681f1935f55d71f05afab0b13fff0505aa17e9a04fb372ff559ef28ed88058f'


def audit(exe,ovr,root):
    sys.path.insert(0,str(root/'tools/overlay'))
    from overlay_inventory import find_units,parse_mz
    from resident_loader_map import OVR_SHA256,START_SHA256,unpack
    U.need(sha256(exe).hexdigest()==START_SHA256 and sha256(ovr).hexdigest()==OVR_SHA256,'1EF8 original file hash changed')
    resident=bytes(unpack(exe)[0]); units=find_units(exe[parse_mz(exe)['header_bytes']:],ovr)
    unit,= (u for u in units if u['stub_para']==UNIT)
    at=unit['ovr_offset']; code=ovr[at:at+unit['code_size']]; fixups=unit['fixups']; stubs=unit['entries']
    U.need(sha256(code).hexdigest()==UNIT_SHA and sha256(code[START:END]).hexdigest()==BODY_SHA,'1EF8 unit/body hash changed')
    stub_base=16*unit['memory_segment']+0x20
    for i,w in enumerate(stubs):
        p=stub_base+5*i
        U.need(resident[p:p+2]==b'\xcd\x3f' and int.from_bytes(resident[p+2:p+4],'little')==w,
               'packed stub differs from live expanded U001C stub',i)
    _,seg,off=RESIDENT_COLLISION; destination=16*seg+off
    U.need(destination<len(resident)-1 and resident[destination:destination+2]!=b'\xcd\x3f',
           'certified resident collision points to an overlay stub')
    for label,blob in [('START packed',exe),('START expanded',resident),('GAME.OVR',ovr)]:
        U.need(PAIR.to_bytes(2,'little') not in blob,'pinned file word names +25A7',label)
        for m in STORE.finditer(blob):
            U.need(int.from_bytes(m[1],'little')!=PAIR,'stored address names +25A7',label,m.start())
    _,body=U.walk(code[START:END],START)
    edges={a:next_ips(i,body) for a,i in body.items()}
    cut=verify_cut(body,edges)
    decoded=decode_outside(code,stubs,fixups,body)
    cross_boundary(code,fixups,decoded,resident)
    ptr_end,stack=layout(0x0c7c,0x14f2)
    # The only raw name for LAST is the verified opcode/literal pair. Retain
    # every other ordinary root; REWRITE is checked as an independent entry.
    U.need([m.start() for m in re.finditer(b'\xcb\x22',code)]==[PAIR] and
           not any(t==LAST for _,t in U.jumped_to(code,START,END)),'another raw source names +22CB')
    held=set(U.words_inside(code,START,END,body))
    U.need(len(held)==29 and held&(cut|EXCLUDED)=={REWRITE,LAST},'ordinary ingress census changed',sorted(held))
    U.need(not evaluate(edges,cut)[DEAD],'some admissible path takes the final JE')
    edges[LAST]=tuple(p for p in edges[LAST] if p!=DEAD)
    U.need(set(body)-closure({START}|(held-{LAST}),edges)==EXCLUDED,'exclusion set is not exactly the authorized block')
    lines=[f'{ROW}: START.EXE {START_SHA256}; GAME.OVR {OVR_SHA256}; U001C {UNIT_SHA}; body {BODY_SHA}.',
           f'{len(cut)} instructions on the cut; {len(held)} ordinary roots; {len(stubs)} matching live expanded stubs.',
           f'DS:49D9 last byte at +{ptr_end:05X}; stack begins at +{stack:05X}.',
           '+2200 stores choice 4 at SS:BP-1; +220E stores AL at SS:BP-043A. If AL is zero the path exits before the second read; nonzero cannot zero an aliased word.',
           '+25A7/+25A8: RETF opcode CB and literal length 22; +261F calls the forward StrLoad reader of the literal. No direct decoded or stored name, fixup overlap, or CS-memory indirect CALL/JMP can use +25A7.',
           '+14F9 far offset collision is the relocated resident 00BA:2199 call, not a unit stub. +2200 is retained as an independent entry.']
    lines.extend(f'Assumption {i}: {assumption}.' for i,assumption in enumerate(ASSUMPTIONS,1))
    lines.append('Proved only under those assumptions: '+' '.join(f'+{a:04X}' for a in sorted(EXCLUDED)))
    return body,lines


def prove(row,entries,dos,root):
    U.need((row['id'],row.get('unit'),row['start'],row['end'],row['sha256'])==(ROW,UNIT,START,END,BODY_SHA),
           'no 1EF8 proof for this row/body')
    U.need({int(e['address'],16) for e in entries}==EXCLUDED and len(entries)==len(EXCLUDED),'1EF8 requires exactly the authorized 20 addresses')
    for e in entries:
        U.need(e['routine']==ROW and e['routine_sha256']==BODY_SHA and
               all(f'Assumption {i}: {s}.' in e['reason'] for i,s in enumerate(ASSUMPTIONS,1)),
               '1EF8 entry does not name original body and all three assumptions',e['address'])
    body,lines=audit((dos/'START.EXE').read_bytes(),(dos/'GAME.OVR').read_bytes(),root)
    for e in entries:
        a=int(e['address'],16)
        U.need(bytes(body[a].bytes).hex()==e['bytes'],'1EF8 entry instruction bytes changed',hex(a))
    return set(EXCLUDED),lines


if __name__=='__main__':
    from check_dos16_handlers import DOS,ROOT
    _,lines=audit((DOS/'START.EXE').read_bytes(),(DOS/'GAME.OVR').read_bytes(),ROOT)
    print('\n'.join(lines))
