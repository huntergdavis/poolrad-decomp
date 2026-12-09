#!/usr/bin/env python3
"""OVL_03BD_0E08 (GAME.OVR unit 3BDh LoadWallSet) against the original bytes, as a composed closure.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate: the body, SYSTEM Str 1366, StrLoad 0B0B,
StrCat 0B98, Move 1685, FreeMem 0254, set IN 0DC0, Write 0919, Writeln 084A; 0802:0716 composed (file service, prompts,
QUIT); 0899:0059 ReadKey; 0899:0000 QUIT (Halt; never returns); 0464:00FF (re-proved in scope, through Dos.Intr); and
U40C:003B through the loaded overlay stub 0428:0025, with 003B's own closure (0464:0111/248E, 2595, 02A5, 0104).

The substrate is the merged U40C:003B audit's (ovl040c_003b_cpu_audit.build): the loader-expanded START.EXE at a test
base with its relocations, unit 40Ch at its segment, the 0716 composed audit's DOS file service, keyboard script, INT
21h 25h/35h/2Ch, ports, the logging INT 10h stub and real-byte Output driver stubs. Here unit 3BDh's code is loaded at its
own segment with its own fixups, and the 0428:0025 overlay stub's five bytes are, identically in both runs, a far JMP
(EAh) to unit 40Ch +003B: the INT 3Fh overlay manager is not executed (the one declared substitution). Archives are
routed by name: WALLDEF*.DAX and 8X8D*. FLAT: no EGA (A0000 is RAM), as the model's contract.
Compared, unmasked: CPU14 (raw outer FLAGS), ALL 1,048,576 RAM bytes, the file-service state and ordered log, the
ordered environment log and the end state. Coverage is required over the 0E08 span (starts and conditional outcomes,
with one pinned infeasible outcome). Media stay under ignored resources/."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl040c_003b_cpu_audit as W
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_03BD_0E08',)
ENTRY, END, RETF = 0x0E08, 0x109D, 0x109A
DIGEST = '88f8bcf2ed9b5333edc375d9acf1aa1e3f8d4203b1f5f4da1cf48297af60f88b'   # the whole 661-byte body [0E08,109D)
SEG3BD = 0x6C00
BUF = (0x8800, 0x0100)
STUB = (W.BASE + 0x428, 0x0025)
# Declared split (VP rule i19555, as system_real/u25_entry20 audits): the model follows pinned DOSBox-X, where a non-zero
# shift sets AF; raw Unicorn clears it. Accepted only when the outer FLAGS differ in AF alone, the model's AF is set and the
# original's last flags writer before the stop was this body's SHL DI,1 at 1091 (visible at the RETF; see the report).
AF_SPLIT_WRITERS = {0x1091}
FLAG_WRITERS = ('add', 'adc', 'sub', 'sbb', 'cmp', 'and', 'or', 'xor', 'inc', 'dec', 'shl', 'shr', 'mul', 'div', 'neg')
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'EXIT', 5: 'RUNERROR', 6: 'LIMIT', 7: 'PORT', 8: 'DIVIDE'}
SP_MIN = 0x0C38
REC = 0x30C
K = W.K
# 0F3C: the copy loop runs at least once (do-while), so n >= 1 and JBE 0F3F is always taken; 0F41 JMP 1061 is unreachable.
UNREACHABLE = {(0x0F3F, 0x0F41): 'n is the copy count of a do-while that runs at least once (size > 0 past 0E79), so 1 <= n'}
# Explicit compiler inputs (the stock source map resolves this argv exactly; the profile pins the count).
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
           'resident_464_bitmask', 'overlay_u3bd_wallset_0e08_cpu')


class Env0E08(ctypes.Structure):
    _fields_ = [('common', W.Env003B), ('max_loopbacks', ctypes.c_size_t)]


class Diag0E08(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int), ('service', ctypes.c_int),
                ('calls', ctypes.c_uint), ('loopbacks', ctypes.c_size_t), ('key', W.R.KeyDiag), ('quit', W.Q.QuitDiag),
                ('load', W.M.Diag), ('symbols', W.Diag003B)]


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u = units[0x3BD]
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    check(len(code) == 4619 and u['entries'][6] == ENTRY and u['memory_segment'] == 0x3D5, 'unit 3BDh code and entry 6')
    check(units[0x40C]['memory_segment'] == 0x428 and units[0x40C]['entries'][1] == 0x003B, 'stub 0428:0025 is unit 40Ch entry 1 (+003B)')
    body = code[ENTRY:END]
    check(sha256(body).hexdigest() == DIGEST, '0E08 identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins) == 258 and sum(i.size for i in ins) == len(body) and ins[-1].address == RETF and ins[-1].op_str == '4', 'extent')
    lc = [i for i in ins if i.mnemonic == 'lcall']
    check(len(lc) == 16 and all(i.address + 3 in u['fixups'] for i in lc), 'the 16 far calls are fixup-backed')
    check(sorted(f for f in u['fixups'] if ENTRY <= f < END) == sorted(i.address + 3 for i in lc), 'no other relocation in the span')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'call', 'ret')], 'no interrupt, port or near call')
    back = sorted((i.address, int(i.op_str, 16)) for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address)
    check(back == [(0x0F1A, 0x0EDF), (0x100C, 0x0F9F), (0x1012, 0x0F95), (0x105E, 0x0F49)], 'the four backward branches')
    members = [n for n in range(256) if code[0x0DE8 + (n >> 3)] & (1 << (n & 7))]
    check(members == [1, 2, 3], 'CS:0DE8 set')
    strings = {o: code[o + 1:o + 1 + code[o]] for o in (0x0DB4, 0x0DBC, 0x0DC1)}
    check(strings[0x0DB4] == b'WALLDEF' and strings[0x0DBC] == b'.dax', 'name constants')
    w = W.source()
    return dict(w=w, code=code, fixups=sorted(u['fixups']), decoded={i.address: i for i in ins}, body=body, strings=strings,
                digest=sha256(body).hexdigest())


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u3bd_wallset_0e08_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env0E08), ctypes.POINTER(Diag0E08)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'u3bd0e08.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def archive(rows):
    return None if rows is None else W.A716.archive(sorted(rows.items()))


def build(ctx, reloc, stub, o):
    rng = random.Random(o.get('seed', 0x3BD0E08))
    slot, wid = o.get('slot', 1), o.get('id', 7)
    m, c, spec = W.build(ctx['w'], reloc, stub, dict(o, slot=slot, disk=wid, blob=None, sp=o.get('sp', 0xF000)))
    m = bytearray(m)
    unit = bytearray(ctx['code'])
    for f in ctx['fixups']:
        struct.pack_into('<H', unit, f, (struct.unpack_from('<H', unit, f)[0] + W.BASE) & 0xFFFF)
    at = physical(SEG3BD, 0); m[at:at + len(unit)] = unit
    at = physical(*STUB); m[at:at + 5] = struct.pack('<BHH', 0xEA, 0x003B, W.OVSEG)          # the declared trampoline
    ds = W.BASE + W.SEG['data']
    put16(m, ds, 0x6A58, BUF[1]); put16(m, ds, 0x6A5A, BUF[0])
    for k in range(4 * REC + 0x400):
        m[physical(BUF[0], (BUF[1] + k) & 0xFFFF)] = rng.randrange(256)
    for k in range(4):
        put16(m, ds, 0x2722 + 2 * k, o.get('table', {}).get(k, rng.randrange(65536)))
    put16(m, ds, 0x272C, o.get('threshold', 0x80))
    for k in range(8):
        put16(m, ds, 0x6AAE + 4 * k, rng.randrange(65536)); put16(m, ds, 0x6AB0 + 4 * k, rng.randrange(65536))
    walls = o.get('walls')
    syms = o.get('syms', {})
    blobs = {'wall': archive({wid: walls}) if walls is not None else None, 'sym': archive(syms) if syms else None}
    spec.update(blobs=blobs, suffixes={'wall': 'WALLDEF', 'sym': '8X8D'})
    c.cs, c.ip = SEG3BD, ENTRY
    return bytes(m), c, spec


def run_unicorn(name, ctx, m, c, spec):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_INSN
    from unicorn import x86_const as RR
    Q, M = W.Q, W.M
    env = Q.Env(**M.ENVSPEC); fs = W.file_service(spec); script = list(spec['keys']); ahead = list(spec['typeahead'])
    uc = Uc(UC_ARCH_X86, UC_MODE_16); backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    for origin in (0, SIZE):
        uc.mem_map_ptr(origin, SIZE, 7, ctypes.addressof(backing))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    s = dict(stop=None, steps=0, last=None, writer=None); seen, edges = set(), set()
    SYS = W.SYS

    def code(em, address, size, user):
        cs = uc.reg_read(RR.UC_X86_REG_CS); ip = uc.reg_read(RR.UC_X86_REG_IP)
        if (cs, ip) == spec['ret']:
            s['stop'] = 'RETURN'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E2):
            s['stop'] = 'RUNERROR'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E9):
            s['stop'] = 'EXIT'; return uc.emu_stop()
        if (cs, ip) == (W.BASE + W.R.CRT, 0x014B):
            s['stop'] = 'BREAK'; return uc.emu_stop()
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (W.STUB_SEG, W.OVSEG, SEG3BD), f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG3BD and ENTRY <= ip < END:
            check(ip in ctx['decoded'], f'{name}: fetch off the decode {ip:04x}')
            if s['last'] is not None:
                prev = ctx['decoded'][s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    edges.add((s['last'], ip))
            seen.add(ip); s['last'] = ip
            if ctx['decoded'][ip].mnemonic in FLAG_WRITERS:
                s['writer'] = ip
        else:
            s['last'] = None; s['writer'] = 'callee'
        s['steps'] += 1
        if s['steps'] > 150000000:
            s['stop'] = 'RUNAWAY'; uc.emu_stop()

    def intr(em, intno, user):
        ax = uc.reg_read(RR.UC_X86_REG_AX); ah, al = ax >> 8, ax & 0xFF; fl = uc.reg_read(RR.UC_X86_REG_EFLAGS)
        if intno == 0:
            s['stop'] = 'DIVIDE'; return uc.emu_stop()
        if intno == 0x16:
            check(ah in (0x00, 0x01), f'ENV refusal {name}: INT 16h AH {ah:#x}')
            if ah == 0x01:
                env.log.append(('16', 1, ahead[0] if ahead else None))
                if ahead:
                    uc.reg_write(RR.UC_X86_REG_AX, ahead[0]); uc.reg_write(RR.UC_X86_REG_EFLAGS, fl & ~0x40)
                else:
                    uc.reg_write(RR.UC_X86_REG_EFLAGS, fl | 0x40)
                return
            src = ahead if ahead else script
            check(bool(src), f'ENV refusal {name}: INT 16h AH 00h with the script empty')
            k = src.pop(0); env.log.append(('16', 0, k)); uc.reg_write(RR.UC_X86_REG_AX, k); return
        check(intno == 0x21, f'ENV refusal {name}: INT {intno:#x}')
        if ah == 0x2C:
            cx, dx = env.gettime(); uc.reg_write(RR.UC_X86_REG_CX, cx); uc.reg_write(RR.UC_X86_REG_DX, dx); return
        if ah in (0x25, 0x35):
            sp = uc.reg_read(RR.UC_X86_REG_SP); ss_ = uc.reg_read(RR.UC_X86_REG_SS)
            for k, v in ((2, fl & 0xFFFF), (4, uc.reg_read(RR.UC_X86_REG_CS)), (6, uc.reg_read(RR.UC_X86_REG_IP))):
                uc.mem_write(physical(ss_, (sp - k) & 0xFFFF), struct.pack('<H', v))
            out = env.dos(ah, al, dict(ds=uc.reg_read(RR.UC_X86_REG_DS), dx=uc.reg_read(RR.UC_X86_REG_DX)))
            for k, v in out.items():
                uc.reg_write(dict(es=RR.UC_X86_REG_ES, bx=RR.UC_X86_REG_BX)[k], v)
            return
        check(ah in (0x3D, 0x3E, 0x3F, 0x42), f'ENV refusal {name}: INT 21h AH {ah:#x}')
        ds_, dx_ = uc.reg_read(RR.UC_X86_REG_DS), uc.reg_read(RR.UC_X86_REG_DX)
        nm = bytes(backing[physical(ds_, dx_):physical(ds_, dx_) + 80]).split(b'\0')[0].decode('latin-1') if ah == 0x3D else None
        at = physical(ds_, dx_)

        def write(chunk):
            for k, v in enumerate(chunk):
                backing[(at + k) % SIZE] = v
        cf, ax_out, dx_out = fs.call(ah, al, uc.reg_read(RR.UC_X86_REG_BX), uc.reg_read(RR.UC_X86_REG_CX), dx_, nm, write)
        uc.reg_write(RR.UC_X86_REG_AX, ax_out)
        if dx_out is not None:
            uc.reg_write(RR.UC_X86_REG_DX, dx_out)
        uc.reg_write(RR.UC_X86_REG_EFLAGS, (fl | 1) if cf else (fl & ~1))

    def port_in(em, port, size, user):
        check(port == 0x61 and size == 1, f'ENV refusal {name}: IN {port:#x}')
        env.log.append(('in', port, env.in61)); return env.in61

    def port_out(em, port, size, value, user):
        check(port in (0x40, 0x43, 0x61, 0xC0) and size == 1, f'ENV refusal {name}: OUT {port:#x}')
        env.log.append(('out', port, value))
    uc.hook_add(UC_HOOK_CODE, code); uc.hook_add(UC_HOOK_INTR, intr)
    uc.hook_add(UC_HOOK_INSN, port_in, None, 1, 0, RR.UC_X86_INS_IN)
    uc.hook_add(UC_HOOK_INSN, port_out, None, 1, 0, RR.UC_X86_INS_OUT)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=300000000)
    check(s['stop'] in ('RETURN', 'RUNERROR', 'EXIT', 'BREAK', 'DIVIDE'), f'original stop {name}: {s["stop"]}')
    return dict(stop=s['stop'], writer=s['writer'], fs=fs, env=env, seen=seen, edges=edges, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]),
                ram=bytes(backing))


def run_c(f, m, c, spec, max_loopbacks=1 << 20):
    """A port of the merged 003B audit's run_c: the same services and callbacks; only the outer env wraps it."""
    keep = []
    fs = W.file_service(spec)
    q, env = W.Q.c_env(W.M.ENVSPEC, keep, stub_at=(W.STUB_SEG, 0))
    video = W.B.c_video(keep, W.LOG_SEG, (W.STUB_SEG, 0), scratch=W.SCRATCH)
    q.video = video
    script, ahead = list(spec['keys']), list(spec['typeahead'])

    def kb(ctx, before, after):
        b = before[0]; ah = b.ax >> 8
        a = Cpu.from_buffer_copy(b); a.ip = (b.ip + 2) & 0xFFFF
        if ah == 0x01:
            env.log.append(('16', 1, ahead[0] if ahead else None))
            if ahead:
                a.ax = ahead[0]; a.flags = b.flags & ~0x40
            else:
                a.flags = b.flags | 0x40
            after[0] = a; return 0
        src = ahead if ahead else script
        if ah == 0x00 and src:
            k = src.pop(0); env.log.append(('16', 0, k)); a.ax = k; after[0] = a; return 0
        return 1
    kbfn = W.R.KB_FN(kb); keep.append(kbfn)
    ke = W.R.KeyEnv(q, kbfn, None, 64)

    def service(ctx, before, after):
        b = before[0]; nm = None
        if b.ax >> 8 == 0x3D:
            r = ctypes.cast(ctx, ctypes.POINTER(ctypes.c_uint8)); at = physical(b.ds, b.dx)
            nm = bytes(r[at:at + 80]).split(b'\0')[0].decode('latin-1')
        cf, ax, _ = fs.call(b.ax >> 8, b.ax & 0xFF, b.bx, 0, b.dx, nm)
        a = Cpu.from_buffer_copy(b); a.ax = ax; a.flags = (b.flags | 1) if cf else (b.flags & ~1); a.ip = (b.ip + 2) & 0xFFFF
        after[0] = a; return 0

    def read(ctx, before, after, buffer, length):
        b = before[0]

        def write(chunk):
            for k, v in enumerate(chunk[:length]):
                buffer[k] = v
        cf, ax, _ = fs.call(b.ax >> 8, b.ax & 0xFF, b.bx, b.cx, b.dx, None, write)
        a = Cpu.from_buffer_copy(b); a.ax = ax; a.flags = (b.flags | 1) if cf else (b.flags & ~1); a.ip = (b.ip + 2) & 0xFFFF
        after[0] = a; return 0

    def lseek(ctx, before, after):
        b = before[0]
        cf, ax, dx = fs.call(b.ax >> 8, b.ax & 0xFF, b.bx, b.cx, b.dx)
        a = Cpu.from_buffer_copy(b); a.ax = ax
        if dx is not None:
            a.dx = dx
        a.flags = (b.flags | 1) if cf else (b.flags & ~1); a.ip = (b.ip + 2) & 0xFFFF
        after[0] = a; return 0
    fns = (W.M.SERVICE_FN(service), W.A716.READ_FN(read), W.A716.SEEK_FN(lseek)); keep += fns
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag0E08()
    ctx = ctypes.cast(ram, ctypes.c_void_p)
    load = W.M.Env(W.A716.Env716(fns[1], None, fns[2], None, fns[2], None, 100000), W.M.FileEnv(fns[0], ctx, fns[0], ctx),
                 W.P.Env193(W.B.Env(video, None), ke), 100000, 1000000, spec['retries'], spec['max_seams'], spec['max_disk_prompts'])
    text = W.T.c_driver({(W.STUB_SEG, W.IN_STUB): spec.get('r_io', 0), (W.STUB_SEG, W.FLUSH_STUB): spec.get('r_flush', 0)}, False, keep)
    e = Env0E08(W.Env003B(W.VideoEnv(video, None), text, ke, load, 100000, 1 << 20), max_loopbacks)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(e), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), fs=fs, env=env, diag=d)


def sym_rows(rng, keys):
    return {k & 0xFF: W.header_block(rng, 2, 2, 1, 0x200) for k in keys}


def cases(rng=None):
    rng = rng or random.Random(0x3BD0E08)
    out = []

    def add(name, **kw):
        out.append((name, kw))
    walls = lambda n, extra=0: bytes(rng.randrange(256) for _ in range(n * REC + extra))
    for slot in (0, 4, 255):
        add(f'slot-{slot}-ignored', slot=slot, walls=walls(1))
    add('absent-file-notice', slot=1, walls=None, keys=(K['a'],))
    add('notice-hotkey', slot=2, walls=None, keys=(K['s'], K['a']), cur=1, saved=2)
    add('notice-ctrl-c', slot=1, walls=None, keys=(K['c'],), cur=2, saved=1)
    add('too-many-records', slot=3, walls=walls(2), keys=(K['a'],))
    add('too-many-slot1', slot=1, walls=walls(4), keys=(K['a'],))
    for slot, n in ((1, 1), (2, 1), (3, 1)):
        add(f'one-record-slot{slot}', slot=slot, id=7, walls=walls(n), syms=sym_rows(rng, [7]))
    add('two-records-slot1', slot=1, id=7, walls=walls(2), syms=sym_rows(rng, [71, 72]))
    add('three-records-slot1', slot=1, id=5, walls=walls(3), syms=sym_rows(rng, [51, 52, 53]))
    add('two-records-slot2', slot=2, id=9, walls=walls(2), syms=sym_rows(rng, [91, 92]))
    add('id0-two-records', slot=1, id=0, walls=walls(2), syms=sym_rows(rng, [101, 102]))
    add('id10-one-record', slot=1, id=10, walls=walls(1), syms=sym_rows(rng, [10]))
    add('partial-tail-slot3', slot=3, id=4, walls=walls(1, 5), syms=sym_rows(rng, [41, 42]))
    for thr in (0x0000, 0x00FF, 0x0100):
        add(f'threshold-{thr:04x}', slot=1, id=7, threshold=thr, walls=walls(1), syms=sym_rows(rng, [7]))
    add('sym-absent-quit', slot=1, id=7, walls=walls(1), syms={}, keys=(K['a'],))
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags{fl:04x}', slot=2, id=7, flags=fl, walls=walls(1), syms=sym_rows(rng, [7]))
    add('sp-min', slot=1, id=5, sp=SP_MIN, walls=walls(3), syms=sym_rows(rng, [51, 52, 53]))
    add('sp-max', slot=1, id=5, sp=0xFFF8, walls=walls(3), syms=sym_rows(rng, [51, 52, 53]))
    add('sp-min-notice', slot=1, sp=SP_MIN, walls=None, keys=(K['a'],))
    return out


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stats = dict(stops={}, calls=0, loopbacks=0, af_split=0); seen, edges = set(), set()
    for index, (name, o) in enumerate(specs):
        t0 = time.time()
        m, c, spec = build(ctx, reloc, stub, o)
        r = run_c(f, m, c, spec); d = r['diag']
        u = run_unicorn(name, ctx, m, c, spec)
        want = 'EXIT' if u['stop'] == 'BREAK' else u['stop']
        check(r['status'] == want, f'{name}: C {r["status"]} original {u["stop"]} (site {d.site_cs:04x}:{d.site:04x} status {d.status})')
        want_cpu = Cpu.from_buffer_copy(u['cpu'])
        if (r['cpu'].flags ^ want_cpu.flags) == 0x10 and r['cpu'].flags & 0x10 and u['writer'] in AF_SPLIT_WRITERS:
            want_cpu.flags |= 0x10; stats['af_split'] += 1
        W.A716.compare_cpu(name, r['cpu'], want_cpu)
        W.A716.compare_ram(name, r['ram'], u['ram'])
        check(r['fs'].state() == u['fs'].state(), f'{name}: file state'); check(r['fs'].log == u['fs'].log, f'{name}: file log')
        check(r['env'].log == u['env'].log, f'{name}: environment log')
        stats['stops'][want] = stats['stops'].get(want, 0) + 1; stats['calls'] += d.calls; stats['loopbacks'] += d.loopbacks
        seen |= u['seen']; edges |= u['edges']
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} calls, {d.loopbacks} loopbacks, {time.time() - t0:.1f}s',
              file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stats['stops'])
    decoded = ctx['decoded']
    check(seen == set(decoded) - {0x0F41}, f'starts missing {sorted(hex(a) for a in set(decoded) - seen - {0x0F41})}')
    cond = [i for i in decoded.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    missing = sorted(outcomes - edges - set(UNREACHABLE))
    check(not missing, f'outcomes missing {[f"{a:04X}->{b:04X}" for a, b in missing]}')
    return dict(cases=len(specs), end_states=dict(sorted(stats['stops'].items())), calls_composed=stats['calls'],
                loopbacks_taken=stats['loopbacks'], declared_af_splits=stats['af_split'], starts=f'{len(seen)}/{len(decoded)} (0F41 pinned unreachable)',
                outcomes=f'{len(outcomes & edges)}/{len(outcomes)}', unreachable={f'{a:04X}->{b:04X}': v for (a, b), v in UNREACHABLE.items()},
                cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0C28, 0x0C48, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u3bd-0e08-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = W.Q.load_image()
        ctx = source(); stub = W.B.assemble_stub(scratch=W.SCRATCH); reloc = W.Q.relocate(image, sites, W.BASE)
        report = dict(target=dict(span='unit 3BDh [0E08,109D)', bytes=len(ctx['body']), instructions=len(ctx['decoded']),
                                  sha256=ctx['digest'], strings={f'{k:04X}': v.decode('latin-1') for k, v in ctx['strings'].items()},
                                  stub=f'{STUB[0] - W.BASE:04X}:{STUB[1]:04X} -> far JMP 40Ch:003B (declared substitution)'))
        if a.sp_scan:
            import ovl03bd_0e08_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl03bd_0e08_sp_scan.sp_scan(ctx, reloc, stub, *a.scan_range)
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
