#!/usr/bin/env python3
"""OVL_001C_0292 (GAME.OVR unit 1Ch, the ECL two-operand save handler) against the original bytes, as a composed closure.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate: unit 1Ch +[0292,02E0) (78 bytes, 30
instructions, one conditional, RETF) and, through the loaded U25 overlay stubs 002B:002A/004D/0025/0052/005C (populated in
both runs with 5-byte far JMPs; the INT 3Fh overlay manager is not executed, the declared substitution), U25 +0000
(operand loader with its string cores), +06AF (word), +0136 (slot value with +06AF, +0E0C and its chain), +0C77 (store
word with 06FB, 0A74, 0802:094A and U3BD:0E08 with 0E08's merged closure) and +0F53 (store string with SYSTEM StrStore and
the in-place 06FB classifier).

The substrate is ovl0025_0c77_cpu_audit.build plus unit 1Ch at SEG1C with its fixups, the five stub entries, and the ECL
operand stream at DS:[49DE] + 6700h + PC (PC = DS:[49ED]). String operands (tag 81h) are well-formed fixtures in the
DS:[49D2] string window. Compared, unmasked: CPU14 (raw outer FLAGS, with only 0E08's declared SHL DI,1 AF split at
3BDh:1091 when LoadWallSet returns through 0C77 and 0A74), ALL 1,048,576 RAM bytes, file-service state and ordered log,
ordered environment log and end state. Full 30/30 start and 2/2 conditional-outcome coverage."""
import argparse, ctypes, json, random, struct, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl0025_0c77_cpu_audit as C
import ovl0025_0a74_cpu_audit as A
from ovl0025_0a74_cpu_audit import W, E08
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_001C_0292',)
ENTRY, END, RETF = 0x0292, 0x02E0, 0x02DF
DIGEST = '7f66f8be811fe835d3ed3ab0fc0772f57e10ab39b5b5beda8aa2542262f92ebb'
SEG1C = 0x5400
SEG25 = C.SEG25
STUBS = {0x0025: 0x0136, 0x002A: 0x0000, 0x004D: 0x06AF, 0x0052: 0x0C77, 0x005C: 0x0F53}
STUB_SEG = W.BASE + 0x002B
PC, SCRIPT_OFF = 0x9900, 0x1000            # stream at DS:[49DE] + 6700h + PC + 1 with [49DE] = 1000h
AF_SPLIT_WRITERS = A.AF_SPLIT_WRITERS
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER', 4: 'EXIT', 5: 'RUNERROR', 6: 'LIMIT', 7: 'PORT'}
SP_MIN = 0x0C5E
REC = A.REC
K = A.K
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
           'overlay_u25_store_string_0f53',
           'overlay_u1c_save_word_0292_cpu')


class Diag0292(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int), ('calls', ctypes.c_uint),
                ('store', C.Diag0C77), ('string_status', ctypes.c_int)]


class Env0292(ctypes.Structure):
    _fields_ = [('system_cs', ctypes.c_uint16), ('max_operands', ctypes.c_size_t), ('max_string_iterations', ctypes.c_size_t),
                ('store', E08.Env0E08), ('max_loopbacks_0f53', ctypes.c_uint)]


def source():
    ctx = C.source()
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u = units[0x1C]; u25 = units[0x25]
    check(u25['memory_segment'] == 0x2B and all(u25['entries'][(o - 0x20) // 5] == e for o, e in STUBS.items()),
          'stubs 002B:0025/002A/004D/0052/005C are U25 entries 1/2/9/10/12 = 0136/0000/06AF/0C77/0F53')
    code1c = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code1c[ENTRY:END]
    check(sha256(body).hexdigest() == DIGEST, '0292 identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins) == 30 and sum(i.size for i in ins) == len(body) and ins[-1].address == RETF and ins[-1].mnemonic == 'retf'
          and ins[-1].op_str == '', '0292 extent')
    far = [(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall']
    check(far == [(0x029B, '0x2b, 0x2a'), (0x02A8, '0x2b, 0x4d'), (0x02BA, '0x2b, 0x25'), (0x02C8, '0x2b, 0x52'),
                  (0x02D7, '0x2b, 0x5c')], 'the five far calls')
    check(sorted(f for f in u['fixups'] if ENTRY <= f < END) == [a + 3 for a, _ in far], 'every far call is fixup-backed')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'call', 'ret')], 'no interrupt, port or near call')
    check([(i.address, i.mnemonic) for i in ins if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'] == [(0x02B5, 'jae')] and
          not [i for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'one forward conditional, no back-edge')
    callers = [k for k in range(1, len(code1c) - 3) if code1c[k] == 0xE8 and code1c[k - 1] == 0x0E
               and (k + 3 + int.from_bytes(code1c[k + 1:k + 3], 'little')) & 0xFFFF == ENTRY]
    check(callers == [0x2F86], 'one caller: PUSH CS; CALL 0292 at U1C +2F86')
    check(ENTRY not in u['entries'], '0292 is private to U1C')
    ctx.update(code1c=code1c, fixups1c=sorted(u['fixups']), decoded_body={i.address: i for i in ins}, body_body=body)
    return ctx


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u1c_save_word_0292_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Env0292), ctypes.POINTER(Diag0292)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'u1c_0292.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def stream(operands):
    out = []
    for tag, value, third in operands:
        out += [tag, value] + ([third] if tag in (1, 2, 3, 0x81) else [])
    return out


def build(ctx, reloc, stub, o):
    """o: operands (three [tag, value, third]), stale (high bytes for DS:7006..7088 cells), plus the 0C77 substrate options
    (address/value steer only 0E08's file fixtures; sp, flags, walls, syms, keys, win_off...)."""
    win = dict(o.get('win_off', {})); win[0x49DE] = SCRIPT_OFF
    m, c, spec = C.build(ctx, reloc, stub, dict(o, address=o.get('address', 0x0000), value=o.get('value', 0), win_off=win))
    m = bytearray(m)
    rng = random.Random(o.get('seed', 0x001C0292) ^ 0x0292)
    unit = bytearray(ctx['code1c'])
    for f in ctx['fixups1c']:
        struct.pack_into('<H', unit, f, (struct.unpack_from('<H', unit, f)[0] + W.BASE) & 0xFFFF)
    at = physical(SEG1C, 0); m[at:at + len(unit)] = unit
    for off, ip in STUBS.items():
        at = physical(STUB_SEG, off); m[at:at + 5] = struct.pack('<BHH', 0xEA, ip, SEG25)
    ds = W.BASE + W.SEG['data']
    put16(m, ds, 0x49ED, PC)
    for k in range(0x7000, 0x70C0):
        m[physical(ds, k)] = rng.randrange(256)
    for off, v in o.get('stale', {}).items():
        m[physical(ds, off)] = v
    for off, blob in o.get('strings', {}).items():      # well-formed strings in the DS:[49D2] string window (C000h)
        at = physical(C.WINDOWS[0x49D2], off); m[at:at + len(blob)] = blob
    seg49de = 0xF000
    for i, b in enumerate(stream(o['operands']) + [0x41, 0x42, 0x43]):
        m[physical(seg49de, (SCRIPT_OFF + 0x6700 + PC + 1 + i) & 0xFFFF)] = b
    sp = o.get('sp', 0xF000)
    put16(m, W.Q.SS, sp, W.RET_TO[1]); put16(m, W.Q.SS, (sp + 2) & 0xFFFF, W.RET_TO[0])
    c.cs, c.ip, c.sp = SEG1C, ENTRY, sp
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
    seen, edges, seen_cls, edges_cls, seen_0a74, seen_body, edges_body = set(), set(), set(), set(), set(), set(), set()
    own = dict(ctx['decoded_0c77']); own.update(ctx['decoded_06fb'])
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
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (W.STUB_SEG, W.OVSEG, E08.SEG3BD, SEG25, SEG1C),
              f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG1C and ENTRY <= ip < END:
            check(ip in ctx['decoded_body'], f'{name}: fetch off 0292 decode {ip:04x}')
            pb = s.get('body_prev')
            if pb is not None and ctx['decoded_body'][pb].mnemonic.startswith('j') and ctx['decoded_body'][pb].mnemonic != 'jmp':
                edges_body.add((pb, ip))
            s['body_prev'] = ip
            seen_body.add(ip); s['last'] = None
            if ctx['decoded_body'][ip].mnemonic in E08.FLAG_WRITERS:
                s['writer'] = (cs, ip)
            s['steps'] += 1
            return
        if cs == SEG25 and (C.ENTRY <= ip < C.END or C.CLS_START <= ip < C.CLS_END):
            check(ip in own, f'{name}: fetch off 0C77/06FB decode {ip:04x}')
            if s['last'] is not None:
                prev = own[s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    (edges if C.ENTRY <= s['last'] < C.END else edges_cls).add((s['last'], ip))
            (seen if C.ENTRY <= ip < C.END else seen_cls).add(ip); s['last'] = ip
            if own[ip].mnemonic in E08.FLAG_WRITERS:
                s['writer'] = (cs, ip)
        else:
            s['last'] = None
            if cs == SEG25 and A.ENTRY <= ip < A.END:
                check(ip in ctx['decoded'], f'{name}: fetch off 0A74 decode {ip:04x}')
                seen_0a74.add(ip)
                if ctx['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                    s['writer'] = (cs, ip)
            elif cs == A.RES_0802 and A.SEL_START <= ip < A.SEL_END:
                check(ip in ctx['decoded_094a'], f'{name}: fetch off 094A decode {ip:04x}')
            elif cs == E08.SEG3BD and E08.ENTRY <= ip < E08.END:
                if ctx['e08']['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                    s['writer'] = (cs, ip)
            elif (cs, ip) != A.STUB_0E08:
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
                uc.mem_write(physical(ss_, (sp - k) & 0xFFFF), int(v).to_bytes(2, 'little'))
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
    return dict(stop=s['stop'], writer=s['writer'], fs=fs, env=env, seen_body=seen_body, edges_body=edges_body, seen=seen, edges=edges, seen_cls=seen_cls,
                edges_cls=edges_cls, seen_0a74=seen_0a74, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]),
                ram=bytes(backing))


def run_c(f, m, c, spec, max_loopbacks=1 << 20, max_operands=64):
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
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag0292()
    ctx = ctypes.cast(ram, ctypes.c_void_p)
    load = W.M.Env(W.A716.Env716(fns[1], None, fns[2], None, fns[2], None, 100000), W.M.FileEnv(fns[0], ctx, fns[0], ctx),
                 W.P.Env193(W.B.Env(video, None), ke), 100000, 1000000, spec['retries'], spec['max_seams'], spec['max_disk_prompts'])
    text = W.T.c_driver({(W.STUB_SEG, W.IN_STUB): spec.get('r_io', 0), (W.STUB_SEG, W.FLUSH_STUB): spec.get('r_flush', 0)}, False, keep)
    e = E08.Env0E08(W.Env003B(W.VideoEnv(video, None), text, ke, load, 100000, 1 << 20), max_loopbacks)
    env0 = Env0292(W.SYS, max_operands, 4000, e, 1 << 16)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(env0), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), fs=fs, env=env, diag=d)



def store_args(r, sp):
    """The arguments the body computed, left in its frame: [BP-4] (address) at SS:sp-6, [BP-2] (word-path value) at SS:sp-4."""
    ram = r['ram']
    rd = lambda off: ram[physical(W.Q.SS, off & 0xFFFF)] | ram[physical(W.Q.SS, (off + 1) & 0xFFFF)] << 8
    return rd(sp - 6), rd(sp - 4)


def cases():
    rng = random.Random(0x001C0292)
    out = []

    def add(name, operands, **kw):
        out.append((name, dict(operands=operands, seed=0x1C0292 + len(out), **kw)))
    walls = lambda n: bytes(rng.randrange(256) for _ in range(n * REC))
    syms = lambda keys: E08.sym_rows(rng, keys)
    imm = lambda v: [0, v, 0]
    # tag 1's word is third << 8 | value (U25 06AF over DS:7047/7087): the store address is operand 2 as [1, lo, hi]
    string = dict(win_off={0x49D2: 0x1000}, strings={0x1000: bytes((0x51, 0, 0, 0))})
    # word path: operand 1 tag < 80h; value = slot(1)
    for t in (0, 1, 2, 3):
        add(f'word-op1-tag{t}', [[t, rng.randrange(256), rng.randrange(256)], [1, 0x00, 0x49]])
    add('word-op1-unmatched-tag', [[0x10, 0x22, 0], [1, 0x00, 0x49]])
    for name, lo, hi in (('class0', 0x10, 0x49), ('class0-49fd', 0xFD, 0x49), ('class1-record', 0x48, 0x6B), ('class1-selector', 0x12, 0x6E),
                         ('class2', 0x20, 0x97), ('class3', 0x33, 0xA0), ('class4-low', 0xDE, 0x03), ('class4-e5-loop', 0x4D, 0xC0),
                         ('class4-f1', 0x59, 0xC0)):
        add(f'word-{name}', [imm(rng.randrange(256)), [1, lo, hi]])
    add('word-class1-wall-load', [imm(0x87), [1, 0x22, 0x6E]], address=0x6E22, value=0x0087, walls=walls(1), syms=syms([7]))
    add('word-class1-wall-absent-exit', [imm(0x87), [1, 0x22, 0x6E]], address=0x6E22, value=0x0087, walls=None, keys=(K['a'],))
    # string path: operand 1 tag 81h (a string by address 4900h 'Q' or 4901h empty), stored by U25:0F53
    for a in (0x00, 0x01):
        for name, lo, hi in (('class0', 0x00, 0x49), ('class0-high', 0xF0, 0x4C), ('class1', 0x10, 0x6B), ('class1-6b00', 0x00, 0x6B),
                             ('class2', 0x00, 0x97), ('class3', 0x00, 0x9A), ('class4', 0x00, 0xC0)):
            add(f'string{a}-{name}', [[0x81, a, 0x49], [1, lo, hi]], **string)
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-word-{fl:04x}', [imm(0x11), [1, 0x10, 0x49]], flags=fl)
        add(f'flags-string-{fl:04x}', [[0x81, 0x00, 0x49], [1, 0x00, 0x9A]], flags=fl, **string)
        add(f'flags-wall-{fl:04x}', [imm(0x87), [1, 0x22, 0x6E]], address=0x6E22, value=0x0087, flags=fl, walls=walls(1), syms=syms([7]))
    add('sp-min-wall', [imm(0x85), [1, 0x22, 0x6E]], address=0x6E22, value=0x0085, sp=SP_MIN, walls=walls(3), syms=syms([51, 52, 53]))
    add('sp-min-string', [[0x81, 0x00, 0x49], [1, 0x00, 0x6B]], sp=SP_MIN, **string)
    add('sp-max', [imm(0x11), [1, 0x10, 0x49]], sp=0xFFFC)
    return out


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stops, calls, splits, seen, edges, stores = {}, 0, 0, set(), set(), {}
    for index, (name, o) in enumerate(specs):
        t0 = time.time()
        m, c, spec = build(ctx, reloc, stub, o)
        r = run_c(f, m, c, spec); d = r['diag']
        u = run_unicorn(name, ctx, m, c, spec)
        want = 'EXIT' if u['stop'] == 'BREAK' else u['stop']
        check(r['status'] == want, f'{name}: C {r["status"]} original {u["stop"]} (site {d.site_cs:04x}:{d.site:04x} status {d.status})')
        want_cpu = Cpu.from_buffer_copy(u['cpu'])
        if (r['cpu'].flags ^ want_cpu.flags) == 0x10 and r['cpu'].flags & 0x10 and u['writer'] in AF_SPLIT_WRITERS:
            want_cpu.flags |= 0x10; splits += 1
        W.A716.compare_cpu(name, r['cpu'], want_cpu)
        W.A716.compare_ram(name, r['ram'], u['ram'])
        check(r['fs'].state() == u['fs'].state(), f'{name}: file state'); check(r['fs'].log == u['fs'].log, f'{name}: file log')
        check(r['env'].log == u['env'].log, f'{name}: environment log')
        stops[want] = stops.get(want, 0) + 1; calls += d.calls; seen |= u['seen_body']; edges |= u['edges_body']
        addr, val = store_args(r, o.get('sp', 0xF000))
        path = 'string' if (r['ram'][physical(W.BASE + W.SEG['data'], 0x7006)] >= 0x80) else 'word'
        stores[name] = f'{path} {addr:04X}' + (f'={val:04X}' if path == 'word' else '')
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} calls ({d.store.calls} in 0C77, StrStore {d.string_status}), '
              f'{stores[name]}, {time.time() - t0:.1f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stops, stores=stores)
    dec = ctx['decoded_body']
    cond = [i for i in dec.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    check(seen == set(dec), f'0292 starts missing {sorted(hex(a) for a in set(dec) - seen)}')
    check(not outcomes - edges, f'0292 outcomes missing {sorted(outcomes - edges)}')
    probes = (('sp-below-min', SP_MIN - 1, SEG1C), ('sp-below-min-2', SP_MIN - 2, SEG1C), ('sp-above-fffc', 0xFFFD, SEG1C),
              ('sp-fffe', 0xFFFE, SEG1C), ('cs-aperture', 0xF000, 0xA000))
    for label, sp, cs in probes:
        m, c, spec = build(ctx, reloc, stub, dict(operands=[[0, 1, 0]] * 2, sp=sp if sp <= 0xFFFC else 0xF000))
        c.sp, c.cs = sp, cs
        r = run_c(f, m, c, spec)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(c) and r['ram'] == m, f'atomic refusal {label}: {r["status"]}')
    return dict(cases=len(specs), atomic_refusals=f'{len(probes)}/{len(probes)}', end_states=dict(sorted(stops.items())),
                calls_composed=calls, declared_af_splits=splits, starts=f'{len(seen)}/{len(dec)}',
                outcomes=f'{len(outcomes & edges)}/{len(outcomes)}', stores=stores, cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0B00, 0x0C70, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u1c-0292-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = W.Q.load_image()
        ctx = source(); stub = W.B.assemble_stub(scratch=W.SCRATCH); reloc = W.Q.relocate(image, sites, W.BASE)
        report = dict(target=dict(span='unit 1Ch [0292,02E0)', bytes=len(ctx['body_body']), instructions=len(ctx['decoded_body']),
                                  sha256=DIGEST, stubs={f'002B:{o:04X}': f'U25:{e:04X}' for o, e in STUBS.items()}))
        if a.sp_scan:
            import ovl001c_0292_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl001c_0292_sp_scan.sp_scan(ctx, reloc, stub, *a.scan_range)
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
