#!/usr/bin/env python3
"""U1C +2C03 record search and two stores, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_2C03',)
ENTRY, END, SP_MIN = 0x2C03, 0x2CCF, 0x0C64
DIGEST = 'fcb6c2c304bd02708141d6cc162e03b0e8d911e240d9291b07f61f02f0067c5a'
SITES = [(0x2C0C, '0x2b, 0x2a'), (0x2C14, '0x2b, 0x25'), (0x2C24, '0x2b, 0x4d'), (0x2C34, '0x2b, 0x4d'), (0x2CB5, '0x2b, 0x52'), (0x2CC6, '0x2b, 0x52')]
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
           'overlay_u1c_record_search_2c03_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_record_search_2c03_cpu')


def library(directory):
    path = directory / 'u1c_2c03.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, _, _ = U.source(ENTRY, END, DIGEST, 74, 0x3158, SITES)
    return ctx


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    # BP is entry SP - 2. Nothing initializes [BP-8] before the original test at +2C59.
    m[physical(c.ss, c.sp - 10)] = o['stale_stop']
    off, seg = o.get('offset', 0x1800), 0x3000
    struct.pack_into('<HH', m, physical(c.ds, 0x5D96), *((0, 0) if o['empty'] else (off, seg)))
    for index in range(1, 0x53):
        m[physical(seg, (off + 0x17 + index) & 0xFFFF)] = o['key'] if index in o['hits'] else o['key'] ^ 0xFF
    R.put16(m, seg, (off + 0x104) & 0xFFFF, 0x100 if o['link'] else 0)
    R.put16(m, seg, (off + 0x106) & 0xFFFF, 0x4000 if o['link'] else 0)
    return bytes(m), c, spec


def cases():
    out = []

    def add(name, hits=(), key=0x37, empty=False, stale_stop=0, link=False, first=0xB8, second=0xB9, **kw):
        # The caller keeps only AL of each destination before zero-extending for 0C77.
        ops = [[0, key, 0], [1, first, 0x49], [1, second, 0x6E]]
        scan = not empty and not stale_stop
        result = min(hits, default=0xFF) if scan else 1
        stores = [(first, result), (second, int(scan))]
        out.append((name, dict(hits=hits, key=key, empty=empty, stale_stop=stale_stop, link=link,
                               operands=ops, expected=stores, seed=0x1C2C03 + len(out), **kw)))

    add('null', empty=True)
    add('stale-one', (4,), stale_stop=1)
    add('stale-high', (4,), stale_stop=0x80)
    add('first', (1,))
    add('first-of-many', (2, 5, 82), link=True)
    add('next-to-last', (81,), key=0)
    add('last', (82,), key=0xFF)
    add('miss')
    add('miss-link', link=True)
    add('hit-link', (4,), link=True)
    add('zero-offset', (32,), offset=0)
    add('wrapped-fields', (45,), offset=0xFFE0)
    add('wrapped-link', (1,), offset=0xFF00, link=True)
    add('alias', (17,), first=0xB8, second=0xB8)
    add('quiet-stores', (2,), first=0, second=0xFF)
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', (4,), flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', link=True, sp=sp)
    for tag in (1, 2, 3, 0x10):
        # Exercise real slot lookup, including the unmatched tag's live stack word.
        item = dict(out[3][1])
        del item['expected']
        item['operands'] = [[tag, 0x10, 0x49]] + item['operands'][1:]
        out.append((f'tag-{tag}', item))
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
