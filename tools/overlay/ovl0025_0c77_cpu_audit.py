#!/usr/bin/env python3
"""OVL_0025_0C77 (GAME.OVR unit 25h public entry 10, the ECL store word) against the original bytes, as a composed closure.

Executed as ORIGINAL bytes in the oracle and as composed C in the candidate: unit 25h +[0C77,0E0C) (405 bytes, 141
instructions, RETF 4), the same unit's +[06FB,0756) (91 bytes, 28 instructions, RETF 2: the credited address-class helper,
PUSH CS; CALL at +0C81), and U25:0A74 (the store hook, PUSH CS; CALL at +0CD5) with its whole composed closure: resident
0802:094A, U3BD:0E08 LoadWallSet through the overlay stub 03D5:003E, and 0E08's merged closure (SYSTEM runtime, 0802:0716
composed loader, 0899:0059 ReadKey, 0899:0000 QUIT, 0464:00FF and U40C:003B through 0428:0025 with 0464:0111/248E/2595/02A5
and 0899:0104).

The substrate is ovl0025_0a74_cpu_audit.build (itself over the 0E08/003B substrate): the loader-expanded START.EXE at
W.BASE with relocations, unit 40Ch at W.OVSEG, unit 3BDh at E08.SEG3BD, unit 25h at SEG25 with its fixups, the active
record at REC_AT. Here the four class windows DS:[49D2/49D6/49DA/49DE] point into four distinct random-filled 64 KiB
segments, and every DS global the body writes starts random. Both overlay stubs are populated identically in both runs
with 5-byte far JMPs (EAh); the INT 3Fh overlay manager is not executed (the declared substitution). FLAT: no EGA.
Compared, unmasked: CPU14 (raw outer FLAGS, with only 0E08's declared SHL DI,1 AF split at 3BDh:1091 when LoadWallSet
returns through 0A74), ALL 1,048,576 RAM bytes, file-service state and ordered log, ordered environment log and end state.
Coverage required: every 0C77 start and conditional outcome except the pinned-infeasible start 0D11 and outcome
0D0F->0D11 (06FB returns AL in 0..4, proved from its bytes; reaching either fails), plus 28/28 starts and 16/16 outcomes on
06FB; the 0D91 loop's worst case (16383 back-edges) is run."""
import argparse, ctypes, json, random, subprocess, sys, tempfile, time
from hashlib import sha256
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl0025_0a74_cpu_audit as A
from ovl0025_0a74_cpu_audit import W, E08
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import EXE_SHA, OVR_SHA
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_0025_0C77',)
ENTRY, END, RETF = 0x0C77, 0x0E0C, 0x0E09
DIGEST = '3a7c7ed533244cf2eef7ab02bc9ac923f335b52099cf3e6f452fbe38f4e366c5'       # unit 25h [0C77,0E0C), 405 bytes
CLS_START, CLS_END, CLS_RETF = 0x06FB, 0x0756, 0x0753
CLS_DIGEST = 'e41b64e0284b3dff9398b1d8fe08f2c8c773f8521975021c8d10734118d39347'   # unit 25h [06FB,0756), 91 bytes
SEG25 = A.SEG25
WINDOWS = {0x49D2: 0xC000, 0x49D6: 0xD000, 0x49DA: 0xE000, 0x49DE: 0xF000}   # class 0..3 far pointers -> segment
LOOP_BOUND = 16383
# Pinned infeasible (proved from 06FB's bytes in source()): 06FB returns AL in {0,1,2,3,4}, so after the class-3 test the
# CMP AL,4 / JE 0D14 at 0D0D/0D0F is always taken; the fall-through JMP 0E06 at 0D11 never executes.
INFEASIBLE_STARTS = {0x0D11}
INFEASIBLE_OUTCOMES = {(0x0D0F, 0x0D11)}
AF_SPLIT_WRITERS = A.AF_SPLIT_WRITERS      # inherited: 0E08's SHL DI,1 at 3BDh:1091 (VP rule i19555)
STATUS = A.STATUS
SP_MIN = 0x0C50
REC = A.REC
K = A.K
# Explicit compiler inputs (60 sources; pinned in checker_execution_profiles.json).
SOURCES = ('resident_0802_0716_cpu', 'system_strstore_fullstate_0b25', 'system_string_leaves_cpu', 'system_runtime_leaves_cpu',
           'system_str_1366_cpu', 'system_getmem_023f_cpu', 'system_iocheck_04a9_cpu', 'system_blockread_14fb_cpu',
           'system_filepos_1593_cpu', 'system_seek_1563_cpu', 'system_filecheck_14b6_cpu', 'system_longdiv_0a76_cpu',
           'resident_0802_05cd_cpu', 'resident_0802_025d_cpu', 'resident_0802_02eb_cpu', 'system_ioresult_assign_cpu',
           'system_reset_1410_cpu', 'system_close_1491_cpu', 'system_string_move_leaves_cpu', 'resident_0802_050f_cpu',
           'resident_0802_0020_cpu', 'resident_0802_0000_cpu', 'system_freemem_0254_cpu', 'resident_0802_06e7_cpu',
           'resident_0899_quit_0000_cpu', 'resident_08ae_driver_cpu', 'resident_08ae_dispatch_00dc_cpu',
           'resident_08ae_entry_017b_cpu', 'resident_08ae_vector_137c_cpu', 'resident_08ae_vector_13b1_cpu',
           'resident_08ae_table_1742_cpu', 'resident_08ae_table_17ae_cpu', 'resident_08ae_byte_181a_cpu',
           'resident_08ae_delay_006c_cpu', 'resident_08ae_time_0000_cpu', 'dos_gettime_00a2_cpu', 'system_longmul_0a5b_cpu',
           'dos_intr_000b_cpu', 'memory_bus', 'ega_hw', 'resident_0899_readkey_0059_cpu', 'crt_keypressed_02fd_cpu',
           'crt_readkey_030f_cpu', 'system_paramstr_16bc_cpu', 'resident_0802_0193_cpu', 'resident_0802_0175_cpu',
           'resident_0802_0105_cpu', 'resident_0802_0040_cpu', 'resident_0802_0716_composed_cpu',
           'overlay_u40c_symbols_003b_cpu', 'resident_0464_video_mode_cpu', 'resident_0464_bitmap_release_2595_cpu',
           'resident_0464_postprocess_02a5_cpu', 'system_text_write_cpu', 'resident_0899_idle_0104_cpu',
           'resident_464_bitmask_frame', 'resident_464_bitmask', 'overlay_u3bd_wallset_0e08_cpu',
           'overlay_u25_store_hook_0a74_cpu', 'overlay_u25_store_word_0c77_cpu')
BYTE_GLOBALS = (0x84E8, 0x84E6, 0x84E5, 0x6AAD, 0x6F68, 0x6F69)
WORD_GLOBALS = (0x84CC, 0x84CE, 0x84D0)


class Diag0C77(ctypes.Structure):
    _fields_ = [('site_cs', ctypes.c_uint16), ('site', ctypes.c_uint16), ('status', ctypes.c_int),
                ('calls', ctypes.c_uint), ('loopbacks', ctypes.c_size_t), ('hook', A.Diag0A74)]


def source():
    ctx = A.source()                      # 0A74 + 094A + 0E08 identities, extents and fixups
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes(); ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    u = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x25]
    check(u['entries'][10] == ENTRY, 'U25 public entry 10 is +0C77')
    code = ctx['code']
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    body = code[ENTRY:END]
    check(sha256(body).hexdigest() == DIGEST, '0C77 identity')
    ins = list(md.disasm(body, ENTRY))
    check(len(ins) == 141 and sum(i.size for i in ins) == len(body) and ins[-1].address == RETF and ins[-1].op_str == '4', '0C77 extent')
    near = [(i.address, i.op_str) for i in ins if i.mnemonic == 'call']
    check(near == [(0x0C81, '0x6fb'), (0x0CD5, '0xa74')], 'the two near calls of 0C77')
    by = {i.address: i for i in ins}
    check(all(by[a - 1].mnemonic == 'push' and by[a - 1].op_str == 'cs' for a, _ in near), 'each near call is PUSH CS; CALL')
    check(not [f for f in u['fixups'] if ENTRY <= f < END], 'no fixup in 0C77 (no far call)')
    check(not [i for i in ins if i.mnemonic in ('int', 'in', 'out', 'lcall', 'ret')], 'no interrupt, port, far call or near ret in 0C77')
    back = [(i.address, int(i.op_str, 16)) for i in ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address]
    check(back == [(0x0DD4, 0x0D91)], 'the one back-edge 0DD4->0D91')
    cls = code[CLS_START:CLS_END]
    check(sha256(cls).hexdigest() == CLS_DIGEST, '06FB identity')
    cins = list(md.disasm(cls, CLS_START))
    check(len(cins) == 28 and sum(i.size for i in cins) == len(cls) and cins[-1].address == CLS_RETF and cins[-1].op_str == '2', '06FB extent')
    check(not [i for i in cins if i.mnemonic in ('int', 'in', 'out', 'lcall', 'call', 'ret')], '06FB is a leaf')
    check(not [i for i in cins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch in 06FB')
    check(not [f for f in u['fixups'] if CLS_START <= f < CLS_END], 'no fixup in 06FB')
    # Infeasibility proof for 0D11: the only writes to the byte local [BP-1] are MOV imm8 of 4, 0, 1, 2, 3; nothing else
    # names [BP-1] except the final read into AL, and the exit is MOV AL,[BP-1] / MOV SP,BP / POP BP / RETF 2.
    local = [i for i in cins if '[bp - 1]' in i.op_str]
    writes = [i for i in local if i.mnemonic == 'mov' and i.op_str.startswith('byte ptr [bp - 1], ')]
    check(sorted(int(i.op_str.split(', ')[1], 16) for i in writes) == [0, 1, 2, 3, 4] and
          [i for i in local if i not in writes] == [cins[-4]] and cins[-4].op_str == 'al, byte ptr [bp - 1]' and
          [(i.mnemonic, i.op_str) for i in cins[-3:]] == [('mov', 'sp, bp'), ('pop', 'bp'), ('retf', '2')] and
          not [i for i in cins if i.mnemonic in ('push',) and i.op_str != 'bp'],
          '06FB returns AL in {0..4} (0D11 infeasible)')
    check((by[0x0D0D].mnemonic, by[0x0D0D].op_str, by[0x0D0F].mnemonic, by[0x0D0F].op_str, by[0x0D11].mnemonic) ==
          ('cmp', 'al, 4', 'je', '0xd14', 'jmp'), 'the class-4 test at 0D0D')
    ctx.update(decoded_0c77=by, decoded_06fb={i.address: i for i in cins}, body_0c77=body, digest_0c77=DIGEST, digest_06fb=CLS_DIGEST)
    return ctx


def bind(path):
    lib = ctypes.CDLL(str(path)); f = lib.pr_u25_store_word_0c77_cpu
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(E08.Env0E08), ctypes.POINTER(Diag0C77)]
    f.restype = ctypes.c_int
    return f


def library(directory):
    path = directory / 'u25_0c77.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def build(ctx, reloc, stub, o):
    m, c, spec = A.build(ctx, reloc, stub, o)    # same far frame (ret IP, ret CS, value, address) at SS:sp
    m = bytearray(m)
    rng = random.Random(o.get('seed', 0x00250C77) ^ 0x0C77)
    ds = W.BASE + W.SEG['data']
    for ptr, seg in WINDOWS.items():
        off = o.get('win_off', {}).get(ptr, rng.randrange(65536))
        put16(m, ds, ptr, off); put16(m, ds, ptr + 2, seg)
        at = physical(seg, 0); m[at:at + 0x10000] = rng.randbytes(0x10000)
    for g in BYTE_GLOBALS:
        m[physical(ds, g)] = rng.randrange(256)
    for g in WORD_GLOBALS:
        put16(m, ds, g, rng.randrange(65536))
    c.ip = ENTRY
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
    seen, edges, seen_cls, edges_cls, seen_0a74 = set(), set(), set(), set(), set()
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
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (W.STUB_SEG, W.OVSEG, E08.SEG3BD, SEG25),
              f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG25 and (ENTRY <= ip < END or CLS_START <= ip < CLS_END):
            check(ip in own, f'{name}: fetch off 0C77/06FB decode {ip:04x}')
            if s['last'] is not None:
                prev = own[s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    (edges if ENTRY <= s['last'] < END else edges_cls).add((s['last'], ip))
            (seen if ENTRY <= ip < END else seen_cls).add(ip); s['last'] = ip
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
    return dict(stop=s['stop'], writer=s['writer'], fs=fs, env=env, seen=seen, edges=edges, seen_cls=seen_cls,
                edges_cls=edges_cls, seen_0a74=seen_0a74, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]),
                ram=bytes(backing))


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
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m); cpu = Cpu.from_buffer_copy(c); d = Diag0C77()
    ctx = ctypes.cast(ram, ctypes.c_void_p)
    load = W.M.Env(W.A716.Env716(fns[1], None, fns[2], None, fns[2], None, 100000), W.M.FileEnv(fns[0], ctx, fns[0], ctx),
                 W.P.Env193(W.B.Env(video, None), ke), 100000, 1000000, spec['retries'], spec['max_seams'], spec['max_disk_prompts'])
    text = W.T.c_driver({(W.STUB_SEG, W.IN_STUB): spec.get('r_io', 0), (W.STUB_SEG, W.FLUSH_STUB): spec.get('r_flush', 0)}, False, keep)
    e = E08.Env0E08(W.Env003B(W.VideoEnv(video, None), text, ke, load, 100000, 1 << 20), max_loopbacks)
    status = STATUS.get(f(ram, SIZE, ctypes.byref(cpu), ctypes.byref(e), ctypes.byref(d)))
    return dict(status=status, cpu=cpu, ram=bytes(ram), fs=fs, env=env, diag=d)


def cases(rng=None):
    rng = rng or random.Random(0x00250C77)
    out = []

    def add(name, address, value, **kw):
        out.append((name, dict(address=address, value=value, seed=0x250C77 + len(out), **kw)))
    walls = lambda n, extra=0: bytes(rng.randrange(256) for _ in range(n * REC + extra))
    syms = lambda keys: E08.sym_rows(rng, keys)
    # class 0 (4900..4CFF): word window DS:[49D2] + 2*address + 6E00h; 49FD/49FE also set DS:[84E8]
    add('c0-low-4900', 0x4900, 0x1234)
    add('c0-49fd', 0x49FD, 0xA55A)
    add('c0-49fe', 0x49FE, 0x0001)
    add('c0-high-4cff', 0x4CFF, 0xFEDC, win_off={0x49D2: 0xFFFF})
    # class 1 (6B00..6EFF): word window DS:[49D6] + 2*address + 2A00h, then the composed 0A74 hook
    add('c1-hook-84d3', 0x6B00, 0x0000)
    add('c1-record', 0x6B48, 0xBB55, win_off={0x49D6: 0xFFFF})
    add('c1-selector-094a', 0x6E12, 0x0003, digit=5, prev_digit=9)
    add('c1-wall-load1', 0x6E22, 0x0087, walls=walls(1), syms=syms([7]))
    add('c1-wall-load2', 0x6E24, 0xFF89, walls=walls(2), syms=syms([91, 92]))
    add('c1-wall-absent-exit', 0x6E26, 0x0084, walls=None, keys=(K['a'],))
    add('c1-high-6eff', 0x6EFF, 0x4242)
    # class 2 (9700..98FF): word window DS:[49DA] + 2*address - 2E00h
    add('c2-low-9700', 0x9700, 0x7777)
    add('c2-high-98ff', 0x98FF, 0x8888, win_off={0x49DA: 0xFFFF})
    # class 3 (9900..B6FF): byte window DS:[49DE] + address + 6700h
    add('c3-low-9900', 0x9900, 0xAB12)
    add('c3-high-b6ff', 0xB6FF, 0x00FE, win_off={0x49DE: 0xFFF0})
    # class 4 below BF68h (including every gap between the class ranges)
    for a in (0x0000, 0x00FB, 0x00FC, 0x00B1, 0x03DE, 0x00B8, 0x00B9, 0x48FF, 0x4D00, 0x6AFF, 0x6F00, 0x96FF, 0xB700, 0xBF67):
        add(f'c4-low-{a:04x}', a, rng.randrange(65536))
    # class 4 at or above BF68h: rel := address - BF68h
    add('c4-rel-0000', 0xBF68, 0x1111)
    add('c4-rel-e3', 0xC04B, 0x3456)
    add('c4-rel-e4', 0xC04C, 0x00C3)
    for v in (0, 1, 2, 3, 4, 7, 0x0102, 0xFFFC):
        add(f'c4-rel-e5-{v:04x}', 0xC04D, v)
    add('c4-rel-e5-ffff-worst-loop', 0xC04D, 0xFFFF)
    add('c4-rel-f1', 0xC059, 0x99A1)
    add('c4-rel-f7', 0xC05F, 0x55F7)
    add('c4-rel-10ba', 0xD022, 0x0BAD)
    add('c4-rel-4097', 0xFFFF, 0x0042)
    for fl in (0x0002, 0x08D7, 0x0E57):
        add(f'flags-c0-{fl:04x}', 0x49FD, 0x0101, flags=fl)
        add(f'flags-loop-{fl:04x}', 0xC04D, 0x0011, flags=fl)
        add(f'flags-wall-{fl:04x}', 0x6E22, 0x0087, flags=fl, walls=walls(1), syms=syms([7]))
    add('sp-min', 0x6E22, 0x0085, sp=SP_MIN, walls=walls(3), syms=syms([51, 52, 53]))
    add('sp-max', 0x6E22, 0x0085, sp=0xFFF8, walls=walls(3), syms=syms([51, 52, 53]))
    add('sp-min-notice', 0x6E24, 0x0087, sp=SP_MIN, walls=None, keys=(K['a'],))
    add('sp-min-loop', 0xC04D, 0xFFFF, sp=SP_MIN)
    return out


def differential(ctx, reloc, stub, f, only=()):
    specs = [x for x in cases() if not only or any(t in x[0] for t in only)]
    stats = dict(stops={}, calls=0, hook_calls=0, af_split=0, loopbacks_max=0)
    seen, edges, seen_cls, edges_cls, seen_0a74 = set(), set(), set(), set(), set()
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
        if o['address'] == 0xC04D:
            check(d.loopbacks == o['value'] // 4, f'{name}: {d.loopbacks} back-edges, expected {o["value"] // 4}')
        stats['loopbacks_max'] = max(stats['loopbacks_max'], d.loopbacks)
        stats['stops'][want] = stats['stops'].get(want, 0) + 1
        stats['calls'] += d.calls; stats['hook_calls'] += d.hook.calls
        seen |= u['seen']; edges |= u['edges']; seen_cls |= u['seen_cls']; edges_cls |= u['edges_cls']; seen_0a74 |= u['seen_0a74']
        print(f'[{index + 1}/{len(specs)}] {name}: {want}, {d.calls} direct calls ({d.hook.calls} in 0A74), '
              f'{d.loopbacks} back-edges, {time.time() - t0:.1f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=list(only), end_states=stats['stops'])

    def outcomes(decoded):
        cond = [i for i in decoded.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
        return {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    d0, d1 = ctx['decoded_0c77'], ctx['decoded_06fb']
    o0, o1 = outcomes(d0), outcomes(d1)
    check(not seen & INFEASIBLE_STARTS and not edges & INFEASIBLE_OUTCOMES, 'a pinned-infeasible start or outcome was reached')
    check(seen == set(d0) - INFEASIBLE_STARTS, f'0C77 starts missing {sorted(hex(a) for a in set(d0) - INFEASIBLE_STARTS - seen)}')
    check(seen_cls == set(d1), f'06FB starts missing {sorted(hex(a) for a in set(d1) - seen_cls)}')
    check(not o0 - INFEASIBLE_OUTCOMES - edges, f'0C77 outcomes missing {[f"{a:04X}->{b:04X}" for a, b in sorted(o0 - INFEASIBLE_OUTCOMES - edges)]}')
    check(not o1 - edges_cls, f'06FB outcomes missing {[f"{a:04X}->{b:04X}" for a, b in sorted(o1 - edges_cls)]}')
    check(stats['loopbacks_max'] == LOOP_BOUND, f'worst-case loop {stats["loopbacks_max"]} != {LOOP_BOUND}')
    # Atomic refusal (C only): outside the entry window nothing may change, CPU or RAM.
    probes = (('sp-below-min', SP_MIN - 1, SEG25), ('sp-below-min-2', SP_MIN - 2, SEG25), ('sp-above-fff8', 0xFFF9, SEG25),
              ('sp-fffe', 0xFFFE, SEG25), ('cs-aperture', 0xF000, 0xA000))
    for label, sp, cs in probes:
        m, c, spec = build(ctx, reloc, stub, dict(address=0x6E22, value=0x0085, sp=sp))
        c.cs = cs
        r = run_c(f, m, c, spec)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(c) and r['ram'] == m, f'atomic refusal {label}: {r["status"]}')
    return dict(cases=len(specs), atomic_refusals=f'{len(probes)}/{len(probes)}', end_states=dict(sorted(stats['stops'].items())),
                direct_calls_composed=stats['calls'], hook_nested_calls=stats['hook_calls'], declared_af_splits=stats['af_split'],
                starts_0c77=f'{len(seen)}/{len(d0)}', outcomes_0c77=f'{len(o0 & edges)}/{len(o0)}',
                pinned_infeasible=dict(starts=['0D11'], outcomes=['0D0F->0D11']),
                starts_06fb=f'{len(seen_cls)}/{len(d1)}', outcomes_06fb=f'{len(o1 & edges_cls)}/{len(o1)}',
                starts_0a74_reached=f'{len(seen_0a74)}/{len(ctx["decoded"])}', loop_worst_case_backedges=stats['loopbacks_max'],
                cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    p = argparse.ArgumentParser()
    for flag in ('--compile-only', '--unicorn', '--sp-scan'):
        p.add_argument(flag, action='store_true')
    p.add_argument('--scan-range', nargs=3, type=lambda v: int(v, 0), default=(0x0C40, 0x0C60, 1))
    p.add_argument('--output', type=Path); p.add_argument('--only', nargs='*', default=[]); a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u25-0c77-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK'); return
        image, sites = W.Q.load_image()
        ctx = source(); stub = W.B.assemble_stub(scratch=W.SCRATCH); reloc = W.Q.relocate(image, sites, W.BASE)
        report = dict(target=dict(span='unit 25h [0C77,0E0C)', bytes=len(ctx['body_0c77']), instructions=len(ctx['decoded_0c77']),
                                  sha256=ctx['digest_0c77'], class_06fb_sha256=ctx['digest_06fb'],
                                  class_06fb_instructions=len(ctx['decoded_06fb']), hook_0a74_sha256=ctx['digest'],
                                  stub=f'{A.STUB_0E08[0] - W.BASE:04X}:{A.STUB_0E08[1]:04X} -> far JMP 3BDh:0E08 (declared substitution)'))
        if a.sp_scan:
            import ovl0025_0c77_sp_scan  # scan-only build with the outer floor lowered; not registered evidence
            report['sp_scan'] = ovl0025_0c77_sp_scan.sp_scan(ctx, reloc, stub, *a.scan_range)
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
