#!/usr/bin/env python3
"""OVL_040C_003B (GAME.OVR unit 40Ch symbol-set loader) against the original bytes, as a composed closure.

Re-proved in scope (no separate credit), executed as ORIGINAL bytes in the oracle and as generated C in the candidate:
  START.EXE resident 0464:[0111,02A5) (404 B / 154 instructions) and 0464:[248E,2595) (263 B / 95 instructions), and
  0464:00FF (video-mode restore, through Dos.Intr).
Composed through their merged models (credited or SYSTEM runtime): 0464:2595, 0464:02A5, 0802:0716 composed (its whole
cluster: file service, prompts, QUIT), 0899:0059 ReadKey, 0899:0000 QUIT (Halt; never returns), 0899:0104 idle, SYSTEM
set IN 0DC0, Str 1366, StrLoad 0B0B, StrCat 0B98, StrStore 0B25, Move 1685/0A3F, FillChar 16A8, GetMem 023F, FreeMem
0254, Write 0919 and Writeln 084A.

Oracle: the loader-expanded START.EXE at a test base with its relocation table; unit 40Ch's code at its own segment with
its own fixups; no byte patched. Declared environment, identical in both runs: the 0716 composed audit's DOS file service
(one archive, any name), keyboard script and INT 21h 25h/35h/2Ch, ports 40h/43h/61h/C0h, the logging INT 10h stub, and
real-byte Text driver stubs as Output's InOutFunc and FlushFunc. FLAT: no EGA (A0000 is RAM), as the model's contract.
Compared, unmasked: CPU14 (raw outer FLAGS), ALL 1,048,576 RAM bytes, the file-service state and ordered log, the ordered
environment log, and the end state. Coverage is required over all three generated spans. Media stay under resources/."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import res0802_0716_composed_audit as M
import res0802_0716_cpu_audit as A716
import res0802_0040_cpu_audit as B
import res0802_0193_cpu_audit as P
import res0899_readkey_0059_cpu_audit as R
import res0899_quit_0000_cpu_audit as Q
import system_text_write_cpu_audit as T
from overlay_inventory import find_units, parse_mz
from resident_loader_map import unpack
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_040C_003B',)
ENTRY, END = 0x003B, 0x013A
SPANS = {'003b': (0x003B, 0x013A, 106, 'ad7edbc4df929c7819866a03313aa025fa1a26f524969356106a904542af2297'),
         '0111': (0x0111, 0x02A5, 154, None), '248e': (0x248E, 0x2595, 95, None)}
BASE, STUB_SEG, LOG_SEG, SCRATCH, PSP = Q.BASE, Q.STUB_SEG, B.LOG_SEG, P.SCRATCH, R.PSP
SEG = Q.SEG
OVSEG = 0x6400
RES = BASE + 0x0464
SYS = BASE + SEG['system']
RET_TO = (0x9001, 0x7000)
IN_STUB, FLUSH_STUB, OUTPUT = 0x0200, 0x0220, 0x8608
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'EXIT', 5: 'RUNERROR', 6: 'LIMIT', 7: 'PORT'}
SP_MIN = 0x0B16
K = R.K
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


class VideoEnv(ctypes.Structure):
    _fields_ = [('video', Q.VIDEO_FN), ('context', ctypes.c_void_p)]


class Env003B(ctypes.Structure):
    _fields_ = [('video', VideoEnv), ('text', T.TextEnv), ('key', R.KeyEnv), ('load', M.Env), ('heap_steps', ctypes.c_uint),
                ('max_loopbacks', ctypes.c_size_t)]


class Diag2595(ctypes.Structure):
    _fields_ = [('freemem_status', ctypes.c_int), ('call_site', ctypes.c_uint16), ('calls', ctypes.c_uint)]


class Diag02A5(ctypes.Structure):
    _fields_ = [('move_calls', ctypes.c_int), ('move_status', ctypes.c_int)]


class Diag003B(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int), ('service', ctypes.c_int),
                ('calls', ctypes.c_uint), ('key', R.KeyDiag), ('quit', Q.QuitDiag), ('load', M.Diag), ('release', Diag2595),
                ('post', Diag02A5)]


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    u = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x40C]
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    check(len(code) == 690 and u['entries'] == [0x2AD, 0x3B, 0x15D], 'unit 40Ch code and entries')
    image = bytes(unpack(exe)[0]); res = image[0x464 * 16:0x464 * 16 + 0x2700]
    md = Cs(CS_ARCH_X86, CS_MODE_16); out = dict(code=code, fixups=sorted(u['fixups']), spans={}, digests={})
    for name, (lo, hi, n, digest) in SPANS.items():
        blob = (code if name == '003b' else res)[lo:hi]
        ins = list(md.disasm(blob, lo))
        check(len(ins) == n and sum(i.size for i in ins) == len(blob) and ins[-1].mnemonic == 'retf', f'{name} extent')
        if digest:
            check(sha256(blob).hexdigest() == digest, f'{name} identity')
        check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'ret')], f'{name}: no interrupt, port or near RET')
        check(not [i for i in ins if i.mnemonic.startswith(('j', 'loop')) and i.mnemonic != 'jmp' and int(i.op_str, 16) <= i.address]
              and not [i for i in ins if i.mnemonic == 'jmp' and int(i.op_str, 16) <= i.address], f'{name}: no backward branch')
        out['spans'][name] = {i.address: i for i in ins}; out['digests'][name] = sha256(blob).hexdigest()
    lc = [(i.address, i.op_str) for i in out['spans']['003b'].values() if i.mnemonic == 'lcall']
    check(all(a + 3 in u['fixups'] for a, _ in lc) and len(lc) == 17, 'the 17 far calls of 003B are fixup-backed')
    members = [n for n in range(256) if code[n >> 3] & (1 << (n & 7))]
    out['members'] = members
    out['strings'] = {o: code[o + 1:o + 1 + code[o]] for o in (0x20, 0x25, 0x39)}
    return out


def library(directory, sp_min=None):
    path = directory / ('u40c003b_scan.so' if sp_min is not None else 'u40c003b.so')
    extra = [f'-DPR_U40C_003B_SP_MIN={sp_min:#06x}u'] if sp_min is not None else []
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include'), *extra, *[str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES],
                    '-o', str(path)], check=True)
    lib = ctypes.CDLL(str(path)); f = lib.pr_u40c_symbols_003b_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env003B),
                  ctypes.POINTER(Diag003B)]
    f.restype = ctypes.c_int
    return f


def block(header, data):
    return bytes(header) + bytes(data)


def build(ctx, reloc, stub, o):
    blobs = {'b1': A716.archive([(o.get('disk', 7), o['blob'])]) if o.get('blob') is not None else None}
    sp = o.get('sp', 0xF000)
    m, c, spec = M.build(reloc, stub, dict(blob=None, block_id=0, flag557c=o.get('f557c', 1), heap_paras=o.get('heap_paras', 0x2000),
                                           flags=o.get('flags', 2), sp=sp, regs=o.get('regs'), ss=Q.SS, base=BASE, heap=A716.HEAP,
                                           ret=RET_TO, ds_name=b'ECL', first_handle=5, keys=o.get('keys', (K['a'],)),
                                           typeahead=o.get('typeahead', ()), appear_after=o.get('appear_after'), gone_from=None))
    ds = BASE + SEG['data']
    unit = bytearray(ctx['code'])
    for f in ctx['fixups']:
        struct.pack_into('<H', unit, f, (struct.unpack_from('<H', unit, f)[0] + BASE) & 0xFFFF)
    at = physical(OVSEG, 0); m[at:at + len(unit)] = unit
    m[physical(ds, 0x5376)] = o.get('digit', 3)
    if 'mode' in o:                     # display/alloc mode: 0 single plane, 1 doubled + aux (+13h) block, other doubled
        m[physical(ds, 0x4A1E)] = o['mode']
    slot = o.get('slot', ctx['members'][0])
    prior = o.get('prior', (0, 0))
    put16(m, ds, 0x5E3A + 4 * slot, prior[0]); put16(m, ds, 0x5E3C + 4 * slot, prior[1])
    # Output's TextRec (buffer at +80h; drivers in the stub segment), InOutRes, ReadKey/QUIT state
    for off, v in ((0, 5), (2, 0xD7B2), (4, 0x80), (6, 0), (8, 0), (0x0A, 0), (0x0C, OUTPUT + 0x80), (0x0E, ds),
                   (0x10, 0), (0x12, 0), (0x14, IN_STUB), (0x16, STUB_SEG), (0x18, FLUSH_STUB), (0x1A, STUB_SEG)):
        put16(m, ds, OUTPUT + off, v)
    put16(m, ds, 0x4426, 0)
    s0, s1 = T.stub(o.get('r_io', 0)), T.stub(o.get('r_flush', 0))
    at = physical(STUB_SEG, IN_STUB); m[at:at + len(s0)] = s0
    at = physical(STUB_SEG, FLUSH_STUB); m[at:at + len(s1)] = s1
    m[physical(ds, 0x5372)] = o.get('cur', 1); m[physical(ds, 0x5373)] = o.get('saved', 0)
    put16(m, ds, 0x5374, 1); put16(m, ds, 0x2612, 0); m[physical(ds, 0x4A1C)] = o.get('vmode', 3)
    m[physical(ds, 0x49F7)] = 0; m[physical(ds, 0x8501)] = 0; m[physical(ds, 0x8502)] = o.get('brk', 0)
    put16(m, ds, 0x4422, PSP)
    tail = o.get('tail', b' STING')
    m[physical(PSP, 0x80)] = len(tail)
    for k, ch in enumerate(tail + b'\r'):
        m[physical(PSP, 0x81 + k)] = ch
    m[physical(0x0040, 0x0049)] = 0x5A
    for k, w in enumerate((RET_TO[1], RET_TO[0], 0xA500 | slot, 0xA500 | o.get('disk', 7))):
        put16(m, Q.SS, (sp + 2 * k) & 0xFFFF, w)
    c.cs, c.ip = OVSEG, ENTRY
    spec.update(blobs=blobs, suffixes={'b1': ''}, ret=RET_TO, sp=sp, keys=list(o.get('keys', (K['a'],))),
                typeahead=list(o.get('typeahead', ())))
    return m, c, spec


def file_service(spec):
    from ovl_006f_0ec4_cpu_audit import Routed
    return Routed(spec['blobs'], spec['suffixes'], first_handle=spec['first_handle'], appear_after=spec['appear_after'],
                  gone_from=spec['gone_from'], seek_fail=spec['seek_fail'])


def run_unicorn(name, ctx, m, c, spec):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_INSN
    from unicorn import x86_const as RR
    env = Q.Env(**M.ENVSPEC); fs = file_service(spec); script = list(spec['keys']); ahead = list(spec['typeahead'])
    uc = Uc(UC_ARCH_X86, UC_MODE_16); backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    for origin in (0, SIZE):
        uc.mem_map_ptr(origin, SIZE, 7, ctypes.addressof(backing))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    s = dict(stop=None, steps=0, last=None)
    seen = {k: set() for k in SPANS}; edges = {k: set() for k in SPANS}

    def where(cs, ip):
        if cs == OVSEG and ENTRY <= ip < END:
            return '003b'
        if cs == RES:
            for k in ('0111', '248e'):
                if SPANS[k][0] <= ip < SPANS[k][1]:
                    return k
        return None

    def code(em, address, size, user):
        cs = uc.reg_read(RR.UC_X86_REG_CS); ip = uc.reg_read(RR.UC_X86_REG_IP)
        if (cs, ip) == spec['ret']:
            s['stop'] = 'RETURN'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E2):
            s['stop'] = 'RUNERROR'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E9):
            s['stop'] = 'EXIT'; return uc.emu_stop()
        if (cs, ip) == (BASE + R.CRT, 0x014B):
            s['stop'] = 'BREAK'; return uc.emu_stop()
        check(BASE <= cs < BASE + 0x1000 or cs in (STUB_SEG, OVSEG), f'escape {name} {cs:04x}:{ip:04x}')
        k = where(cs, ip)
        if k is not None:
            check(ip in ctx['spans'][k], f'{name}: fetch off the {k} decode {ip:04x}')
            if s['last'] is not None and s['last'][0] == k:
                prev = ctx['spans'][k][s['last'][1]]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    edges[k].add((s['last'][1], ip))
            seen[k].add(ip); s['last'] = (k, ip)
        else:
            s['last'] = None
        s['steps'] += 1
        if s['steps'] > 90000000:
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
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=200000000)
    check(s['stop'] in ('RETURN', 'RUNERROR', 'EXIT', 'BREAK', 'DIVIDE'), f'original stop {name}: {s["stop"]}')
    return dict(stop=s['stop'], fs=fs, env=env, seen=seen, edges=edges, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]),
                ram=bytes(backing))


def run_c(f, m, c, spec):
    keep = []
    fs = file_service(spec)
    q, env = Q.c_env(M.ENVSPEC, keep, stub_at=(STUB_SEG, 0))
    video = B.c_video(keep, LOG_SEG, (STUB_SEG, 0), scratch=SCRATCH)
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
    kbfn = R.KB_FN(kb); keep.append(kbfn)
    ke = R.KeyEnv(q, kbfn, None, 64)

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
    fns = (M.SERVICE_FN(service), A716.READ_FN(read), A716.SEEK_FN(lseek)); keep += fns
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag003B()
    ctx = ctypes.cast(ram, ctypes.c_void_p)
    load = M.Env(A716.Env716(fns[1], None, fns[2], None, fns[2], None, 100000), M.FileEnv(fns[0], ctx, fns[0], ctx),
                 P.Env193(B.Env(video, None), ke), 100000, 1000000, spec['retries'], spec['max_seams'], spec['max_disk_prompts'])
    text = T.c_driver({(STUB_SEG, IN_STUB): spec.get('r_io', 0), (STUB_SEG, FLUSH_STUB): spec.get('r_flush', 0)}, False, keep)
    e = Env003B(VideoEnv(video, None), text, ke, load, 100000, 1 << 20)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(e), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), fs=fs, env=env, diag=d)


def header_block(rng, rows, cols, depth, extra=0):
    hdr = bytearray(0x11)
    struct.pack_into('<HHHHB', hdr, 0, rows, cols, rng.randrange(65536), rng.randrange(65536), depth)
    hdr[9:0x11] = bytes(rng.randrange(256) for _ in range(8))
    return bytes(hdr) + bytes(rng.randrange(256) for _ in range(extra))


def cases(ctx, rng=None):
    rng = rng or random.Random(0x40C003B)
    out = []
    mem = ctx['members']
    non = [n for n in range(256) if n not in mem]

    def add(name, **kw):
        out.append((name, kw))
    add('not-a-member', slot=non[0], blob=header_block(rng, 2, 2, 1, 64))
    add('not-a-member-high', slot=non[-1], blob=header_block(rng, 2, 2, 1, 64))
    for rows, cols, depth in ((1, 1, 1), (2, 2, 1), (8, 1, 1), (8, 8, 1), (4, 2, 4)):
        add(f'load-{rows}x{cols}x{depth}', slot=mem[0], blob=header_block(rng, rows, cols, depth, 0x400))
    for slot in mem[1:4]:
        add(f'slot-{slot:02x}', slot=slot, blob=header_block(rng, 2, 2, 1, 0x200))
    add('absent-file-then-quit', slot=mem[0], blob=None, keys=(K['a'],))
    add('absent-file-hotkey', slot=mem[0], blob=None, keys=(K['s'], K['a']), cur=1, saved=2)
    add('absent-file-ctrl-c', slot=mem[0], blob=None, keys=(K['c'],), cur=2, saved=1)
    for digit, disk in ((0, 1), (9, 99), (255, 255)):
        add(f'digits-{digit}-{disk}', slot=mem[0], digit=digit, disk=disk, blob=header_block(rng, 2, 2, 1, 0x200))
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags{fl:04x}', slot=mem[0], flags=fl, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-min', slot=mem[0], sp=SP_MIN, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-max', slot=mem[0], sp=0xFFF8, blob=header_block(rng, 2, 2, 1, 0x200))
    add('sp-min-absent', slot=mem[0], sp=SP_MIN, blob=None, keys=(K['a'],))
    add('preload-release', slot=mem[0], preload=header_block(rng, 4, 2, 1, 0x200), blob=header_block(rng, 2, 2, 1, 0x200))
    for mode in (1, 2, 0xFF):
        add(f'mode-{mode:02x}-load', slot=mem[0], mode=mode, blob=header_block(rng, 2, 2, 1, 0x200))
    add('mode-01-load-8x8x2', slot=mem[0], mode=1, blob=header_block(rng, 8, 8, 2, 0x800))
    add('mode-01-preload-release', slot=mem[0], mode=1, preload=header_block(rng, 4, 2, 1, 0x200), blob=header_block(rng, 2, 2, 1, 0x200))
    return out


def preload(ctx, reloc, stub, o):
    """A real prior load: the original 003B runs once with the first archive; its RAM (with the allocated object at the
    slot pointer) is the start state of the case, whose second load releases that object through 2595."""
    m0, c0, spec0 = build(ctx, reloc, stub, dict(o, blob=o['preload']))
    u0 = run_unicorn('preload', ctx, m0, c0, spec0)
    check(u0['stop'] == 'RETURN', f'preload stop {u0["stop"]}')
    m, c, spec = build(ctx, reloc, stub, o)
    ds = BASE + SEG['data']; slot = o['slot']
    ram = bytearray(u0['ram'])
    ptr = ram[physical(ds, 0x5E3A + 4 * slot):physical(ds, 0x5E3A + 4 * slot) + 4]
    check(ptr != b'\0\0\0\0', 'preload produced an object')
    # keep the prior load's heap and object; take the new case's frame, stack and file state
    for k in range(4):
        put16(ram, Q.SS, (o.get('sp', 0xF000) + 2 * k) & 0xFFFF, struct.unpack_from('<H', m, physical(Q.SS, (o.get('sp', 0xF000) + 2 * k) & 0xFFFF))[0])
    return bytes(ram), c, spec


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases(ctx) if not only or any(t in x[0] for t in only)]
    stats = dict(stops={}, calls=0); seen = {k: set() for k in SPANS}; edges = {k: set() for k in SPANS}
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
        for k in SPANS:
            seen[k] |= u['seen'][k]; edges[k] |= u['edges'][k]
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} calls, {time.time() - t0:.1f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stats['stops'])
    pin_unreachable(ctx['spans'])
    cover = {}
    for k in SPANS:
        decoded = ctx['spans'][k]
        check(seen[k] == set(decoded), f'{k}: starts missing {sorted(hex(a) for a in set(decoded) - seen[k])}')
        cond = [i for i in decoded.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
        outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
        declared = {(x, y) for (kk, x, y) in UNREACHABLE if kk == k}
        check(not (declared & edges[k]), f'{k}: a declared-unreachable outcome was reached')
        missing = sorted(outcomes - edges[k])
        check(set(missing) == declared, f'{k}: outcomes missing {[(hex(a), hex(b)) for a, b in sorted(set(missing) - declared)]}')
        cover[k] = dict(starts=f'{len(seen[k])}/{len(decoded)}', outcomes=f'{len(outcomes) - len(missing)}/{len(outcomes)}',
                        unreachable_declared=[f'{a:04X}->{b:04X}' for a, b in missing])
    return dict(cases=len(specs), end_states=dict(sorted(stats['stops'].items())), calls_composed=stats['calls'], coverage=cover,
                cpu_words=14, ram_bytes=SIZE, flag_masks=0)


# Conditional outcomes no input of this closure can reach, each statically pinned from the bytes below (fail closed both ways).
UNREACHABLE = {('248e', 0x2520, 0x258F): '003B pushes the constant 1 (00A7 MOV AL,1; 00A9 PUSH AX) as 0111 [BP+0Ch]; 0111 forwards that '
               'byte unchanged (0215 MOV AL,[BP+0Ch]; 0218 PUSH AX) as 248E [BP+0Ah]; 251C AND AL,1 leaves 1, so 2520 JBE is never taken'}


def pin_unreachable(spans):
    def ins(k, a):
        i = spans[k][a]
        return i.mnemonic, i.op_str
    check([ins('003b', 0x00A7), ins('003b', 0x00A9)] == [('mov', 'al, 1'), ('push', 'ax')], '003B pushes constant 1 for 0111 [BP+0Ch]')
    check([ins('0111', 0x0215), ins('0111', 0x0218)] == [('mov', 'al, byte ptr [bp + 0xc]'), ('push', 'ax')], '0111 forwards [BP+0Ch]')
    check(not [a for a, i in spans['0111'].items() if '[bp + 0xc]' in i.op_str and i.op_str.split(',')[0].strip().endswith('[bp + 0xc]')],
          '0111 never writes its [BP+0Ch]')
    check([ins('248e', a) for a in (0x2519, 0x251C, 0x251E, 0x2520)] ==
          [('mov', 'al, byte ptr [bp + 0xa]'), ('and', 'al, 1'), ('or', 'al, al'), ('jbe', '0x258f')], '248E bit test')


def sp_scan(ctx, reloc, stub, lo=0x0A00, hi=0x0C00, step=1):
    """With the outer refusal disabled, find the lowest entry SP at which no nested model refuses, on the deepest paths."""
    with tempfile.TemporaryDirectory(prefix='u40c-003b-scan-') as tmp:
        g = library(Path(tmp), sp_min=2)
        rng = random.Random(1); worst = None
        for name, o in (('load', dict(slot=ctx['members'][0], blob=header_block(rng, 2, 2, 1, 0x200))),
                        ('absent', dict(slot=ctx['members'][0], blob=None, keys=(K['a'],)))):
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = build(ctx, reloc, stub, dict(o, sp=sp))
                if run_c(g, m, c, spec)['status'] not in ('RETURN', 'EXIT'):
                    bad.append(sp)
            top = max(bad) if bad else None
            worst = top if worst is None or (top is not None and top > worst) else worst
            print(f'sp-scan {name}: nested refusals up to {top and hex(top)}', file=sys.stderr, flush=True)
    return dict(scanned=f"{lo:04X}..{hi - 1:04X} step {step}", highest_nested_refusal=worst and f'{worst:04X}', sp_min=f'{SP_MIN:04X}')


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u40c-003b-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = Q.load_image()
        ctx = source(); stub = B.assemble_stub(scratch=SCRATCH); reloc = Q.relocate(image, sites, BASE)
        report = dict(target=dict(span='unit 40Ch [003B,013A)', bytes=0xFF, instructions=106, digests=ctx['digests'],
                                  set_members=ctx['members'], strings={f'{k:04X}': v.decode('latin-1') for k, v in ctx['strings'].items()},
                                  closure=dict(reproved_in_scope=['RES_0464_0111 404B/154', 'RES_0464_248E 263B/95', 'RES_0464_00FF'],
                                               credited=['RES_0464_2595', 'RES_0464_02A5', 'RES_0802_0716 (composed)', 'RES_0899_0104',
                                                         'RES_0899_0000 (QUIT: Halt, EXIT; never a return)', 'RES_0899_0059'])))
        if a.sp_scan:
            report['sp_scan'] = sp_scan(ctx, reloc, stub, lo=0x0B00, hi=0x0B30, step=1)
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
