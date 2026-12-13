#!/usr/bin/env python3
"""U1C +13D7 four stores from the caller frame, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_13D7',)
ENTRY, END, SP_MIN = 0x13D7, 0x1435, 0x0C5A
DIGEST = '4557b520d71ca57dcc67d14a3f92549dd275dfc0ac4307e95b202c7f7f06c7dc'
SITES = [(0x13EB, '0x2b, 0x52'), (0x1401, '0x2b, 0x52'), (0x1417, '0x2b, 0x52'), (0x142C, '0x2b, 0x52')]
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
           'overlay_u1c_store_frame_13d7_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_store_frame_13d7_cpu')


def library(directory):
    path = directory / 'u1c_13d7.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = _source_nested(ENTRY, END, DIGEST, 32, 0x1532, SITES)
    return ctx


# 13D7 is a nested far procedure of +1435 (three call sites, no loader call). Two shared oracle functions are used
# as local copies with these changes only: _source_nested accepts the three PUSH CS / CALL sites and the final RETF 2, and
# _differential_no_loader replaces the loader-budget probe with a loaded-stub refusal probe on the first call.
# The shared module u1c_store_oracle.py is unchanged.
import sys
import time
from hashlib import sha256
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from u1c_store_oracle import C, Cpu, SEG1C, SIZE, EXE_SHA, OVR_SHA, find_units, parse_mz


def _source_nested(entry, end, digest, count, caller, sites):
    ctx = C.source()
    exe, ovr = [(ROOT / 'resources/DOS/POOLRAD' / name).read_bytes() for name in ('START.EXE', 'GAME.OVR')]
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u, u25 = units[0x1C], units[0x25]
    check(u25['memory_segment'] == 0x2B and all(u25['entries'][(o - 0x20) // 5] == e for o, e in R.STUBS.items()),
          'U25 loaded overlay entries')
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code[entry:end]
    check(sha256(body).hexdigest() == digest, 'body identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, entry))
    # The nested procedure ends in RETF 2 (drops the static link), a 3-byte instruction.
    check(len(ins) == count and sum(i.size for i in ins) == len(body) and ins[-1].address == end - 3
          and ins[-1].mnemonic == 'retf' and ins[-1].op_str == '2', 'extent')
    check([(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall'] == sites, 'far calls')
    check(sorted(f for f in u['fixups'] if entry <= f < end) == [a + 3 for a, _ in sites], 'fixups')
    check(not any(i.mnemonic in ('int', 'in', 'out', 'call', 'ret') for i in ins), 'unexpected transfer')
    callers = [k for k in range(1, len(code) - 2) if code[k] == 0xE8 and code[k - 1] == 0x0E
               and (k + 3 + int.from_bytes(code[k + 1:k + 3], 'little')) & 0xFFFF == entry]
    # Nested procedure of +1435: three PUSH BP / PUSH CS / CALL sites instead of one dispatcher call.
    check(callers == [0x1532, 0x15A8, 0x1622] and caller in callers and entry not in u['entries'],
          'private PUSH CS / CALL sites')
    ctx.update(code1c=code, fixups1c=sorted(u['fixups']), decoded_body={i.address: i for i in ins},
               extra_segments=(), entry=entry)
    return ctx, units, ovr


def _differential_no_loader(ctx, reloc, stub, f, cases, build, sp_min, only=()):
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
    # 13D7 makes no U25:0000 call, so the shared loader-budget probe cannot stop. Substitute: corrupt the loaded stub
    # of the first far call (002B:0052, U25:0C77); C must refuse at the stub with CALLEE after one call.
    first = next(i for i in dec.values() if i.mnemonic == 'lcall')
    first_call, stub_off = first.address, int(first.op_str.split(',')[1], 16)
    bad_stub = bytearray(m)
    bad_stub[physical(R.STUB_SEG, stub_off)] = 0x90
    r = R.run_c(f, bytes(bad_stub), c, spec)
    d = r['diag']
    check(r['status'] == 'CALLEE' and d.calls == 1 and (r['cpu'].cs, r['cpu'].ip) == (R.STUB_SEG, stub_off) and
          (d.site_cs, d.site) == (c.cs, first_call + 5), 'loaded-stub refusal probe')
    return dict(cases=len(selected), atomic_refusals='5/5', end_states=stops, calls_composed=calls,
                declared_af_splits=splits, callee_site_probes=1, stub_refusal_probes=1, starts=f'{len(seen)}/{len(dec)}',
                outcomes=f'{len(edges)}/{len(outcomes)}', stores=stores, cpu_words=14, ram_bytes=SIZE, flag_masks=0)


LINK = 0x0020   # the static link (caller BP) sits this far above entry SP; the caller locals lie below it


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    link = (c.sp + o.get('link', LINK)) & 0xFFFF
    R.put16(m, c.ss, (c.sp + 4) & 0xFFFF, link)               # the static-link argument above return IP / CS
    for off, dest in zip((0x13, 0x15, 0x17, 0x19), o['dests']):
        R.put16(m, c.ss, (link - off) & 0xFFFF, dest)
    for off, v in zip((0x11, 0x10, 0x0F, 0x0A), o['bytes']):
        m[physical(c.ss, (link - off) & 0xFFFF)] = v
    return bytes(m), c, spec


def cases():
    out = []

    def add(name, dests, values, **kw):
        # Independent restatement: (dest -13, byte -11), (dest -15, byte -10), (dest -17, byte -0F) zero-extended,
        # then (dest -19, byte -0A) sign-extended by CBW.
        stores = [(d, v) for d, v in zip(dests[:3], values[:3])] + [(dests[3], values[3] | (0xFF00 if values[3] & 0x80 else 0))]
        out.append((name, dict(dests=list(dests), bytes=values,
                               operands=[[0, 0, 0]], expected=stores, seed=0x1C13D7 + len(out), **kw)))

    plain = (0x49B8, 0x49BA, 0x49BC, 0x49BE)
    add('zeros', plain, (0, 0, 0, 0))
    add('values', plain, (0x01, 0x7F, 0x80, 0x7F))
    add('sign-extended', plain, (0xFF, 0xFE, 0x81, 0x80))
    add('max', plain, (0xFF, 0xFF, 0xFF, 0xFF))
    add('aliased-dests', (0x49B8,) * 4, (1, 2, 3, 0x84))
    add('classes', (0x49FD, 0x6B20, 0x9700, 0x00B8), (5, 6, 7, 8))
    add('class1-selector-wall', (0x6E12, 0x6E22, 0x9A00, 0xC04B), (1, 0, 1, 0xF0))
    add('link-far', plain, (9, 8, 7, 6), link=0x0400)
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', plain, (3, 4, 5, 0x96), flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFDC):
        add(f'sp-{sp:04x}', (0x6E12, 0x6E12, 0x6E12, 0x6E12), (1, 2, 3, 4), sp=sp)
    add('sp-wrapped-link', plain, (1, 2, 3, 0xFF), sp=0xFFFC)
    return out

def differential(ctx, reloc, stub, f, only=()):
    return _differential_no_loader(ctx, reloc, stub, f, cases(), build, SP_MIN, only)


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
