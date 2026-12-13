#!/usr/bin/env python3
"""U1C +01A3 ECL ADD, SUBTRACT, DIVIDE and MULTIPLY, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_01A3',)
ENTRY, END, SP_MIN = 0x01A3, 0x0234, 0x0C64
DIGEST = '32f04c0374596652b532b94da3cd8eddfaa90108b8b3b7ed9f754c7591aa7707'
SITES = [(0x01AC, '0x2b, 0x2a'), (0x01BE, '0x2b, 0x25'), (0x01DE, '0x2b, 0x4d'), (0x022B, '0x2b, 0x52')]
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
           'overlay_u1c_arith_01a3_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_arith_01a3_cpu')


def library(directory):
    path = directory / 'u1c_01a3.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = U.source(ENTRY, END, DIGEST, 57, 0x2F70, SITES)
    return ctx


# The 01A3 enum appends DIVIDE after PORT (value 8); the shared 0234 run_c names statuses through R.STATUS.
R.STATUS.setdefault(8, 'DIVIDE')


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    # The dispatcher's opcode latch selects the operation: 4 ADD, 5 SUBTRACT, 6 DIVIDE, 7 MULTIPLY.
    m[physical(c.ds, 0x6F7F)] = o['latch']
    # [BP-9] is never written on a latch outside 4..7; the store then takes the stale stack word.
    if 'stale_result' in o:
        R.put16(m, c.ss, (c.sp - 11) & 0xFFFF, o['stale_result'])
    return bytes(m), c, spec


def cases():
    out = []

    def word(v):
        return [2, v & 0xFF, v >> 8]

    def add(name, latch, v1, v2, dest=(1, 0xB8, 0x49), result=None, **kw):
        # Operands: two slot values (0136, full 16-bit AX) and the destination word (06AF).
        ops = [word(v1) if isinstance(v1, int) else v1, word(v2) if isinstance(v2, int) else v2, list(dest)]
        opts = dict(latch=latch, operands=ops, seed=0x1C01A3 + len(out), **kw)
        if result is not None:   # the original stores the result once, at the destination variable's address
            opts['expected'] = [((dest[2] << 8) | dest[1], result)]
        out.append((name, opts))

    # Independent restatement: unsigned 16-bit, SUBTRACT is v2 - v1, DIVIDE v1 / v2, MULTIPLY keeps AX only.
    for a, b in ((0, 0), (1, 1), (0xFFFF, 1), (0x8000, 0x8000), (0x1234, 0xFEDC), (0x100, 0x100), (7, 3)):
        add(f'add-{a:04x}-{b:04x}', 4, a, b, result=(a + b) & 0xFFFF)
        add(f'sub-{a:04x}-{b:04x}', 5, a, b, result=(b - a) & 0xFFFF)
        add(f'mul-{a:04x}-{b:04x}', 7, a, b, result=(a * b) & 0xFFFF)
        if b:
            add(f'div-{a:04x}-{b:04x}', 6, a, b, result=a // b)
    add('div-by-zero', 6, 0x1234, 0, expected=[])            # #DE at +0210 before the store
    add('div-zero-by-zero', 6, 0, 0, expected=[])
    add('div-ffff-by-1', 6, 0xFFFF, 1, result=0xFFFF)
    for latch in (0, 3, 8, 0xFF):
        add(f'latch-{latch:02x}', latch, 5, 9, stale_result=0xBEEF, result=0xBEEF)
    add('byte-literals', 4, [0, 0x7F, 0], [0, 0x81, 0], result=0x0100)
    add('variable-operands', 4, [1, 0x10, 0x49], [1, 0x12, 0x49])
    add('dest-alias-operand', 5, [1, 0xB8, 0x49], 3, dest=(1, 0xB8, 0x49))
    for dest in ((1, 0xFD, 0x49), (1, 0x20, 0x6B), (1, 0x12, 0x6E), (1, 0x00, 0x97), (1, 0x00, 0x9A), (1, 0xB8, 0x00)):
        add(f'dest-{dest[2]:02x}{dest[1]:02x}', 4, 0x0102, 0x0304, dest=dest, result=0x0406)
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', 6, 100, 7, flags=flags, result=14)
        add(f'flags-mul-{flags:04x}', 7, 0x0101, 0x0100, flags=flags, result=0x0100)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', 4, 1, 2, sp=sp, result=3)
    return out


def differential(ctx, reloc, stub, f, only=()):
    return U.differential(ctx, reloc, stub, f, cases(), build, SP_MIN, only)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--compile-only', action='store_true')
    p.add_argument('--unicorn', action='store_true')
    p.add_argument('--output', type=Path)
    p.add_argument('--only', nargs='+', default=[])
    a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix='u1c-') as tmp:
        f = library(Path(tmp))
        if a.compile_only:
            print('CHECKER_BUILD_OK')
            return
        ctx = source()
        report = dict(target=dict(entry=ENTRY, end=END, sha256=DIGEST, instructions=len(ctx['decoded_body'])))
        if a.unicorn:
            image, sites = W.Q.load_image()
            stub = W.B.assemble_stub(scratch=W.SCRATCH)
            report['unicorn'] = differential(ctx, W.Q.relocate(image, sites, W.BASE), stub, f, a.only)
            if not a.only:
                for row in CHECKER_ROWS:
                    print(f'ROW_EXECUTED {row} PASS')
    if a.output:
        a.output.write_text(json.dumps(report, sort_keys=True, indent=2) + '\n')
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
