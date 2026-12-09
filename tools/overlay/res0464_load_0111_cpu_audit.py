#!/usr/bin/env python3
"""RES_0464_0111 (START.EXE resident 0464:[0111,02A5), the bitmap-block loader) against the original bytes.

Candidate: the standalone entry pr_r0464_load_0111_cpu over the generated 0111 body in
src/recovered/overlay_u40c_symbols_003b_cpu.c (the same cases 003B's call runs; the near 248E is the generated body of
RES_0464_248E), with every other callee through its merged model: StrStore 0B25, the credited 0464:2595, StrLoad 0B0B,
the composed 0802:0716 (file service, disk prompts, QUIT), Move 1685/0A3F, the credited 0464:02A5, FreeMem 0254 and
0899:0104. Oracle and environment: the 003B audit's (ovl040c_003b_cpu_audit.py): the loader-expanded START.EXE at a
test base with its relocation table, the 0716 composed audit's DOS file service (one archive, any name), keyboard script,
INT 21h 25h/35h/2Ch and ports; no byte patched. 0111 is entered directly at 0464:0111 with its own RETF 0Eh frame.
FLAT: no EGA (A0000 is RAM), the model's contract.

Compared, unmasked: CPU14 (raw FLAGS), ALL 1,048,576 RAM bytes, the file-service state and ordered log, the ordered
environment log and the end state. Direct-entry sweeps cover the callers' argument shapes (selector 0, 1, 0Dh, variable;
flag byte 0 and 1, so 248E's auxiliary bit both ways; block IDs 1..6, FFh), name strings (empty to 255 bytes), a nil and
a non-nil prior slot (a real prior load released through 2595), DS:[4A1E] modes 0, 1, 2 and FFh, absent files (a zero size
return, with and without a prior object), RunError on either 248E allocation, FLAGS patterns and SP endpoints; atomic C refusals cover SP, IP and the segment windows.
Required: 0111 154/154 starts and 4/4 conditional outcomes; 248E 95/95 and 6/6. Media stay under resources/."""
import argparse, ctypes, json, random, struct, sys, tempfile, time
from pathlib import Path
import subprocess
import ovl040c_003b_cpu_audit as X
from ovl040c_003b_cpu_audit import (Cpu, ROOT, SIZE, Q, B, A716, BASE, RES, SEG, K, RET_TO, STATUS, Env003B, Diag003B,
                                    check, physical, put16, header_block, run_c, run_unicorn)

CHECKER_ROWS = ('RES_0464_0111',)
ENTRY = 0x0111
SP_MIN = 0x09FA
NAME_AT = 0x7100
# Explicit compiler inputs (the source map resolves this argv exactly; the profile pins the count).
SOURCES = ('resident_0802_0716_cpu', 'system_strstore_fullstate_0b25', 'system_string_leaves_cpu', 'system_runtime_leaves_cpu',
           'system_str_1366_cpu', 'system_getmem_023f_cpu', 'system_iocheck_04a9_cpu', 'system_blockread_14fb_cpu',
           'system_filepos_1593_cpu', 'system_seek_1563_cpu', 'system_filecheck_14b6_cpu', 'system_longdiv_0a76_cpu',
           'resident_0802_05cd_cpu', 'resident_0802_025d_cpu', 'resident_0802_02eb_cpu', 'system_ioresult_assign_cpu',
           'system_reset_1410_cpu', 'system_close_1491_cpu', 'system_string_move_leaves_cpu', 'resident_0802_050f_cpu',
           'resident_0802_0020_cpu', 'resident_0802_0000_cpu', 'system_freemem_0254_cpu', 'resident_0802_06e7_cpu',
           'resident_0899_quit_0000_cpu', 'resident_08ae_driver_cpu', 'resident_08ae_dispatch_00dc_cpu', 'resident_08ae_entry_017b_cpu',
           'resident_08ae_vector_137c_cpu', 'resident_08ae_vector_13b1_cpu', 'resident_08ae_table_1742_cpu', 'resident_08ae_table_17ae_cpu',
           'resident_08ae_byte_181a_cpu', 'resident_08ae_delay_006c_cpu', 'resident_08ae_time_0000_cpu', 'dos_gettime_00a2_cpu',
           'system_longmul_0a5b_cpu', 'dos_intr_000b_cpu', 'memory_bus', 'ega_hw',
           'resident_0899_readkey_0059_cpu', 'crt_keypressed_02fd_cpu', 'crt_readkey_030f_cpu', 'system_paramstr_16bc_cpu',
           'resident_0802_0193_cpu', 'resident_0802_0175_cpu', 'resident_0802_0105_cpu', 'resident_0802_0040_cpu',
           'resident_0802_0716_composed_cpu', 'overlay_u40c_symbols_003b_cpu', 'resident_0464_video_mode_cpu', 'resident_0464_bitmap_release_2595_cpu',
           'resident_0464_postprocess_02a5_cpu', 'system_text_write_cpu', 'resident_0899_idle_0104_cpu', 'resident_464_bitmask_frame',
           'resident_464_bitmask')


def bind(path):
    f = ctypes.CDLL(str(path)).pr_r0464_load_0111_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env003B),
                  ctypes.POINTER(Diag003B)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'r0464_0111.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def frame_words(o, ds):
    slot = o.get('slot_ptr', (0x5E3A + 4 * o.get('slot', 3), ds))
    return (RET_TO[1], RET_TO[0], slot[0], slot[1], 0xA500 | o.get('selector', 0), 0x5A00 | o.get('flag', 0),
            0xC300 | o.get('block', 7), NAME_AT, ds)


def build(ctx, reloc, stub, o):
    """The 003B audit's machine and environment, entered at 0464:0111 with this case's own frame and name string."""
    o = dict(o); o.setdefault('disk', o.get('block', 7))
    m, c, spec = X.build(ctx, reloc, stub, o)
    m = bytearray(m)
    ds = BASE + SEG['data']; sp = o.get('sp', 0xF000)
    name = o.get('name', b'SYMBOLS')
    m[physical(ds, NAME_AT)] = len(name)
    for k, ch in enumerate(name):
        m[physical(ds, NAME_AT + 1 + k)] = ch
    for k, w in enumerate(frame_words(o, ds)):
        put16(m, Q.SS, (sp + 2 * k) & 0xFFFF, w)
    c.cs, c.ip = RES, ENTRY
    for key in ('cs', 'ds', 'ss', 'ip'):
        if key in o:
            setattr(c, key, o[key])
    return bytes(m), c, spec


def preload(ctx, reloc, stub, o):
    """A real prior load: the original 0111 runs once with the first archive; its RAM (with the allocated object at the
    slot) is the start state of the case, whose load releases that object through 2595."""
    m0, c0, spec0 = build(ctx, reloc, stub, dict(o, blob=o['preload']))
    u0 = run_unicorn('preload', ctx, m0, c0, spec0)
    check(u0['stop'] == 'RETURN', f'preload stop {u0["stop"]}')
    m, c, spec = build(ctx, reloc, stub, o)
    ds = BASE + SEG['data']; sp = o.get('sp', 0xF000)
    ram = bytearray(u0['ram'])
    slot = o.get('slot_ptr', (0x5E3A + 4 * o.get('slot', 3), ds))
    check(ram[physical(slot[1], slot[0]):physical(slot[1], slot[0]) + 4] != b'\0\0\0\0', 'preload produced an object')
    for k, w in enumerate(frame_words(o, ds)):     # keep the prior heap and object; take the new frame
        put16(ram, Q.SS, (sp + 2 * k) & 0xFFFF, w)
    return bytes(ram), c, spec


def cases(rng=None):
    rng = rng or random.Random(0x04640111)
    out = []

    def add(label_, **kw):
        out.append((label_, kw))
    for selector, flag, block in ((0, 0, 1), (0, 0, 2), (0x0D, 1, 7), (1, 0, 1), (0, 0, 6), (0x0D, 0, 3), (0, 1, 5), (0xFF, 0, 0xFF)):
        add(f'load-s{selector:02x}-f{flag}-b{block:02x}', selector=selector, flag=flag, block=block,
            blob=header_block(rng, 2, 2, 1, 0x200))
    for rows, cols, depth in ((1, 1, 1), (8, 1, 1), (8, 8, 1), (4, 2, 4)):
        add(f'load-{rows}x{cols}x{depth}-f0', flag=0, block=1, blob=header_block(rng, rows, cols, depth, 0x400))
    for mode in (0, 1, 2, 0xFF):
        for flag in (0, 1):
            add(f'mode-{mode:02x}-f{flag}', mode=mode, flag=flag, block=1, blob=header_block(rng, 2, 2, 1, 0x200))
    add('mode-01-f1-8x8x2', mode=1, flag=1, block=1, blob=header_block(rng, 8, 8, 2, 0x800))
    add('preload-release-f0', flag=0, block=1, preload=header_block(rng, 4, 2, 1, 0x200), blob=header_block(rng, 2, 2, 1, 0x200))
    add('preload-release-mode1-f1', mode=1, flag=1, block=1, preload=header_block(rng, 4, 2, 1, 0x200),
        blob=header_block(rng, 2, 2, 1, 0x200))
    for label, name in (('name-empty', b''), ('name-1', b'X'), ('name-255', bytes(0x41 + k % 26 for k in range(255)))):
        add(label, name=name, flag=0, block=1, blob=header_block(rng, 2, 2, 1, 0x200))
    add('absent-file', blob=None)                           # 0716 returns a zero size: +0171 -> +029F
    add('absent-file-prior', blob=None, preload=header_block(rng, 2, 2, 1, 0x200))
    add('heap-exhausted-loader', mode=1, flag=1, block=1, heap_paras=0x30, blob=header_block(rng, 8, 8, 2, 0x200))
    add('heap-exhausted-248e-main', mode=2, flag=1, block=1, heap_paras=0x50, blob=header_block(rng, 8, 8, 8, 0x200))
    add('heap-exhausted-248e-aux-mode1', mode=1, flag=1, block=1, heap_paras=0x44, blob=header_block(rng, 8, 8, 2, 0x200))
    add('heap-exhausted-248e-aux-full', mode=2, flag=1, block=1, heap_paras=0x44, blob=header_block(rng, 8, 8, 2, 0x200))
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags{fl:04x}', flags=fl, flag=0, block=1, blob=header_block(rng, 2, 2, 1, 0x200))
    add('slot-outside-table', slot_ptr=(0x7200, BASE + SEG['data']), flag=0, block=2, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-min', sp=SP_MIN, flag=0, block=1, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-max', sp=0xFFEE, flag=1, block=1, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-min-absent', sp=SP_MIN, blob=None, keys=(K['a'],))
    return out


REFUSALS = (('sp-below', dict(sp=SP_MIN - 2)), ('sp-above', dict(sp=0xFFF0)), ('ip', dict(ip=0x0112)),
            ('ds-window', dict(ds=0x9001)), ('ss-window', dict(ss=0xA000)), ('cs-window', dict(cs=0xAFFF)))


def differential(ctx, reloc, stub, f):
    specs = cases()
    stats = dict(stops={}, calls=0); seen = {k: set() for k in X.SPANS}; edges = {k: set() for k in X.SPANS}
    results = {}
    for index, (name, o) in enumerate(specs):
        t0 = time.time()
        m, c, spec = preload(ctx, reloc, stub, o) if o.get('preload') else build(ctx, reloc, stub, o)
        r = run_c(f, m, c, spec); d = r['diag']
        u = run_unicorn(name, ctx, m, c, spec)
        want = 'EXIT' if u['stop'] == 'BREAK' else u['stop']
        check(r['status'] == want, f'{name}: C {r["status"]} original {u["stop"]} (site {d.site_cs:04x}:{d.site:04x} status {d.status})')
        A716.compare_cpu(name, r['cpu'], u['cpu'])
        A716.compare_ram(name, r['ram'], u['ram'])
        check(r['fs'].state() == u['fs'].state(), f'{name}: file state'); check(r['fs'].log == u['fs'].log, f'{name}: file log')
        check(r['env'].log == u['env'].log, f'{name}: environment log')
        stats['stops'][want] = stats['stops'].get(want, 0) + 1; stats['calls'] += d.calls
        for k in X.SPANS:
            seen[k] |= u['seen'][k]; edges[k] |= u['edges'][k]
        results[name] = dict(status=want, calls=d.calls)
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} calls, {time.time() - t0:.1f}s', file=sys.stderr, flush=True)
    for name, o in REFUSALS:
        m, c, spec = build(ctx, reloc, stub, dict(o, flag=0, block=1, blob=header_block(random.Random(7), 2, 2, 1, 0x200)))
        before = bytes(c)
        r = run_c(f, m, c, spec)
        check(r['status'] == 'ARGUMENT' and r['ram'] == bytes(m) and bytes(r['cpu']) == before, f'{name}: not an atomic refusal')
        results[name] = dict(status='ARGUMENT', unchanged=True)
    cover = {}
    for k in ('0111', '248e'):
        decoded = ctx['spans'][k]
        check(seen[k] == set(decoded), f'{k}: starts missing {sorted(hex(a) for a in set(decoded) - seen[k])}')
        cond = [i for i in decoded.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
        outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
        check(edges[k] == outcomes, f'{k}: outcomes missing {[(hex(a), hex(b)) for a, b in sorted(outcomes - edges[k])]}')
        cover[k] = dict(starts=[len(seen[k]), len(decoded)], outcomes=[len(edges[k]), len(outcomes)])
    check(not seen['003b'], '003B is never entered by the standalone entry')
    return dict(checker='RES_0464_0111', cases=results, end_states=dict(sorted(stats['stops'].items())),
                calls_composed=stats['calls'], coverage=cover, starts=cover['0111']['starts'],
                conditional_outcomes=cover['0111']['outcomes'], cpu_words=14, ram_bytes=SIZE, flag_masks=0,
                sp_domain=[SP_MIN, 0xFFEE])


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--output', type=Path); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='r0464-0111-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        header = (ROOT / 'include/poolrad/recovered/overlay_u40c_symbols_003b_cpu.h').read_text()
        check(f'#define PR_R0464_0111_SP_MIN 0x{SP_MIN:04X}u' in header, 'the header SP floor matches the audit')
        image, sites = Q.load_image()
        ctx = X.source(); stub = B.assemble_stub(scratch=X.SCRATCH); reloc = Q.relocate(image, sites, BASE)
        report = differential(ctx, reloc, stub, f) if a.unicorn else {}
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))
    if a.unicorn:
        for row in CHECKER_ROWS:
            print(f'ROW_EXECUTED {row} PASS')


if __name__ == '__main__':
    main()
