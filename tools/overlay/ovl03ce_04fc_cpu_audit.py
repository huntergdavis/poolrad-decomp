#!/usr/bin/env python3
"""OVL_03CE_04FC (GAME.OVR unit 3CEh public entry 5, the table bitmap draw) against the original bytes, as a composed closure.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate: unit 3CEh +[04FC,0640) (324 bytes, 130
instructions, RETF 0Ah, no loops) with its five far callees from the expanded START.EXE: 0464:248E (bitmap constructor,
with SYSTEM GetMem/FillChar), 0464:15C7 (mirror, with Move and its bit-reversal leaves), SYSTEM Move 0AF8:1685,
0464:0D71 (sprite compositor, with SYSTEM LongInt multiply and Move) and 0464:2595 (release, with SYSTEM FreeMem).

The substrate is ovl040c_003b_cpu_audit.build (the loader-expanded START.EXE at W.BASE with relocations, SYSTEM, a heap
of heap_paras paragraphs at A716.HEAP), with unit 3CEh loaded at SEG3CE with its fixups. Source objects follow 248E's own
size rule (dimension words, depth 1, span at +11h, inline plane at +17h, auxiliary block at +13h), so the temporary copy
248E builds has the same geometry. The destination object DS:[4A20] and 0D71's save buffer DS:[4A24] are fixed ordinary
RAM. FLAT: no EGA (A0000..AFFFF excluded by contract; the oracle refuses any aperture access). Compared, unmasked: CPU14
(raw outer FLAGS), ALL 1,048,576 RAM bytes and the end state. Full 130/130 start and 6/6 conditional-outcome coverage."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl040c_003b_cpu_audit as W
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_03CE_04FC',)
ENTRY, END, RETF = 0x04FC, 0x0640, 0x063D
DIGEST = '22e43a3087551f5396eac5786c4ce7aa528c2c99c67897bc273f760149ba91be'       # unit 3CEh [04FC,0640), 324 bytes
SEG3CE = 0xB400
SRC_SEG, DST_AT, SAVE_AT = 0xC000, (0xD000, 0x0100), (0xD800, 0x0000)
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'RUNERROR', 5: 'LIMIT', 6: 'PORT'}
SP_MIN = 0x0052
# Explicit compiler inputs (pinned in checker_execution_profiles.json).
SOURCES = ('overlay_u40c_symbols_003b_cpu', 'resident_0802_0716_composed_cpu', 'resident_0802_0716_cpu', 'system_strstore_fullstate_0b25',
           'system_string_leaves_cpu', 'system_runtime_leaves_cpu', 'system_str_1366_cpu', 'system_getmem_023f_cpu',
           'system_iocheck_04a9_cpu', 'system_blockread_14fb_cpu', 'system_filepos_1593_cpu', 'system_seek_1563_cpu',
           'system_filecheck_14b6_cpu', 'system_longdiv_0a76_cpu', 'resident_0802_05cd_cpu', 'resident_0802_025d_cpu',
           'resident_0802_02eb_cpu', 'system_ioresult_assign_cpu', 'system_reset_1410_cpu', 'system_close_1491_cpu',
           'system_string_move_leaves_cpu', 'resident_0802_050f_cpu', 'resident_0802_0020_cpu', 'resident_0802_0000_cpu',
           'system_freemem_0254_cpu', 'resident_0802_06e7_cpu', 'resident_0899_quit_0000_cpu', 'resident_08ae_driver_cpu',
           'resident_08ae_dispatch_00dc_cpu', 'resident_08ae_entry_017b_cpu', 'resident_08ae_vector_137c_cpu',
           'resident_08ae_vector_13b1_cpu', 'resident_08ae_table_1742_cpu', 'resident_08ae_table_17ae_cpu',
           'resident_08ae_byte_181a_cpu', 'resident_08ae_delay_006c_cpu', 'resident_08ae_time_0000_cpu', 'dos_gettime_00a2_cpu',
           'system_longmul_0a5b_cpu', 'dos_intr_000b_cpu', 'memory_bus', 'ega_hw', 'resident_0899_readkey_0059_cpu',
           'crt_keypressed_02fd_cpu', 'crt_readkey_030f_cpu', 'system_paramstr_16bc_cpu', 'resident_0802_0193_cpu',
           'resident_0802_0175_cpu', 'resident_0802_0105_cpu', 'resident_0802_0040_cpu', 'resident_0464_video_mode_cpu',
           'resident_0464_bitmap_release_2595_cpu', 'resident_0464_postprocess_02a5_cpu', 'system_text_write_cpu',
           'resident_0899_idle_0104_cpu', 'resident_464_bitmask_frame', 'resident_464_bitmask', 'resident_0464_mirror_15c7_cpu',
           'resident_0464_sprite_0d71_cpu', 'resident_464_reverse_1484', 'overlay_u3ce_sprite_04fc_cpu')


class Env04FC(ctypes.Structure):
    _fields_ = [('heap_steps', ctypes.c_uint), ('max_loopbacks', ctypes.c_size_t)]


class Diag04FC(ctypes.Structure):     # leading fields of pr_u3ce_04fc_diagnostic; the tail is padding the C side owns
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int), ('calls', ctypes.c_uint),
                ('tail', ctypes.c_uint8 * 8192)]


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u = units[0x3CE]
    check(u['memory_segment'] == 0x3E9 and u['entries'][5] == ENTRY, 'U3CE entry 5 (stub 03E9:0039) is +04FC')
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code[ENTRY:END]
    digest = sha256(body).hexdigest()
    check(digest == DIGEST and len(body) == 324, '04FC identity')
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    ins = list(md.disasm(body, ENTRY))
    check(len(ins) == 130 and sum(i.size for i in ins) == len(body) and ins[-1].address == RETF and ins[-1].op_str == '0xa', '04FC extent')
    far = [(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall']
    check(far == [(0x0561, '0x464, 0x248e'), (0x0592, '0x464, 0x15c7'), (0x05B2, '0xaf8, 0x1685'), (0x05DC, '0xaf8, 0x1685'),
                  (0x05FC, '0xaf8, 0x1685'), (0x062B, '0x464, 0xd71'), (0x0635, '0x464, 0x2595')], 'the seven far calls')
    check(sorted(f for f in u['fixups'] if ENTRY <= f < END) == [a + 3 for a, _ in far], 'every far call is fixup-backed')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'call', 'ret')], 'no interrupt, port or near call/ret')
    check(not [i for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch')
    callers = sorted((p, f - 3) for p, x in units.items() for f in x['fixups']
                     if f >= 3 and x['code_size'] > f + 1 and
                     ovr[x['ovr_offset'] + f - 3] == 0x9A and
                     struct.unpack_from('<HH', ovr, x['ovr_offset'] + f - 2) == (0x0039, 0x03E9))
    check(len(callers) == 10, f'10 fixup-backed far callers of 03E9:0039, got {len(callers)}')
    return dict(w=W.source(), code=code, fixups=sorted(u['fixups']), decoded={i.address: i for i in ins}, body=body,
                digest=digest, callers=[f'{p:03X}:{a:04X}' for p, a in callers])


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u3ce_sprite_04fc_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env04FC), ctypes.POINTER(Diag04FC)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'u3ce_04fc.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def span(w, h, mode):
    return (w * h * 2 * (1 if mode == 0 else 2)) & 0xFFFF


def build(ctx, reloc, stub, o):
    rng = random.Random(o.get('seed', 0x03CE04FC))
    sp = o.get('sp', 0xF000); mode = o.get('vmode', 1)
    m, c, spec = W.build(ctx['w'], reloc, stub, dict(slot=ctx['w']['members'][0], disk=1, blob=None, sp=sp, mode=mode,
                                                     flags=o.get('flags', 2), heap_paras=o.get('heap_paras', 0x2000)))
    m = bytearray(m)
    unit = bytearray(ctx['code'])
    for f in ctx['fixups']:
        struct.pack_into('<H', unit, f, (struct.unpack_from('<H', unit, f)[0] + W.BASE) & 0xFFFF)
    at = physical(SEG3CE, 0); m[at:at + len(unit)] = unit
    ds = W.BASE + W.SEG['data']
    # The bitmap table DS:[5E5A + 8*i + 4*j]: random far pointers, with the selected entry a real source object (or nil).
    for k in range(0, 0x100, 2):
        put16(m, ds, 0x5E5A + k, rng.randrange(65536))
    i, j = o.get('i', 1), o.get('j', 0)
    entry = 0x5E5A + 8 * i + 4 * j
    w, h = o.get('dims', (16, 4))
    if o.get('nil'):
        put16(m, ds, entry, 0); put16(m, ds, entry + 2, 0)
    else:
        sp_ = span(w, h, mode); src = (SRC_SEG, 0x0010)
        put16(m, ds, entry, src[1]); put16(m, ds, entry + 2, src[0])
        base = physical(*src)
        m[base:base + 0x17] = bytes(0x17)
        struct.pack_into('<HH', m, base, w, h); m[base + 8] = 1
        struct.pack_into('<HHH', m, base + 0x11, sp_, 0x0000, SRC_SEG + 0x0400)
        m[base + 0x17:base + 0x17 + sp_] = rng.randbytes(sp_)
        aux = physical(SRC_SEG + 0x0400, 0); n = sp_ // 4 if mode == 1 else sp_
        m[aux:aux + n] = rng.randbytes(n)
    # Destination object DS:[4A20] (64 wide, dst_h rows, row bytes 8) and 0D71's save buffer DS:[4A24].
    dh = o.get('dst_h', 24)
    put16(m, ds, 0x4A20, DST_AT[1]); put16(m, ds, 0x4A22, DST_AT[0])
    base = physical(*DST_AT)
    struct.pack_into('<HH', m, base, 64, dh); struct.pack_into('<H', m, base + 0x11, 8)
    m[base + 0x17:base + 0x17 + 0x800] = rng.randbytes(0x800)
    put16(m, ds, 0x4A24, SAVE_AT[1]); put16(m, ds, 0x4A26, SAVE_AT[0])
    m[physical(ds, 0x5370)] = o.get('clip', 0)
    for k, v in enumerate((W.RET_TO[1], W.RET_TO[0], i, j, o.get('m', 0), o.get('x', 1) & 0xFFFF, o.get('y', 1) & 0xFFFF)):
        put16(m, W.Q.SS, (sp + 2 * k) & 0xFFFF, v)
    c.cs, c.ip, c.sp = SEG3CE, ENTRY, sp
    return bytes(m), c, spec


def run_unicorn(name, ctx, m, c, spec):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
    from unicorn import x86_const as RR
    uc = Uc(UC_ARCH_X86, UC_MODE_16); backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    for origin in (0, SIZE):
        uc.mem_map_ptr(origin, SIZE, 7, ctypes.addressof(backing))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    s = dict(stop=None, steps=0, last=None); seen, edges, aperture = set(), set(), []

    def code(em, address, size, user):
        cs = uc.reg_read(RR.UC_X86_REG_CS); ip = uc.reg_read(RR.UC_X86_REG_IP)
        if (cs, ip) == spec['ret']:
            s['stop'] = 'RETURN'; return uc.emu_stop()
        if (cs, ip) == (W.SYS, 0x00E2):
            s['stop'] = 'RUNERROR'; return uc.emu_stop()
        check(W.BASE <= cs < W.BASE + 0x1000 or cs == SEG3CE, f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG3CE:
            check(ip in ctx['decoded'], f'{name}: fetch off 04FC decode {ip:04x}')
            if s['last'] is not None:
                prev = ctx['decoded'][s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    edges.add((s['last'], ip))
            seen.add(ip); s['last'] = ip
        else:
            s['last'] = None
        s['steps'] += 1
        if s['steps'] > 50000000:
            s['stop'] = 'RUNAWAY'; uc.emu_stop()

    def intr(em, intno, user):
        s['stop'] = f'INT{intno:02X}'; uc.emu_stop()
    uc.hook_add(UC_HOOK_CODE, code); uc.hook_add(UC_HOOK_INTR, intr)
    uc.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, lambda _u, _a, at, *_: aperture.append(at), None, 0xA0000, 0xAFFFF)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=100000000)
    check(s['stop'] in ('RETURN', 'RUNERROR'), f'original stop {name}: {s["stop"]}')
    check(not aperture, f'{name}: original touched the A0000 aperture')
    return dict(stop=s['stop'], seen=seen, edges=edges, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]), ram=bytes(backing))


def run_c(f, m, c):
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag04FC()
    e = Env04FC(100000, 1 << 20)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(e), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), diag=d)


def cases():
    out = []

    def add(name, **kw):
        out.append((name, dict(seed=0x3CE04FC + len(out), **kw)))
    add('nil-entry', nil=True, i=2, j=1)
    for vm in (0, 1, 2):
        add(f'copy-vmode{vm}', vmode=vm, m=0, x=2, y=1)
        add(f'copy-mode3-vmode{vm}', vmode=vm, m=3, x=0, y=0, dims=(8, 6))
        add(f'mirror-mode4-vmode{vm}', vmode=vm, m=4, x=3, y=2)
        add(f'mirror-modeff-vmode{vm}', vmode=vm, m=0xFF, x=1, y=4, dims=(24, 3))
    add('copy-negative-xy', vmode=1, m=1, x=-2, y=-1)
    add('mirror-negative-xy', vmode=1, m=5, x=-1, y=-3)
    add('copy-index-high', vmode=1, m=2, i=7, j=1, x=5, y=2)
    add('copy-clip', vmode=1, m=0, clip=1, x=4, y=3)
    add('copy-short-dest', vmode=2, m=0, dst_h=6, x=1, y=1)
    add('heap-exhausted-runerror', vmode=1, m=0, heap_paras=0x0001)
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-copy-{fl:04x}', vmode=1, m=0, flags=fl)
        add(f'flags-mirror-{fl:04x}', vmode=1, m=4, flags=fl)
    add('sp-min', vmode=1, m=4, sp=SP_MIN)
    add('sp-min-copy', vmode=1, m=0, sp=SP_MIN)
    add('sp-max', vmode=1, m=4, sp=0xFFF2)
    return out


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stops, calls = {}, 0
    seen, edges = set(), set()
    for index, (name, o) in enumerate(specs):
        t0 = time.time()
        m, c, spec = build(ctx, reloc, stub, o)
        r = run_c(f, m, c); d = r['diag']
        u = run_unicorn(name, ctx, m, c, spec)
        check(r['status'] == u['stop'], f'{name}: C {r["status"]} original {u["stop"]} (site {d.site_cs:04x}:{d.site:04x} status {d.status})')
        W.A716.compare_cpu(name, r['cpu'], u['cpu'])
        W.A716.compare_ram(name, r['ram'], u['ram'])
        stops[u['stop']] = stops.get(u['stop'], 0) + 1; calls += d.calls
        seen |= u['seen']; edges |= u['edges']
        print(f'[{index + 1}/{len(specs)}] {name}: {u["stop"]}, {d.calls} calls, {time.time() - t0:.1f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stops)
    dec = ctx['decoded']
    cond = [i for i in dec.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    check(seen == set(dec), f'04FC starts missing {sorted(hex(a) for a in set(dec) - seen)}')
    check(not outcomes - edges, f'04FC outcomes missing {sorted(outcomes - edges)}')
    probes = (('sp-below-min', SP_MIN - 1, SEG3CE), ('sp-below-min-2', SP_MIN - 2, SEG3CE), ('sp-above-fff2', 0xFFF3, SEG3CE),
              ('sp-fffe', 0xFFFE, SEG3CE), ('cs-aperture', 0xF000, 0xA000))
    for label, sp, cs in probes:
        m, c, spec = build(ctx, reloc, stub, dict(vmode=1, m=0, sp=sp if sp <= 0xFFF2 else 0xF000))
        c.sp, c.cs = sp, cs
        r = run_c(f, m, c)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(c) and r['ram'] == m, f'atomic refusal {label}: {r["status"]}')
    return dict(cases=len(specs), atomic_refusals=f'{len(probes)}/{len(probes)}', end_states=dict(sorted(stops.items())),
                calls_composed=calls, starts=f'{len(seen)}/{len(dec)}', outcomes=f'{len(outcomes & edges)}/{len(outcomes)}',
                cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0040, 0x0200, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u3ce-04fc-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = W.Q.load_image()
        ctx = source(); stub = W.B.assemble_stub(scratch=W.SCRATCH); reloc = W.Q.relocate(image, sites, W.BASE)
        report = dict(target=dict(span='unit 3CEh [04FC,0640)', bytes=len(ctx['body']), instructions=len(ctx['decoded']),
                                  sha256=ctx['digest'], far_callers=ctx['callers']))
        if a.sp_scan:
            import ovl03ce_04fc_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl03ce_04fc_sp_scan.sp_scan(ctx, reloc, stub, *a.scan_range)
        if a.unicorn:
            report['unicorn'] = differential(ctx, reloc, stub, f, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
