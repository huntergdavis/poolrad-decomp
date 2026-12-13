#!/usr/bin/env python3
"""U31 +02EB candidate check over a target row, original far/near calls versus composed C on identical state.

Builds on the registered U31 +0255 checker's world (original image at base 0, U31/U3C2/U3C6 loaded, U3C2 and U3C6
stubs, DS row tables, slot records) and adds U5E and U86 with loaded stubs for every entry. No original bytes are
embedded here.
"""
import argparse
import ctypes
import json
import random
import struct
import subprocess
import tempfile
from hashlib import sha256
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import u31_candidate_check_0255_cpu_audit as Q
from overlay_inventory import find_units, parse_mz

CHECKER_ROWS = ('OVL_0031_02EB',)
ENTRY, END, SP_MIN, SP_MAX = 0x02EB, 0x03E4, 0x00C4, 0xFFF4
BODY_SHA = 'c6410b03d993facb4cc30e6546eac412fdc2626170a39d262380ac69b856df0a'
U5E_CS, U86_CS = 0x7000, 0xB000
STUBS = {0x5E: U5E_CS, 0x86: U86_CS, 0x3C2: Q.U3C2_CS, 0x3C6: Q.U3C6_CS}
Cpu, physical, put16, SIZE, REGISTERS = Q.Cpu, Q.physical, Q.put16, Q.SIZE, Q.REGISTERS
STATUS = {0: 'OK', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'LIMIT'}
# Proven infeasible outcome (VP ruling 2026-12-13: accepted subject to review). In U31 +02EB:
#   +035D CMP BYTE [BP-6],0 / +0361 JBE 03DB   -> the count byte [BP-6] is nonzero past +0361
#   +037B MOV AL,[BP-6] / +037E MOV [BP-8],AL  -> [BP-8] := [BP-6]; no write to [BP-6] or [BP-8] in +0363..+037E
#   +0381 MOV AL,1 / +0383 CMP AL,[BP-8] / +0386 JA 03D7
# so at +0386 the guard compares 1 with a nonzero byte and 1 > [BP-8] cannot hold: (+0386 -> +03D7) is unreachable.
# The checker also asserts on every case that each original arrival at +0386 has [BP-8] >= 1.
INFEASIBLE = {(0x0386, 0x03D7)}
SOURCES = ('overlay_u31_candidate_any_02eb_cpu.c', 'overlay_u31_candidate_check_0255_cpu.c', 'overlay_u3c2_caller_0909.c',
           'overlay_u3c6_table_pair_0000.c', 'overlay_u3c2_record_sort_002e_cpu.c', 'system_runtime_leaves_cpu.c',
           'overlay_u3c2_entry4_057b.c', 'overlay_u3c2_entry5_0422.c', 'overlay_u3c2_line_init_01a0.c',
           'overlay_u3c2_sign_entry1_0000.c', 'overlay_u3c2_entry3_02cc.c', 'resident_00ba_zero_test_23b7_cpu.c',
           'resident_00ba_target_filter_2433_cpu.c', 'overlay_u3c6_slot_getters_cpu.c', 'system_string_move_leaves_cpu.c',
           'overlay_u5e_neighbor_1bf8.c', 'overlay_u3c6_04be_cpu.c', 'overlay_u86_entry3_0729.c',
           'resident_00ba_class_value_26c2_cpu.c')


class Env(ctypes.Structure):
    _fields_ = [('pair_cs', ctypes.c_uint16), ('system_cs', ctypes.c_uint16), ('budget_2433', ctypes.c_size_t),
                ('max_iterations_1bf8', ctypes.c_size_t), ('max_caller_iterations_0255', ctypes.c_size_t),
                ('max_line_iterations_0255', ctypes.c_size_t), ('max_sort_loopbacks_0255', ctypes.c_uint),
                ('max_loopbacks', ctypes.c_size_t)]


class Diag(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int), ('calls', ctypes.c_uint)]


def check(condition, message):
    if not condition:
        raise ValueError(message)


def library(directory):
    so = directory / 'u3102eb.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-shared', '-fPIC',
                    '-I', str(Q.ROOT / 'include'), *[str(Q.ROOT / 'src/recovered' / s) for s in SOURCES], '-o', str(so)],
                   check=True)
    f = ctypes.CDLL(str(so)).pr_u31_candidate_any_02eb_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env), ctypes.POINTER(Diag)]
    f.restype = ctypes.c_int
    return f


def source():
    target, code31, code3c2, code3c6, image = Q.source()
    exe = (Q.ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
    ovr = (Q.ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    units = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    body = code31[ENTRY:END]
    check(sha256(body).hexdigest() == BODY_SHA, 'U31 +02EB body identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins) == 97 and sum(i.size for i in ins) == len(body) and ins[-1].mnemonic == 'retf' and ins[-1].op_str == '8',
          'extent')
    check([(i.address, i.mnemonic, i.op_str) for i in ins if 'call' in i.mnemonic] ==
          [(0x0335, 'lcall', '0x68, 0x61'), (0x034F, 'lcall', '0x96, 0x2f'), (0x0355, 'lcall', '0xba, 0x2433'),
           (0x03C6, 'call', '0x255')], 'calls')
    check(sorted(f for f in units[0x31]['fixups'] if ENTRY <= f < END) == [0x0338, 0x0352, 0x0358], 'fixups')
    whole = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(code31, 0))
    near = [(i.address, whole[k - 1].mnemonic) for k, i in enumerate(whole) if i.mnemonic == 'call' and i.op_str == hex(ENTRY)]
    check(near == [(0x04EB, 'push'), (0x062F, 'push')], f'near callers {near}')
    for para, seg in ((0x5E, 0x68), (0x86, 0x96)):
        check(units[para]['memory_segment'] == seg, f'unit {para:X} stub segment')
    check(units[0x5E]['entries'][(0x61 - 0x20) // 5] == 0x1BF8 and units[0x86]['entries'][(0x2F - 0x20) // 5] == 0x0729,
          'stub entries')
    codes = {p: ovr[units[p]['ovr_offset']:units[p]['ovr_offset'] + units[p]['code_size']] for p in (0x5E, 0x86)}
    decoded = {i.address: i for i in ins}
    cond = {i.address: (i.address + i.size, int(i.op_str, 16)) for i in ins if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}
    return (code31, code3c2, code3c6, image, units, codes), decoded, cond


def build(world, o):
    code31, code3c2, code3c6, image, units, codes = world
    rng = random.Random(o['seed'])
    m, c, _ = Q.build(code31, code3c2, code3c6, image, rng, party=o['party'], row=o['row'], radius=o.get('radius', 100),
                      fields=o.get('fields'), active=o.get('active', 0), sp=o.get('sp', 0xF000), flags=o.get('flags', 0x0602))
    m = bytearray(m)
    for para, code in codes.items():
        at = physical(STUBS[para], 0); m[at:at + len(code)] = code
    for para, seg in STUBS.items():                       # loaded EA stubs for every entry of the four units
        u = units[para]
        for k, entry in enumerate(u['entries']):
            at = physical(u['memory_segment'], 0x20 + 5 * k); m[at:at + 5] = struct.pack('<BHH', 0xEA, entry, seg)
    if 'neighbor' in o:   # the U5E +1BF8 world of its registered checker's fixture, on this world's slot table
        x, y = o['party'][0][0], o['party'][0][1]
        for i in range(1250):
            m[physical(Q.DS, 0x60DB + i)] = 0
        def rec(slot):
            return (m[physical(Q.DS, 0x65B9 + 4 * slot)] | m[physical(Q.DS, 0x65BA + 4 * slot)] << 8,
                    m[physical(Q.DS, 0x65BB + 4 * slot)] | m[physical(Q.DS, 0x65BC + 4 * slot)] << 8)
        for slot, (group, rank, cap) in enumerate(o['neighbor']['slots'], 1):
            off, seg = rec(slot)
            m[physical(seg, off + 0x10E)] = group; m[physical(seg, off + 0x11B)] = rank; m[physical(seg, off + 0x32)] = cap
        shifts = [(m[physical(Q.DS, 0x2736 + i)], m[physical(Q.DS, 0x273F + i)]) for i in range(9)]
        for (dx, dy), who in zip(shifts, o['neighbor'].get('occupants', (0,) * 9)):
            col, row_ = (x + (dx - 256 if dx & 0x80 else dx)) & 255, (y + (dy - 256 if dy & 0x80 else dy)) & 255
            if col <= 49 and row_ <= 24:
                m[physical(Q.DS, 0x60DB + 50 * row_ + col)] = who
        objects = o['neighbor'].get('objects', ())
        m[physical(Q.DS, 0x6715)] = len(objects)
        for i, (slot, dx, dy, kind) in enumerate(objects, 1):
            off, seg = rec(slot)
            put16(m, Q.DS, 0x66D6 + 7 * i, off); put16(m, Q.DS, 0x66D8 + 7 * i, seg)
            m[physical(Q.DS, 0x66DA + 7 * i)] = (x + dx) & 255; m[physical(Q.DS, 0x66DB + 7 * i)] = (y + dy) & 255
            m[physical(seg, off + 0x10C)] = kind
    row = o['row']
    m[physical(Q.DS, 0x3207 + 16 * row)] = o['threshold']
    m[physical(Q.DS, 0x3208 + 16 * row)] = o.get('flag', 0)
    # The far record argument is slot 1's record (DS:65B9 + 4*1), as in the registered 2433 checker's fixture: the
    # resident filter locates the actor through the slot table.
    rec_off = m[physical(Q.DS, 0x65BD)] | m[physical(Q.DS, 0x65BE)] << 8
    rec_seg = m[physical(Q.DS, 0x65BF)] | m[physical(Q.DS, 0x65C0)] << 8
    for k, w in enumerate((Q.RET_IP, Q.RET_CS, o['level'], row, rec_off, rec_seg)):
        put16(m, c.ss, (c.sp + 2 * k) & 0xFFFF, w)
    c.cs, c.ip = Q.CALLER_CS, ENTRY
    return m, c


def run_original(m, c, seen, edges, decoded):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_CS, UC_X86_REG_IP, UC_X86_REG_SS, UC_X86_REG_BP
    raw = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map_ptr(0, SIZE, 7, ctypes.addressof(raw)); uc.mem_map_ptr(SIZE, SIZE, 7, ctypes.addressof(raw))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    st = dict(stop=False, prev=None, calls=0, guard=[])

    def hook(uc, address, size, _):
        cs, ip = uc.reg_read(UC_X86_REG_CS), uc.reg_read(UC_X86_REG_IP) & 0xFFFF
        if (cs, ip) == (Q.RET_CS, Q.RET_IP):
            st['stop'] = True; return uc.emu_stop()
        if cs == Q.CALLER_CS and ENTRY <= ip < END:
            check(ip in decoded, f'fetch outside body {ip:04X}')
            seen.add(ip)
            p = st['prev']
            if p is not None and decoded[p].mnemonic.startswith('j') and decoded[p].mnemonic != 'jmp':
                edges.add((p, ip))
            st['prev'] = ip
            if 'call' in decoded[ip].mnemonic:
                st['calls'] += 1
            if ip == 0x0386:   # the for-loop guard: record [BP-8] (the loop bound) at every arrival
                ss_, bp = uc.reg_read(UC_X86_REG_SS), uc.reg_read(UC_X86_REG_BP)
                st['guard'].append(bytes(uc.mem_read(physical(ss_, (bp - 8) & 0xFFFF), 1))[0])
    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=40000000)
    check(st['stop'], 'original did not return')
    return Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]), bytes(raw), st['calls'], st['guard']


def run_c(f, m, c, budgets=(20000, 1 << 16, 20000, 20000, 1 << 16), loops=1 << 20):
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    cpu, d = Cpu.from_buffer_copy(c), Diag()
    env = Env(Q.U3C6_CS, Q.SYSTEM_CS, budgets[0], budgets[1], budgets[2], budgets[3], budgets[4], loops)
    s = f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(env), ctypes.byref(d))
    return STATUS.get(s), cpu, bytes(ram), d


def cases():
    out = []

    def add(name, **o):
        o.setdefault('party', ((12, 12, 1),)); o.setdefault('row', 0); o.setdefault('threshold', 5); o.setdefault('level', 3)
        out.append((name, dict(seed=len(out), **o)))

    near = ((10, 10, 1), (11, 10, 1), (12, 10, 1), (10, 12, 1))
    add('level-gate-closed', threshold=2, level=3, want=0)                     # [3207+16r] < level: result 0
    add('level-gate-equal', threshold=3, level=3, want=1)                       # gate passes, flag 0: result 1
    add('row-flag-zero', row=1, flag=0, want=1)                                # row != 3 and [3208+16r] == 0: result 1
    add('row3-neighbor', row=3, flag=1, party=near)                            # row 3: U5E +1BF8 first
    add('row3-neighbor-far', row=3, flag=1, party=((30, 30, 1),))
    nb = dict(slots=((1, 6, 20), (1, 3, 20), (2, 1, 20)), objects=((4, 0, 0, 5), (5, 1, 0, 6), (6, 0, 1, 9)))
    trio = ((10, 10, 1), (11, 10, 1), (10, 11, 1), (11, 11, 1), (12, 12, 1), (9, 9, 1))
    add('row3-neighbor-objects', row=3, flag=1, party=trio, neighbor=nb)
    add('row3-neighbor-objects-b', row=3, flag=1, party=trio, neighbor=dict(slots=((2, 6, 20), (1, 3, 20), (2, 1, 20)),
                                                                          objects=((2, 1, 0, 5), (3, 0, 1, 6))))
    for rank, cap in ((3, 20), (7, 20), (8, 20), (20, 20), (3, 0), (3, 1), (3, 255)):
        add(f'row3-occupied-{rank}-{cap}', row=3, flag=1, party=trio,
            neighbor=dict(slots=((1, 6, 20), (1, rank, cap), (2, 1, 20)), occupants=(2,) * 9))
    add('filter-none', row=2, flag=1, party=((40, 40, 1),), fields=[0] * 11, active=0)
    add('filter-opposing-radius0', row=2, flag=1, party=near, fields=[0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0], active=0, radius=0)
    add('filter-opposing', row=2, flag=1, party=near, fields=[0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0], active=0, radius=100)
    add('filter-opposing-mixed', row=4, flag=1, party=near, fields=[1, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0], active=0, radius=6)
    add('filter-same-side', row=4, flag=1, party=near, fields=[0] * 11, active=0)
    opp = [0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0]
    for r in (1, 2, 4, 8):
        add(f'loop-radius{r}-active0', row=2, flag=1, party=near, fields=opp, active=0, radius=r)
        add(f'loop-radius{r}-active1', row=2, flag=1, party=near, fields=opp, active=1, radius=r)
    spread = ((10, 10, 1), (20, 10, 1), (10, 20, 1), (20, 20, 1))
    allopp = [0, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1]   # actor slot 1 nonzero; slots 2-4 zero: opposing, and equal to DL
    add('loop-spread', row=2, flag=1, party=spread, fields=opp, active=1, radius=3)
    for r in (1, 2, 5):
        add(f'loop-clear-radius{r}', row=2, flag=1, party=spread, fields=allopp, active=1, radius=r)
    for flags in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-{flags:04x}', row=2, flag=1, party=near, fields=[0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0], active=0, flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, SP_MAX, 0xF000):
        add(f'sp-{sp:04x}', row=2, flag=1, party=near, fields=[0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0], active=0, sp=sp)
    return out


def differential(f, world, decoded, cond, only=()):
    seen, edges, results, calls, guards = set(), set(), {}, 0, []
    selected = [(n, o) for n, o in cases() if not only or any(t in n for t in only)]
    check(bool(selected), 'empty selection')
    for name, o in selected:
        m, c = build(world, o)
        ucpu, uram, ucalls, guard = run_original(m, c, seen, edges, decoded)
        guards += guard
        status, ccpu, cram, d = run_c(f, m, c)
        check(status == 'OK', f'{name}: C {status} (callee status {d.status}, site {d.site_cs:04X}:{d.site:04X})')
        for n, _ in Cpu._fields_:
            check(getattr(ccpu, n) == getattr(ucpu, n), f'{name}: {n} C {getattr(ccpu, n):04X} original {getattr(ucpu, n):04X}')
        check(cram == uram, f'{name}: RAM differs at {[hex(i) for i, (a, b) in enumerate(zip(cram, uram)) if a != b][:8]}')
        check(d.calls == ucalls and (d.site_cs, d.site) == (0, 0), f'{name}: diagnostic calls {d.calls}/{ucalls}')
        if 'want' in o:   # independent restatement of the gate paths that depend on no callee result
            check(ucpu.ax & 0xFF == o['want'], f'{name}: AL {ucpu.ax & 0xFF} expected {o["want"]}')
        results[name] = dict(al=ucpu.ax & 0xFF, calls=ucalls, count_2433=uram[physical(c.ss, (c.sp - 8) & 0xFFFF)])
        calls += d.calls
    if only:
        return dict(only=only, results=results)
    outcomes = {(a, t) for a, ts in cond.items() for t in ts}
    check(INFEASIBLE <= outcomes and not (edges & INFEASIBLE), 'declared infeasible outcome observed')
    check(guards and min(guards) >= 1, f'+0386 guard state: [BP-8] = 0 at an arrival {guards}')   # standalone assertion
    check(seen == set(decoded), f'missing starts {sorted(set(decoded) - seen)}')
    check(edges == outcomes - INFEASIBLE, f'outcome differences {sorted((outcomes - INFEASIBLE) ^ edges)}')
    m, c = build(world, dict(cases())['filter-opposing'])
    for sp, cs in ((SP_MIN - 1, Q.CALLER_CS), (SP_MAX + 1, Q.CALLER_CS), (0xFFFE, Q.CALLER_CS), (0xF000, 0xA000), (0xF000, 0x9800)):
        bad = Cpu.from_buffer_copy(c); bad.sp, bad.cs = sp, cs
        s, cpu, ram, _ = run_c(f, m, bad)
        check(s == 'ARGUMENT' and bytes(cpu) == bytes(bad) and ram == bytes(m), 'atomic refusal')
    s, cpu, ram, d = run_c(f, m, c, budgets=(1, 1 << 16, 20000, 20000, 1 << 16))
    check(s == 'CALLEE' and (d.site_cs, d.site) == (Q.CALLER_CS, 0x035A), f'2433 budget probe {s} {d.site:04X}')
    return dict(cases=len(selected), starts=f'{len(seen)}/{len(decoded)}',
                outcomes=f'{len(edges)}/{len(outcomes) - len(INFEASIBLE)}, plus {len(INFEASIBLE)} proven infeasible',
                infeasible_guard=dict(edge='+0386->+03D7', arrivals=len(guards), min_bp_minus_8=min(guards)),
                calls_composed=calls, atomic_refusals='5/5', callee_probes=1, cpu_words=14, ram_bytes=SIZE, flag_masks=0,
                results=results)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--compile-only', action='store_true')
    p.add_argument('--unicorn', action='store_true')
    p.add_argument('--output', type=Path)
    p.add_argument('--only', nargs='+', default=[])
    a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u31-02eb-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK')
            return
        world, decoded, cond = source()
        report = dict(target=dict(entry=ENTRY, end=END, sha256=BODY_SHA, instructions=len(decoded)))
        if a.unicorn:
            report['unicorn'] = differential(f, world, decoded, cond, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
