#!/usr/bin/env python3
"""U1C +16C9 four-slot surprise result, original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_16C9',)
ENTRY, END, SP_MIN = 0x16C9, 0x178F, 0x0C64
DIGEST = '85c9d34635ee54fac2bcf25953df145e1ba558d9531a88da6375f0f1c1e1b6d8'
SITES = [(0x16D2, '0x2b, 0x2a'), (0x16E8, '0x2b, 0x25'), (0x172B, '0xb0, 0x48'), (0x1739, '0xb0, 0x48'), (0x1786, '0x2b, 0x52')]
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
           'system_seed_fullstate_120f', 'system_random_fullstate_11c0', 'overlay_u9e_entry8_fullstate_compose_0de3',
           'overlay_u9e_entry8_fullstate_prefix_0de3', 'overlay_u9e_entry8_fullstate_loop_0e05',
           'overlay_u9e_entry8_fullstate_postcall_0e13', 'overlay_u9e_entry8_fullstate_tail_0e1f',
           'overlay_u9e_entry8_system_call_0e0e', 'overlay_u1c_surprise_16c9_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_surprise_16c9_cpu')


def library(directory):
    path = directory / 'u1c_16c9.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = U.source(ENTRY, END, DIGEST, 84, 0x3073, SITES)
    dice = units[0x9E]
    check(dice['memory_segment'] == 0xB0 and dice['entries'][8] == 0x0DE3 and 0x0E11 in dice['fixups'],
          'loaded U9E entry 8 and SYSTEM Random relocation')
    unit = bytearray(ovr[dice['ovr_offset']:dice['ovr_offset'] + dice['code_size']])
    check(U.sha256(unit[0xDE3:0xE2E]).hexdigest() == '7df225682ebb94351984048ef7a4fdccc8de60f9ef2450751a696fde74c583ba',
          'dice identity')
    for off in dice['fixups']:
        struct.pack_into('<H', unit, off, (struct.unpack_from('<H', unit, off)[0] + W.BASE) & 0xFFFF)
    ctx.update(dice=bytes(unit), extra_segments=(0x5800,))
    return ctx


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    seg, = ctx['extra_segments']
    at = physical(seg, 0)
    check(physical(U.SEG1C, len(ctx['code1c'])) <= at, 'U9E overlaps U1C')
    m[at:at + len(ctx['dice'])] = ctx['dice']
    struct.pack_into('<BHH', m, physical(W.BASE + 0xB0, 0x48), 0xEA, 0xDE3, seg)
    c.ip = ENTRY
    return bytes(m), c, spec


def cases():
    out = []

    def add(name, values, seed=0, **options):
        ops = [[0, v, 0] if isinstance(v, int) else v for v in values]
        out.append((name, dict(operands=ops, rand_seed=seed, seed=0x1C16C9 + len(out), **options)))

    # Signed low-byte thresholds, including the transient 3 overwritten by 2.
    for name, values, result in (('neither', [3, 0, 3, 0], 0), ('first', [0, 0, 3, 4], 1),
                                 ('second', [3, 4, 0, 0], 2), ('both', [0, 4, 0, 4], 2),
                                 ('negative-128', [0, 126, 0, 126], 0), ('positive-127', [0, 125, 0, 125], 2),
                                 # Seed zero rolls 1 then 5. Wrapped thresholds 1 and 1 take the first equality.
                                 ('wrap', [255, 255, 0, 254], 1), ('equal-both', [2, 5, 2, 1], 2)):
        add(name, values, expected=[(0x6DCB, result)])
    for i in range(1, 7):
        add(f'threshold-{i}', [2, i, 2, i], seed=i * 0x13579)
    for tag in (1, 2, 3, 0x10):
        add(f'tag-{tag}', [[tag, 0x10, 0x49], 0, 3, 4], seed=0xFFFFFFFF)
    add('string', [[0x81, 0, 0x49], 1, 2, 3], win_off={0x49D2: 0x1000}, strings={0x1000: bytes((0x51, 0, 0, 0))})
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', [0, 0, 0, 0], seed=0x80000000, flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', [0, 0, 0, 0], seed=0x12345678, sp=sp)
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
