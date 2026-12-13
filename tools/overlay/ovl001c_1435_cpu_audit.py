#!/usr/bin/env python3
"""U1C +1435 ECL party statistics (sidecar count, minimum, maximum, average), original far calls versus composed C on identical state."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path

import u1c_store_oracle as U
from u1c_store_oracle import R, W, ROOT, check, physical

CHECKER_ROWS = ('OVL_001C_1435',)
ENTRY, END, SP_MIN = 0x1435, 0x1629, 0x0C7C
DIGEST = 'cc48d6044499007b8e31cbd858f1c9f9c23b48126250e2bf8fc4d2c92a563f95'
SITES = [(0x143E, '0x2b, 0x2a'), (0x1463, '0x2b, 0x4d'), (0x1470, '0x2b, 0x25'), (0x147B, '0x2b, 0x25'), (0x148B, '0x2b, 0x4d'), (0x149B, '0x2b, 0x4d'), (0x14AB, '0x2b, 0x4d'), (0x14BB, '0x2b, 0x4d'), (0x14F9, '0xba, 0x2199')]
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
           'overlay_u1c_store_frame_13d7_cpu', 'resident_00ba_sidecar_lookup_2199_cpu',
           'overlay_u1c_party_stats_1435_cpu')


def bind(path):
    return U.bind(path, 'pr_u1c_party_stats_1435_cpu')


def library(directory):
    path = directory / 'u1c_1435.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include')] + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
                   + ['-o', str(path)], check=True)
    return bind(path)


def source():
    ctx, units, ovr = _source_with_nested(ENTRY, END, DIGEST, 177, 0x3043, SITES)
    return ctx


# +1435 composes its nested far procedure +13D7 through three near CALLs. The shared oracle source() is used as a
# local copy with two changes only: those three CALLs are allowed, and the instruction map that original fetches
# and coverage are checked against is 1435 followed by 13D7. The shared module u1c_store_oracle.py is unchanged.
from hashlib import sha256
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from u1c_store_oracle import C, EXE_SHA, OVR_SHA, find_units, parse_mz


def _source_with_nested(entry, end, digest, count, caller, sites):
    ctx = C.source()
    exe, ovr = [(ROOT / 'resources/DOS/POOLRAD' / name).read_bytes() for name in ('START.EXE', 'GAME.OVR')]
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u, u25 = units[0x1C], units[0x25]
    check(u25['memory_segment'] == 0x2B and all(u25['entries'][(o - 0x20) // 5] == e for o, e in R.STUBS.items()),
          'U25 loaded overlay entries')
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code[entry:end]
    check(sha256(body).hexdigest() == digest, 'body identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, entry))
    check(len(ins) == count and sum(i.size for i in ins) == len(body) and ins[-1].address == end - 1
          and ins[-1].mnemonic == 'retf' and not ins[-1].op_str, 'extent')
    check([(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall'] == sites, 'far calls')
    check(sorted(f for f in u['fixups'] if entry <= f < end) == [a + 3 for a, _ in sites], 'fixups')
    # +1435 makes exactly three near CALLs, each to its nested far procedure +13D7 (after PUSH BP / PUSH CS).
    check([i.op_str for i in ins if i.mnemonic == 'call'] == ['0x13d7'] * 3 and
          not any(i.mnemonic in ('int', 'in', 'out', 'ret') for i in ins), 'unexpected transfer')
    callers = [k for k in range(1, len(code) - 2) if code[k] == 0xE8 and code[k - 1] == 0x0E
               and (k + 3 + int.from_bytes(code[k + 1:k + 3], 'little')) & 0xFFFF == entry]
    check(callers == [caller] and entry not in u['entries'], 'private PUSH CS / CALL')
    nested = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(code[0x13D7:0x1435], 0x13D7))
    check(len(nested) == 32 and nested[-1].address == 0x1432 and nested[-1].op_str == '2', 'nested 13D7 extent')
    body_decode = {i.address: i for i in ins}
    body_decode.update({i.address: i for i in nested})   # 1435 first: its first far call leads
    ctx.update(code1c=code, fixups1c=sorted(u['fixups']), decoded_body=body_decode,
               extra_segments=(), entry=entry)
    return ctx, units, ovr


R.STATUS.setdefault(8, 'DIVIDE')   # the generated enum appends DIVIDE after PORT


def build(ctx, reloc, stub, o):
    m, c, spec = R.build(ctx, reloc, stub, o)
    m = bytearray(m)
    c.ip = ENTRY
    nodes = o['nodes']                       # (byte +79, byte +11C, sidecar keys)
    pointers = [(o.get('offset', 0x1800), 0x3000 + i * 0x40) for i in range(len(nodes))] + [(0, 0)]
    R.put16(m, c.ds, 0x5D96, pointers[0][0]); R.put16(m, c.ds, 0x5D98, pointers[0][1])
    car = 0x4000
    for i, (v79, v11c, keys) in enumerate(nodes):
        off, seg = pointers[i]
        m[physical(seg, (off + 0x79) & 0xFFFF)] = v79
        m[physical(seg, (off + 0x11C) & 0xFFFF)] = v11c
        for k, word in enumerate(pointers[i + 1]):
            R.put16(m, seg, (off + 0x104 + 2 * k) & 0xFFFF, word)
        side = [(0, car + 0x10 * j) for j in range(len(keys))] + [(0, 0)]   # 9-byte sidecar nodes, link +5/+7
        R.put16(m, seg, (off + 0x7F) & 0xFFFF, side[0][0]); R.put16(m, seg, (off + 0x81) & 0xFFFF, side[0][1])
        for j, key in enumerate(keys):
            so, ss_ = side[j]
            m[physical(ss_, so)] = key
            R.put16(m, ss_, so + 5, side[j + 1][0]); R.put16(m, ss_, so + 7, side[j + 1][1])
        car += 0x10 * max(1, len(keys))
    return bytes(m), c, spec


def cases():
    out = []
    dests = [[1, 0xB8, 0x49], [1, 0xBA, 0x49], [1, 0xBC, 0x49], [1, 0xBE, 0x49]]

    def add(name, selector, nodes, key=5, stats=None, **kw):
        sel = [2, selector & 0xFF, selector >> 8] if isinstance(selector, int) else list(selector)
        opts = dict(nodes=nodes, operands=[sel, [0, key, 0]] + dests, seed=0x1C1435 + len(out), **kw)
        if stats is not None:
            # Independent restatement of the 6BA7 (+79) / 6C1B (+11C) branches: minimum from FFh, maximum from 0,
            # byte count, word sum, quotient's low byte; the fourth store is the untouched [BP-0Ah] = 0.
            values = [n[stats] for n in nodes]
            count = len(values) & 0xFF
            if count == 0:
                opts['expected'] = []          # #DE at the DIV: no 13D7 call, no store
            else:
                avg = (sum(values) & 0xFFFF) // count
                opts['expected'] = [(0x49B8, min([0xFF] + values)), (0x49BA, max([0] + values)),
                                    (0x49BC, avg & 0xFF), (0x49BE, 0)]
        elif selector == 0:
            # Sidecar branch: walk until 2199 returns nonzero (AL = 1 on a key match in that node's sidecar chain);
            # the three statistic bytes are zeroed and the fourth store is the sign-extended AL.
            hit = any(key in n[2] for n in nodes)
            opts['expected'] = [(0x49B8, 0), (0x49BA, 0), (0x49BC, 0), (0x49BE, int(hit))]
        elif selector not in (0, 0x6BA7, 0x6C1B) and isinstance(selector, int):
            opts['expected'] = []              # no branch taken: no 13D7 call
        out.append((name, opts))

    party = [(10, 200, (1, 2)), (0x40, 3, (5,)), (0xFE, 0x81, ())]
    for sel, tag in ((0x6BA7, 0), (0x6C1B, 1)):
        add(f'stats-{sel:04x}', sel, party, stats=tag)
        add(f'stats-{sel:04x}-one', sel, [(0x80, 0x80, ())], stats=tag)
        add(f'stats-{sel:04x}-extremes', sel, [(0, 0xFF, ()), (0xFF, 0, ())], stats=tag)
        add(f'stats-{sel:04x}-empty', sel, [], stats=tag)
        add(f'stats-{sel:04x}-long', sel, [(i * 7 & 0xFF, 255 - i, ()) for i in range(40)], stats=tag)
        add(f'stats-{sel:04x}-wrapped', sel, [(0x11, 0x22, ()), (0x33, 0x44, ())], stats=tag, offset=0xFF00)
    add('stats-variable-selector', (1, 0xA7, 0x6B), party, stats=0)   # tag 1: the variable's own word, 6BA7
    for name, nodes, key in (('sidecar-hit-first', party, 1), ('sidecar-hit-second-node', party, 5),
                             ('sidecar-miss', party, 9), ('sidecar-empty-party', [], 5),
                             ('sidecar-no-sidecars', [(1, 1, ()), (2, 2, ())], 5),
                             ('sidecar-long-chain', [(0, 0, tuple(range(10, 30)))], 29)):
        add(name, 0, nodes, key=key)
    for sel in (1, 0x6BA6, 0x6C1C, 0xFFFF):
        add(f'no-branch-{sel:04x}', sel, party)
    for flags in (2, 0x8D7, 0xE57):
        add(f'flags-{flags:04x}', 0x6BA7, party, stats=0, flags=flags)
    for sp in (SP_MIN, SP_MIN + 1, 0xFFFC):
        add(f'sp-{sp:04x}', 0x6C1B, party, stats=1, sp=sp)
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
