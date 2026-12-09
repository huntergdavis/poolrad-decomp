#!/usr/bin/env python3
"""Relocated U1C:+0A09 (ECL PRINT/PRINTCLEAR) against original bytes, every callee real.

The original runs the U1C body, the loaded U25 stubs and U25 code, resident
00BA:1073, SYSTEM StrStore and 0709:0768 with its window-full 0709:0BF5 prompt
and ReadKey, under one declared environment: EGA aperture as an independent
device, scripted INT 16h/21h and driver ports (any other IN/OUT/INT refuses).
C composes the same real models. Compared unmasked: CPU14 including raw FLAGS,
the full backing RAM, the EGA state, ordered EGA OUTs and VRAM writes, the
scripted device log, every reached callee entry frame and continuation SP.

Inherited precondition (checker contract): the numeric path calls U25:0136,
whose strict credit (docs/re/U25_SLOT_VALUE_0136.md) admits finite party
lists only; its load-word chain may walk DS:5D96 through record +104h/+106h.
0A09 adds no loop. Fixtures here use nil and finite lists (active member,
absent active), never a cyclic one, and claim nothing about cyclic lists.
Media and outputs stay under ignored resources/."""
import argparse
import contextlib
import ctypes as c
from hashlib import sha256
import io
import json
from pathlib import Path
import random
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_INSN
from unicorn import x86_const as x86

from overlay_inventory import find_units, parse_mz
from res0709_ega_reset_0000_cpu_audit import Cpu, Env, OUT_FN, IN_FN, REGISTERS
with contextlib.redirect_stdout(io.StringIO()):
    import res0899_quit_0000_cpu_audit as Q
    import res0899_readkey_0059_cpu_audit as ReadKey
    import res0709_msgbox_0bf5_cpu_audit as Prompt
    import res0709_printer_0768_cpu_audit as P

ROOT = Path(__file__).resolve().parents[2]
MEDIA = ROOT / 'resources/DOS/POOLRAD'
CHECKER_ROWS = ('OVL_001C_0A09',)
SOURCES = (
    'overlay_u1c_print_0a09_cpu',
    'overlay_u25_loader_0000',
    'overlay_u25_string_cores',
    'overlay_u25_slot_value_0136',
    'overlay_u25_entry1_0136',
    'overlay_u25_load_word_0e0c',
    'overlay_u25_party_index_0756',
    'resident_00ba_word_string_1073_cpu',
    'system_str_1366_cpu',
    'resident_0709_printer_0768_cpu',
    'resident_0709_skip_spaces_0714_cpu',
    'resident_0899_idle_0104_cpu',
    'system_set_expand_0d12_cpu',
    'system_runtime_leaves_cpu',
    'system_string_leaves_cpu',
    'system_strstore_fullstate_0b25',
    'resident_0709_text_06a7_cpu',
    'resident_a40_delay_029c_cpu',
    'resident_0709_glyph_01df_cpu',
    'memory_bus',
    'ega_hw',
    'resident_0709_clear_0dd3_cpu',
    'resident_0709_rect_fill_00b7_cpu',
    'resident_0709_page_select_00a0_cpu',
    'resident_0709_ega_reset_0000_cpu',
    'system_fillchar_bus_16a8_cpu',
    'resident_0899_quit_0000_cpu',
    'resident_08ae_driver_cpu',
    'resident_08ae_dispatch_00dc_cpu',
    'resident_08ae_entry_017b_cpu',
    'resident_08ae_vector_137c_cpu',
    'resident_08ae_vector_13b1_cpu',
    'resident_08ae_table_1742_cpu',
    'resident_08ae_table_17ae_cpu',
    'resident_08ae_byte_181a_cpu',
    'resident_08ae_delay_006c_cpu',
    'resident_08ae_time_0000_cpu',
    'dos_gettime_00a2_cpu',
    'system_longmul_0a5b_cpu',
    'dos_intr_000b_cpu',
    'resident_0899_readkey_0059_cpu',
    'crt_keypressed_02fd_cpu',
    'crt_readkey_030f_cpu',
    'system_paramstr_16bc_cpu',
    'system_string_move_leaves_cpu',
    'resident_0709_msgbox_0bf5_cpu',
    'resident_0709_space_05eb_cpu',
    'resident_0709_printer_0626_cpu',
)
SIZE = 1 << 20
ENTRY, END = 0x0A09, 0x0A9F
DIGEST = 'e14b2134252480a0c064c7e6bdf7f9623935e41c0f3a3a23f95aad6fd16ea838'
BASE = Q.BASE
DS = BASE + Q.SEG['data']
TEXT, SYSTEM, BA = BASE + 0x709, BASE + 0xAF8, BASE + 0xBA
STUB = BASE + 0x2B
CS1C, U25, SS = 0x8800, 0x8000, 0x7000
RET = (0x0100, 0x7E00)
WINDOWS = ((0x49D2, 0x6800), (0x49D6, 0x6900), (0x49DA, 0x6A00), (0x49DE, 0x6B00))
SCRIPT, PC = 0x6B00, 0x0100
ACTIVE = 0x6C00
# Far-call site -> (original segment, offset, real entry, entry SP below S, argument bytes).
CALLS = {
    0x0A13: (0x2B, 0x002A, (U25, 0x0000), 0x108, 2),
    0x0A32: (0x2B, 0x0025, (U25, 0x0136), 0x10C, 2),
    0x0A38: (0xBA, 0x1073, (BA, 0x1073), 0x10C, 2),
    0x0A46: (0xAF8, 0x0B25, (SYSTEM, 0x0B25), 0x110, 10),
    0x0A69: (0x709, 0x0768, (TEXT, 0x0768), 0x116, 16),
    0x0A91: (0x709, 0x0768, (TEXT, 0x0768), 0x116, 16),
}
SP_MIN, SP_MAX = 0x0416, 0xFFFC
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CODE', 3: 'TRANSFER', 4: 'CALLEE_STOP', 5: 'LIMIT'}
ENVSPEC = dict(table={8: (0x0123, 0xF000)}, in61=0xB0, time_start=4736147, time_step=7)


class Limits(c.Structure):
    _fields_ = [('max_operands', c.c_size_t), ('max_string_iterations', c.c_size_t),
                ('printer', P.Budget), ('prompt_env', c.POINTER(Prompt.Env0BF5)), ('max_prompts', c.c_size_t)]


class Diagnostic(c.Structure):
    _fields_ = [('site', c.c_int), ('callee_status', c.c_int)]


def physical(seg, off):
    return ((seg << 4) + off) & (SIZE - 1)


def put16(ram, seg, off, value):
    at = physical(seg, off)
    ram[at], ram[(at + 1) & (SIZE - 1)] = value & 255, value >> 8


def far(ram, seg, off, target_seg, target_off):
    put16(ram, seg, off, target_off)
    put16(ram, seg, off + 2, target_seg)


def library(directory):
    path = Path(directory) / 'print0a09.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2',
                    '-fPIC', '-shared', '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
                   + [str(ROOT / f'src/recovered/{source}.c') for source in SOURCES]
                   + ['-o', str(path)], check=True)
    lib = c.CDLL(str(path))
    f = lib.pr_u1c_print_0a09_bus_cpu
    f.argtypes = [c.POINTER(P.Bus), c.c_size_t, c.POINTER(Cpu), c.POINTER(Limits), c.POINTER(Diagnostic)]
    f.restype = c.c_int
    lib.pr_ega_reset.argtypes = [c.POINTER(P.Ega)]
    return lib


def pin_frames(image, ins, u25):
    """Pin the original push counts and every callee's RETF cleanup from the bytes."""
    def pushes(first, last):
        return sum(i.mnemonic == 'push' for off, i in ins.items() if first <= off < last)
    assert (ins[ENTRY].mnemonic, ins[ENTRY].op_str) == ('push', 'bp')
    assert sum((i.mnemonic, i.op_str) == ('sub', 'sp, 0x100') for i in ins.values()) == 1
    assert pushes(ENTRY, 0x0A13) == 2 and pushes(0x0A29, 0x0A32) == 3
    assert pushes(0x0A37, 0x0A38) == 1 and pushes(0x0A3D, 0x0A46) == 3
    assert pushes(0x0A52, 0x0A69) == 8 and pushes(0x0A70, 0x0A91) == 8
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    for data, off, cleanup in ((u25, 0x0133, 2), (u25, 0x01B3, 2)):
        ret, = md.disasm(data[off:off + 3], off)
        assert ret.mnemonic == 'retf' and int(ret.op_str, 0) == cleanup, off
    for seg, off, cleanup in ((0xBA, 0x10AA, 2), (0xAF8, 0x0B46, 10), (0x709, 0x09E0, 16)):
        at = physical(seg, off)
        ret, = md.disasm(image[at:at + 3], off)
        assert ret.mnemonic == 'retf' and int(ret.op_str, 0) == cleanup, (seg, off)


def source():
    exe, ovr = ((MEDIA / name).read_bytes() for name in ('START.EXE', 'GAME.OVR'))
    assert sha256(exe).hexdigest() == 'd825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd'
    assert sha256(ovr).hexdigest() == '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
    units = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u1c, u25 = units[0x1C], units[0x25]
    off = u1c['ovr_offset']
    assert off + ENTRY == 0x174F
    code = bytearray(ovr[off + ENTRY:off + END])
    assert sha256(code).hexdigest() == DIGEST
    ins = {i.address: i for i in Cs(CS_ARCH_X86, CS_MODE_16).disasm(bytes(code), ENTRY)}
    assert len(ins) == 65 and sum(i.size for i in ins.values()) == len(code)
    assert ins[0x0A9E].mnemonic == 'retf' and not ins[0x0A9E].op_str
    assert [a for a, i in ins.items() if i.mnemonic == 'lcall'] == list(CALLS)
    assert not [i for i in ins.values() if i.mnemonic in ('call', 'in', 'out', 'int', 'ret')]
    assert all(int(i.op_str, 16) > a for a, i in ins.items() if i.mnemonic.startswith('j'))
    assert [f for f in u1c['fixups'] if ENTRY <= f < END] == [site + 3 for site in CALLS]
    for site, (seg, ip, *_rest) in CALLS.items():
        at = site - ENTRY
        assert code[at] == 0x9A and struct.unpack_from('<HH', code, at + 1) == (ip, seg)
        struct.pack_into('<H', code, at + 3, BASE + seg)
    # U25: the loader (entry 2) and slot value (entry 1) behind memory segment 002B.
    assert u25['memory_segment'] == 0x2B and u25['entries'][2] == 0 and u25['entries'][1] == 0x136
    unit = bytearray(ovr[u25['ovr_offset']:u25['ovr_offset'] + u25['code_size']])
    assert sha256(unit).hexdigest() == u25['code_sha256']
    for fixup in u25['fixups']:
        struct.pack_into('<H', unit, fixup, (struct.unpack_from('<H', unit, fixup)[0] + BASE) & 0xFFFF)
    with contextlib.redirect_stdout(io.StringIO()):
        image, sites = Q.load_image()
    assert sha256(image[0x1C13:0x1C4D]).hexdigest() == '189b8c5536f60fd2c20e4c087348c50648140cce18d772087470e3ec1f11bd4c'
    pin_frames(image, ins, ovr[u25['ovr_offset']:u25['ovr_offset'] + u25['code_size']])
    return Q.relocate(image, sites, BASE), bytes(code), bytes(unit), ins


def fixture(reloc, code, unit, operand, *, latch=0x11, sp=0x8000, flags=0x0202, cursor=(1, 0x11),
            speed=0, calibration=1, party=None, residue=0, regs=None):
    m, _, _ = P.build(reloc, Q.INT10_STUB, text=b'', cursor=cursor, gate=0, speed=speed,
                      calibration=calibration, ss=SS, sp=0x4000)
    m[physical(U25, 0):physical(U25, 0) + len(unit)] = unit
    m[physical(CS1C, ENTRY):physical(CS1C, ENTRY) + len(code)] = code
    for slot, entry in ((0x002A, 0x0000), (0x0025, 0x0136)):
        at = physical(STUB, slot)
        m[at:at + 5] = bytes((0xEA,)) + struct.pack('<HH', entry, U25)
    for offset, seg in WINDOWS:
        far(m, DS, offset, seg, 0x1000)
        if seg != SCRIPT:
            for i in range(12):
                put16(m, seg, 0x1000 + 2 * i, 0x41 + (i * 7 + seg // 0x100) % 26)
            put16(m, seg, 0x1018, 0)
    far(m, DS, 0x5D92, ACTIVE, 0x1000)
    far(m, DS, 0x5D96, 0, 0)
    m[physical(ACTIVE, 0x1000):physical(ACTIVE, 0x1000) + 5] = bytes([4]) + b'Kord'
    if party is not None:
        members, active = party
        far(m, DS, 0x5D96, 0x5000 if members else 0, 0x100 if members else 0)
        far(m, DS, 0x5D92, 0x5100 if active < 0 else 0x5000 + 0x20 * active, 0x100)
        for i in range(members):
            nxt = i + 1 < members
            far(m, 0x5000 + 0x20 * i, 0x204, 0x5000 + 0x20 * (i + 1) if nxt else 0, 0x100 if nxt else 0)
    put16(m, DS, 0x49ED, PC)
    for i, value in enumerate(operand):
        m[physical(SCRIPT, 0x1000 + PC + 1 + i + 0x6700)] = value
    m[physical(SCRIPT, 0x1000 + PC + len(operand) + 1 + 0x6700)] = 0x7E
    m[physical(DS, 0x6F7F)] = latch
    rng = random.Random(residue)
    for k in range(0x200):                       # live residue below the frame (uninitialized locals)
        m[physical(SS, (sp - 0x200 + k) & 0xFFFF)] = rng.randrange(256)
    put16(m, SS, sp, RET[0])
    put16(m, SS, (sp + 2) & 0xFFFF, RET[1])
    r = regs or (0xA142, 0x1331, 0x5445, 0x2442, 0x1357, 0x2468, 0x1234)
    return m, Cpu(*r, sp, CS1C, ENTRY, DS, 0x5511, SS, flags)


def run_c(lib, ram, cpu, keys, max_prompts=16):
    keep = []
    driver, environment = Q.c_env(ENVSPEC, keep)
    blocking = ReadKey.keyboard(environment, keys, keep)

    def keyboard(ctx, before, after):              # empty typeahead: KeyPressed reports no key
        if before[0].ax >> 8 != 1:
            return blocking(ctx, before, after)
        environment.log.append(('16', 1, None))
        state = Cpu.from_buffer_copy(before[0])
        state.ip = (state.ip + 2) & 0xFFFF
        state.flags |= 0x40
        after[0] = state
        return 0

    callback = ReadKey.KB_FN(keyboard)
    prompt_env = Prompt.Env0BF5(ReadKey.KeyEnv(driver, callback, None, 64), 65536, 65536, 65536)
    backing = (c.c_uint8 * SIZE).from_buffer_copy(ram)
    ega = P.Ega()
    lib.pr_ega_reset(c.byref(ega))
    for p in range(4):
        c.memset(c.addressof(ega.plane[p]), 0x31 + p * 0x27, 65536)
    outs, writes = [], []

    def out(_, port, value, size, cs, ip):
        outs.append((port, value, size, cs, ip))
        return 0

    out_fn, write_fn = OUT_FN(out), P.WRITE_FN(lambda _, a, v: writes.append((a, v)))
    ports = Env(None, out_fn, IN_FN())
    bus = P.Bus(backing, c.pointer(ega), c.pointer(ports), write_fn, None)
    limits = Limits(1, 4096, P.Budget(65536, 65536, 65536, 65536, 10**8, 65536, 65536, 65536),
                    c.pointer(prompt_env), max_prompts)
    diag = Diagnostic()
    status = lib.pr_u1c_print_0a09_bus_cpu(c.byref(bus), SIZE, c.byref(cpu), c.byref(limits), c.byref(diag))
    return STATUS[status], bytes(backing), bytes(ega), outs, writes, environment.log, (diag.site, diag.callee_status)


def run_original(ram, cpu, ins, keys, max_prompts=16):
    env = Q.Env(**ENVSPEC)
    script = list(keys)
    device = Prompt.new_device()
    backing = (c.c_uint8 * SIZE).from_buffer_copy(ram)
    u = Uc(UC_ARCH_X86, UC_MODE_16)

    def vread(_, off, size, __):
        return sum(device.read((off + j) & 0xFFFF) << (8 * j) for j in range(size))

    def vwrite(_, off, size, value, __):
        for j in range(size):
            device.write((off + j) & 0xFFFF, (value >> (8 * j)) & 255)

    for origin in (0, SIZE):
        u.mem_map_ptr(origin, 0xA0000, 7, c.addressof(backing))
        u.mmio_map(origin + 0xA0000, 65536, vread, None, vwrite, None)
        u.mem_map_ptr(origin + 0xB0000, 0x50000, 7, c.addressof(backing) + 0xB0000)
    for (name, _), reg in zip(Cpu._fields_, REGISTERS):
        u.reg_write(reg, getattr(cpu, name))
    entry_sp = cpu.sp
    known = {CS1C, U25, STUB, Q.STUB_SEG} | {BASE + v for v in Q.SEG.values()} | {TEXT, BA, BASE + 0x0A40}
    s = dict(stop=None, pending=None, resume=None, previous=None, site=-1, status=-1, prompts=0, steps=0)
    starts, edges, frames, outs = set(), set(), [], []
    conds = {a for a, i in ins.items() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}

    def hook(em, address, size, user):
        cs, ip, sp = (u.reg_read(r) for r in (x86.UC_X86_REG_CS, x86.UC_X86_REG_IP, x86.UC_X86_REG_SP))
        if (cs, ip) == (RET[1], RET[0]):
            assert s['previous'] == 0x0A9E and sp == (entry_sp + 4) & 0xFFFF
            s['stop'] = 'RETURN'
            return u.emu_stop()
        assert cs in known, ('escape', hex(cs), hex(ip))
        if s['pending'] is not None and cs != STUB:
            site = s['pending']
            seg, off, target, depth, argb = CALLS[site]
            assert (cs, ip) == target and sp == (entry_sp - depth) & 0xFFFF, ('entry', site, cs, ip, sp)
            ret, retcs = struct.unpack('<2H', u.mem_read(physical(SS, sp), 4))
            assert (ret, retcs) == (site + 5, CS1C), ('frame', site)
            args = tuple(struct.unpack(f'<{argb // 2}H', u.mem_read(physical(SS, sp + 4), argb)))
            frames.append((site, sp, args))
            s['resume'] = (site + 5, (sp + 4 + argb) & 0xFFFF)
            s['pending'] = None
        if (cs, ip) == (TEXT, Prompt.ENTRY):
            ret, retcs = struct.unpack('<2H', u.mem_read(physical(SS, sp), 4))
            if (ret, retcs) == (0x0999, TEXT):
                if s['prompts'] == max_prompts:
                    s['status'] = 2
                    s['stop'] = 'LIMIT'
                    return u.emu_stop()
                s['prompts'] += 1
        if cs == CS1C:
            assert ip in ins, ('escape inside 0A09', hex(ip))
            if s['resume'] is not None:
                assert (ip, sp) == s['resume'], ('continuation', s['site'], ip, sp, s['resume'])
                s['resume'] = None
                s['status'] = 0
            if s['previous'] in conds:
                edges.add((s['previous'], ip))
            s['previous'] = ip
            starts.add(ip)
            if ip in CALLS:
                s['pending'] = s['site'] = ip
        s['steps'] += 1
        if s['steps'] > 30000000:
            s['stop'] = 'RUNAWAY'
            u.emu_stop()

    def intr(em, intno, user):
        ax = u.reg_read(x86.UC_X86_REG_AX)
        ah, al = ax >> 8, ax & 0xFF
        if intno == 0x16:
            assert ah in (0, 1), ('INT 16h', ah)
            fl = u.reg_read(x86.UC_X86_REG_EFLAGS)
            if ah == 1:
                env.log.append(('16', 1, None))
                u.reg_write(x86.UC_X86_REG_EFLAGS, fl | 0x40)
                return
            assert script, 'INT 16h AH 00h with the key script empty'
            k = script.pop(0)
            env.log.append(('16', 0, k))
            u.reg_write(x86.UC_X86_REG_AX, k)
            return
        assert intno == 0x21, ('INT', intno)
        if ah == 0x2C:
            cx, dx = env.gettime()
            u.reg_write(x86.UC_X86_REG_CX, cx)
            u.reg_write(x86.UC_X86_REG_DX, dx)
            return
        assert ah in (0x25, 0x35), ('INT 21h', ah)
        sp, ss = u.reg_read(x86.UC_X86_REG_SP), u.reg_read(x86.UC_X86_REG_SS)
        fl = u.reg_read(x86.UC_X86_REG_EFLAGS) & 0xFFFF
        for k, v in ((2, fl), (4, u.reg_read(x86.UC_X86_REG_CS)), (6, u.reg_read(x86.UC_X86_REG_IP))):
            u.mem_write(physical(ss, (sp - k) & 0xFFFF), struct.pack('<H', v))
        result = env.dos(ah, al, dict(ds=u.reg_read(x86.UC_X86_REG_DS), dx=u.reg_read(x86.UC_X86_REG_DX)))
        for k, v in result.items():
            u.reg_write(dict(es=x86.UC_X86_REG_ES, bx=x86.UC_X86_REG_BX)[k], v)

    def port_in(em, port, size, user):
        assert port == 0x61 and size == 1, ('IN', port)
        env.log.append(('in', port, env.in61))
        return env.in61

    def port_out(em, port, size, value, user):
        if port in Prompt.EGA_PORTS:
            outs.append((port, value, size, u.reg_read(x86.UC_X86_REG_CS), u.reg_read(x86.UC_X86_REG_IP)))
            device.out(port, value, size)
            return
        assert port in (0x40, 0x43, 0x61, 0xC0) and size == 1, ('OUT', port)
        env.log.append(('out', port, value))

    u.hook_add(UC_HOOK_CODE, hook)
    u.hook_add(UC_HOOK_INTR, intr)
    u.hook_add(UC_HOOK_INSN, port_in, None, 1, 0, x86.UC_X86_INS_IN)
    u.hook_add(UC_HOOK_INSN, port_out, None, 1, 0, x86.UC_X86_INS_OUT)
    u.emu_start(physical(cpu.cs, cpu.ip), 2 * SIZE, count=60000000)
    assert s['stop'] in ('RETURN', 'LIMIT'), ('instruction ceiling or refusal, not return', s['stop'])
    if s['stop'] == 'RETURN':
        assert s['pending'] is None and s['resume'] is None
    state = tuple(u.reg_read(r) & 0xFFFF for r in REGISTERS)
    return (s['stop'], state, bytes(backing), device.packed(), outs, device.writes, env.log,
            (s['site'], s['status']), starts, edges, frames, s['prompts'])


def cases():
    keys = (0x1C0D,) * 8
    long_text = bytes([0x80, 191]) + bytes((k * 37 + 11) % 256 for k in range(191))
    out = [
        ('num-byte', dict(operand=b'\x00\x2a')),
        ('num-byte-clear', dict(operand=b'\x00\x00', latch=0x12)),
        ('num-pair-max', dict(operand=b'\x02\xff\xff')),
        ('num-pair-zero-clear', dict(operand=b'\x02\x00\x00', latch=0x12)),
        ('num-window-word', dict(operand=b'\x01\x00\x49')),
        ('num-pseudo-byte', dict(operand=b'\x03\x4b\xc0')),
        ('num-party-member', dict(operand=b'\x01\xb1\x6d', party=(3, 1))),
        ('num-party-absent', dict(operand=b'\x01\xb4\x6d', party=(2, -1), latch=0x12)),
        ('num-party-nil', dict(operand=b'\x01\xb1\x6d', party=(0, -1))),
        ('num-uninitialized', dict(operand=b'\x40\x17', residue=7)),
        ('str-packed', dict(operand=b'\x80\x03\x04\x20\x3f')),
        ('str-address-clear', dict(operand=b'\x81\x00\x49', latch=0x12)),
        ('str-empty', dict(operand=b'\x80\x00')),
        ('str-long-prompts', dict(operand=long_text, keys=keys)),
        ('str-long-prompt-limit', dict(operand=long_text, keys=keys, max_prompts=0)),
        ('cursor-outside', dict(operand=b'\x00\x05', cursor=(30, 2))),
        ('delay-on', dict(operand=b'\x00\x63', speed=1, calibration=1)),
        ('low-sp', dict(operand=b'\x02\x34\x12', sp=SP_MIN)),
        ('high-sp', dict(operand=b'\x81\x00\x49', sp=SP_MAX, latch=0x12)),
    ]
    out += [(f'flags-{fl:04x}', dict(operand=b'\x00\x07', flags=fl)) for fl in (0x0002, 0x0ED7, 0x0602)]
    return out


def differential(lib):
    reloc, code, unit, ins = source()
    all_starts, all_edges, report, totals = set(), set(), {}, dict(prompts=0, outs=0, writes=0)
    for name, o in cases():
        keys = o.pop('keys', ())
        max_prompts = o.pop('max_prompts', 16)
        ram, cpu = fixture(reloc, code, unit, **o)
        stop, state, memory, ega, outs, writes, log, diag, starts, edges, frames, prompts = run_original(
            ram, cpu, ins, keys, max_prompts)
        actual = Cpu.from_buffer_copy(cpu)
        status, c_ram, c_ega, c_outs, c_writes, c_log, c_diag = run_c(lib, ram, actual, keys, max_prompts)
        assert status == stop and c_diag == diag, (name, status, c_diag, stop, diag)
        assert tuple(getattr(actual, k) for k, _ in Cpu._fields_) == state, (name, 'CPU14/raw FLAGS')
        assert c_ram == memory, (name, 'full backing RAM')
        assert (c_ega, c_outs, c_writes) == (ega, outs, writes), (name, 'EGA state or event order')
        assert c_log == log, (name, 'scripted device log')
        all_starts |= starts
        all_edges |= edges
        totals['prompts'] += prompts
        totals['outs'] += len(outs)
        totals['writes'] += len(writes)
        report[name] = dict(stop=stop, prompts=prompts, frames=[f[0] for f in frames], outs=len(outs), writes=len(writes))
    for name, sp, ss in (('lower-refused', SP_MIN - 1, SS), ('upper-refused', SP_MAX + 1, SS),
                         ('stack-segment-refused', 0x8000, 0x9000)):
        ram, cpu = fixture(reloc, code, unit, b'\x00\x01', sp=sp)
        cpu.ss = ss
        actual = Cpu.from_buffer_copy(cpu)
        status, c_ram, c_ega, c_outs, c_writes, c_log, c_diag = run_c(lib, ram, actual, ())
        assert (status, c_diag, bytes(actual), c_ram) == ('ARGUMENT', (-1, -1), bytes(cpu), bytes(ram)), name
        assert c_ega == Prompt.new_device().packed() and not c_outs and not c_writes and not c_log, name
        report[name] = dict(stop=status, entry_sp=sp, unchanged=True)
    conditional = {(a, t) for a, i in ins.items() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'
                   for t in (a + i.size, int(i.op_str, 16))}
    assert all_starts == set(ins), sorted(hex(a) for a in set(ins) - all_starts)
    assert conditional <= all_edges, conditional - all_edges
    assert totals['prompts'] > 0, 'the window-full prompt path was not reached'
    return dict(starts=[len(all_starts), len(ins)], conditional_outcomes=[len(conditional & all_edges), len(conditional)],
                totals=totals, cases=report, cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory(prefix='poolrad-print0a09-') as directory:
        lib = library(directory)
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        report = json.dumps(differential(lib), sort_keys=True)
    if args.output:
        args.output.write_text(report + '\n')
    print(report)
    print('ROW_EXECUTED OVL_001C_0A09 PASS')


if __name__ == '__main__':
    main()
