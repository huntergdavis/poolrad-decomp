#!/usr/bin/env python3
"""Conservative 16-bit boundary summaries from hash-checked, local listings.

The three may sets are use-before-def, unknown-before-def and unchanged
on some returning path. A caller continuation is a separate query, not
an assumption that all values not read by the callee are disposable.
No original code or instruction text is emitted in the generated table.
"""
import argparse
import csv
import re
import sys
from collections import defaultdict, deque
from dataclasses import dataclass
from pathlib import Path
from typing import NamedTuple

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone.x86_const import X86_OP_REG, X86_OP_MEM, X86_OP_IMM

from flag_fold_liveness import JCC
from overlay_inventory import find_units, parse_mz, routine_start
from resident_loader_map import overlay_stub_words, relocations, word

ROOT = Path(__file__).resolve().parents[2]
NAMES = 'al ah bl bh cl ch dl dh si di es C P A Z S D O'.split()
BITS = {n: 1 << j for j, n in enumerate(NAMES)}
ALL = (1 << len(NAMES)) - 1
REG = {**BITS, **{c+'x': BITS[c+'l'] | BITS[c+'h'] for c in 'abcd'}}
# These words (and all other flag bits) are always compared, never poisonable.
REG.update(dict.fromkeys(('cs', 'ip', 'ds', 'ss', 'sp', 'bp'), 0))
FLAGS = dict(C=1, P=4, A=16, Z=64, S=128, D=1024, O=2048)


def flags(chars):
    return sum(BITS[c] for c in chars)


def masks(bits):
    """Eligible bits of each CPU word; all unspecified bits are protected."""
    result = {}
    for name in ('ax', 'bx', 'cx', 'dx'):
        result[name] = ((255 if bits & BITS[name[0]+'l'] else 0) |
                        (65280 if bits & BITS[name[0]+'h'] else 0))
    for name in ('si', 'di', 'es'):
        result[name] = 65535 if bits & BITS[name] else 0
    result['flags'] = sum(v for k, v in FLAGS.items() if bits & BITS[k])
    return result


def fmt(bits):
    return '.'.join(n for n in NAMES if bits & BITS[n]) or '-'


class Summary(NamedTuple):
    use: int
    unknown: int
    through: int

    def then(self, other):
        return Summary(self.use | (self.through & other.use),
                       self.unknown | (self.through & other.unknown),
                       self.through & other.through)

    def either(self, other):
        return Summary(*(a | b for a, b in zip(self, other)))


EMPTY = Summary(0, 0, 0)
RETURN = Summary(0, 0, ALL)
UNKNOWN = Summary(0, ALL, ALL)


def effect(i):
    """Read masks include address calculations, even for write-only operands.
    Only unconditional definitions kill. Do not infer kills for undefined
    flags, a variable shift count, or a zero-iteration REP.
    """
    m, ops = i.mnemonic, i.operands
    if any(p in (0x66, 0x67, 0xf0) for p in i.prefix):
        return UNKNOWN
    read = kill = 0
    args = []
    for op in ops:
        if op.type == X86_OP_MEM:
            for r in (op.mem.base, op.mem.index, op.mem.segment):
                if r:
                    name = i.reg_name(r)
                    if name not in REG:
                        return UNKNOWN
                    read |= REG[name]
            args.append(0)
        elif op.type == X86_OP_REG and i.reg_name(op.reg) in REG:
            args.append(REG[i.reg_name(op.reg)])
        elif op.type == X86_OP_IMM:
            args.append(0)
        else:
            return UNKNOWN
    a, b = (args + [0, 0])[:2]
    rep = m.startswith(('rep ', 'repe ', 'repne '))
    op = m.split()[-1]
    if op in ('movsb', 'movsw', 'lodsb', 'lodsw', 'stosb', 'stosw',
              'scasb', 'scasw', 'cmpsb', 'cmpsw'):
        read |= BITS['D']
        acc = REG['al' if op.endswith('b') else 'ax']
        if rep:
            read |= REG['cx']
        if op[:4] in ('lods', 'movs', 'cmps'):
            read |= REG['si']
        if op[:4] in ('stos', 'movs', 'scas', 'cmps'):
            read |= REG['di'] | REG['es']
        if op[:4] in ('stos', 'scas'):
            read |= acc
        if not rep and op.startswith('lods'):
            kill |= acc
        if not rep and op[:4] in ('scas', 'cmps'):
            kill |= flags('CPAZSO')
    elif m in ('mov', 'lea', 'lds', 'les', 'pop'):
        read |= b
        kill |= a
        if m == 'les':
            kill |= REG['es']
    elif m in ('push', 'not'):
        read |= a
    elif m in ('nop', 'jmp', 'call', 'lcall', 'ret', 'retf'):
        pass
    elif m in ('cld', 'std', 'clc', 'stc'):
        kill |= flags('D' if m.endswith('d') else 'C')
    elif m in ('lahf', 'pushf', 'sahf', 'popf'):
        if m == 'lahf':
            read |= flags('SZAPC')
            kill |= REG['ah']
        elif m == 'sahf':
            read |= REG['ah']
            kill |= flags('SZAPC')
        elif m == 'pushf':
            read |= flags(FLAGS)
        else:
            kill |= flags(FLAGS)
    elif i.opcode[0] in (0x98, 0x99):
        # Capstone 5 calls these CWDE/CDQ even in 16-bit mode. No 66 above.
        read |= REG['al' if i.opcode[0] == 0x98 else 'ax']
        kill |= REG['ah' if i.opcode[0] == 0x98 else 'dx']
    elif m in ('mul', 'imul', 'div', 'idiv') and len(args) == 1:
        read |= a | REG['al' if ops[0].size == 1 and 'mul' in m else 'ax']
        if ops[0].size == 2 and 'div' in m:
            read |= REG['dx']
        if 'mul' in m:
            kill |= flags('CO')
            if ops[0].size == 2:
                kill |= REG['dx']
        else:
            return UNKNOWN  # possible divide trap
    elif m in ('shl', 'sal', 'shr', 'sar', 'rol', 'ror', 'rcl', 'rcr', 'xchg'):
        read |= a | b
        if m in ('rcl', 'rcr'):
            read |= flags('C')
    elif m in ('add', 'adc', 'sub', 'sbb', 'cmp', 'neg', 'inc', 'dec',
               'or', 'and', 'xor', 'test'):
        read |= a | b
        if m in ('adc', 'sbb'):
            read |= flags('C')
        if m in ('inc', 'dec'):
            kill |= flags('PAZSO')
        elif m in ('or', 'and', 'xor', 'test'):
            kill |= flags('CPZSO')  # AF is not a portable definite kill
        else:
            kill |= flags('CPAZSO')
    elif m in JCC or m in ('jcxz', 'loop'):
        read |= flags(JCC.get(m, ''))
        if m.startswith('loop') or m == 'jcxz':
            read |= REG['cx']
    else:
        return UNKNOWN
    return Summary(read, 0, ALL & ~kill)


@dataclass(frozen=True)
class Node:
    local: Summary
    successors: tuple = ()
    callee: tuple = None


def solve(roots, lookup):
    """Least fixed point of may-path summaries. Calls compose, branches join.
    Missing/unsupported paths explicitly taint every value that reaches them.
    """
    graph, parents = {}, defaultdict(set)
    pending = list(roots)
    while pending:
        at = pending.pop()
        if at in graph:
            continue
        node = graph[at] = lookup(at)
        for child in node.successors + ((node.callee,) if node.callee else ()):
            parents[child].add(at)
            pending.append(child)
    values = dict.fromkeys(graph, EMPTY)
    queue = deque(graph)
    queued = set(graph)
    while queue:
        at = queue.popleft()
        queued.remove(at)
        node = graph[at]
        after = EMPTY if node.successors else RETURN
        for child in node.successors:
            after = after.either(values[child])
        if node.callee:
            after = values[node.callee].then(after)
        updated = node.local.then(after)
        if updated != values[at]:
            values[at] = updated
            todo = parents[at] - queued
            queued.update(todo)
            queue.extend(todo)
    return values


def decoder():
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    md.detail = True
    return md


def direct(i):
    if i.mnemonic == 'lcall':
        if len(i.operands) == 2 and all(o.type == X86_OP_IMM for o in i.operands):
            return tuple(o.imm & 65535 for o in i.operands)
    elif len(i.operands) == 1 and i.operands[0].type == X86_OP_IMM:
        return (i.operands[0].imm & 65535,)
    return ()


def signed_division(i, key, fetch):
    """Prove the non-trapping path CWD; MOV r16,k; IDIV r16.

    Sign extension makes DX:AX lie in [-32768,32767]. For |k| >= 2 the
    quotient magnitude cannot exceed 16384. Recognize only this forward
    straight-line path. An edge into the MOV or IDIV has no such fact.
    Keep all undefined flags potentially unchanged, not dead.
    """
    if i.size != 1 or i.opcode[0] != 0x99 or i.address > 0xfff9:
        return None
    load = fetch((*key[:2], i.address + 1))
    if not load or load.size != 3 or load.opcode[0] not in (0xb9, 0xbb, 0xbe, 0xbf):
        return None  # CX/BX/SI/DI only: neither half of DX:AX
    divisor = int.from_bytes(load.bytes[1:], 'little', signed=True)
    if abs(divisor) < 2:
        return None
    div = fetch((*key[:2], i.address + 4))
    register = load.opcode[0] - 0xb8
    if not div or bytes(div.bytes) != bytes((0xf7, 0xf8 | register)):
        return None
    operand = REG[load.reg_name(load.operands[0].reg)]
    quotient = Summary(REG['ax'] | REG['dx'] | operand, 0, ALL & ~(REG['ax'] | REG['dx']))
    local = effect(i).then(effect(load)).then(quotient)
    return Node(local, ((*key[:2], i.address + 6),))


def transport(i, key, fetch):
    """Certify a local balanced save only on this straight-line path.

    Accept only register/immediate MOVs and NOPs between an ordinary
    16-bit register PUSH and its matching POP. No memory operand, SP/SS
    access, call, branch, interrupt, I/O or other implicit stack user can
    read, change or expose the saved slot. Other entry paths are analyzed
    independently. A restored value remains available to its successor.
    """
    if (i.mnemonic != 'push' or i.size != 1 or len(i.operands) != 1
            or i.operands[0].type != X86_OP_REG):
        return None
    saved = i.operands[0].reg
    bit = REG.get(i.reg_name(saved))
    if not bit:
        return None
    at = i.address + i.size
    body = RETURN
    for _ in range(16):  # longer saves remain live
        j = fetch((*key[:2], at))
        if not j or at + j.size > 0xffff or any(j.prefix):
            return None
        at += j.size
        if j.mnemonic == 'pop':
            if (j.size != 1 or len(j.operands) != 1 or
                    j.operands[0].type != X86_OP_REG or j.operands[0].reg != saved):
                return None
            restored = Summary(body.use, body.unknown, body.through | bit)
            return Node(restored, ((*key[:2], at),))
        if j.mnemonic == 'nop' and j.size == 1:
            continue
        if j.mnemonic != 'mov' or len(j.operands) != 2:
            return None
        for op in j.operands:
            if op.type == X86_OP_IMM:
                continue
            if op.type != X86_OP_REG or not REG.get(j.reg_name(op.reg)):
                return None
        change = effect(j)
        if change.unknown or change.use & bit:
            return None
        body = body.then(change)
    return None


def node_for(i, key, target, fetch=None):
    if i is None:
        return Node(UNKNOWN)
    if fetch and i.mnemonic == 'push':
        proven = transport(i, key, fetch)
        if proven:
            return proven
    if fetch and i.opcode[0] == 0x99:
        proven = signed_division(i, key, fetch)
        if proven:
            return proven
    local = effect(i)
    if local == UNKNOWN or i.mnemonic in ('ret', 'retf'):
        return Node(local)
    nxt = (*key[:-1], i.address + i.size)
    if i.mnemonic in ('call', 'lcall'):
        return Node(local, (nxt,), target) if target else Node(UNKNOWN)
    if i.mnemonic.startswith(('j', 'loop')):
        if not direct(i):
            return Node(UNKNOWN)
        dest = (*key[:-1], direct(i)[0])
        return Node(local, (dest,) if i.mnemonic == 'jmp' else (dest, nxt))
    return Node(local, (nxt,))


def label(k):
    return f'{k[0]}{k[1]:04X}:{k[2]:04X}' if k else '?'


class Listings:
    def __init__(self):
        sys.path.insert(0, str(ROOT / 'tests/recovered'))
        import check_dos16_handlers as original
        program = original.whole_program()
        self.im = program['resident']
        exe = (original.DOS / 'START.EXE').read_bytes()
        ovr = program['ovr']
        overlay_stub_words(exe, ovr, self.im)
        self.md = decoder()
        self.code, self.fix, self.stubs = {}, {}, {}
        self.reloc = set(relocations(exe, self.im)[0])
        self.units = set()
        for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr):
            unit, seg, start = u['stub_para'], u['memory_segment'], u['ovr_offset']
            self.code[unit] = buf = ovr[start:start + u['code_size']]
            self.fix[unit] = set(u['fixups'])
            self.units.add(seg)
            for n, entry in enumerate(u['entries']):
                slot = 32 + 5*n
                loc = seg*16 + slot
                # Five packed words carry +0800. Require agreement between
                # the normalized prologue address and the expanded operand.
                entry = routine_start(buf, entry)
                if self.im[loc:loc+2] != b'\xcd\x3f' or word(self.im, loc+2) != entry:
                    raise ValueError(f'unverified stub {seg:04X}:{slot:04X}')
                self.stubs[seg, slot] = ('U', unit, entry)
        with (ROOT/'docs/re/overlay_function_ledger.csv').open() as f:
            self.ledger = {('U', int(r['unit'], 0), int(r['offset'], 0)): r for r in csv.DictReader(f)}

    def insn(self, key):
        space, s, ip = key
        if space == 'U':
            buf, pos = self.code[s], ip
        else:
            buf, pos = self.im, s*16 + ip
        if ip < 0 or ip > 65535 or pos >= len(buf):
            return None
        return next(self.md.disasm(buf[pos:pos+15], ip, 1), None)

    def resolve(self, key, i):
        d = direct(i)
        if not d:
            return None
        if len(d) == 1:
            return (*key[:2], d[0])
        space, seg, ip = key
        if space == 'U':
            fixed = ip + i.size - 2 in self.fix[seg]
        else:
            fixed = 16*seg + ip + i.size - 2 in self.reloc
        if not fixed:
            return None
        if d[0] in self.units:
            return self.stubs.get(d)
        if 16*d[0] + d[1] >= len(self.im):
            return None
        return ('R', *d)

    def node(self, key):
        i = self.insn(key)
        t = self.resolve(key, i) if i and i.mnemonic in ('call', 'lcall') else None
        return node_for(i, key, t, self.insn)

    def calls(self, entry):
        """Walk both branch arms but not call edges. No guessed spans or tables."""
        row = self.ledger[entry]
        end = entry[2] + int(row['bound'])
        todo, seen, calls = [entry], set(), {}
        while todo:
            k = todo.pop()
            if k in seen:
                continue
            seen.add(k)
            i = self.insn(k)
            if not i or not entry[2] <= k[2] < k[2]+i.size <= end:
                raise ValueError(f'incomplete area listing: {label(k)}')
            if i.mnemonic in ('call', 'lcall'):
                calls[k] = self.resolve(k, i)
            elif i.mnemonic in ('ret', 'retf'):
                continue
            elif i.mnemonic.startswith(('j', 'loop')):
                if not direct(i):
                    raise ValueError(f'unresolved branch in inventory: {label(k)}')
                todo.append((*k[:2], direct(i)[0]))
                if i.mnemonic == 'jmp':
                    continue
            elif i.mnemonic in ('ljmp', 'iret', 'int', 'hlt'):
                raise ValueError(f'unresolved control flow: {label(k)}')
            todo.append((*k[:2], k[2]+i.size))
        expected = sum(int(row[k]) for k in ('far_runtime','far_overlay','far_resident','near','indirect'))
        if len(calls) != expected:
            raise ValueError((label(entry), len(calls), expected))
        return calls

    def boundaries(self, area):
        sites = {}
        for entry in sorted(area):
            for k, target in self.calls(entry).items():
                sites[k] = 'internal' if target in area else 'out', target
        # Inbound direct far relocations plus near calls in the same unit.
        # Keep even raw candidates (including any not owned by a ledger row).
        for space, s, buf, fixes in [('R', 0, self.im, self.reloc)] + [
                ('U', u, buf, self.fix[u]) for u, buf in self.code.items()]:
            for pos in fixes:
                if pos < 3 or buf[pos-3] != 0x9a:
                    continue
                target = self.stubs.get((word(buf, pos), word(buf, pos-2)))
                if target in area:
                    if space != 'U':
                        raise ValueError('resident caller requires a proven CS for continuation')
                    sites.setdefault((space,s,pos-3), ('in',target))
            if space == 'U' and any(u == s for _,u,_ in area):
                for j in range(len(buf)-2):
                    if buf[j] == 0xe8:
                        target = ('U',s,(j+3+word(buf,j+1)) & 65535)
                        if target in area:
                            sites.setdefault(('U',s,j), ('in',target))
        return sites


def row(kind, site, target, cont, callee, caller, binding):
    # Unknown callers above the continuation remain observable on return.
    live_out = caller.use | caller.unknown | caller.through
    live_in = callee.use | callee.unknown
    # At a scripted boundary even values the real callee overwrites may
    # survive. Require both sides dead for entry poisoning or exemptions.
    return dict(kind=kind, site=label(site), binding=binding, target=label(target),
                continuation=label(cont), read_in=fmt(callee.use),
                unknown_in=fmt(callee.unknown), may_survive=fmt(callee.through),
                read_out=fmt(caller.use), unknown_out=fmt(caller.unknown | caller.through),
                dead_in=fmt(ALL & ~live_in), dead_out=fmt(ALL & ~live_out),
                dead_both=fmt(ALL & ~(live_in | live_out)))


def generate(listings, area):
    sites = listings.boundaries(area)
    roots, edges = set(), []
    for site, (kind, t) in sorted(sites.items()):
        i = listings.insn(site)
        cont = (*site[:2], site[2] + i.size)
        roots.add(cont)
        if t:
            roots.add(t)
        binding = ':'.join(f'{x:04X}' for x in direct(i)) or '?'
        edges.append((kind,site,t,cont,binding))
    values = solve(roots, listings.node)
    for kind,k,t,c,b in edges:
        yield row(kind,k,t,c,values.get(t,UNKNOWN),values[c],b)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('manifest', type=Path, help='area document containing OVL_XXXX_YYYY ids')
    args = p.parse_args()
    area = {('U',int(u,16),int(a,16)) for u,a in re.findall(
        r'`OVL_([0-9A-Fa-f]{4})_([0-9A-Fa-f]{4})`',args.manifest.read_text())}
    if not area:
        p.error('no area entries')
    entries = list(generate(Listings(), area))
    if not entries:
        p.error('no edges')
    writer = csv.DictWriter(sys.stdout, list(entries[0]), lineterminator='\n')
    writer.writeheader()
    writer.writerows(entries)


if __name__ == '__main__':
    main()
