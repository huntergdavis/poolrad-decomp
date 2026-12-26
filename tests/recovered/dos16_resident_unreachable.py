"""Closed proof for RES_0464_2632 only; does not change the overlay walk.

The cut for each dead JMP is CMP/JBE/JMP: every other instruction starts
outside that cut. Direct far and near transfers into the body are checked
at byte positions, not just at decoded starts. Untyped offset words matter
at the cut's instruction starts; the explicit limitation is no calculated
jump target (including computed reads into code/data). Like the overlay
proof this is for intact instructions and ordinary call/interrupt returns,
not damaged or externally supplied return frames.

Run this file with no arguments for the pinned original-file audit.
"""
from hashlib import sha256
import re
import struct
import sys

from dos16_targets import STORE
from dos16_unreachable import JCC, LOOPS, decoder, jumped_to, need, ways_in, walk

ROW = 'RES_0464_2632'
SEG, START, END = 0x0464, 0x2632, 0x2a0d
BASE = SEG * 16
BODY_SHA = 'ee35f98f513d5144e92e55e2afafbe176bba9ab65acc905ea151c19c5a9d713a'
ASSUMPTION = 'no calculated jump target'
DEAD = {0x280a, 0x295a}
CUT = {a - k for a in DEAD for k in (0, 2, 5)}
CUT_BYTES = {p for a in DEAD for p in range(a-6,a+3)}  # excludes the first byte of each XOR, a safe entry
FAR_CALLS = {('006C', a) for a in (0x3518, 0x354e)} | {('03BD', a) for a in (0x198, 0x1be, 0x1e4, 0x20a)}
WORDS = {'START expanded': {(0x1578, 0x280a), (0x2015, 0x2805), (0x9a58, 0x280a)},
         '006C': {(0x2d6d, 0x295a)}, '0077': {(0, 0x2805)}, '0086': {(0x82c, 0x2805)}}
# DOS Int 21h/AH=25h installs; the two other sites restore vectors saved by DOS.
VECTORS = {0x9e7e: (0x08, 0x08ae, 0x13ea), 0xa493: (0x1b, 0x0a40, 0x012d),
           0xaafb: (0x3f, 0x0aa2, 0x02e6), 0xafe5: (0x00, 0x0af8, 0x00df),
           0xafed: (0x23, 0x0af8, 0x00e6), 0xaff5: (0x24, 0x0af8, 0x00ae),
           0xaffd: (0x3f, 0x0af8, 0x00d7)}
RESTORES = {0x9ea6, 0xb0e4}
SET_VECTOR = re.compile(rb'\xb4\x25|\xb8.\x25', re.S)
ZERO_SEGMENT = re.compile(rb'(?:\x33\xc0|\x31\xc0|\x2b\xc0|\x29\xc0|\xb8\0\0|\x33\xdb|\x33\xd2)\x8e[\xc0\xd8\xc3\xdb\xc2\xda]')


def word(code, p):
    return struct.unpack_from('<H', code, p)[0]


def insns(code, first, stop, base=0):
    result = list(decoder().disasm(code[base+first:base+stop], first))
    need(sum(i.size for i in result) == stop - first, 'evidence does not decode', hex(first))
    return result


def body_proof(body):
    need(sha256(body).hexdigest() == BODY_SHA, '2632 body hash changed')
    _, decoded = walk(body, START)  # only for full decode and control-transfer validation, not value reasoning
    for dead in sorted(DEAD):
        z, c, j = dead-7, dead-5, dead-2
        need([(decoded[p].mnemonic, decoded[p].op_str) for p in (z,c,j,dead)] ==
             [('xor','ax, ax'), ('cmp','ax, word ptr [bp - 0x23]'), ('jbe',hex(dead+3)),
              ('jmp',hex({0x280a:0x28d6,0x295a:0x2a07}[dead]))], '2632 guard instructions changed')
        need([ways_in(decoded, p) for p in (c,j,dead)] == [[z],[c],[j]], 'another body edge enters the cut')
    need(not any(i.mnemonic in JCC+LOOPS+('jmp','call') and (int(i.op_str,0)&0xffff) in CUT_BYTES
                 for i in decoded.values()), 'an explicit branch inside the body enters the cut')
    return decoded


def near_ingress(image):
    # Check in physical coordinates as well as the 0464 window, to cover near branches
    # from other resident paragraphs and IP wrapping. Overlay near transfers stay there.
    for code, origin in ((image, BASE), (image[BASE:BASE+0x10000], 0)):
        hits = [(p,t) for p,t in jumped_to(code,origin+START,origin+END) if origin+START <= t < origin+END]
        need(not hits, 'new near transfer into 2632', hits)


def far_ingress(label, code, fixups):
    bindings, incoming = 0, set()
    for site in fixups:
        need(0 <= site <= len(code)-2, 'segment fixup outside source', label, site)
        seg = word(code,site)
        op = code[site-3] if site >= 3 else None
        if seg == SEG:
            bindings += 1
            need(op == 0x9a, 'new non-call use of segment 0464', label, site)
        if site >= 2:
            off = word(code,site-2)
            if BASE+START <= seg*16+off < BASE+END:
                need(seg == SEG and off == START and op == 0x9a and (label,site-3) in FAR_CALLS,
                     'new far transfer or relocated stored pointer into 2632', label, site, seg, off)
                incoming.add((label,site-3))
    return bindings, incoming


def stored_words(label, code):
    hits = {(m.start(),v) for v in CUT
            for m in re.finditer(rb'(?='+re.escape(v.to_bytes(2,'little'))+rb')',code)}
    need(hits == WORDS.get(label,set()), 'new or changed stored offset into the cut', label, sorted(hits))
    for m in STORE.finditer(code):
        off,seg,low,high = (int.from_bytes(g,'little') for g in m.groups())
        need(high != low+2 or not BASE+START <= seg*16+off < BASE+END,
             'stored split far pointer into 2632', label, m.start())
    # Any PUSH imm16 that could name an operand byte in the cut is refused too.
    # PUSH imm8 sign-extends and cannot name anything in the cut.
    need(not any(code[p] == 0x68 and word(code,p+1) in CUT_BYTES for p in range(len(code)-2)),
         'a pushed offset names the cut', label)
    return hits


def vector_sites(label, code):
    sites = {m.start() for m in re.finditer(rb'\xcd\x21',code) if SET_VECTOR.search(code,max(0,m.start()-24),m.start())}
    zero = {m.end() for m in ZERO_SEGMENT.finditer(code)}
    if label == 'START expanded':
        need(sites == set(VECTORS) | RESTORES and zero == {0xa339}, 'vector install/read sites changed', sites,zero)
        for a,(num,seg,off) in VECTORS.items():
            need(code[a-3] == 0xb8 and word(code,a-2) == 0x2500+num, 'vector number changed', a)
            dx = a - (8 if a == 0xaafb else 6)
            need(code[dx] == 0xba and word(code,dx+1) == off and not BASE+START <= 16*seg+off < BASE+END,
                 'vector target changed', a)
        need(word(code,0x9e74) == 0x08ae and code[0xa48b:0xa48d] == code[0xaaf6:0xaaf8] ==
             code[0xafdd:0xafdf] == b'\x0e\x1f', 'vector segment setup changed')
        for a,b,expected in ((0x9ecb,0x9ecc,[('push','ax')]),(0x9f47,0x9f4d,[('pop','ax'),('ljmp','cs:[0x1378]')]),
                             (0x9f55,0x9f57,[('pop','ax'),('iret','')]),(0xa52d,0xa52e,[('push','ax')]),
                             (0xa541,0xa543,[('pop','ax'),('iret','')])):
            need([(i.mnemonic,i.op_str) for i in insns(code,a,b)] == expected, 'asynchronous handler AX/frame path changed', a)
    else:
        need(not sites and not zero, 'new overlay vector/IVT site', label,sites,zero)


def strload_consumer(image, code, at, target):
    seq = insns(code,at,at+10)
    dest = hex(target) if target else '0'
    need([(i.mnemonic,i.op_str) for i in seq] == [('mov',f'di, {dest}'),('push','cs'),('push','di'),
         ('lcall','0xaf8, 0xb0b')], 'stored word is not solely a StrLoad source setup', hex(at))
    n = code[target]
    need(target+n < len(code) and all(0x20 <= x <= 0x7e for x in code[target+1:target+1+n]),
         'the source is not a length-prefixed literal', hex(target))
    leaf = insns(image,0xb0b,0xb25,0xaf80)
    need([(i.mnemonic,i.op_str) for i in leaf if i.mnemonic in ('les','lds','retf')] ==
         [('les','di, ptr ss:[bx + 8]'),('lds','si, ptr ss:[bx + 4]'),('retf','4')] and
         any(i.mnemonic == 'rep movsb' for i in leaf) and not any(i.mnemonic.startswith(('j','call','lcall')) for i in leaf),
         'StrLoad no longer consumes the literal and overwrites DI')
    return n


def explain_words(image, u6c, u77, u86):
    resident = image[0x0ba0:]
    need(strload_consumer(image,resident,0xb5e,0x09d8) == 10 and
         insns(image,0x1566,0x1569)[0].mnemonic == 'retf' and image[0x1583] == 0x55,
         'START +1578 literal boundaries changed')
    need(strload_consumer(image,u6c,0x2d6c,0x295a) > 0, 'U006C literal changed')
    need([(i.mnemonic,i.op_str) for i in insns(u6c,0x1e6,0x1f0)] ==
         [('mov','byte ptr [0x6ea], 1'),('mov','byte ptr [0x73e], 1')], 'U006C unrelocated alias-shaped bytes changed')
    # The prior LEA and SS:DI pushes supply StrLoad's destination. StrLoad consumes
    # the separate CS:DI source and replaces DI before reading the literal.
    need([(i.mnemonic,i.op_str) for i in insns(u6c,0x2d67,0x2d6c)] ==
         [('lea','di, [bp - 0x2f]'),('push','ss'),('push','di')], 'U006C string destination changed')
    tail = insns(u6c,0x2d76,0x2d8b)
    need(tail[0].op_str == '0x709, 0x626' and any(i.address==0x2d88 and i.mnemonic=='les' and
         i.op_str=='di, ptr [bp - 0x21]' for i in tail), 'U006C DI continuation changed')
    # This is the driver's data stream, not the x86 dispatch table at 0221. Its
    # index-39 row-0 cursor points just before the suspect word. The driver has
    # a stream return at +0F77; its handler reloads the data cursor, not IP.
    driver = image[0x8ae0:]
    need(word(driver,0x55f+8*39) == 0xf73 and word(driver,0x68b) == 0xf8f and
         sha256(driver[0xf73:0xf7b]).hexdigest() == 'ef113937dc6f6aeb5ebcc3c4c522c6d27a7bcd0ef922985469224ce842e00c3b' and
         word(driver,0x221+2*(driver[0xf77]-0xfa)) == 0x16ac, '08AE stream-data owner changed')
    need([(i.mnemonic,i.op_str) for i in insns(driver,0x16ac,0x16b3)] ==
         [('mov','di, word ptr [0x207]'),('jmp','0x1618')], '08AE stream return no longer reloads the data cursor')
    # These three adjacent byte pairs spell the first CMP offset, not a pointer.
    need([(i.mnemonic,i.op_str) for i in insns(image,0x2015,0x201b)] ==
         [('add','ax, 0x2328'),('mov','word ptr [bp - 2], ax')], 'START +2015 arithmetic owner changed')
    need(strload_consumer(image,u77,0xb3,0) == 5, 'U0077 +0000 literal owner changed')
    need([(i.mnemonic,i.op_str) for i in insns(u86,0x82c,0x832)] ==
         [('add','ax, 0x28'),('mov','word ptr [bp - 4], ax')], 'U0086 +082C arithmetic owner changed')
    return [
        'START +1578: 0A 28 = 280A, literal 00BA:09D8 length and first character; +16FE/+1703 pass it to StrLoad.',
        'START +9A58: 0A 28 = 280A, 08AE:0F78 driver stream-data region; table slot 0697 -> 0F73, stream return at 0F77, neighboring stream at 0F8F. The x86 dispatch table is 08AE:0221, not here.',
        'U006C +2D6D: 5A 29 = 295A, MOV DI,imm16 (BF 5A 29) at +2D6C; +2D6F/+2D70 pass CS:DI to StrLoad as data, not a control target. StrLoad loads the source into SI, overwrites DI with the SS:BP-2Fh destination, and RETF 4 returns normally. +2D88 reloads DI before its next caller-side read.',
        'Additional 05 28 matches for CMP +2805 (not transfers): START +2015 ADD AX,2328h; U0077 +0000 literal length+character used by StrLoad at +00B8; U0086 +082C ADD AX,28h. Both ADD results go to BP-relative numeric locals.',
    ]


def audit(exe, ovr, root):
    sys.path.insert(0,str(root/'tools/overlay'))
    from overlay_inventory import find_units, parse_mz
    from resident_loader_map import OVR_SHA256, START_SHA256, relocations, unpack
    need(sha256(exe).hexdigest() == START_SHA256 and sha256(ovr).hexdigest() == OVR_SHA256,
         '2632 START.EXE or GAME.OVR hash changed')
    image = bytes(unpack(exe)[0]); rel, _ = relocations(exe,image)
    decoded = body_proof(image[BASE+START:BASE+END])
    near_ingress(image)
    units = find_units(exe[parse_mz(exe)['header_bytes']:],ovr)
    known = {u['memory_segment'] for u in units}
    headers = {a//16 for a in range(0,len(image)-32,16) if image[a:a+4] == b'\xcd\x3f\0\0'}
    need(len(units)==34 and headers-known=={0x16} and known <= headers, 'overlay census changed')
    off,size,fix,count = struct.unpack_from('<IHHH',image,0x164)
    stubpos = range(0x180,0x180+5*count,5)
    need(all(image[a:a+2]==b'\xcd\x3f' for a in stubpos), 'expanded U0016 stub census changed')
    units.append(dict(stub_para=0x16,ovr_offset=off,code_size=size,entries=[word(image,a+2) for a in stubpos],
                      fixups=[a for a, in struct.iter_unpack('<H',ovr[off+size:off+size+fix])]))
    need((len(rel),sum(len(u['fixups']) for u in units),sum(len(u['entries']) for u in units)) == (561,4228,406),
         'resident relocations, overlay fixups or stub counts changed')
    lines = [f'{ROW}: pinned START.EXE {START_SHA256}; GAME.OVR {OVR_SHA256}; body {BODY_SHA}',
             'Ingress: 35 units, 4228 fixups, 561 expanded relocations, 406 overlay stubs; no resident near transfer into body.']
    seen, owner_units, overlays = set(), {}, 0
    for label, code, fixups in [('START expanded',image,rel)] + [
            (f"{u['stub_para']:04X}",ovr[u['ovr_offset']:u['ovr_offset']+u['code_size']],u['fixups']) for u in units]:
        bindings, incoming = far_ingress(label,code,fixups)
        hits = stored_words(label,code)
        vector_sites(label,code)
        if label in ('006C','0077','0086'):
            owner_units[label] = code
        seen |= incoming
        overlays += bindings if label != 'START expanded' else 0
        offsets = ', '.join(f'{p:04X}->{v:04X}' for p,v in sorted(hits)) or '-'
        calls = ', '.join(f'{p:04X}->0464:2632' for _,p in sorted(incoming)) or '-'
        lines.append(f'{label}: {len(code)} bytes, {len(fixups)} reloc/fixups; 0464 calls {bindings}; incoming {calls}; cut words {offsets}')
    need(seen==FAR_CALLS and overlays==110 and far_ingress('START expanded',image,rel)[0]==20, 'far call census changed')
    # All bytes, including packed/overlay padding, for exact unrelocated far pairs.
    for label, code, expected in [('packed START',exe,set()),('expanded START',image,set()),('whole OVR',ovr,FAR_CALLS)]:
        at = {m.start()-2 for m in re.finditer(rb'(?=\x64\x04)',code) if m.start()>=2 and START <= word(code,m.start()-2) < END}
        expect = {u['ovr_offset']+p+1 for u in units for name,p in expected if name==f"{u['stub_para']:04X}"}
        need(at==expect, 'unclassified literal far pointer into 2632', label, sorted(at))
        lines.append(f'{label}: exact raw 0464 far pair sites: ' + (' '.join(f'{p:05X}' for p in sorted(at)) or '-'))
        direct = {(p,seg,off) for p in range(len(code)-4) if code[p] in (0x9a,0xea)
                  for off,seg in (struct.unpack_from('<HH',code,p+1),) if BASE+START <= seg*16+off < BASE+END}
        alias = {(0x19b67,0x06c6,0x0106)} if label == 'whole OVR' else set()
        need(direct=={(p-1,SEG,START) for p in expect}|alias, 'new raw far/physical-alias transfer', label, sorted(direct))
    lines.append('OVR +19B67 (006C:+01E8): an unrelocated physical-alias JMP shape, made by two decoded MOV instructions; not a transfer.')
    lines.extend(explain_words(image,*(owner_units[n] for n in ('006C','0077','0086'))))
    lines.extend(f'IVT +{a:04X}: vector {n:02X} -> {s:04X}:{o:04X}' for a,(n,s,o) in sorted(VECTORS.items()))
    lines.append('IVT +9EA6/+B0E4 restore DOS vectors; +A339 reads through segment zero, not an install.')
    lines.append('Timer 08h and CRT 1Bh save/restore AX on return; normal IRET restores flags (including the chained BIOS handler).')
    lines.append(f'Assumption: {ASSUMPTION}. No unclassified stored offset to either CMP, JBE or JMP; all matching words are explained above.')
    lines.extend(f'{ROW} +{p:04X} can never run under this assumption: XOR AX,AX; CMP AX,[BP-23h]; JBE is always taken.' for p in sorted(DEAD))
    return decoded, lines


def prove(row, entries, dos, root):
    need((row['id'],row.get('segment'),row['start'],row['end'],row['sha256']) ==
         (ROW,SEG,START,END,BODY_SHA), 'no resident proof for this row/body')
    need({int(e['address'],16) for e in entries} == DEAD and len(entries)==len(DEAD), '2632 requires exactly +280A and +295A')
    decoded, lines = audit((dos/'START.EXE').read_bytes(),(dos/'GAME.OVR').read_bytes(),root)
    for e in entries:
        p = int(e['address'],16)
        need(e['routine']==ROW and e['routine_sha256']==BODY_SHA and bytes(decoded[p].bytes).hex()==e['bytes'] and
             f'Assumption: {ASSUMPTION}.' in e['reason'], '2632 entry does not name the exact bytes and assumption', e)
    return DEAD.copy(), lines


if __name__ == '__main__':
    from check_dos16_handlers import DOS, ROOT
    _, report = audit((DOS/'START.EXE').read_bytes(),(DOS/'GAME.OVR').read_bytes(),ROOT)
    print('\n'.join(report))
