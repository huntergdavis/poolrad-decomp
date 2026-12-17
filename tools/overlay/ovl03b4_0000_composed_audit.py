#!/usr/bin/env python3
"""Zero-credit 03B4 composition: original DOS instructions vs C, with real 04FC/1B52 bodies."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
from unicorn import x86_const as UX

import ovl03ce_04fc_cpu_audit as draw
import res0464_flush_1b52_cpu_audit as flush
import verify_unicorn_vm as vm

CHECKER_ROWS = ('OVL_03B4_0000',)

W = draw.W
SIZE = vm.RAM_SIZE
ROOT = draw.ROOT
CALLER_CS = 0xB000
RECORD_CS = 0xDE00
STUB_CS = W.BASE + 0x03E9
DRAW_CS = draw.SEG3CE
CGA_CS, TANDY_CS = 0xE000, 0xE800
ROWS, ROW_UNITS = 168, 21
SPAN_SHA = '4a0b67222fd84d903b9a817b68b7cd6398cbc864b7737e198427034682788880'
OUT = ct.CFUNCTYPE(ct.c_int, ct.c_void_p, ct.c_uint16, ct.c_uint16, ct.c_uint, ct.c_uint16, ct.c_uint16)
VRAM = ct.CFUNCTYPE(None, ct.c_void_p, ct.c_uint16, ct.c_uint8)


class Ports(ct.Structure):
    _fields_ = [('ctx', ct.c_void_p), ('out', OUT), ('in_', ct.c_void_p)]


class Bus(ct.Structure):
    _fields_ = [('ram', ct.POINTER(ct.c_uint8)), ('ega', ct.POINTER(vm.PrEga)),
                ('ports', ct.POINTER(Ports)), ('vram_write', VRAM), ('ctx', ct.c_void_p)]


class Env(ct.Structure):
    _fields_ = [('load_base', ct.c_uint16), ('sprite_cs', ct.c_uint16),
                ('sprite', draw.Env04FC), ('flush_steps', ct.c_uint64)]


class Diag(ct.Structure):
    _fields_ = [('site', ct.c_uint16), ('callee_status', ct.c_int)]


def check(ok, detail):
    if not ok:
        raise AssertionError(detail)


def library(work_dir):
    dest = work_dir / 'lib03b4.so'
    sources = [f'src/recovered/{s}.c' for s in draw.SOURCES]
    sources += list(flush.SOURCES) + ['src/recovered/overlay_u3b4_entry2_0000.c']
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-fPIC', '-shared',
                    '-Wl,-z,defs', '-I', str(ROOT / 'include'),
                    *(str(ROOT / s) for s in dict.fromkeys(sources)), '-o', str(dest)], check=True)
    lib = ct.CDLL(str(dest))
    p = ct.POINTER(vm.PrEga)
    lib.pr_ega_reset.argtypes = [p]
    lib.pr_ega_read.argtypes = [p, ct.c_uint16]
    lib.pr_ega_read.restype = ct.c_uint8
    lib.pr_ega_write.argtypes = [p, ct.c_uint16, ct.c_uint8]
    lib.pr_ega_out.argtypes = [p, ct.c_uint16, ct.c_uint16, ct.c_uint]
    for fn in (lib.pr_ega_reset, lib.pr_ega_write, lib.pr_ega_out):
        fn.restype = None
    lib.pr_u3b4_entry2_0000_composed.argtypes = [ct.POINTER(Bus), ct.c_size_t, ct.POINTER(vm.PrCpu),
                                               ct.POINTER(Env), ct.POINTER(Diag)]
    lib.pr_u3b4_entry2_0000_composed.restype = ct.c_int
    return lib


def inputs():
    flush.verify_pinned_binaries()
    ctx = draw.source()
    directory = ROOT / 'resources/DOS/POOLRAD'
    exe, ovr = ((directory / name).read_bytes() for name in ('START.EXE', 'GAME.OVR'))
    image = exe[draw.parse_mz(exe)['header_bytes']:]
    unit = next(u for u in draw.find_units(image, ovr) if u['stub_para'] == 0x03B4)
    pos = unit['ovr_offset']
    body = ovr[pos:pos + 199]
    check(sha256(body).hexdigest() == SPAN_SHA, '03B4 span provenance')
    instructions = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, 0))
    check(len(instructions) == 72 and sum(i.size for i in instructions) == 199, 'caller decode')
    check([i.address for i in instructions if i.mnemonic == 'lcall'] == [0xA9, 0xBE], 'caller sites')
    check(sorted(f for f in unit['fixups'] if f < len(body)) == [0xAC, 0xC1], 'caller relocation sites')
    code = bytearray(body)
    for f in (0xAC, 0xC1):
        struct.pack_into('<H', code, f, struct.unpack_from('<H', code, f)[0] + W.BASE)
    check(struct.unpack_from('<HH', code, 0xAA) == (0x39, STUB_CS), 'sprite stub')
    check(struct.unpack_from('<HH', code, 0xBF) == (0x1B52, W.RES), 'flush entry')
    image, sites = W.Q.load_image()
    return ctx, code, instructions, W.Q.relocate(image, sites, W.BASE), W.B.assemble_stub(scratch=W.SCRATCH)


def world(lib, src, selector, video, draw_mode, y, x, *, nil=False, exhausted=False, clipped=False, sp=0xF000):
    ctx, code, _, reloc, stub = src
    i, j = 9 + selector // 2, selector % 2
    m, c, _ = draw.build(ctx, reloc, stub, dict(i=i, j=j, vmode=video, dims=(16, 4), sp=sp,
                                               clip=int(clipped), heap_paras=1 if exhausted else 0x2000))
    ram = bytearray(m)
    cpu = vm.PrCpu.from_buffer_copy(bytes(c))
    cpu.cs, cpu.ip = CALLER_CS, 0
    ds = cpu.ds << 4
    ram[CALLER_CS << 4:(CALLER_CS << 4) + len(code)] = code
    # Model only the overlay manager's resolved transfer, with no stack/flags effects.
    struct.pack_into('<BHH', ram, (STUB_CS << 4) + 0x39, 0xEA, draw.ENTRY, DRAW_CS)
    struct.pack_into('<HH', ram, ds + 0x4414, 0x00A9, W.SYS)
    struct.pack_into('<HH', ram, ds + 0x49D2, 0x0020, RECORD_CS)
    ram[ds + 0x49FA] = 17
    ram[ds + 0x3C76 + 17] = 0x17
    struct.pack_into('<HH', ram, (RECORD_CS << 4) + 0x1A6, ((y - 0x17) & 0xFFFF), x)
    ram[ds + 0x6AAF], ram[ds + 0x6DDC] = draw_mode, selector
    # Populate the six reachable slots with distinct source/auxiliary objects.
    length = draw.span(16, 4, video)
    start = (draw.SRC_SEG << 4) + 0x10
    template = bytes(ram[start:start + 0x17 + length])
    aux_len = length // 4 if video == 1 else length
    aux_start = (draw.SRC_SEG + 0x400) << 4
    aux = bytes(ram[aux_start:aux_start + aux_len])
    for k in range(6):
        off = 0x10 + k * 0x200
        aux_off = k * 0x100
        at = (draw.SRC_SEG << 4) + off
        ram[at:at + len(template)] = template
        struct.pack_into('<H', ram, at + 0x13, aux_off)
        ram[at + 0x17:at + 0x17 + length] = bytes(b ^ k for b in template[0x17:])
        ram[aux_start + aux_off:aux_start + aux_off + aux_len] = bytes(b ^ k for b in aux)
        ptr = (0, 0) if nil and k == selector else (off, draw.SRC_SEG)
        struct.pack_into('<HH', ram, ds + 0x5E5A + 4 * k + 8 * 9, *ptr)
    # Synthetic offscreen object, in the measured 168 by 21 shape. Start
    # clean: any dirty extents seen by 1B52 must come from this draw.
    dst = (draw.DST_AT[0] << 4) + draw.DST_AT[1]
    stride = ROW_UNITS * (2 if video == 0 else 4)
    ram[dst:dst + 0x17] = bytes(0x17)
    struct.pack_into('<HH', ram, dst, ROWS, ROW_UNITS)
    struct.pack_into('<H', ram, dst + 0x11, stride)
    ram[dst + 0x17:dst + 0x17 + ROWS * stride] = bytes((i * 37 + 0x5A) & 0xFF for i in range(ROWS * stride))
    ram[ds + 0x25F6:ds + 0x25FA] = bytes((1, 2, 4, 8))
    ram[ds + 0x4A28:ds + 0x4A28 + ROWS] = bytes(ROWS)
    for row in range(ROWS):
        for table, value in ((0x4AD0, 0), (0x4C20, 0xFFFF), (0x4D70, 0),
                             (0x4ED0, CGA_CS + 8 * row), (0x5060, row * 40), (0x51F0, TANDY_CS + 8 * row)):
            struct.pack_into('<H', ram, ds + table + 2 * row, value)
    for seg in (CGA_CS, TANDY_CS):
        ram[seg << 4:(seg << 4) + 0x8000] = b'\xA5' * 0x8000
    ega = vm.PrEga()
    lib.pr_ega_reset(ct.byref(ega))
    for i, plane in enumerate(ega.plane):
        ct.memset(plane, 0x90 + i, len(plane))
    return cpu, ram, ega


def candidate(lib, cpu, ram, ega, *, budget=1000000, with_ega=True):
    cpu = vm.PrCpu.from_buffer_copy(bytes(cpu))
    backing = (ct.c_uint8 * SIZE).from_buffer_copy(ram)
    ega = vm.PrEga.from_buffer_copy(bytes(ega))
    events = []

    @OUT
    def out(_ctx, port, value, size, _cs, _ip):
        events.append((vm.PR_VM_DEV_PORT_OUT, port, value, size))
        return 0

    @VRAM
    def write(_ctx, off, value):
        events.append((vm.PR_VM_DEV_VRAM_WRITE, off, value, 1))

    ports = Ports(None, out, None)
    bus = Bus(backing, ct.pointer(ega) if with_ega else None, ct.pointer(ports), write, None)
    env, diag = Env(W.BASE, DRAW_CS, draw.Env04FC(100000, 1 << 20), budget), Diag()
    status = lib.pr_u3b4_entry2_0000_composed(ct.byref(bus), SIZE, ct.byref(cpu), ct.byref(env), ct.byref(diag))
    return status, cpu, bytes(backing), bytes(ega), events, (diag.site, diag.callee_status)


def original(lib, cpu, ram, ega, instructions):
    runner = vm.ReusableUnicorn16(lib)
    pcs = {i.address for i in instructions}
    runner.branch_map = {i.address: (int(i.op_str, 16), i.address + i.size)
                         for i in instructions if i.mnemonic in ('jge', 'jae')}
    ds = cpu.ds << 4
    counts = dict(steps=0, draw=0, flush=0, heap_grow=0, heap_fail=0, dirty=0, runerror=0)
    aperture_outside_flush = []

    def trace(uc, _at, _size, _data):
        cs, ip = (uc.reg_read(reg) & 0xFFFF for reg in (UX.UC_X86_REG_CS, UX.UC_X86_REG_IP))
        counts['steps'] += 1
        check(counts['steps'] < 1_000_000, 'original step bound reached')
        if cs == CALLER_CS:
            check(ip in pcs, f'original caller decode escape: {ip:04X}')
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (CALLER_CS, DRAW_CS),
              f'original escaped the declared code segments: {cs:04X}:{ip:04X}')
        if (cs, ip) == (DRAW_CS, draw.ENTRY):
            counts['draw'] += 1
        if (cs, ip) == (W.RES, 0x1B52):
            counts['flush'] += 1
            counts['dirty'] = sum(bool(v) for v in uc.mem_read(ds + 0x4A28, 168))
        if cs == W.SYS and ip == 0x00A9:
            ss, sp = (uc.reg_read(reg) & 0xFFFF for reg in (UX.UC_X86_REG_SS, UX.UC_X86_REG_SP))
            ret_ip = int.from_bytes(uc.mem_read(((ss << 4) + sp) & (SIZE - 1), 2), 'little')
            check(ret_ip in (0x03BB, 0x03C7), f'unexpected HeapError caller: {ret_ip:04X}')
            counts['heap_grow' if ret_ip == 0x03BB else 'heap_fail'] += 1
        if cs == W.SYS and ip == 0x00E2:
            counts['runerror'] += 1
            uc.emu_stop()

    def aperture(_uc, _access, address, _size, _value, _data):
        if not counts['flush']:
            aperture_outside_flush.append(address)

    runner.uc.hook_add(UC_HOOK_CODE, trace)
    runner.uc.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, aperture, None, 0xA0000, 0xAFFFF)
    out, ram_out, ega_out, events, _ = runner.run(cpu, ram, ega, (W.RET_TO[0] << 4) + W.RET_TO[1],
                                                  CALLER_CS, 0, 199, {})
    check(not aperture_outside_flush, 'caller or draw touched EGA aperture')
    return out, bytes(ram_out), bytes(ega_out), events, counts, runner._run_body_pcs, runner._run_branch_outcomes


def verify(lib, src):
    # All six selectors, signed y clamp and unsigned x band boundaries, copy and
    # mirror. Include clipped, nil and exhausted controls; exhaustion skips flush.
    cases = [
        ('cga-copy-lo',   (0, 0, 0, 1, 1), {}),
        ('ega-copy-mid',  (1, 1, 3, 2, 2), {}),
        ('ega-mirror-3',  (2, 1, 4, 0x2A, 0x22), {}),
        ('tandy-copy-hi', (3, 2, 1, 0x2B, 0x23), {}),
        ('ega-copy-5',    (4, 1, 2, 0x102, 0), {'sp': 0x0064}),
        ('ega-mirror-6',  (5, 1, 0xFF, 0x101, 0x22), {'sp': 0xFFFC}),
        ('cga-clipped-y', (2, 0, 0, 0xFF, 0x21), {'clipped': True}),
        ('ega-nil',       (5, 1, 0, 0, 0), {'nil': True}),
        ('heap-runerror', (0, 1, 0, 0, 0), {'exhausted': True}),
    ]
    seen, edges = set(), set()
    for name, args, kw in cases:
        cpu, ram, ega = world(lib, src, *args, **kw)
        status, c, r, e, dev, diag = candidate(lib, cpu, ram, ega)
        u, ru, eu, events, counts, pcs, branch_edges = original(lib, cpu, ram, ega, src[2])
        seen |= pcs
        edges |= branch_edges
        exhausted = kw.get('exhausted', False)
        check(counts['draw'] == 1 and counts['flush'] == int(not exhausted), f'{name}: unexpected original call sequence {counts}')
        check(status == (2 if exhausted else 0), f'{name}: unexpected C status {status}, callee {diag}')
        if exhausted:
            check(counts['runerror'] == counts['heap_fail'] == 1 and diag == (0xA9, 4), f'{name}: missing HeapError/RunError')
        else:
            check((u.cs, u.ip) == W.RET_TO and u.sp == ((cpu.sp + 4) & 0xFFFF) and u.bp == cpu.bp,
                  f'{name}: incorrect original far return')
            check(not counts['heap_fail'] and counts['heap_grow'] == (0 if kw.get('nil') else 2), f'{name}: incorrect HeapError path')
        check(bytes(c) == bytes(u), f'{name}: CPU differs: ' + ', '.join(f'{k}: C={getattr(c,k):04X} DOS={getattr(u,k):04X}'
              for k, _ in vm.PrCpu._fields_ if getattr(c, k) != getattr(u, k)))
        # Unicorn uses scratch backing bytes for EGA accesses. Compare ordinary
        # RAM plus all EGA state and events, not Unicorn's scratch aperture bytes.
        for lo, hi in ((0, 0xA0000), (0xB0000, SIZE)):
            if r[lo:hi] != ru[lo:hi]:
                at = next(i for i in range(lo, hi) if r[i] != ru[i])
                raise AssertionError(f'{name}: RAM {at:05X}: C={r[at]:02X} DOS={ru[at]:02X}')
        check(r[0xA0000:0xB0000] == ram[0xA0000:0xB0000], f'{name}: C wrote aperture backing RAM')
        check(e == eu and dev == events, f'{name}: EGA state or event mismatch')
        ds = cpu.ds << 4
        pix = (draw.DST_AT[0] << 4) + draw.DST_AT[1] + 0x17
        length = ROWS * ROW_UNITS * (2 if args[1] == 0 else 4)
        changed = r[pix:pix + length] != ram[pix:pix + length]
        writes = sum(ev[0] == vm.PR_VM_DEV_VRAM_WRITE for ev in dev)
        positive_draw = not (kw.get('nil') or kw.get('clipped') or exhausted)
        if positive_draw:
            check(counts['dirty'] and changed, f'{name}: no draw-to-flush effect (dirty={counts["dirty"]}, changed={changed})')
            if args[1] == 1:
                check(writes and e != bytes(ega), f'{name}: no EGA draw-to-flush effect')
            else:
                screen = (CGA_CS if args[1] == 0 else TANDY_CS) << 4
                check(not dev and r[screen:screen + 0x8000] != ram[screen:screen + 0x8000], f'{name}: no RAM screen effect')
        else:
            check(not counts['dirty'] and not writes and not changed, f'{name}: control painted')
        check(r[ds + 0x6DDC] == (args[0] if exhausted else (args[0] + 1) % 6), f'{name}: selector update')
        if not exhausted:
            for off, size, value in ((0x4A28, ROWS, 0), (0x4C20, 2 * ROWS, 255), (0x4D70, 2 * ROWS, 0)):
                check(r[ds + off:ds + off + size] == bytes([value]) * size, f'{name}: dirty metadata not reset')
        print(f'{name}: {"RUNERROR" if exhausted else "RETURN"}, dirty rows {counts["dirty"]}, VRAM writes {writes}, HeapError growth/failure {counts["heap_grow"]}/{counts["heap_fail"]}', flush=True)
    check(len(seen) == 72 and len(edges) == 12, f'caller coverage: {len(seen)}/72 starts, {len(edges)}/12 edges')

    cpu, ram, ega = world(lib, src, 1, 1, 0, 1, 1)
    ds = cpu.ds << 4
    bad = bytearray(ram)
    bad[ds + 0x4414] ^= 1
    for label, memory, options in [('handler', bad, {}), ('no EGA', ram, {'with_ega': False})]:
        status, c, r, e, dev, _ = candidate(lib, cpu, memory, ega, **options)
        check(status == 1 and bytes(c) == bytes(cpu) and r == memory and e == bytes(ega) and not dev,
              f'{label}: refusal was not atomic')
    status, _, r, _, dev, diag = candidate(lib, cpu, ram, ega, budget=1)
    check((status, diag) == (3, (0xBE, 2)) and r[ds + 0x6DDC] == 2 and not dev, 'flush budget propagation')
    print('COMPOSED_VERIFY OK: 9 original-byte cases, 72/72 starts, 12/12 branch outcomes, 2 atomic refusals, 1 budget stop; zero credit')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--compile-only', action='store_true', help='compile, load and bind without game media')
    ap.add_argument('--work-dir', type=Path, help='scratch directory outside the repository')
    args = ap.parse_args()
    if args.work_dir is None:
        if not args.compile_only:
            ap.error('--work-dir is required for the original-byte comparison')
    else:
        if args.work_dir.resolve().is_relative_to(ROOT):
            ap.error('--work-dir must be outside the checkout')
        args.work_dir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='03b4-', dir=args.work_dir) as tmp:
        lib = library(Path(tmp))
        if args.compile_only:
            print('CHECKER_BUILD_OK')
        else:
            verify(lib, inputs())


if __name__ == '__main__':
    main()
