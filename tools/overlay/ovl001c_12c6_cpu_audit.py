#!/usr/bin/env python3
"""U1C +12C6 ECL PARTY STRENGTH, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_12C6',)
ENTRY, END, SP_MIN = 0x12C6, 0x13D7, 0x0C66
DIGEST = 'd05d638ad745ffead625d9983e1ad6751d0ce20254c40cef299403b7fad18058'
SITES = [(0x12CF, '0x2b, 0x2a'), (0x13BD, '0x2b, 0x4d'), (0x13CE, '0x2b, 0x52')]
SOURCES = ('resident_0802_0716_cpu', 'system_strstore_fullstate_0b25', 'system_string_leaves_cpu', 'system_runtime_leaves_cpu',
           'system_str_1366_cpu', 'system_getmem_023f_cpu', 'system_iocheck_04a9_cpu', 'system_blockread_14fb_cpu',
           'system_filepos_1593_cpu', 'system_seek_1563_cpu', 'system_filecheck_14b6_cpu', 'system_longdiv_0a76_cpu',
           'resident_0802_05cd_cpu', 'resident_0802_025d_cpu', 'resident_0802_02eb_cpu',
           'system_ioresult_assign_cpu', 'system_reset_1410_cpu', 'system_close_1491_cpu',
           'system_string_move_leaves_cpu', 'resident_0802_050f_cpu', 'resident_0802_0020_cpu',
           'resident_0802_0000_cpu', 'system_freemem_0254_cpu', 'resident_0802_06e7_cpu',
           'resident_0899_quit_0000_cpu', 'resident_08ae_driver_cpu', 'resident_08ae_dispatch_00dc_cpu',
           'resident_08ae_entry_017b_cpu', 'resident_08ae_vector_137c_cpu', 'resident_08ae_vector_13b1_cpu',
           'resident_08ae_table_1742_cpu', 'resident_08ae_table_17ae_cpu', 'resident_08ae_byte_181a_cpu',
           'resident_08ae_delay_006c_cpu', 'resident_08ae_time_0000_cpu', 'dos_gettime_00a2_cpu',
           'system_longmul_0a5b_cpu', 'dos_intr_000b_cpu', 'memory_bus', 'ega_hw', 'resident_0899_readkey_0059_cpu',
           'crt_keypressed_02fd_cpu', 'crt_readkey_030f_cpu', 'system_paramstr_16bc_cpu', 'resident_0802_0193_cpu',
           'resident_0802_0175_cpu', 'resident_0802_0105_cpu', 'resident_0802_0040_cpu',
           'resident_0802_0716_composed_cpu', 'overlay_u40c_symbols_003b_cpu', 'resident_0464_video_mode_cpu',
           'resident_0464_bitmap_release_2595_cpu', 'resident_0464_postprocess_02a5_cpu', 'system_text_write_cpu',
           'resident_0899_idle_0104_cpu', 'resident_464_bitmask_frame', 'resident_464_bitmask',
           'overlay_u3bd_wallset_0e08_cpu', 'overlay_u25_store_hook_0a74_cpu', 'overlay_u25_loader_0000',
           'overlay_u25_string_cores', 'overlay_u25_slot_value_0136', 'overlay_u25_entry1_0136',
           'overlay_u25_load_word_0e0c', 'overlay_u25_party_index_0756', 'overlay_u25_store_word_0c77_cpu',
           'overlay_u1c_party_strength_12c6_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_party_strength_12c6_cpu')


def library(directory):
    path = directory / 'u1c_12c6.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = U.source(ENTRY, END, DIGEST, 100, 0x3038, SITES)
    return ctx


# 12C6 loads ONE operand, so the shared oracle's C-only loader-budget probe (max_operands=1) cannot stop: a
# one-operand load reaches +0022 once, and a zero budget is an invalid argument. This is u1c_store_oracle.differential
# verbatim except that probe, which is replaced by a loaded-stub refusal probe. The shared module is unchanged.
import sys
import time
from u1c_store_oracle import Cpu, SEG1C, SIZE


def _differential_one_operand(ctx, reloc, stub, f, cases, build, sp_min, only=()):
    selected = [(n, o) for n, o in cases if not only or any(t in n for t in only)]
    check(bool(selected), 'empty selection')
    seen, edges, stores, stops = set(), set(), {}, {}
    splits = calls = 0
    for name, o in selected:
        tick = time.perf_counter()
        m, c, spec = build(ctx, reloc, stub, o)
        u = U.run_unicorn(name, ctx, m, c, spec)
        r = R.run_c(f, m, c, spec)
        d = r['diag']
        want = 'EXIT' if u['stop'] == 'BREAK' else u['stop']
        check(r['status'] == want, f'{name}: C {r["status"]} original {want} at {d.site:04X} status {d.status}')
        check(d.calls == len(u['calls']), f'{name}: number of composed calls')
        site = (0, 0) if want == 'RETURN' else (c.cs, u['calls'][-1] + 5)
        check((d.site_cs, d.site) == site, f'{name}: continuation')
        cpu = Cpu.from_buffer_copy(u['cpu'])
        if (r['cpu'].flags ^ cpu.flags) == 0x10 and r['cpu'].flags & 0x10 and u['writer'] in R.AF_SPLIT_WRITERS:
            cpu.flags |= 0x10
            splits += 1
        W.A716.compare_cpu(name, r['cpu'], cpu)
        W.A716.compare_ram(name, r['ram'], u['ram'])
        check(r['fs'].state() == u['fs'].state() and r['fs'].log == u['fs'].log, f'{name}: files')
        check(r['env'].log == u['env'].log, f'{name}: environment')
        if 'expected' in o:
            check(u['stores'] == o['expected'], f'{name}: original stores {u["stores"]} expected {o["expected"]}')
        stores[name] = [f'{a:04X}={v:04X}' for a, v in u['stores']]
        stops[want] = stops.get(want, 0) + 1
        calls += d.calls
        seen.update(u['seen_body'])
        edges.update(u['edges_body'])
        print(f'{name}: {want}, {d.calls} calls, {stores[name]}, {time.perf_counter()-tick:.3f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=only, stores=stores, end_states=stops)
    dec = ctx['decoded_body']
    cond = [i for i in dec.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    check(seen == set(dec), f'missing starts {set(dec) - seen}')
    check(edges == outcomes, f'outcome differences {outcomes ^ edges}')
    m, c, spec = build(ctx, reloc, stub, selected[0][1])
    for sp, cs in ((sp_min-1, SEG1C), (sp_min-2, SEG1C), (0xFFFD, SEG1C), (0xFFFE, SEG1C), (0xF000, 0xA000)):
        bad = Cpu.from_buffer_copy(c)
        bad.sp, bad.cs = sp, cs
        r = R.run_c(f, m, bad, spec)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(bad) and r['ram'] == m, 'atomic refusal')
    # One-operand substitute for the shared loader-budget probe (a one-operand load reaches +0022 once and a zero
    # budget is an invalid argument): corrupt the loaded 002B:002A stub byte; C must refuse at the stub with CALLEE.
    bad_stub = bytearray(m)
    bad_stub[physical(R.STUB_SEG, 0x002A)] = 0x90
    r = R.run_c(f, bytes(bad_stub), c, spec)
    d = r['diag']
    first_call = next(i.address for i in dec.values() if i.mnemonic == 'lcall')
    check(r['status'] == 'CALLEE' and d.calls == 1 and (r['cpu'].cs, r['cpu'].ip) == (R.STUB_SEG, 0x002A) and
          (d.site_cs, d.site) == (c.cs, first_call + 5), 'loaded-stub refusal probe')
    return dict(cases=len(selected), atomic_refusals='5/5', end_states=stops, calls_composed=calls,
                declared_af_splits=splits, callee_site_probes=1, stub_refusal_probes=1, starts=f'{len(seen)}/{len(dec)}',
                outcomes=f'{len(edges)}/{len(outcomes)}', stores=stores, cpu_words=14, ram_bytes=SIZE, flag_masks=0)




FIELDS = (0x11B, 0x111, 0x110, 0x09B, 0x096)   # a, b, c, d, e


def strength(a, b, c, d, e):
    """Independent restatement of one node's contribution (the quotient, before the byte add)."""
    b = b - 0x3C if b > 0x3C else 0
    c = c - 0x27 if c > 0x27 else 0
    return ((d << 3) + 5 * c + 5 * b + a + (e << 2)) // 10


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    nodes = o['nodes']
    pointers = [(o.get('offset', 0x1800), 0x3000 + i * 0x40) for i in range(len(nodes))]
    pointers.append((0, 0))
    struct.pack_into('<HH', m, physical(c.ds, 0x5D96), *pointers[0])
    for i, values in enumerate(nodes):
        off, seg = pointers[i]
        for k, v in zip(FIELDS, values):
            m[physical(seg, (off + k) & 0xFFFF)] = v
        for k, word in enumerate(pointers[i + 1]):
            R.put16(m, seg, (off + 0x104 + 2 * k) & 0xFFFF, word)
    return bytes(m), c, spec


def cases():
    out = []

    def add(name, nodes, dest=0x49B8, tag=1, **kw):
        total = sum(strength(*n) for n in nodes) & 0xFF
        ops = [[tag, dest & 0xFF, dest >> 8]]
        out.append((name, dict(nodes=nodes, operands=ops, expected=[(dest, total)], seed=0x1C12C6 + len(out), **kw)))

    zero, top = (0, 0, 0, 0, 0), (0xFF,) * 5
    add('empty', [])
    add('one-zero', [zero])
    add('one-max', [top])                                  # w = 5370, quotient 537, low byte 19h
    add('b-threshold-3c', [(0, 0x3C, 0, 0, 0)])
    add('b-threshold-3d', [(9, 0x3D, 0, 0, 0)])
    add('c-threshold-27', [(0, 0, 0x27, 0, 0)])
    add('c-threshold-28', [(5, 0, 0x28, 0, 0)])
    add('d-only', [(0, 0, 0, 0x80, 0)])
    add('e-only', [(0, 0, 0, 0, 0x81)])
    add('a-rounding', [(9, 0, 0, 0, 0), (19, 0, 0, 0, 0)])
    add('sum-wrap', [top] * 11)                             # 11 x 25 + ... exceeds 255
    add('mixed', [(0x12, 0x50, 0x30, 0x10, 0x20), (0x40, 0x3C, 0x28, 0, 0x7F), top])
    add('long', [(i, 0x3C + i, 0x27 + i, i, i) for i in range(32)])
    add('non-null-zero-offset', [(1, 0x41, 0x2A, 2, 3)], offset=0)
    add('wrapped-fields', [top, (7, 0x60, 0x60, 7, 7)], offset=0xFFE0)
    add('wrapped-link', [(3, 0x70, 0x30, 4, 5), (6, 0x3D, 0x28, 1, 2)], offset=0xFF00)
    add('class0-flags', [top], 0x49FD)
    add('class1-record', [(1, 2, 3, 4, 5)], 0x6B20)
    add('class1-selector', [top], 0x6E12)
    add('class1-wall-skip', [(10, 0x50, 0x50, 10, 10)], 0x6E22)
    add('class2', [top], 0x9700)
    add('class3', [top], 0x9A00)
    add('class4', [top], 0x00B8)
    add('class4-high', [top], 0xC04B)
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', [top, zero], flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', [top], 0x6E12, sp=sp)
    return out


def differential(ctx, reloc, stub, f, only=()):
    return _differential_one_operand(ctx, reloc, stub, f, cases(), build, SP_MIN, only)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--compile-only', action='store_true')
    p.add_argument('--unicorn', action='store_true')
    p.add_argument('--output', type=Path)
    p.add_argument('--only', nargs='+', default=[])
    a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u1c-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK')
            return
        ctx = source()
        report = dict(target=dict(entry=ENTRY, end=END, sha256=DIGEST, instructions=len(ctx['decoded_body'])))
        if a.unicorn:
            image, sites = W.Q.load_image()
            stub = W.B.assemble_stub(scratch=W.SCRATCH)
            report['unicorn'] = differential(ctx, W.Q.relocate(image, sites, W.BASE), stub, f, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
