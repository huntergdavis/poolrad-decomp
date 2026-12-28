#!/usr/bin/env python3
"""Generate conservative BP-relative slot and alias evidence for an area.

Static candidates are NOT reachability claims. No exemption from a missing
row, padding, an unresolved subscript, or an unanalyzed call. A direct
scalar read is not a pointer escape. An explicitly passed parent BP is
not the same as the saved frame link at the child's BP+0.
"""
import argparse
import csv
import re
import sys
from collections import defaultdict, deque
from functools import lru_cache
from pathlib import Path

from capstone.x86_const import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

from boundary_liveness import Listings, direct, label


def width(i, op):
    # Capstone gives operand size 2 even for the offset+segment pair.
    return 4 if i.mnemonic in ('les', 'lds') else op.size


def reg(i, op):
    return i.reg_name(op.reg) if op.type == X86_OP_REG else None


def fixed_bp(i, op):
    return (op.type == X86_OP_MEM and i.reg_name(op.mem.base) == 'bp'
            and not op.mem.index and i.reg_name(op.mem.segment) in (None, 'ss'))


def pair_candidates(distance, displacement, scale, size, frame_size):
    """Invert (child BP + scale*byte + disp) for each accessed byte.
    Require a non-wrapping bound stack before using this layout at runtime.
    """
    for index in range(256):
        for j in range(size):
            off = distance - displacement - scale*index - j
            if 1 <= off <= frame_size:
                yield off,index


class Flow:
    """Reachable instructions only. Exclude literal pools after returns."""
    def __init__(self, listings, start):
        self.start = start
        self.ins = {}
        self.call = {}
        self.pred = defaultdict(set)
        self.succ = {}
        self.exits = set()
        self.open = False
        todo = [start[2]]
        while todo:
            ip = todo.pop()
            if ip in self.ins:
                continue
            key = (*start[:2],ip)
            i = listings.insn(key)
            if not i or len(self.ins) >= 4096:
                self.open = True
                break
            self.ins[ip] = i
            m = i.mnemonic
            dest = []
            if m in ('ret', 'retf'):
                self.exits.add((4 if m == 'retf' else 2) + int(i.op_str or '0',0))
            elif m in ('ljmp','iret','hlt','int','int3','into'):
                self.open = True
            else:
                if m in ('call','lcall'):
                    self.call[ip] = listings.resolve(key,i)
                    if not self.call[ip]:
                        self.open = True
                if m.startswith(('j','loop')):
                    if direct(i):
                        dest.append(direct(i)[0])
                    else:
                        self.open = True
                if m != 'jmp':
                    dest.append(ip+i.size)
            self.succ[ip] = dest
            for j in dest:
                self.pred[j].add(ip)
                todo.append(j)
        self.bp = None
        self.size = None
        first = self.ins.get(start[2])
        if not first or (first.mnemonic, first.op_str) != ('push','bp'):
            return
        second = self.ins.get(first.address + first.size)
        if not second or (second.mnemonic,second.op_str) != ('mov','bp, sp'):
            return
        self.bp = second.address + second.size
        sub = self.ins.get(self.bp)
        if not sub:
            return
        self.size = 0
        if sub.mnemonic == 'sub' and sub.op_str.startswith('sp, '):
            if sub.operands[1].type != X86_OP_IMM:
                self.size = None
            else:
                self.size = sub.operands[1].imm

    def chain(self, ip, count):
        seq = []
        for _ in range(count):
            if len(self.pred[ip]) != 1:
                break
            prior, = self.pred[ip]
            i = self.ins[prior]
            if i.address+i.size != ip or len(self.succ[prior]) != 1:
                break
            seq.append(i)
            ip = prior
        return seq[::-1]

    def key(self, ip):
        return label((*self.start[:2],ip))


def post_depth(flow, ip, depth, get):
    """Distance below current BP. RET n and RETF n include different
    return widths. In a PUSH CS; E8 pair, the PUSH is already in depth.
    """
    i = flow.ins[ip]
    m = i.mnemonic
    if i.op_str == 'sp, bp' and m == 'mov':
        return 0
    if depth is None:
        return None
    if m in ('call','lcall'):
        target = flow.call[ip]
        callee = get(target) if target else None
        if not callee or callee.open or len(callee.exits) != 1:
            return None
        removed, = callee.exits
        return depth + (4 if m == 'lcall' else 2) - removed
    if m in ('push','pop'):
        return depth + (2 if m == 'push' else -2) if i.operands[0].size == 2 else None
    if m in ('sub','add') and i.op_str.startswith('sp, ') and i.operands[1].type==X86_OP_IMM:
        return depth + (1 if m=='sub' else -1)*i.operands[1].imm
    if ('sp' in i.op_str or m in ('leave','enter','pushf','popf','pusha','popa')
            or any(p in (0x66,0x67) for p in i.prefix)):
        return None
    return depth


def depths(flow,get):
    if flow.bp is None:
        return {}
    values = {flow.bp:0}
    todo = deque(values)
    while todo:
        ip = todo.popleft()
        if ip not in flow.ins:
            continue
        new = post_depth(flow,ip,values[ip],get)
        if new is not None and not 0 <= new < 65536:
            new = None
        for s in flow.succ[ip]:
            if s not in values:
                values[s] = new
                todo.append(s)
            elif values[s] is not None and values[s] != new:
                values[s] = None
                todo.append(s)
    return values


def parent_parameters(flow, site):
    """Find an explicitly passed BP (including a register copy), not BP
    saved in a prologue. Return BP-relative argument offsets in the child.
    Unknown aliases never certify privacy.
    """
    args = []
    aliases = {'bp'}
    if flow.bp is None:
        return set()
    for i in flow.chain(site,24):
        if i.address < flow.bp:
            continue
        m = i.mnemonic
        ops = i.operands
        if m in ('call','lcall','pop','leave','enter') or i.op_str.startswith('sp,'):
            args.clear()
            aliases = {'bp'}
        elif m == 'push' and ops[0].size==2:
            args.insert(0,reg(i,ops[0]) in aliases)
        elif ops and reg(i,ops[0]) and ops[0].access & 2:
            dest = reg(i,ops[0])
            copied = m=='mov' and reg(i,ops[1]) in aliases
            aliases.discard(dest)
            if copied:
                aliases.add(dest)
    base = 6 if flow.ins[site].mnemonic=='lcall' else 4
    return {base+2*j for j,v in enumerate(args) if v}


def nested_index(flow, ip, slots):
    """Recognize a zero-extended byte doubled and added to a parent
    pointer. Require one straight-line chain; other shapes are unknown.
    """
    i = flow.ins[ip]
    seq = flow.chain(ip,5)
    if len(seq)!=5:
        return
    byte,zero,scale,parent,add = seq
    if not (byte.mnemonic=='mov' and byte.op_str.startswith('al, ')
            and byte.operands[1].size==1 and zero.mnemonic=='xor'
            and zero.op_str=='ah, ah' and scale.mnemonic in ('shl','sal')
            and scale.op_str=='ax, 1' and parent.mnemonic=='mov'
            and fixed_bp(parent,parent.operands[1])
            and parent.operands[1].mem.disp in slots
            and add.mnemonic=='add' and add.op_str==parent.op_str.split(',')[0]+', ax'):
        return
    for op in i.operands:
        if (op.type==X86_OP_MEM and i.reg_name(op.mem.segment)=='ss'
                and op.mem.base==parent.operands[0].reg and not op.mem.index):
            yield op.mem.disp,2,width(i,op)


def escapes(flow):
    """BP addresses, register-to-register aliases and SS:offset pairs.
    A non-canonical use taints the frame, never licenses a hole.
    """
    events = defaultdict(set)
    opaque = set()
    for ip,i in flow.ins.items():
        if ip < flow.bp:
            continue
        m = i.mnemonic
        ops = i.operands
        if m=='lea' and fixed_bp(i,ops[1]):
            origin = -ops[1].mem.disp
            events[origin].add('address@'+flow.key(ip))
            names = {reg(i,ops[0])}
            pos = ip
            high = None
            for _ in range(16):
                if len(flow.succ[pos])!=1:
                    break
                pos, = flow.succ[pos]
                if pos not in flow.ins or len(flow.pred[pos])!=1:
                    break
                j = flow.ins[pos]
                if j.mnemonic=='push' and j.op_str=='ss':
                    high = pos
                elif j.mnemonic=='push' and reg(j,j.operands[0]) in names:
                    if high is not None:
                        events[origin].add('far-push@'+flow.key(pos))
                    break
                elif j.mnemonic=='mov' and reg(j,j.operands[1]) in names and reg(j,j.operands[0]):
                    names.add(reg(j,j.operands[0]))
                else:
                    break
        elif m=='push' and i.op_str=='ss':
            opaque.add('ss-argument')
        elif any(reg(i,o)=='bp' for o in ops) and not (
                (m=='mov' and i.op_str=='sp, bp') or (m=='pop' and i.op_str=='bp')):
            opaque.add('bp-value')
        elif any(o.type==X86_OP_MEM and i.reg_name(o.mem.base)=='bp' and
                 (o.mem.index or not fixed_bp(i,o)) for o in ops):
            opaque.add('variable-bp')
    return events,opaque


def incoming_links(flow):
    """Conservative observations of the caller link, not a whitelist
    of callees. Reading the saved word, or using BP before establishing
    a local one, is different from a matched prologue and POP BP.
    """
    for ip,i in flow.ins.items():
        if flow.bp is None and 'bp' in i.op_str:
            yield 'inherited-bp@'+flow.key(ip)
        for op in i.operands:
            if fixed_bp(i,op) and op.mem.disp < 2 and op.mem.disp+width(i,op)>0:
                yield 'saved-link@'+flow.key(ip)
            if op.type==X86_OP_MEM and i.reg_name(op.mem.base)=='bp' and op.mem.index:
                yield 'indexed-frame@'+flow.key(ip)


def analyze(flow,get):
    if flow.open or flow.size is None or not 0<=flow.size<=65535:
        raise ValueError('no complete owner layout: '+label(flow.start))
    operands = defaultdict(set)
    nested = defaultdict(set)
    addresses,reason = escapes(flow)
    depth = depths(flow,get)
    for ip,i in flow.ins.items():
        if i.mnemonic=='lea':
            continue
        for op in i.operands:
            if fixed_bp(i,op) and op.mem.disp<0:
                for pos in range(-op.mem.disp-width(i,op)+1,-op.mem.disp+1):
                    if not 1<=pos<=flow.size:
                        raise ValueError(('out of frame',flow.key(ip),pos))
                    operands[pos].add(flow.key(ip))
    for site,target in flow.call.items():
        child = get(target)
        reason.update(incoming_links(child))
        if depth.get(site) is None or child.bp is None:
            reason.add('unknown-chain')
            continue
        dist = depth[site]+(4 if flow.ins[site].mnemonic=='lcall' else 2)+2
        for sub,target2 in child.call.items():
            slots = parent_parameters(child,sub)
            if not slots:
                continue
            reason.add('passed-bp@'+child.key(sub))
            if not target2:
                continue
            callee = get(target2)
            for ip in callee.ins:
                for disp,mul,size in nested_index(callee,ip,slots):
                    for pos,index in pair_candidates(dist,disp,mul,size,flow.size):
                        nested[pos].add(f'{flow.key(site)}>{child.key(sub)}>{callee.key(ip)}'
                                        f':depth={dist}:index={index}')
    # A positive private proof in this version is deliberately narrow:
    # a closed, non-escaping leaf with only direct BP and no foreign
    # memory, implicit string/port use or stack tricks. More complex
    # procedures retain every unproved byte, even if never observed.
    if flow.call:
        reason.add('calls-not-closed')
    if addresses:
        reason.add('address-extents')
    for ip,i in flow.ins.items():
        if i.mnemonic not in ('push','pop','mov','sub','cmp','jmp','retf','ret','xor',
                              'add','or','and','test','inc','dec','cbw','cwde','cwd','cdq',
                              'ja','jb','jae','jbe','jl','jge','jg','jle','je','jne'):
            reason.add('other-effects')
        if any(o.type==X86_OP_MEM and not fixed_bp(i,o) for o in i.operands):
            reason.add('other-memory')
        if ip>=flow.bp and i.mnemonic not in ('ret','retf') and (depth.get(ip) is None or
                (i.mnemonic=='push' or (i.mnemonic=='pop' and i.op_str!='bp'))):
            reason.add('stack-effects')
    owner = label(flow.start)
    for pos in range(1,flow.size+1):
        if addresses[pos]:
            state = 'address-taken'
        elif nested[pos]:
            state = 'nested-candidate'
        elif not operands[pos]:
            state = 'unclassified'
        elif reason:
            state = 'protected'
        else:
            state = 'private-leaf'
        yield (owner,flow.size,pos,state,';'.join(sorted(operands[pos])),
               ';'.join(sorted(addresses[pos])),';'.join(sorted(nested[pos])))
    yield (owner,flow.size,0,'frame','', ';'.join(sorted(reason)),'')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('manifest',type=Path)
    args=parser.parse_args()
    listing=Listings()
    area={('U',int(u,16),int(a,16)) for u,a in re.findall(
        r'`OVL_([0-9A-Fa-f]{4})_([0-9A-Fa-f]{4})`',args.manifest.read_text())}
    if not area:
        parser.error('no entries')
    get=lru_cache(None)(lambda start:Flow(listing,start))
    out=csv.writer(sys.stdout,lineterminator='\n')
    out.writerow(('owner','size','bp_minus','status','operands','escape_or_frame_notes','possible_alias'))
    for entry in sorted(area):
        flow=get(entry)
        if flow.call!= {k[2]:v for k,v in listing.calls(entry).items()}:
            raise ValueError('incomplete calls: '+label(entry))
        out.writerows(analyze(flow,get))


if __name__=='__main__':
    main()
