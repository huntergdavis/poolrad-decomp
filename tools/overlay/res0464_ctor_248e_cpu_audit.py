#!/usr/bin/env python3
"""RES_0464_248E (START.EXE resident 0464:[248E,2595), the bitmap-object constructor) against the original bytes.

Candidate: the standalone entry pr_r0464_ctor_248e_cpu over the generated 248E body in
src/recovered/overlay_u40c_symbols_003b_cpu.c (the same cases 003B's in-scope 0111 call runs), with SYSTEM GetMem 023F
and FillChar 16A8 through their merged models. Oracle: the hash-locked expanded START.EXE at load segment 0 under
Unicorn, 248E entered directly with a far return frame, GetMem and FillChar executed from their original bytes; no byte
patched. Heaps are built as in the GetMem audit (DS 1800h, heap arena from 3000h). FLAT: 1 MiB A20-off ordinary RAM
mirrored at 1 MiB; no EGA, the aperture excluded by contract.

The original decides each stop: the fetch at the return address after RETF 0Ch (OK), RunError's entry 0AF8:00E2
(RUNERROR), an indirect HeapError LCALL whose live pointer is not the default 0AF8:00A9 (CALLEE, GetMem HEAP_ERROR),
or the free-list walk's taken JA past the host cap (CALLEE, GetMem LIMIT). Any fetch outside the decoded 248E, GetMem
and FillChar spans is an error. Compared: CPU14, ALL 1,048,576 RAM bytes and the stop kind. FLAGS are exact except where
the last FLAGS writer is a non-zero shift (248E's SHR AX,1 pairs before the auxiliary FillChar): there the repository's
declared pinned split applies (tools/overlay/pinned_shift_flags.py: C = Unicorn with AF set, the pinned DOSBox-X rule;
counted, never a blanket mask).
Direct-entry sweeps cover the dimension words, the depth byte, the flag byte, DS:[4A1E] modes 0, 1, 2 and FFh, 16-bit
size wrap, nil (zero-size) auxiliary blocks, free-list and heap-top allocation, RunError on either allocation,
HeapError and walk-cap stops, slot aliasing (heap and frame), FLAGS patterns and SP endpoints; atomic C refusals cover
SP, IP and the segment windows. Required: 95/95 starts and 6/6 conditional outcomes. Media stay under resources/."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from resident_loader_map import unpack
from u86_procvars_3413_audit import Cpu, ROOT, SIZE, EXE_SHA, REGISTERS, physical, put16
import system_getmem_023f_audit as G
from ovl040c_003b_cpu_audit import Diag003B
from pinned_shift_flags import LastFlagWriter, declared_flags_split, split_used, SPLIT_BY_RULE

CHECKER_ROWS = ('RES_0464_248E',)
RES, SYS = 0x0464, 0x0AF8
ENTRY, END, COUNT = 0x248E, 0x2595, 95
BODY_SHA = '3476a8ae8b3a3c1430c591b9922d493db2e4c475d542f089257464a82ce9d32f'
FILL = (0x16A8, 0x16BC)
DS, SS, HEAP = G.DS, G.SS, G.HEAP
SLOT = 0x6000
RET_TO = (0x9001, 0x7000)
SP_MIN = 0x0020
OK, ARGUMENT, CALLEE, TRANSFER, RUNERROR = 0, 1, 2, 3, 5
NAMES = {OK: 'RETURN', ARGUMENT: 'ARGUMENT', CALLEE: 'CALLEE', TRANSFER: 'TRANSFER', RUNERROR: 'RUNERROR'}
FLAGS = (0x0002, 0x0602, 0x0ED7, 0x0213, 0x0A87)
# FillChar's CLD writes DF only: it is not an arithmetic FLAGS writer for the declared shift-AF split.
CONTROL_ONLY = frozenset(('cld', 'std', 'cli', 'sti'))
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


def check(condition, message):
    if not condition:
        raise ValueError(message)


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA, 'START.EXE provenance')
    image = bytes(unpack(exe)[0])
    check(len(image) <= DS * 16, 'the image stays below the data segment')
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    body = image[physical(RES, ENTRY):physical(RES, END)]
    check(sha256(body).hexdigest() == BODY_SHA, '248E identity')
    ins = list(md.disasm(body, ENTRY))
    check(len(ins) == COUNT and sum(i.size for i in ins) == len(body) and ins[-1].mnemonic == 'retf' and ins[-1].op_str == '0xc',
          '248E extent')
    check(not [i for i in ins if i.mnemonic.startswith(('j', 'loop')) and int(i.op_str, 16) <= i.address], '248E: no backward branch')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'ret', 'call')], '248E: no interrupt, port, near call or RET')
    calls = [(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall']
    check(calls == [(0x24C0, '0xaf8, 0x23f'), (0x24E1, '0xaf8, 0x16a8'), (0x2531, '0xaf8, 0x23f'), (0x255B, '0xaf8, 0x16a8'),
                    (0x2565, '0xaf8, 0x23f'), (0x258A, '0xaf8, 0x16a8')], '248E far calls: GetMem and FillChar only')
    decoded = {i.address: i for i in ins}
    conditional = {i.address: (i.address + i.size, int(i.op_str, 16)) for i in ins if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}
    check(sorted(conditional) == [0x24A4, 0x2520, 0x2527], 'conditional branches')
    header = (ROOT / 'include/poolrad/recovered/overlay_u40c_symbols_003b_cpu.h').read_text()
    check(f'#define PR_R0464_248E_SP_MIN 0x{SP_MIN:04X}u' in header, 'the header SP floor matches the audit')
    system = {}
    for lo, hi in tuple(G.SPANS) + (FILL,):
        span = image[physical(SYS, lo):physical(SYS, hi)]
        got = list(md.disasm(span, lo))
        check(sum(i.size for i in got) == len(span), f'SYSTEM {lo:#x} decodes cleanly')
        system.update({i.address: i for i in got})
    last = system[max(x for x in system if FILL[0] <= x < FILL[1])]
    check(last.mnemonic == 'retf' and last.op_str == '8' and last.address + last.size == FILL[1], 'FillChar extent')
    return dict(image=image, decoded=decoded, conditional=conditional, system=system)


def library(directory):
    path = directory / 'r0464_248e.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    f = ctypes.CDLL(str(path)).pr_r0464_ctor_248e_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.c_uint, ctypes.POINTER(Diag003B)]
    f.restype = ctypes.c_int
    return f


def fixture(ctx, rng, o):
    m = bytearray([0xA5]) * SIZE if o.get('background') is None else bytearray(o['background'])
    m[0:len(ctx['image'])] = ctx['image']
    G.heap(m, blocks=o.get('blocks', ()), top=o.get('top', (HEAP + 0x400, 0)), end=o.get('end', (0x8000, 0)),
           heap_error=o.get('heap_error', (0x00A9, SYS)))
    for seg, off, data in o.get('writes', ()):
        for j, v in enumerate(data):
            m[physical(seg, (off + j) & 0xFFFF)] = v
    m[physical(DS, 0x4A1E)] = o.get('mode', 0)
    sp, ss = o.get('sp', 0xF000), o.get('ss', SS)
    slot = o.get('slot', (SLOT, DS))
    frame = (RET_TO[1], RET_TO[0], slot[0], slot[1], 0xA500 | o.get('flag', 0), 0x5A00 | o.get('depth', 2),
             o.get('cols', 4), o.get('rows', 3))
    for k, w in enumerate(frame):
        put16(m, ss, (sp + 2 * k) & 0xFFFF, w)
    reg = [rng.randrange(0x10000) for _ in range(7)]
    c = Cpu(*reg, sp, o.get('cs', RES), o.get('ip', ENTRY), o.get('ds', DS), rng.randrange(0x10000), ss, o.get('flags', 0x0602))
    return m, c


def original(ctx, m, c, cap, count=4000000):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as RR
    uc = Uc(UC_ARCH_X86, UC_MODE_16); backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    for origin in (0, SIZE):
        uc.mem_map_ptr(origin, SIZE, 7, ctypes.addressof(backing))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    s = dict(stop=None, last=None, previous=None, walks=0, unexpected=None, min_sp=c.sp, getmem=None)
    writer = LastFlagWriter()
    seen, edges = set(), set()

    def hook(em, address, size, user):
        cs, ip = uc.reg_read(RR.UC_X86_REG_CS), uc.reg_read(RR.UC_X86_REG_IP)
        if (cs, ip) == RET_TO:
            s['stop'] = OK; return uc.emu_stop()
        if (cs, ip) == (SYS, G.RUNERROR_IP):
            s['stop'] = RUNERROR; return uc.emu_stop()
        if cs == RES and ip in ctx['decoded']:
            writer.step(uc, address)
            s['min_sp'] = min(s['min_sp'], uc.reg_read(RR.UC_X86_REG_SP))
            seen.add(ip)
            if s['previous'] in ctx['conditional']:
                edges.add((s['previous'], ip))
            s['previous'] = ip; s['last'] = None
            return None
        if cs != SYS or ip not in ctx['system']:
            if s['last'] is not None and ctx['system'][s['last']].mnemonic == 'retf':
                s['stop'] = TRANSFER; return uc.emu_stop()   # a callee returned elsewhere (its frame was overwritten)
            s['unexpected'] = (cs, ip); return uc.emu_stop()
        s['previous'] = None
        s['min_sp'] = min(s['min_sp'], uc.reg_read(RR.UC_X86_REG_SP))
        if ip in G.HEAP_ERROR_SITES:
            pointer = bytes(uc.mem_read(physical(uc.reg_read(RR.UC_X86_REG_DS), 0x4414), 4))
            if pointer != struct.pack('<HH', 0x00A9, SYS):
                s['stop'] = CALLEE; s['getmem'] = 'HEAP_ERROR'; return uc.emu_stop()
        if ip == G.WALK_HEAD and s['last'] in G.WALK_JAS:
            s['walks'] += 1
            if s['walks'] > cap:
                s['stop'] = CALLEE; s['getmem'] = 'LIMIT'; return uc.emu_stop()
        if ip == G.ENTRY:
            s['walks'] = 0
        if ctx['system'][ip].mnemonic not in CONTROL_ONLY:
            writer.step(uc, address)
        s['last'] = ip
        return None

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=count)
    writer.finish(uc)
    s['writer'] = writer
    check(s['unexpected'] is None, 'original left the decoded code at %04x:%04x' % s['unexpected'] if s['unexpected'] else '')
    check(s['stop'] is not None, 'original did not stop (ceiling)')
    cpu = {n: uc.reg_read(reg) & 0xFFFF for (n, _), reg in zip(Cpu._fields_, REGISTERS)}
    return bytes(backing), cpu, s, seen, edges


def cases():
    out = []
    for mode in (0, 1, 2, 0xFF):
        for flag in (0, 1, 0xFE, 0xFF):
            out.append((f'm{mode:02x}-f{flag:02x}', dict(mode=mode, flag=flag)))
    out += [('wrap-product', dict(mode=2, flag=1, rows=0x0100, cols=0x0100, depth=5)),
            ('wrap-size', dict(mode=0, flag=1, rows=0x7FF4, cols=1, depth=1, ss=0xB000, sp=0x0400)),
            ('fill-over-frame', dict(mode=0, flag=1, rows=0x7FF4, cols=1, depth=1)),
            ('big-mode1', dict(mode=1, flag=1, rows=0x00FF, cols=0x0081, depth=0x3F, ss=0xB000, sp=0x0400)),
            ('big-over-frame', dict(mode=1, flag=1, rows=0x00FF, cols=0x0081, depth=0x3F)),
            ('high-words', dict(mode=1, flag=0x81, rows=0xFFFF, cols=0xFFFF, depth=0xFF)),
            ('depth0-mode1-aux-nil', dict(mode=1, flag=1, depth=0)),
            ('depth0-mode2-aux-nil', dict(mode=2, flag=3, depth=0)),
            ('quarter-zero', dict(mode=1, flag=1, rows=1, cols=1, depth=1)),
            ('dims-zero', dict(mode=0, flag=1, rows=0, cols=7, depth=9))]
    two = ((HEAP + 0x10, 0, 2, 0), (HEAP + 0x20, 8, 4, 8))
    out += [('free-list-main', dict(mode=0, flag=0, rows=1, cols=1, depth=4, blocks=two)),
            ('free-list-both', dict(mode=1, flag=1, rows=2, cols=2, depth=2, blocks=two)),
            ('free-list-exact', dict(mode=0, flag=0, rows=1, cols=1, depth=0, blocks=((HEAP + 0x10, 0, 1, 8),))),
            ('runerror-main', dict(mode=2, flag=1, rows=0x40, cols=0x40, depth=2, end=(HEAP + 0x410, 0))),
            ('runerror-aux-mode1', dict(mode=1, flag=1, rows=8, cols=8, depth=8, end=(HEAP + 0x400 + 0x42, 0))),
            ('runerror-aux-other', dict(mode=2, flag=1, rows=8, cols=8, depth=8, end=(HEAP + 0x400 + 0x82, 0))),
            ('heap-error-top', dict(mode=0, flag=0, heap_error=(0x1234, 0x5678))),
            ('heap-error-aux', dict(mode=1, flag=1, blocks=((HEAP + 0x10, 0, 0x10, 0),), heap_error=(0x1234, 0x5678))),
            ('walk-limit', dict(mode=0, flag=0, rows=0x10, cols=0x10, depth=4, blocks=((HEAP + 0x10, 0, 1, 0),),
                                writes=((HEAP + 0x10, 0, struct.pack('<HH', 0, HEAP + 0x10)),), cap=5)),
            ('slot-in-heap', dict(mode=1, flag=1, slot=(0x0004, HEAP + 0x400))),
            ('slot-in-frame', dict(mode=2, flag=1, sp=0xE000, slot=(0xE004, SS))),
            ('slot-wraps', dict(mode=0, flag=1, slot=(0xFFFE, DS + 0x10)))]
    for k, fl in enumerate(FLAGS):
        out.append((f'flags-{fl:04x}', dict(mode=k % 3, flag=k & 1, flags=fl)))
    out += [('sp-min', dict(mode=1, flag=1, sp=SP_MIN, ss=0x2400)), ('sp-max', dict(mode=1, flag=1, sp=0xFFF0)),
            ('sp-odd', dict(mode=2, flag=1, sp=0x8001)), ('ss-high', dict(mode=0, flag=1, ss=0xB000, sp=0x0400)),
            ('random-background', dict(mode=1, flag=1, background=bytes(random.Random(0x0464248E).randbytes(SIZE))))]
    return out


REFUSALS = (('sp-below', dict(sp=SP_MIN - 2)), ('sp-above', dict(sp=0xFFF2)), ('ip', dict(ip=0x248F)),
            ('ds-window', dict(ds=0x9001)), ('ss-window', dict(ss=0xA000)), ('cs-window', dict(cs=0xAFFF)))


def differential(ctx, f):
    rng = random.Random(0x248E)
    seen, edges, results, depth, splits = set(), set(), {}, 0, 0
    totals = dict(RETURN=0, RUNERROR=0, CALLEE=0, TRANSFER=0, getmem_calls=0)
    for name, o in cases():
        m, c = fixture(ctx, rng, o)
        cap = o.get('cap', 64)
        want_ram, want_cpu, s, sn, ed = original(ctx, m, c, cap)
        ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); d = Diag003B()
        status = f(ram, SIZE, ctypes.byref(c), cap, ctypes.byref(d))
        check(status == s['stop'], f'{name}: C status {NAMES.get(status, status)}, original {NAMES[s["stop"]]}')
        if status == CALLEE:
            check({3: 'HEAP_ERROR', 5: 'LIMIT'}.get(d.status) == s['getmem'], f'{name}: GetMem stop {d.status} vs {s["getmem"]}')
        got = bytes(ram)
        if got != want_ram:
            diff = [i for i in range(SIZE) if got[i] != want_ram[i]]
            raise ValueError(f'{name}: RAM differs at {[hex(i) for i in diff[:6]]} ({len(diff)} bytes)')
        for n, _ in Cpu._fields_:
            if n == 'flags':
                problem = declared_flags_split(c.flags, want_cpu[n], s['writer'])
                check(problem is None, f'{name}: {problem}')
                splits += split_used(c.flags, want_cpu[n], s['writer'])
                continue
            check(getattr(c, n) == want_cpu[n], f'{name}: {n} C={getattr(c, n):04x} original={want_cpu[n]:04x}')
        seen |= sn; edges |= ed
        if o.get('sp', 0xF000) >= 0x0100:
            depth = max(depth, (o.get('sp', 0xF000) - s['min_sp']) & 0xFFFF)
        totals[NAMES[status]] += 1; totals['getmem_calls'] += d.calls
        results[name] = dict(status=NAMES[status], getmem=s['getmem'], calls=d.calls, bytes_changed=sum(a != b for a, b in zip(m, got)))
    for name, o in REFUSALS:
        m, c = fixture(ctx, rng, dict(mode=1, flag=1, **o))
        before = bytes(Cpu.from_buffer_copy(c)); ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
        status = f(ram, SIZE, ctypes.byref(c), 64, None)
        check(status == ARGUMENT and bytes(ram) == bytes(m) and bytes(c) == before, f'{name}: not an atomic refusal')
        results[name] = dict(status='ARGUMENT', unchanged=True)
    check(seen == set(ctx['decoded']), f'starts missing {sorted(hex(a) for a in set(ctx["decoded"]) - seen)}')
    outcomes = {(a, t) for a, ts in ctx['conditional'].items() for t in ts}
    check(edges == outcomes, f'outcomes missing {sorted((hex(a), hex(t)) for a, t in outcomes - edges)}')
    check(depth <= SP_MIN, f'measured stack depth {depth:#x} exceeds the declared floor {SP_MIN:#x}')
    return dict(checker='RES_0464_248E', cases=results, starts=[len(seen), COUNT], conditional_outcomes=[len(edges), len(outcomes)],
                flag_masks=0, declared_af_splits=splits, split_by_rule=dict(SPLIT_BY_RULE), stack_depth=depth, sp_domain=[SP_MIN, 0xFFF0], totals=totals)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--compile-only', action='store_true'); ap.add_argument('--unicorn', action='store_true')
    ap.add_argument('--output')
    a = ap.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return 0
        if not a.unicorn:
            ap.error('--unicorn or --compile-only')
        report = differential(source(), f)
    text = json.dumps(report, sort_keys=True)
    if a.output:
        Path(a.output).write_text(json.dumps(report, indent=2, sort_keys=True) + '\n')
    print(text)
    print('ROW_EXECUTED RES_0464_248E PASS')
    return 0


if __name__ == '__main__':
    sys.exit(main())
