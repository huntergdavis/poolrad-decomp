#!/usr/bin/env python3
"""U1C +1629 party traversal and two stores, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_1629',)
ENTRY, END, SP_MIN = 0x1629, 0x16C9, 0x0C66
DIGEST = 'd63cdc3dadb9a9cffce7594b4e7a564eda5a9ee01af2b3a447807d51f6d64e07'
SITES = [(0x1632, '0x2b, 0x2a'), (0x1691, '0x2b, 0x4d'), (0x16A1, '0x2b, 0x4d'), (0x16B2, '0x2b, 0x52'), (0x16C0, '0x2b, 0x52')]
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
           'overlay_u1c_party_surprise_1629_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_party_surprise_1629_cpu')


def library(directory):
    path = directory / 'u1c_1629.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, _, _ = U.source(ENTRY, END, DIGEST, 55, 0x3068, SITES)
    return ctx


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    nodes = o['nodes']
    pointers = [(o.get('offset', 0x1800), 0x3000 + i * 0x40) for i in range(len(nodes))]
    pointers.append((0, 0))
    struct.pack_into('<HH', m, physical(c.ds, 0x5D96), *pointers[0])
    for i, value in enumerate(nodes):
        off, seg = pointers[i]
        m[physical(seg, (off + 0x2F) & 0xFFFF)] = value
        for k, word in enumerate(pointers[i+1]):
            R.put16(m, seg, (off + 0x104 + 2*k) & 0xFFFF, word)
    return bytes(m), c, spec


def cases():
    out = []

    def add(name, nodes, first=0x4910, second=0x4912, tags=(1, 1), **kw):
        ops = [[tag, dest & 0xFF, dest >> 8] for tag, dest in zip(tags, (first, second))]
        stores = [(first, int(any(v in (4, 10) for v in nodes))), (second, 0)]
        out.append((name, dict(nodes=nodes, operands=ops, expected=stores, seed=0x1C1629 + len(out), **kw)))

    add('empty', [])
    add('miss', [3, 5, 9, 11, 0, 255])
    add('first-04', [4, 0])
    add('last-0a', [0, 1, 10])
    add('both', [10, 3, 4])
    add('alias', [4], 0x4910, 0x4910)
    add('non-null-zero-offset', [10, 9], offset=0)
    add('wrapped-fields', [0, 4], offset=0xFFE0)
    add('wrapped-link', [3, 10], offset=0xFF00)
    add('long', [0] * 31 + [4])
    add('class0-flags', [10], 0x49FD, 0x49FE)
    add('class1-record', [4], 0x6B20, 0x6B70)
    add('class1-selector', [10], 0x6E12, 0x6B00)
    add('class1-wall-skip', [4], 0x6E22, 0x6C00)
    add('class2', [0], 0x9700, 0x98FF)
    add('class3', [4], 0x9A00, 0xB6FF)
    add('class4', [4], 0x00B8, 0x00B9)
    add('class4-high', [10], 0xC04B, 0xC04C)
    add('mixed-tags', [4], 0x4910, 0x6B00, tags=(2, 3))
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', [10, 2], flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', [0, 4], 0x6E12, 0x6E22, sp=sp)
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
