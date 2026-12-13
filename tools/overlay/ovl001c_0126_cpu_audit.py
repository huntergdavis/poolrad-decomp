#!/usr/bin/env python3
"""U1C +0126 ECL COMPARE, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_0126',)
ENTRY, END, SP_MIN = 0x0126, 0x01A3, 0x0436
DIGEST = '330e74c38244df80bd2af04209126a207b5ebdf5dcf97c4781d4b960e2a52404'
SITES = [(0x0130, '0x2b, 0x2a'), (0x0152, '0xaf8, 0xb25'), (0x0166, '0xaf8, 0xb25'), (0x0177, '0x2b, 0x6b'), (0x0181, '0x2b, 0x25'), (0x018C, '0x2b, 0x25'), (0x019A, '0x2b, 0x70')]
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
           'overlay_u25_compare_strings_1815_cpu', 'overlay_u25_compare_words_18eb_cpu',
           'overlay_u1c_ecl_compare_0126_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_ecl_compare_0126_cpu')


def library(directory):
    path = directory / 'u1c_0126.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = U.source(ENTRY, END, DIGEST, 50, 0x2F59, SITES)
    return ctx


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    # The 0234 fixture loads only the 25/2A/4D/52 stubs; 0126 also reaches U25 entries 15 (1815) and 16 (18EB).
    for off, ip in ((0x006B, 0x1815), (0x0070, 0x18EB)):
        at = physical(R.STUB_SEG, off)
        m[at:at + 5] = struct.pack('<BHH', 0xEA, ip, R.SEG25)
    # String operands (tag 80h or above) leave their Pascal strings in the DS:70C8 / DS:71C8 buffers.
    for slot, text in enumerate(o.get('texts', ())):
        at = physical(c.ds, 0x70C8 + 256 * slot)
        m[at:at + len(text) + 1] = bytes([len(text)]) + text
    return bytes(m), c, spec


def cases():
    out = []

    def word(v):
        return [2, v & 0xFF, v >> 8]

    def add(name, first, second, **kw):
        ops = [word(x) if isinstance(x, int) else list(x) for x in (first, second)]
        # 0126 makes no 0C77 store; the compare result is checked through the full RAM and CPU comparison.
        out.append((name, dict(operands=ops, expected=[], seed=0x1C0126 + len(out), **kw)))

    # Word branch: both tags below 80h, slots 1 and 2 through U25:0136, then U25:18EB.
    for a in (0, 1, 0x7FFF, 0x8000, 0xFFFF):
        for b in (0, 1, 0x7FFF, 0x8000, 0xFFFF):
            add(f'words-{a:04x}-{b:04x}', a, b)
    add('byte-literals', (0, 0x7F, 0), (0, 0x80, 0))
    add('variables', (1, 0x10, 0x49), (1, 0x12, 0x49))
    # String branch: either tag at 80h or above copies both buffers to locals through SYSTEM:0B25, then U25:1815.
    s82 = (0x82, 0, 0)
    for name, texts in (('equal', (b'alpha', b'alpha')), ('less', (b'alpha', b'beta')), ('greater', (b'beta', b'alpha')),
                        ('prefix', (b'alp', b'alpha')), ('longer', (b'alpha', b'alp')), ('empty-both', (b'', b'')),
                        ('empty-first', (b'', b'a')), ('high-bytes', (b'\xff\x80', b'\xff\x7f')),
                        ('max-equal', (b'A' * 255, b'A' * 255)), ('max-differ-last', (b'A' * 255, b'A' * 254 + b'B'))):
        add(f'strings-{name}', s82, s82, texts=texts)
    add('string-first-tag-only', s82, (0, 2, 0), texts=(b'x', b'y'))
    add('string-second-tag-only', (0, 1, 0), s82, texts=(b'x', b'x'))
    for tag in (0x7F, 0x80, 0xFF):
        add(f'tag-{tag:02x}', (tag, 0, 0), (0, 2, 0), texts=(b'q', b'r'))
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-words-{flags:04x}', 5, 9, flags=flags)
        add(f'flags-strings-{flags:04x}', s82, s82, texts=(b'ab', b'ac'), flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-words-{sp:04x}', 3, 3, sp=sp)
        add(f'sp-strings-{sp:04x}', s82, s82, texts=(b'A' * 255, b'A' * 255), sp=sp)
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
