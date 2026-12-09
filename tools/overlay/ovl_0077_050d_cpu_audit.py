#!/usr/bin/env python3
"""Relocated U77:+050D with real mode-1 clear, print and decimal formatting."""
import argparse
import contextlib
import ctypes as c
from hashlib import sha256
import io
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INSN
from unicorn import x86_const as x86

from overlay_inventory import find_units, parse_mz
import res0899_quit_0000_cpu_audit as image_loader
from res00ba_display_1693_cpu_audit import PythonEga
import res0709_glyph_01df_cpu_audit as glyph
from res0709_printer_0626_cpu_audit import Bus, Ega, Env, IN_FN, OUT_FN, WRITE_FN, Cpu, REGISTERS

ROOT = Path(__file__).resolve().parents[2]
MEDIA = ROOT / 'resources/DOS/POOLRAD'
CHECKER_ROWS = ('OVL_0077_050D',)
SOURCES = (
    'overlay_u77_wealth_050d_cpu',
    'resident_03f1_clear_0137_cpu',
    'resident_0709_rect_fill_00b7_cpu',
    'resident_0709_page_select_00a0_cpu',
    'resident_0709_ega_reset_0000_cpu',
    'system_fillchar_bus_16a8_cpu',
    'memory_bus',
    'ega_hw',
    'resident_0709_printer_0626_cpu',
    'system_strstore_fullstate_0b25',
    'resident_0709_glyph_01df_cpu',
    'system_runtime_leaves_cpu',
    'resident_00ba_word_string_1073_cpu',
    'system_str_1366_cpu',
)
SIZE = 1 << 20
ENTRY, END = 0x050D, 0x05BE
BASE, CS, SS, DS = 0x1000, 0x8800, 0x3000, 0x5000
RET, ACTOR = (0x7E00, 0x0100), (0x6800, 0x1200)
CALLS = {
    0x0520: (0x3F1, 0x0137, 0x13A),
    0x0560: (0xAF8, 0x0B25, 0x13C),
    0x057E: (0x709, 0x0626, 0x13C),
    0x05A4: (0x0BA, 0x1073, 0x13E),
    0x05A9: (0x709, 0x0626, 0x13C),
}
SP_MIN, SP_MAX = 0x033E, 0xFFFB


class Limits(c.Structure):
    _fields_ = [(x, c.c_size_t) for x in ('rows', 'clear', 'rect', 'printer', 'glyph')]


class Diagnostic(c.Structure):
    _fields_ = [(x, c.c_int) for x in ('site', 'callee_status')]


def physical(seg, off):
    return ((seg << 4) + off) & (SIZE - 1)


def words(ram, seg, off, *values):
    struct.pack_into(f'<{len(values)}H', ram, physical(seg, off), *values)


def library(directory):
    path = Path(directory) / 'wealth050d.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2',
                    '-fPIC', '-shared', '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
                   + [str(ROOT / f'src/recovered/{source}.c') for source in SOURCES]
                   + ['-o', str(path)], check=True)
    lib = c.CDLL(str(path))
    f = lib.pr_u77_wealth_050d_bus_cpu
    f.argtypes = [c.POINTER(Bus), c.c_size_t, c.POINTER(Cpu), c.POINTER(Limits), c.POINTER(Diagnostic)]
    f.restype = c.c_int
    lib.pr_ega_reset.argtypes = [c.POINTER(Ega)]
    return lib


def pin_stack_frames(image, ins):
    # Check the original push counts and cleanups rather than deriving the
    # admissible floor from C's push helpers or the old callback fixtures.
    assert (ins[ENTRY].mnemonic, ins[ENTRY].op_str) == ('push', 'bp')
    assert sum((i.mnemonic, i.op_str) == ('sub', 'sp, 0x12c') for i in ins.values()) == 1

    def pushes(first, last):
        return sum(i.mnemonic == 'push' for off, i in ins.items() if first <= off < last)

    assert pushes(ENTRY, 0x0520) == 5  # saved BP plus four clear operands
    assert pushes(0x0532, 0x0560) == 5
    assert pushes(0x0565, 0x057E) == 5
    assert pushes(0x0583, 0x05A4) == 6  # five second-print operands plus the amount
    assert max(off for off in ins if off < 0x05A9) == 0x05A4 and ins[0x05A4].size == 5
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    for seg, off, arg_bytes in ((0x3F1, 0x02E5, 8), (0xAF8, 0x0B46, 10),
                                (0x709, 0x06A4, 10), (0xBA, 0x10AA, 2)):
        at = physical(seg, off)
        ret, = md.disasm(image[at:at+3], off)
        assert ret.mnemonic == 'retf' and int(ret.op_str, 0) == arg_bytes, (seg, off)


def source():
    exe, ovr = ((MEDIA / name).read_bytes() for name in ('START.EXE', 'GAME.OVR'))
    assert sha256(exe).hexdigest() == 'd825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd'
    assert sha256(ovr).hexdigest() == '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
    units = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u = units[0x77]
    off = u['ovr_offset']
    assert off + ENTRY == 0x21547 and u['memory_segment'] == 0x85 and u['entries'][4] == ENTRY
    code = bytearray(ovr[off + ENTRY:off + END])
    assert sha256(code).hexdigest() == '0db79ab56afb9e28224d1e5550fecb67d8be60cfbdcd625e6f74cdf8142c5081'
    ins = {i.address: i for i in Cs(CS_ARCH_X86, CS_MODE_16).disasm(code, ENTRY)}
    assert len(ins) == 75 and ins[0x05BD].mnemonic == 'retf' and not ins[0x05BD].op_str
    assert [f for f in u['fixups'] if ENTRY <= f < END] == [site + 3 for site in CALLS]
    for site, (seg, ip, _) in CALLS.items():
        at = site - ENTRY
        assert code[at] == 0x9A and struct.unpack_from('<HH', code, at + 1) == (ip, seg)
        struct.pack_into('<H', code, at + 3, BASE + seg)
    for site in (0x02E0, 0x0CE6, 0x21A1, 0x24AF):
        pos = off + site
        assert ovr[pos - 1:pos + 1] == bytes((0x0E, 0xE8))
        assert (site + 3 + struct.unpack_from('<h', ovr, pos + 1)[0]) & 0xFFFF == ENTRY
    pos = units[0x6C]['ovr_offset'] + 0x1DFF
    assert ovr[pos] == 0x9A and struct.unpack_from('<HH', ovr, pos + 1) == (0x34, 0x85)
    assert 0x1E02 in units[0x6C]['fixups']
    with contextlib.redirect_stdout(io.StringIO()):
        image, fixups = image_loader.load_image()
    assert sha256(image[0x1C13:0x1C4D]).hexdigest() == '189b8c5536f60fd2c20e4c087348c50648140cce18d772087470e3ec1f11bd4c'
    pin_stack_frames(image, ins)
    labels = tuple(image[0xD7BA + 11*i + 1:0xD7BA + 11*i + 1 + image[0xD7BA + 11*i]] for i in range(7))
    assert all(len(s) <= 10 for s in labels)
    return image_loader.relocate(image, fixups, BASE), bytes(code), ins, labels


def fixture(image, code, labels, values, sp, flags, active, draw):
    ram, _ = glyph.build({}, ss=SS, ds=DS, pages=(0xA000 + 0x200*active, 0xA000 + 0x200*draw))
    ram[BASE << 4:(BASE << 4) + len(image)] = image
    start = physical(CS, ENTRY)
    ram[start:start + len(code)] = code
    ram[physical(DS, 0x4A1A):physical(DS, 0x4A1A) + 2] = bytes((draw, active))
    words(ram, DS, 0x5D92, ACTOR[1], ACTOR[0])
    words(ram, ACTOR[0], ACTOR[1] + 0x88, *values)
    for i, label in enumerate(labels):
        at = physical(DS, 0x0FFA + i*11)
        ram[at:at + 1 + len(label)] = bytes((len(label),)) + label
    words(ram, SS, sp, RET[1], RET[0])
    cpu = Cpu(0xA142, 0x1331, 0x5445, 0x2442, 0x1357, 0x2468, 0x1234,
              sp, CS, ENTRY, DS, 0x5511, SS, flags)
    return ram, cpu


def run_c(lib, ram, cpu, limit):
    backing = (c.c_uint8 * SIZE).from_buffer_copy(ram)
    ega = Ega()
    lib.pr_ega_reset(c.byref(ega))
    for p in range(4):
        c.memset(c.addressof(ega.plane[p]), 0x31 + p*0x27, 65536)
    outs, writes = [], []

    def out(_, port, value, size, cs, ip):
        outs.append((port, value, size, cs, ip))
        return 0

    env = Env(None, OUT_FN(out), IN_FN())
    bus = Bus(backing, c.pointer(ega), c.pointer(env), WRITE_FN(lambda _, a, v: writes.append((a, v))), None)
    limits, diag = Limits(limit, 65536, 65536, 65536, 65536), Diagnostic()
    status = lib.pr_u77_wealth_050d_bus_cpu(c.byref(bus), SIZE, c.byref(cpu), c.byref(limits), c.byref(diag))
    return status, bytes(backing), bytes(ega), outs, writes, (diag.site, diag.callee_status)


def run_original(ram, cpu, ins, values, labels, limit):
    backing = (c.c_uint8 * SIZE).from_buffer_copy(ram)
    u = Uc(UC_ARCH_X86, UC_MODE_16)
    device = PythonEga()

    def read(_, off, size, __):
        return sum(device.read((off+j) & 0xffff) << (8*j) for j in range(size))

    def write(_, off, size, value, __):
        for j in range(size):
            device.write((off+j) & 0xffff, (value >> (8*j)) & 0xff)

    for base in (0, SIZE):
        u.mem_map_ptr(base, 0xA0000, 7, c.addressof(backing))
        u.mmio_map(base + 0xA0000, 65536, read, None, write, None)
        u.mem_map_ptr(base + 0xB0000, 0x50000, 7, c.addressof(backing) + 0xB0000)
    for (name, _), reg in zip(Cpu._fields_, REGISTERS):
        u.reg_write(reg, getattr(cpu, name))
    entry_sp = cpu.sp
    bp = entry_sp - 2
    visits, emitted = 0, 0
    stop, pending, resume, previous, last_site = None, None, None, None, -1
    starts, edges, frames, outs, decimal = set(), set(), [], [], []

    def hook(em, address, size, user):
        nonlocal stop, pending, resume, previous, visits, emitted, last_site
        cs, ip = (u.reg_read(reg) for reg in (x86.UC_X86_REG_CS, x86.UC_X86_REG_IP))
        sp = u.reg_read(x86.UC_X86_REG_SP)
        if (cs, ip) == RET:
            assert previous == 0x05BD and sp == entry_sp + 4 and visits == 7
            stop = 0
            return u.emu_stop()
        if pending is not None:
            site = pending
            seg, target, delta = CALLS[site]
            assert (cs, ip, sp) == (BASE + seg, target, entry_sp - delta), (site, cs, ip, sp)
            narg = {0x0520:4, 0x0560:5, 0x057E:5, 0x05A4:1, 0x05A9:5}[site]
            ret, retcs, *args = struct.unpack(f'<{narg+2}H', u.mem_read(physical(SS, sp), 4 + 2*narg))
            assert (ret, retcs) == (site + 5, CS)
            if site == 0x0520:
                assert [x & 255 for x in args] == [14, 26, 7, 12]
            else:
                index = 7 - visits
                row = 7 + emitted
                assert values[index]
                assert bytes(u.mem_read(physical(SS, bp - 2), 2)) == bytes((index, row))
                if site == 0x0560:
                    assert args == [40, bp - 0x2B, SS, 0x0FFA + 11*index, DS]
                elif site == 0x05A4:
                    assert args == [values[index]]
                    assert struct.unpack('<2H', u.mem_read(physical(SS, sp+6), 4)) == (bp-0x12B, SS)
                else:
                    text = labels[index] if site == 0x057E else str(values[index]).encode('ascii')
                    dest = bp - (0x2B if site == 0x057E else 0x12B)
                    col = 20 - len(text) if site == 0x057E else 21
                    assert args[:2] == [dest, SS]
                    assert [x & 255 for x in args[2:]] == [10, row, col]
                    assert bytes(u.mem_read(physical(SS, dest), len(text)+1)) == bytes((len(text),)) + text
                    if site == 0x05A9:
                        emitted += 1
            frames.append((site, sp, args))
            cleanup = 2 if site == 0x05A4 else narg * 2
            resume = (site + 5, sp + 4 + cleanup)
            pending = None
        if cs == BASE + 0xAF8 and ip in (0x1366, 0x0B25):
            ipc, csc = struct.unpack('<2H', u.mem_read(physical(SS, sp), 4))
            if csc == BASE + 0xBA:
                decimal.append((ip, ipc))
        if cs != CS:
            assert cs in {BASE + 0x3F1, BASE + 0x709, BASE + 0xBA, BASE + 0xAF8}, (cs, ip)
            return
        assert ip in ins, (cs, ip)
        if resume is not None:
            assert (ip, sp) == resume, ('child continuation', last_site, ip, sp, resume)
            resume = None
        if ip == 0x0532:
            if visits == limit:
                stop = 6
                return u.emu_stop()
            visits += 1
        if previous is not None and previous not in CALLS:
            edges.add((previous, ip))
        previous = ip
        starts.add(ip)
        if ip in CALLS:
            pending = last_site = ip

    def out(em, port, size, value, user):
        outs.append((port, value, size, u.reg_read(x86.UC_X86_REG_CS), u.reg_read(x86.UC_X86_REG_IP)))
        device.out(port, value, size)

    u.hook_add(UC_HOOK_CODE, hook)
    u.hook_add(UC_HOOK_INSN, out, None, 1, 0, x86.UC_X86_INS_OUT)
    u.emu_start(physical(CS, ENTRY), 2*SIZE, count=1000000)
    assert stop is not None and pending is None and resume is None, 'instruction ceiling or unfinished call, not return'
    assert decimal == [(0x1366, 0x1093), (0x0B25, 0x10A7)] * emitted
    state = tuple(u.reg_read(r) & 0xffff for r in REGISTERS)
    return stop, state, bytes(backing), device.packed(), outs, device.writes, (last_site, 0), starts, edges, frames, visits


def differential(lib):
    image, code, ins, labels = source()
    cases = [
        ('empty', (0,)*7, 0x8000, 2, 0, 0, 7),
        ('dense', (1, 9, 10, 255, 256, 32768, 65535), 0x8000, 0x8D7, 0, 1, 7),
        ('low-sp', (1, 0, 23, 0, 0, 777, 65535), SP_MIN, 0x0CD7, 1, 0, 7),
        ('high-sp', (0, 0, 10, 0, 65535, 0, 0), SP_MAX, 0x0402, 7, 7, 7),
        ('budget-zero', (0,)*7, 0x8000, 2, 0, 0, 0),
        ('budget-one', (0, 0, 0, 0, 0, 0, 65535), 0x8000, 2, 0, 1, 1),
    ]
    all_starts, all_edges, report = set(), set(), {}
    for name, values, sp, flags, active, draw, limit in cases:
        ram, cpu = fixture(image, code, labels, values, sp, flags, active, draw)
        status, state, memory, ega, outs, writes, diag, starts, edges, frames, visits = run_original(
            ram, cpu, ins, values, labels, limit)
        assert status == (0 if limit == 7 else 6), name
        actual, result_ram, result_ega, result_out, result_writes, result_diag = run_c(lib, ram, cpu, limit)
        assert (actual, result_diag) == (status, diag), (name, actual, result_diag, status, diag)
        assert tuple(getattr(cpu, k) for k, _ in Cpu._fields_) == state, (name, 'CPU14/raw FLAGS')
        assert result_ram == memory, (name, 'full backing RAM')
        assert (result_ega, result_out, result_writes) == (ega, outs, writes), (name, 'EGA state or event order')
        assert writes and outs, (name, 'real clear not observed')
        all_starts |= starts
        all_edges |= edges
        report[name] = dict(status=status, visits=visits, frames=frames, outs=len(outs), writes=len(writes))
    for name, sp in (('lower-refused', SP_MIN-1), ('upper-refused', SP_MAX+1)):
        ram, cpu = fixture(image, code, labels, (0,)*7, sp, 2, 0, 0)
        before = bytes(cpu)
        status, memory, ega, outs, writes, diag = run_c(lib, ram, cpu, 7)
        assert (status, diag, bytes(cpu), memory) == (1, (-1,-1), before, bytes(ram)), name
        assert ega == PythonEga().packed() and not outs and not writes
        report[name] = dict(status=status, entry_sp=sp, unchanged=True)
    conditional = {(i.address, target) for i in ins.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'
                   for target in (i.address+i.size, int(i.op_str,16))}
    assert all_starts == set(ins) and conditional <= all_edges, (set(ins)-all_starts, conditional-all_edges)
    return dict(starts=[len(all_starts), len(ins)], conditional_outcomes=len(conditional), cases=report)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory(prefix='poolrad-wealth050d-') as directory:
        lib = library(directory)
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        report = json.dumps(differential(lib), sort_keys=True)
    if args.output:
        args.output.write_text(report + '\n')
    print(report)
    print('ROW_EXECUTED OVL_0077_050D PASS')


if __name__ == '__main__':
    main()
