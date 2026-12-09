#!/usr/bin/env python3
"""OVL_03B9_0708 (GAME.OVR unit 3B9h entry 7, range-checked record-slot sprite draw) against the original bytes, composed.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate (pr_u3b9_0708_composed): the body with its
folded SYSTEM +0A3F value copy, 0464:00FF (re-proved in scope, through Dos.Intr), SYSTEM Write 0919 and Writeln 084A,
0899:0000 QUIT (reaches Halt: EXIT, never a return), 0464:0D71 sprite compositor and 0464:1B52 dirty-row flush.

Oracle: the merged 015D audit's substrate (the loader-expanded START.EXE at a test base with its relocations; the INT
10h stub, Output driver stubs, keyboard/QUIT state) with unit 3B9h's code at its own segment and its own fixups; no byte
patched. An independent Python EGA device is MMIO at A0000 (planes, latches, registers); every EGA OUT goes to it.
Compared, unmasked: CPU14 (raw outer FLAGS), all 1,048,576 RAM bytes, the ordered environment log, the ordered EGA OUT
events, the ordered VRAM write operands and the full EGA state, plus the end state. Coverage: all 74 body starts and
all conditional outcomes. Media stay under ignored resources/."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl040c_015d_cpu_audit as F
from overlay_inventory import find_units, parse_mz
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check, Env as PortEnv, OUT_FN, IN_FN

CHECKER_ROWS = ('OVL_03B9_0708',)
ENTRY, END = 0x0708, 0x07C0
DIGEST = 'e86596a8c7b47ea2dd6ff9a00a8419242be12e2f1ae306605745938e10eb7a93'
Q, K, T, B = F.Q, F.K, F.T, F.B
OVSEG = F.OVSEG
REC = (0x5800, 0x0000)
SPRITES = ((0x5A00, 0x0000), (0x5C00, 0x0000), (0x5E00, 0x0000))
OFF = (0x6400, 0x1000)               # DS:4A20 offscreen object
SAVE, MASK = (0x6A00, 0x0300), (0x6C00, 0x0300)
EXIT = 64
STATUS = {0: 'RETURN', 1: 'ARGUMENT', EXIT: 'EXIT'}
SP_MIN = 0x0090
# Explicit compiler inputs (the stock source map resolves this argv exactly; the profile pins the count).
SOURCES = ('src/recovered/overlay_u3b9_entry7_0708_composed.c', 'src/recovered/overlay_u3b9_entry7_0708_cpu.c',
           'src/recovered/resident_0464_sprite_0d71_cpu.c', 'src/recovered/resident_0464_flush_1b52_cpu.c',
           'src/vm/pr_vm.c', 'src/vm/pr_vm_harness.c', 'src/vm/pr_borland_rtl.c',
           'src/recovered/resident_0464_video_mode_cpu.c', 'src/recovered/dos_intr_000b_cpu.c',
           'src/recovered/system_text_write_cpu.c', 'src/recovered/resident_0899_quit_0000_cpu.c',
           'src/recovered/resident_08ae_driver_cpu.c', 'src/recovered/resident_08ae_dispatch_00dc_cpu.c',
           'src/recovered/resident_08ae_entry_017b_cpu.c', 'src/recovered/resident_08ae_vector_137c_cpu.c',
           'src/recovered/resident_08ae_vector_13b1_cpu.c', 'src/recovered/resident_08ae_table_1742_cpu.c',
           'src/recovered/resident_08ae_table_17ae_cpu.c', 'src/recovered/resident_08ae_byte_181a_cpu.c',
           'src/recovered/resident_08ae_delay_006c_cpu.c', 'src/recovered/resident_08ae_time_0000_cpu.c',
           'src/recovered/dos_gettime_00a2_cpu.c', 'src/recovered/system_longmul_0a5b_cpu.c',
           'src/recovered/system_string_move_leaves_cpu.c', 'src/recovered/system_runtime_leaves_cpu.c',
           'src/recovered/memory_bus.c', 'src/recovered/ega_hw.c')


class Env0708(ctypes.Structure):
    _fields_ = [('video', F.VideoEnv), ('text', T.TextEnv), ('quit', Q.QuitEnv), ('sprite_loopbacks', ctypes.c_size_t),
                ('flush_steps', ctypes.c_uint64)]


class SpriteDiag(ctypes.Structure):
    _fields_ = [('multiply_calls', ctypes.c_int), ('move_calls', ctypes.c_int), ('move_status', ctypes.c_int)]


class Diag0708(ctypes.Structure):
    _fields_ = [('site', ctypes.c_uint16), ('status', ctypes.c_int), ('service', ctypes.c_int), ('calls', ctypes.c_uint),
                ('quit', Q.QuitDiag), ('sprite', SpriteDiag)]


def unit():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    u = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x3B9]
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    check(len(code) == 1989 and u['entries'][7] == ENTRY and u['memory_segment'] == 0x3D0, 'unit 3B9h code and entry 7')
    body = code[ENTRY:END]
    check(sha256(body).hexdigest() == DIGEST, '0708 identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins) == 74 and sum(i.size for i in ins) == len(body) and ins[-1].op_str == '6', 'extent')
    check(not [i for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch')
    lc = [i for i in ins if i.mnemonic == 'lcall']
    check(len(lc) == 7 and all(i.address + 3 in u['fixups'] for i in lc), 'the 7 far calls are fixup-backed')
    return code, sorted(u['fixups']), {i.address: i for i in ins}


def library(directory):
    path = directory / 'u3b9_0708.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / s) for s in SOURCES] + ['-o', str(path)], check=True)
    return bind(path)


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u3b9_0708_composed
    f.argtypes = [ctypes.POINTER(F.Bus), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env0708), ctypes.POINTER(Diag0708)]
    f.restype = ctypes.c_int
    f.ega_reset = lib.pr_ega_reset; f.ega_reset.argtypes = [ctypes.POINTER(F.B.Ega)]; f.ega_reset.restype = None
    return f


def sprite_object(m, at, w, h, x, y, rng, mask=False):
    put16(m, at[0], at[1], w); put16(m, at[0], at[1] + 2, h); put16(m, at[0], at[1] + 4, x); put16(m, at[0], at[1] + 6, y)
    put16(m, at[0], at[1] + 0x11, w // 8)
    put16(m, at[0], at[1] + 0x13, MASK[1] if mask else 0); put16(m, at[0], at[1] + 0x15, MASK[0] if mask else 0)
    for k in range((w // 8) * h * 4):
        m[physical(at[0], at[1] + 0x17 + k)] = rng.randrange(256)


def build(image_reloc, code, fixups, o):
    rng = random.Random(o.get('seed', 0x3B90708))
    sp = o.get('sp', 0xF000)
    m, c, envspec, keys, stubs = F.build(image_reloc, code, fixups, mode=o.get('mode', 1), keys=o.get('keys', ()), sp=sp,
                                         flags=o.get('flags', 2), base=F.BASE, ovseg=OVSEG)
    ds = F.BASE + F.SEG['data']
    # offscreen object at DS:4A20 (width 320, 168 rows, 40 bytes per row), background save and mask buffers
    put16(m, ds, 0x4A20, OFF[1]); put16(m, ds, 0x4A22, OFF[0])
    put16(m, OFF[0], OFF[1], 320); put16(m, OFF[0], OFF[1] + 2, 168); put16(m, OFF[0], OFF[1] + 0x11, 40)
    for k in range(40 * 168):
        m[physical(OFF[0], (OFF[1] + 0x17 + k) & 0xFFFF)] = ((k * 53 + 0x19) & 0xFF) or 0x19
    put16(m, ds, 0x4A24, SAVE[1]); put16(m, ds, 0x4A26, SAVE[0])
    for k in range(0x400):
        m[physical(MASK[0], MASK[1] + k)] = (0xA5 ^ (k * 13)) & 255
    m[physical(ds, 0x5370)] = o.get('clip', 1)
    m[physical(ds, 0x4A1E)] = o.get('mode', 1)
    for p, v in enumerate((1, 2, 4, 8)):
        m[physical(ds, 0x25F6 + p)] = v
    for r in range(168):                             # clean dirty tables, then the row tables of 1B52's three modes
        m[physical(ds, 0x4A28 + r)] = 0
        put16(m, ds, 0x4AD0 + 2 * r, r * 16); put16(m, ds, 0x4C20 + 2 * r, 0xFFFF); put16(m, ds, 0x4D70 + 2 * r, 0)
    for r in range(168 + 8):
        put16(m, ds, 0x4EC0 + 2 * r, 0x7800); put16(m, ds, 0x5050 + 2 * r, ((r - 8) * 40) & 0xFFFF); put16(m, ds, 0x51E0 + 2 * r, 0x7A00)
    # the 0x42-byte record: slot k (1..3) far pointer at +8k-2 (offset) / +8k (segment)
    for k in range(0x42):
        m[physical(REC[0], REC[1] + k)] = rng.randrange(256)
    for k, at in enumerate(SPRITES, 1):
        nil = k in o.get('nil', ())
        put16(m, REC[0], REC[1] + 8 * k - 2, 0 if nil else at[1]); put16(m, REC[0], REC[1] + 8 * k, 0 if nil else at[0])
        x, y = o.get('xy', {}).get(k, (8 * k, 4 * k))
        sprite_object(m, at, o.get('w', 16), o.get('h', 8), x, y, rng, mask=o.get('mask', False))
    # the entry frame: [SP] IP, [SP+2] CS, [SP+4]/[SP+6] the far record, [SP+8] the index word
    for k, w in enumerate((F.RETURN_TO[1], F.RETURN_TO[0], REC[1], REC[0], o.get('index', 1) | (o.get('index_hi', 0xA5) << 8))):
        put16(m, F.SS, (sp + 2 * k) & 0xFFFF, w)
    c.ip = ENTRY
    return m, c, envspec, keys, stubs


def run_c(f, m, c, envspec, keys, stubs, sprite_loopbacks=1 << 20, flush_steps=1 << 24):
    keep = []
    q, env = Q.c_env(envspec, keep)
    text = T.c_driver(stubs, False, keep)
    ega = F.B.Ega(); f.ega_reset(ctypes.byref(ega))
    for plane in range(4):
        ctypes.memset(ctypes.addressof(ega.plane[plane]), 0x31 + plane * 0x27, 65536)
    outs, writes = [], []

    def pout(ctx, port, value, size, cs, ip):
        if port in F.EGA_PORTS:
            outs.append((port, value, size, cs, ip)); return 0
        env.log.append(('out', port, value)); return 0 if port in (0x3C4, 0x3C5) else 1

    def pin(ctx, port, size, cs, ip, value):
        return 1
    fo, fi = OUT_FN(pout), IN_FN(pin); keep += [fo, fi]
    ports = PortEnv(None, fo, fi)
    e = Env0708(F.VideoEnv(q.video, None), text, q, sprite_loopbacks, flush_steps)
    actual = Cpu.from_buffer_copy(c); ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); d = Diag0708()

    def write(ctx, off, value):
        writes.append((off, value))
    wfn = F.C8.WRITE_FN(write); keep.append(wfn)
    bus = F.Bus(ram, ctypes.cast(ctypes.pointer(ega), ctypes.c_void_p), ctypes.pointer(ports), wfn, None)
    raw = f(ctypes.byref(bus), SIZE, ctypes.byref(actual), ctypes.byref(e), ctypes.byref(d))
    return STATUS.get(raw, f'STATUS{raw}'), actual, bytes(ram), env, d, outs, writes, bytes(ega)


def cases():
    out = []

    def add(name, **kw):
        out.append((name, kw))
    for mode in (0, 1, 2):
        for index in (1, 2, 3):
            add(f'mode{mode}-index{index}', mode=mode, index=index)
    add('nil-slot', index=2, nil=(2,))
    for index in (0, 4, 255):
        add(f'index-{index}-quit', index=index)
    add('index-hi-byte-ignored', index=1, index_hi=0x7F)
    add('mask', index=1, mask=True)
    for mode in (0, 1, 2):
        add(f'clip0-mode{mode}', index=3, clip=0, mode=mode)
    add('edge-negative-xy', index=1, xy={1: (0xFFFE, 0xFFFE)})
    add('wide-sprite', index=2, w=32, h=16)
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags{fl:04x}', index=1, flags=fl)
    add('sp-min', index=1, sp=SP_MIN)
    add('sp-max', index=1, sp=0xFFF8)
    return out


def differential(image_reloc, code, fixups, body_ips, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stops, seen, edges = {}, set(), set()
    for name, o in specs:
        m, c, envspec, keys, stubs = build(image_reloc, code, fixups, o)
        attached = {}
        uc, backing, uenv, ustop, s, e = F.run_unicorn(name, m, c, envspec, keys, body_ips, body=(OVSEG, ENTRY, END), attached=attached)
        status, actual, ram, cenv, d, outs, writes, ega = run_c(f, m, c, envspec, keys, stubs)
        want = 'EXIT' if ustop == 'BREAK' else ustop
        check(status == want, f'{name}: C {status} original {ustop} (site {d.site:04x} status {d.status})')
        F.compare_boundary(name, actual, ram, cenv, uc, backing, uenv)
        check(outs == attached['outs'], f'{name}: EGA OUT events {len(outs)}/{len(attached["outs"])}')
        check(writes == attached['device'].writes, f'{name}: VRAM write operands {len(writes)}/{len(attached["device"].writes)}')
        check(ega == attached['device'].packed(), f'{name}: EGA state')
        stops[want] = stops.get(want, 0) + 1; seen |= s; edges |= e
        print(f'{name}: {want}, {d.calls} hooks, {len(outs)} OUTs, {len(writes)} VRAM writes', file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stops)
    check(seen == set(body_ips), f'starts missing {sorted(hex(a) for a in set(body_ips) - seen)}')
    cond = [i for i in body_ips.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    check(outcomes <= edges, f'outcomes missing {sorted((hex(a), hex(b)) for a, b in outcomes - edges)}')
    return dict(cases=len(specs), end_states=dict(sorted(stops.items())), starts=f'{len(seen)}/{len(body_ips)}',
                outcomes=f'{len(outcomes)}/{len(outcomes)}', cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0080, 0x00A0, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u3b9-0708-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = Q.load_image(); image_reloc = Q.relocate(image, sites, F.BASE)
        code, fixups, body_ips = unit()
        report = dict(target=dict(span='unit 3B9h [0708,07C0)', bytes=END - ENTRY, instructions=len(body_ips), sha256=DIGEST))
        if a.sp_scan:
            import ovl03b9_0708_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl03b9_0708_sp_scan.sp_scan(image_reloc, code, fixups, *a.scan_range)
        if a.unicorn:
            report['unicorn'] = differential(image_reloc, code, fixups, body_ips, f, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
