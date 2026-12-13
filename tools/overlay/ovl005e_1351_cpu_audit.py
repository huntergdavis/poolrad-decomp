#!/usr/bin/env python3
"""U5E +1351 slot minimum after RES_00BA:2433, original far call versus composed C on identical state.

Reuses the registered RES_00BA:2433 checker's fixture (U3C2 world, loaded resident 2433, U3C6 pair, slot records) and
adds the U5E body, its frame and the record fields it reads. No original bytes are embedded here.
"""
import argparse
import ctypes as C
import json
import random
import subprocess
import tempfile
from hashlib import sha256
from importlib import import_module
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import res00ba_target_filter_2433_cpu_audit as T

CHECKER_ROWS = ('OVL_005E_1351',)
ENTRY, END, SP_MIN, SP_MAX = 0x1351, 0x1406, 0x00C6, 0xFFF4
BODY_SHA = 'a429b659304ffbbdd4d95d2a31127f0c1ae6ce408dcffd93d406b0a7ce68d210'
SEG5E, OUT, TARGETS, RET_IP = 0x0800, (0x0100, 0x7800), 0x7400, 0x9000
SOURCES = T.SOURCES + ('overlay_u5e_slot_minimum_1351_cpu.c',)
STATUS = {0: 'OK', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'LIMIT'}
Cpu, physical, put, SIZE, NAMES, REGS = T.Cpu, T.physical, T.put, T.SIZE, T.NAMES, T.REGS


class Env(C.Structure):
    _fields_ = [('pair_cs', C.c_uint16), ('budget_2433', C.c_size_t), ('max_loopbacks', C.c_size_t)]


class Diag(C.Structure):
    _fields_ = [('site_cs', C.c_uint16), ('site', C.c_uint16), ('status', C.c_int), ('calls', C.c_uint)]


def check(condition, message):
    if not condition:
        raise ValueError(message)


def library(directory):
    so = directory / 'u5e1351.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-shared', '-fPIC',
                    '-I', str(T.ROOT / 'include'), *[str(T.ROOT / 'src/recovered' / s) for s in SOURCES], '-o', str(so)],
                   check=True)
    f = C.CDLL(str(so)).pr_u5e_slot_minimum_1351_cpu
    f.argtypes = [C.POINTER(C.c_uint8), C.c_size_t, C.POINTER(Cpu), C.POINTER(Env), C.POINTER(Diag)]
    f.restype = C.c_int
    return f


def source(fixture_module):
    inputs = T.load_original(fixture_module)
    image, ovr, original, units, bodies, decoded = inputs
    u = units[0x5E]
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code[ENTRY:END]
    check(sha256(body).hexdigest() == BODY_SHA, 'U5E +1351 body identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins) == 62 and sum(i.size for i in ins) == len(body) and ins[-1].mnemonic == 'retf' and ins[-1].op_str == '8',
          'extent')
    check([(i.address, i.op_str) for i in ins if 'call' in i.mnemonic] == [(0x1370, '0xba, 0x2433')], 'far call')
    check(sorted(f for f in u['fixups'] if ENTRY <= f < END) == [0x1373], 'fixups')
    check(u['entries'][10] == ENTRY, 'public entry 10')
    whole = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(code, 0))
    near = [(i.address, whole[k - 1].mnemonic, whole[k - 1].op_str) for k, i in enumerate(whole)
            if i.mnemonic == 'call' and i.op_str == hex(ENTRY)]
    check(near == [(0x120A, 'push', 'cs')], f'near caller {near}')
    decoded_body = {i.address: i for i in ins}
    cond = {i.address: (i.address + i.size, int(i.op_str, 16)) for i in ins if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}
    return inputs, code, decoded_body, cond


def build(inputs, code, fixture_module, o):
    party = o['party']
    m, c, pair, ret, res = T.fixture(party, 0, o['filter'], o['seed'], o.get('sp', 0xF000), inputs, fixture_module)
    m = bytearray(m)
    T.copy(m, SEG5E, 0, code)
    put(m, SEG5E, 0x1373, res)                                    # relocated segment word of LCALL 00BA:2433
    for i, (target, level) in enumerate(o['records'], 1):         # slot record i at 7000:200*i (from the 2433 fixture)
        rec = 0x200 * i
        put(m, 0x7000, rec + 0x108, 0x20 * i); put(m, 0x7000, rec + 0x10A, TARGETS)
        m[physical(TARGETS, 0x20 * i + 0x10)] = target
        m[physical(0x7000, rec + 0x76)] = level & 0xFF
    put(m, OUT[1], OUT[0], 0xBEEF); put(m, OUT[1], OUT[0] + 2, 0xCAFE)   # cleared by the body before the filter
    for k, w in enumerate((RET_IP, ret, OUT[0], OUT[1], 0x200, 0x7000)):
        put(m, c.ss, (c.sp + 2 * k) & 0xFFFF, w)
    c.cs, c.ip = SEG5E, ENTRY
    if 'flags' in o:
        c.flags = o['flags']
    return m, c, pair, ret


def run_original(m, c, ret, seen, edges, decoded_body):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as R
    raw = (C.c_uint8 * SIZE).from_buffer_copy(m)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map_ptr(0, SIZE, 7, C.addressof(raw)); uc.mem_map_ptr(SIZE, SIZE, 7, C.addressof(raw))
    for n, r in zip(NAMES, REGS):
        uc.reg_write(r, getattr(c, n))
    st = dict(stop=False, prev=None, calls=0)

    def hook(uc, address, size, _):
        cs, ip = uc.reg_read(R.UC_X86_REG_CS), uc.reg_read(R.UC_X86_REG_IP) & 0xFFFF
        if (cs, ip) == (ret, RET_IP):
            st['stop'] = True; return uc.emu_stop()
        if cs == SEG5E:
            check(ip in decoded_body, f'fetch outside body {ip:04X}')
            seen.add(ip)
            p = st['prev']
            if p is not None and decoded_body[p].mnemonic.startswith('j') and decoded_body[p].mnemonic != 'jmp':
                edges.add((p, ip))
            st['prev'] = ip
            if decoded_body[ip].mnemonic == 'lcall':
                st['calls'] += 1
    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=5000000)
    check(st['stop'], 'original did not return')
    return Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGS]), bytes(raw), st['calls']


def run_c(f, m, c, pair, budget=20000, loops=1 << 20):
    ram = (C.c_uint8 * SIZE).from_buffer_copy(m)
    cpu, d = Cpu.from_buffer_copy(c), Diag()
    s = f(ram, SIZE, C.byref(cpu), C.byref(Env(pair, budget, loops)), C.byref(d))
    return STATUS.get(s), cpu, bytes(ram), d


def cases():
    out = []

    def add(name, party, filt, records, **kw):
        out.append((name, dict(party=party, filter=filt, records=records, seed=len(out), **kw)))

    three = ((10, 10, 1), (12, 12, 1), (13, 10, 1))
    add('one-qualifies', ((10, 10, 1),), (0,), [(0, 5)])
    add('one-target-busy', ((10, 10, 1),), (0,), [(1, 5)])
    add('one-level-zero', ((10, 10, 1),), (0,), [(0, 0)])
    add('one-level-negative', ((10, 10, 1),), (0,), [(0, 0x90)])
    add('one-level-13', ((10, 10, 1),), (0,), [(0, 13)])
    add('one-level-12', ((10, 10, 1),), (0,), [(0, 12)])
    add('three-minimum', three, (0, 0, 0), [(0, 9), (0, 3), (0, 7)])
    add('three-tie', three, (0, 0, 0), [(0, 4), (0, 4), (0, 6)])
    add('three-mixed', three, (0, 0, 0), [(1, 1), (0, 0x80), (0, 11)])
    add('three-none', three, (0, 0, 0), [(1, 2), (2, 3), (0, 0)])
    add('filter-values', three, (0, 1, 2), [(0, 2), (0, 1), (0, 3)])
    add('filter-mixed', three, (1, 0, 1), [(0, 8), (0, 6), (0, 1)])
    add('far-party', ((10, 10, 1), (36, 36, 1)), (0, 1), [(0, 5), (0, 2)])
    add('empty-type', ((10, 10, 0),), (0,), [(0, 5)])
    near = ((10, 10, 1), (11, 10, 1), (10, 11, 1), (11, 11, 1), (12, 10, 1))
    add('near-all-pass', near, (0, 1, 1, 1, 1), [(0, 9), (0, 3), (0, 7), (0, 5), (0, 8)])
    add('near-minimum-last', near, (0, 1, 1, 1, 1), [(0, 9), (0, 12), (0, 11), (0, 10), (0, 1)])
    add('near-busy-targets', near, (0, 1, 1, 1, 1), [(0, 9), (1, 2), (3, 3), (0, 6), (0, 6)])
    add('near-negative-levels', near, (0, 1, 1, 1, 1), [(0, 0xFF), (0, 0x80), (0, 2), (0, 0x81), (0, 1)])
    add('near-mixed-filter', near, (0, 1, 0, 1, 1), [(0, 9), (0, 4), (0, 1), (0, 5), (0, 3)])
    # 2433 publishes the slots on the side opposite the actor (record 1): +10E zero-test differs from the actor's.
    add('near-actor-nonzero', near, (1, 0, 0, 1, 0), [(0, 2), (0, 7), (0, 6), (0, 1), (0, 9)])
    for flags in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-{flags:04x}', near, (0, 1, 1, 1, 1), [(0, 9), (0, 3), (0, 7), (0, 5), (0, 8)], flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, SP_MAX, 0xF000):
        add(f'sp-{sp:04x}', near, (1, 0, 0, 0, 0), [(0, 9), (0, 3), (0, 7), (0, 5), (0, 8)], sp=sp)
    return out


def differential(f, inputs, code, decoded_body, cond, fixture_module, only=()):
    seen, edges, results, calls = set(), set(), {}, 0
    selected = [(n, o) for n, o in cases() if not only or any(t in n for t in only)]
    check(bool(selected), 'empty selection')
    for name, o in selected:
        m, c, pair, ret = build(inputs, code, fixture_module, o)
        ucpu, uram, ucalls = run_original(m, c, ret, seen, edges, decoded_body)
        status, ccpu, cram, d = run_c(f, m, c, pair)
        check(status == 'OK', f'{name}: C {status}')
        for n in NAMES:
            check(getattr(ccpu, n) == getattr(ucpu, n), f'{name}: {n} C {getattr(ccpu, n):04X} original {getattr(ucpu, n):04X}')
        check(cram == uram, f'{name}: RAM differs at {[hex(i) for i, (a, b) in enumerate(zip(cram, uram)) if a != b][:8]}')
        check(d.calls == ucalls == 1 and (d.site_cs, d.site) == (0, 0), f'{name}: diagnostic')
        # Independent restatement of the body's selection, given what RES_00BA:2433 published: the slot count (its AL,
        # kept by the body at [BP-9], entry SP - 0Bh, still in RAM) and the 1-based slot list at DS:6DE4. For each listed
        # slot, record = DS:[65B9 + 4*slot]; it qualifies when byte [record+108 -> +10] is 0 and the signed byte
        # [record+76] is above 0 and below the best so far (initially 13); the last strictly smaller one wins.
        count = uram[physical(c.ss, (c.sp - 0x0B) & 0xFFFF)]
        best, ptr, found = 13, (0, 0), 0
        for k in range(1, count + 1):
            slot = uram[physical(c.ds, 0x6DE4 + k)]
            off = uram[physical(c.ds, 0x65B9 + 4 * slot)] | uram[physical(c.ds, 0x65BA + 4 * slot)] << 8
            seg = uram[physical(c.ds, 0x65BB + 4 * slot)] | uram[physical(c.ds, 0x65BC + 4 * slot)] << 8
            toff = uram[physical(seg, off + 0x108)] | uram[physical(seg, off + 0x109)] << 8
            tseg = uram[physical(seg, off + 0x10A)] | uram[physical(seg, off + 0x10B)] << 8
            lv = uram[physical(seg, off + 0x76)]
            lv = lv - 256 if lv & 0x80 else lv
            if uram[physical(tseg, toff + 0x10)] == 0 and 0 < lv < best:
                best, ptr, found = lv, (off, seg), 1
        got = (uram[physical(OUT[1], OUT[0])] | uram[physical(OUT[1], OUT[0] + 1)] << 8,
               uram[physical(OUT[1], OUT[0] + 2)] | uram[physical(OUT[1], OUT[0] + 3)] << 8)
        check(ucpu.ax & 0xFF == found and got == ptr, f'{name}: restatement AL {ucpu.ax & 0xFF}/{found} out {got}/{ptr}')
        if 'want_found' in o:
            check(found == o['want_found'], f'{name}: expected found {o["want_found"]}')
        results[name] = dict(count=count, al=found, out=f'{ptr[1]:04X}:{ptr[0]:04X}')
        calls += d.calls
    if only:
        return dict(only=only, results=results)
    outcomes = {(a, t) for a, ts in cond.items() for t in ts}
    check(seen == set(decoded_body), f'missing starts {sorted(set(decoded_body) - seen)}')
    check(edges == outcomes, f'outcome differences {sorted(outcomes ^ edges)}')
    # C-only probes: atomic refusals, the back-edge budget and a 2433 budget stop.
    m, c, pair, ret = build(inputs, code, fixture_module, dict(cases())['near-all-pass'])
    for sp, cs in ((SP_MIN - 1, SEG5E), (SP_MAX + 1, SEG5E), (0xFFFE, SEG5E), (0xF000, 0xA000), (0xF000, 0x9800)):
        bad = Cpu.from_buffer_copy(c); bad.sp, bad.cs = sp, cs
        s, cpu, ram, _ = run_c(f, m, bad, pair)
        check(s == 'ARGUMENT' and bytes(cpu) == bytes(bad) and ram == bytes(m), 'atomic refusal')
    s, cpu, ram, d = run_c(f, m, c, pair, loops=0)
    check(s == 'LIMIT' and cpu.ip == 0x13FB and d.calls == 1, f'loop budget probe {s} {cpu.ip:04X}')
    s, cpu, ram, d = run_c(f, m, c, pair, budget=1)
    check(s == 'CALLEE' and d.calls == 1 and (d.site_cs, d.site) == (SEG5E, 0x1375), f'2433 budget probe {s}')
    return dict(cases=len(selected), starts=f'{len(seen)}/{len(decoded_body)}', outcomes=f'{len(edges)}/{len(outcomes)}',
                calls_composed=calls, atomic_refusals='5/5', limit_probes=2, cpu_words=14, ram_bytes=SIZE, flag_masks=0,
                results=results)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--compile-only', action='store_true')
    p.add_argument('--unicorn', action='store_true')
    p.add_argument('--output', type=Path)
    p.add_argument('--only', nargs='+', default=[])
    a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u5e-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK')
            return
        fixture_module = import_module('u3c2_caller_0909_audit')
        inputs, code, decoded_body, cond = source(fixture_module)
        report = dict(target=dict(entry=ENTRY, end=END, sha256=BODY_SHA, instructions=len(decoded_body)))
        if a.unicorn:
            report['unicorn'] = differential(f, inputs, code, decoded_body, cond, fixture_module, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
