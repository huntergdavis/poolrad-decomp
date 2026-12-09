#!/usr/bin/env python3
"""OVL_0025_0A74 (GAME.OVR unit 25h class-1 ECL store hook) against the original bytes, as a composed closure.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate: unit 25h +[0A74,0C77) (515 bytes, 163
instructions, RETF 4), resident 0802:[094A,095D) (19 bytes, 8 instructions, RETF 2: the credited DAX disk-selector push
called at +0C03), and U3BD:0E08 LoadWallSet through the loaded overlay stub 03D5:003E (called at +0C26, +0C49, +0C6C),
together with 0E08's full merged closure (SYSTEM runtime, 0802:0716 composed loader, 0899:0059 ReadKey, 0899:0000 QUIT,
0464:00FF and U40C:003B through 0428:0025 with 0464:0111/248E/2595/02A5 and 0899:0104).

The substrate is ovl03bd_0e08_cpu_audit.build: the loader-expanded START.EXE at W.BASE with relocations, unit 40Ch at
W.OVSEG, unit 3BDh at E08.SEG3BD, and here unit 25h at SEG25 with its fixups. Both overlay stubs (03D5:003E -> 3BDh:0E08
and 0428:0025 -> 40Ch:003B) are populated identically in both runs with 5-byte far JMPs (EAh); the INT 3Fh overlay
manager is not executed (the declared substitution). FLAT: no EGA (A0000..AFFFF excluded by contract).
Compared, unmasked: CPU14 (raw outer FLAGS, with only 0E08's declared SHL DI,1 AF split at 3BDh:1091 when LoadWallSet
returns), ALL 1,048,576 RAM bytes, file-service state and ordered log, ordered environment log and end state. Full
163/163 start and 56/56 conditional-outcome coverage on 0A74 plus 8/8 start coverage on 0802:094A is required."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl040c_003b_cpu_audit as W
import ovl03bd_0e08_cpu_audit as E08
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_0025_0A74',)
ENTRY, END, RETF = 0x0A74, 0x0C77, 0x0C74
DIGEST = '258b587e214213205991b5eb810131948000e266d244bf086a7b427bb8bf0938'       # unit 25h [0A74,0C77), 515 bytes
SEL_START, SEL_END, SEL_RETF = 0x094A, 0x095D, 0x095A
SEL_DIGEST = '9cb0afed6f73df887b61f47778db5d55bd9063b59c8f6067ab0c38ec3350d205'   # 0802:[094A,095D), 19 bytes
SEG25 = 0xB400
REC_AT = (0xB800, 0x0040)
RES_0802 = W.BASE + 0x0802
STUB_0E08 = (W.BASE + 0x03D5, 0x003E)
# Declared split inherited from OVL_03BD_0E08 (VP rule i19555): 0A74 and 094A have zero undefined-flag writers; when
# LoadWallSet returns, its last flags writer SHL DI,1 at 3BDh:1091 remains live across 0E08's RETF 4 and 0A74's
# JMP/MOV SP,BP/POP BP/RETF 4 epilogue. Accepted only when outer FLAGS differ in AF alone, C sets AF and Unicorn's last
# flags writer was (SEG3BD, 0x1091).
AF_SPLIT_WRITERS = {(E08.SEG3BD, 0x1091)}
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'EXIT', 5: 'RUNERROR', 6: 'LIMIT', 7: 'PORT'}
SP_MIN = 0x0C44
REC = E08.REC
K = W.K
# Explicit compiler inputs (59 sources; pinned in checker_execution_profiles.json).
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
           'resident_464_bitmask', 'overlay_u3bd_wallset_0e08_cpu', 'overlay_u25_store_hook_0a74_cpu')


class Diag0A74(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int),
                ('calls', ctypes.c_uint), ('wallset', E08.Diag0E08)]


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u = units[0x25]
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    check(len(code) == 8730 and u['memory_segment'] == 0x2B, 'unit 25h code and stub segment')
    check(units[0x3BD]['memory_segment'] == 0x3D5 and units[0x3BD]['entries'][6] == 0x0E08, 'stub 03D5:003E is unit 3BDh entry 6 (+0E08)')
    check(units[0x3B9]['memory_segment'] == 0x3D0, 'unit 3B9h stub segment is 03D0 (not called by 0A74)')
    body = code[ENTRY:END]
    check(sha256(body).hexdigest() == DIGEST, '0A74 identity')
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    ins = list(md.disasm(body, ENTRY))
    check(len(ins) == 163 and sum(i.size for i in ins) == len(body) and ins[-1].address == RETF and ins[-1].op_str == '4', '0A74 extent')
    lc = [i for i in ins if i.mnemonic == 'lcall']
    check([(i.address, i.op_str) for i in lc] == [
        (0x0C03, '0x802, 0x94a'), (0x0C26, '0x3d5, 0x3e'), (0x0C49, '0x3d5, 0x3e'), (0x0C6C, '0x3d5, 0x3e')
    ], 'the four far calls of 0A74')
    check(sorted(f for f in u['fixups'] if ENTRY <= f < END) == [0x0C06, 0x0C29, 0x0C4C, 0x0C6F], 'exact four fixups in 0A74 span')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'call', 'ret')], 'no interrupt, port or near call/ret in 0A74')
    check(not [i for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch in 0A74')
    unpacked, sites = W.Q.load_image()                       # loader-expanded START.EXE (identity-checked) + relocation sites
    sel_body = bytes(unpacked[0x802 * 16 + SEL_START:0x802 * 16 + SEL_END])
    check(sha256(sel_body).hexdigest() == SEL_DIGEST, '0802:094A identity')
    sel_ins = list(md.disasm(sel_body, SEL_START))
    check(len(sel_ins) == 8 and sum(i.size for i in sel_ins) == len(sel_body) and sel_ins[-1].address == SEL_RETF and sel_ins[-1].op_str == '2',
          '0802:094A extent')
    check(not [s for s in sites if 0x802 * 16 + SEL_START - 1 <= s < 0x802 * 16 + SEL_END], '0802:094A has zero relocations')
    e08 = E08.source()
    return dict(e08=e08, code=code, fixups=sorted(u['fixups']), decoded={i.address: i for i in ins},
                decoded_094a={i.address: i for i in sel_ins}, body=body, digest=DIGEST, sel_digest=SEL_DIGEST)


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u25_store_hook_0a74_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(E08.Env0E08), ctypes.POINTER(Diag0A74)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'u25_0a74.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def build(ctx, reloc, stub, o):
    rng = random.Random(o.get('seed', 0x00250A74))
    addr, val = o['address'] & 0xFFFF, o['value'] & 0xFFFF
    sp = o.get('sp', 0xF000)
    slot = {0x6E22: 1, 0x6E24: 2, 0x6E26: 3}.get(addr, 1)
    wid = (val & 0x7F) if addr in (0x6E22, 0x6E24, 0x6E26) and val > 0x80 else o.get('id', 7)
    m, c, spec = E08.build(ctx['e08'], reloc, stub, dict(o, slot=slot, id=wid, sp=sp))
    m = bytearray(m)
    unit = bytearray(ctx['code'])
    for f in ctx['fixups']:
        struct.pack_into('<H', unit, f, (struct.unpack_from('<H', unit, f)[0] + W.BASE) & 0xFFFF)
    at = physical(SEG25, 0); m[at:at + len(unit)] = unit
    at = physical(*STUB_0E08); m[at:at + 5] = struct.pack('<BHH', 0xEA, E08.ENTRY, E08.SEG3BD)
    ds = W.BASE + W.SEG['data']
    rec_seg, rec_off = o.get('rec_at', REC_AT)
    put16(m, ds, 0x5D92, rec_off); put16(m, ds, 0x5D94, rec_seg)
    for k in range(0x140):
        m[physical(rec_seg, (rec_off + k) & 0xFFFF)] = rng.randrange(256)
    m[physical(ds, 0x84D3)] = o.get('b84d3', 0x5A)
    m[physical(ds, 0x84D2)] = o.get('b84d2', 0xA5)
    m[physical(ds, 0x5376)] = o.get('digit', 3)
    m[physical(ds, 0x5377)] = o.get('prev_digit', 0x77)
    for k, w in enumerate((W.RET_TO[1], W.RET_TO[0], val, addr)):
        put16(m, W.Q.SS, (sp + 2 * k) & 0xFFFF, w)
    c.cs, c.ip = SEG25, ENTRY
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
    s = dict(stop=None, steps=0, last=None, writer=None)
    seen, edges, seen_094a = set(), set(), set()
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
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (W.STUB_SEG, W.OVSEG, E08.SEG3BD, SEG25),
              f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG25 and ENTRY <= ip < END:
            check(ip in ctx['decoded'], f'{name}: fetch off 0A74 decode {ip:04x}')
            if s['last'] is not None:
                prev = ctx['decoded'][s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    edges.add((s['last'], ip))
            seen.add(ip); s['last'] = ip
            if ctx['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                s['writer'] = (cs, ip)
        else:
            s['last'] = None
            if cs == RES_0802 and SEL_START <= ip < SEL_END:
                check(ip in ctx['decoded_094a'], f'{name}: fetch off 094A decode {ip:04x}')
                seen_094a.add(ip)
            elif cs == E08.SEG3BD and E08.ENTRY <= ip < E08.END:
                if ctx['e08']['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                    s['writer'] = (cs, ip)
            elif (cs, ip) != STUB_0E08:
                s['writer'] = 'callee'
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
    return dict(stop=s['stop'], writer=s['writer'], fs=fs, env=env, seen=seen, edges=edges, seen_094a=seen_094a,
                cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]), ram=bytes(backing))


def run_c(f, m, c, spec, max_loopbacks=1 << 20):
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
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag0A74()
    ctx = ctypes.cast(ram, ctypes.c_void_p)
    load = W.M.Env(W.A716.Env716(fns[1], None, fns[2], None, fns[2], None, 100000), W.M.FileEnv(fns[0], ctx, fns[0], ctx),
                 W.P.Env193(W.B.Env(video, None), ke), 100000, 1000000, spec['retries'], spec['max_seams'], spec['max_disk_prompts'])
    text = W.T.c_driver({(W.STUB_SEG, W.IN_STUB): spec.get('r_io', 0), (W.STUB_SEG, W.FLUSH_STUB): spec.get('r_flush', 0)}, False, keep)
    e = E08.Env0E08(W.Env003B(W.VideoEnv(video, None), text, ke, load, 100000, 1 << 20), max_loopbacks)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(e), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), fs=fs, env=env, diag=d)


def cases(rng=None):
    rng = rng or random.Random(0x00250A74)
    out = []

    def add(name, address, value, **kw):
        out.append((name, dict(address=address, value=value, seed=0x250A74 + len(out), **kw)))
    walls = lambda n, extra=0: bytes(rng.randrange(256) for _ in range(n * REC + extra))
    syms = lambda keys: E08.sym_rows(rng, keys)
    add('flag-84d3-zero', 0x6B00, 0x0000)
    add('flag-84d3-nonzero', 0x6B00, 0x1234)
    add('below-range-6b1f', 0x6B1F, 0x0042)
    add('range-low-6b20', 0x6B20, 0xAA11)
    add('range-mid-6b48', 0x6B48, 0xBB55)
    add('range-high-6b70', 0x6B70, 0xCC99)
    add('above-range-6b71', 0x6B71, 0x0077)
    add('wrap-below-6aff', 0x6AFF, 0x0033)
    add('b8-le-b2', 0x6BB8, 0x00B2)
    add('b8-gt-b2', 0x6BB8, 0x00B3)
    add('b8-high-word', 0x6BB8, 0x0210)
    add('word-6bbb', 0x6BBB, 0x1357)
    add('word-6bbd', 0x6BBD, 0x2468)
    add('word-6bbf', 0x6BBF, 0x9BDF)
    add('word-6bc1', 0x6BC1, 0xCAFE)
    add('word-6bc3', 0x6BC3, 0xBEEF)
    add('word-6bf7', 0x6BF7, 0x4321)
    add('byte-6bf9', 0x6BF9, 0xFF6E)
    add('c00-zero', 0x6C00, 0x0000)
    add('c00-low-nonzero', 0x6C00, 0x007F)
    add('c00-ge80-not87', 0x6C00, 0x0080)
    add('c00-eq87', 0x6C00, 0x0087)
    add('c0c-zero', 0x6C0C, 0x0000)
    add('c0c-80', 0x6C0C, 0x0080)
    add('c0c-81', 0x6C0C, 0x0081)
    add('c0c-unmatched', 0x6C0C, 0x0082)
    add('selector-094a-low', 0x6E12, 0x0002, digit=5, prev_digit=9)
    add('selector-094a-highbyte', 0x6E12, 0xFE04, digit=2, prev_digit=8)
    add('wall-slot1-skip-80', 0x6E22, 0x0080)
    add('wall-slot1-load1', 0x6E22, 0x0087, walls=walls(1), syms=syms([7]))
    add('wall-slot1-load3-id0', 0x6E22, 0x0100, walls=walls(3), syms=syms([101, 102, 103]))
    add('wall-slot2-skip-00', 0x6E24, 0x0000)
    add('wall-slot2-load2', 0x6E24, 0xFF89, walls=walls(2), syms=syms([91, 92]))
    add('wall-slot3-skip-7f', 0x6E26, 0x007F)
    add('wall-slot3-load1', 0x6E26, 0x0084, digit=1, walls=walls(1), syms=syms([4]))
    add('wall-unmatched-6e27', 0x6E27, 0x0099)
    add('wall-slot1-absent-exit', 0x6E22, 0x0087, walls=None, keys=(K['a'],))
    add('wall-slot3-overcount-exit', 0x6E26, 0x0084, walls=walls(2), keys=(K['a'],))
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-record-{fl:04x}', 0x6BB8, 0x00B3, flags=fl)
        add(f'flags-094a-{fl:04x}', 0x6E12, 0x0003, flags=fl)
        add(f'flags-wall-{fl:04x}', 0x6E24, 0x0087, flags=fl, walls=walls(1), syms=syms([7]))
    add('sp-min', 0x6E22, 0x0085, sp=SP_MIN, walls=walls(3), syms=syms([51, 52, 53]))
    add('sp-max', 0x6E22, 0x0085, sp=0xFFF8, walls=walls(3), syms=syms([51, 52, 53]))
    add('sp-min-notice', 0x6E24, 0x0087, sp=SP_MIN, walls=None, keys=(K['a'],))
    return out


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stats = dict(stops={}, calls=0, wallset_calls=0, af_split=0)
    seen, edges, seen_094a = set(), set(), set()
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
        stats['stops'][want] = stats['stops'].get(want, 0) + 1
        stats['calls'] += d.calls; stats['wallset_calls'] += d.wallset.calls
        seen |= u['seen']; edges |= u['edges']; seen_094a |= u['seen_094a']
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} direct calls ({d.wallset.calls} in 0E08), {time.time() - t0:.1f}s',
              file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stats['stops'])
    decoded, decoded_094a = ctx['decoded'], ctx['decoded_094a']
    check(seen == set(decoded), f'0A74 starts missing {sorted(hex(a) for a in set(decoded) - seen)}')
    check(seen_094a == set(decoded_094a), f'094A starts missing {sorted(hex(a) for a in set(decoded_094a) - seen_094a)}')
    cond = [i for i in decoded.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    missing = sorted(outcomes - edges)
    check(not missing, f'0A74 outcomes missing {[f"{a:04X}->{b:04X}" for a, b in missing]}')
    # Atomic refusal (C only): outside the entry window nothing may change, CPU or RAM.
    probes = (('sp-below-min', SP_MIN - 1, SEG25), ('sp-below-min-2', SP_MIN - 2, SEG25), ('sp-above-fff8', 0xFFF9, SEG25),
              ('sp-fffe', 0xFFFE, SEG25), ('cs-aperture', 0xF000, 0xA000))
    for label, sp, cs in probes:
        m, c, spec = build(ctx, reloc, stub, dict(address=0x6E22, value=0x0085, sp=sp))
        c.cs = cs
        r = run_c(f, m, c, spec)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(c) and r['ram'] == m, f'atomic refusal {label}: {r["status"]}')
    return dict(cases=len(specs), atomic_refusals=f'{len(probes)}/{len(probes)}', end_states=dict(sorted(stats['stops'].items())), direct_calls_composed=stats['calls'],
                wallset_nested_calls=stats['wallset_calls'], declared_af_splits=stats['af_split'],
                starts_0a74=f'{len(seen)}/{len(decoded)}', outcomes_0a74=f'{len(outcomes & edges)}/{len(outcomes)}',
                starts_094a=f'{len(seen_094a)}/{len(decoded_094a)}', cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0C34, 0x0C54, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u25-0a74-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = W.Q.load_image()
        ctx = source(); stub = W.B.assemble_stub(scratch=W.SCRATCH); reloc = W.Q.relocate(image, sites, W.BASE)
        report = dict(target=dict(span='unit 25h [0A74,0C77)', bytes=len(ctx['body']), instructions=len(ctx['decoded']),
                                  sha256=ctx['digest'], selector_094a_sha256=ctx['sel_digest'],
                                  selector_094a_instructions=len(ctx['decoded_094a']),
                                  stub=f'{STUB_0E08[0] - W.BASE:04X}:{STUB_0E08[1]:04X} -> far JMP 3BDh:0E08 (declared substitution)'))
        if a.sp_scan:
            import ovl0025_0a74_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl0025_0a74_sp_scan.sp_scan(ctx, reloc, stub, *a.scan_range)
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
