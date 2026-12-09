#!/usr/bin/env python3
"""U3BD:+0211 (view-piece tile placement) composed with the strict U40C +015D, against original bytes.

The original runs the U3BD body, the loaded 0428:002A stub (EA to 40C:015D) and every byte of 015D's closure under
015D's declared environment (ovl040c_015d_cpu_audit.build/run_unicorn): the relocated START.EXE image, unit 40Ch with
its fixups, tile sets, objects and 08D4 metadata. C runs pr_u3bd_place_0211_bus_cpu with the same environment.
Compared unmasked: CPU14 including raw FLAGS, the full 1 MiB, the ordered environment log, the stop, and every reached
015D entry SP, return frame and its five argument words. Every positive cell reaches 015D's 08D4 compositor branch
([BP+8] = 1); the item byte 1..FFh is below 11Fh, so 015D's error branch cannot be reached from this caller.
Media and generated programs stay under ignored resources/."""
import argparse
import contextlib
import ctypes
from hashlib import sha256
import io
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16

from overlay_inventory import find_units, parse_mz
with contextlib.redirect_stdout(io.StringIO()):
    import ovl040c_015d_cpu_audit as A
    import res0899_quit_0000_cpu_audit as Q
    import res0899_readkey_0059_cpu_audit as K
    import system_text_write_cpu_audit as T
from res0709_ega_reset_0000_cpu_audit import Cpu, SIZE, physical, put16, check, Env as PortEnv, OUT_FN, IN_FN

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ('OVL_03BD_0211',)
SOURCES = (
    'crt_keypressed_02fd_cpu',
    'crt_readkey_030f_cpu',
    'dos_gettime_00a2_cpu',
    'dos_intr_000b_cpu',
    'ega_hw',
    'memory_bus',
    'overlay_u3bd_place_0211',
    'overlay_u3bd_place_0211_cpu',
    'overlay_u40c_tile_015d_cpu',
    'resident_0464_blit_1951_cpu',
    'resident_0464_compose_08d4_cpu',
    'resident_0464_video_mode_cpu',
    'resident_0899_quit_0000_cpu',
    'resident_0899_readkey_0059_cpu',
    'resident_08ae_byte_181a_cpu',
    'resident_08ae_delay_006c_cpu',
    'resident_08ae_dispatch_00dc_cpu',
    'resident_08ae_driver_cpu',
    'resident_08ae_entry_017b_cpu',
    'resident_08ae_table_1742_cpu',
    'resident_08ae_table_17ae_cpu',
    'resident_08ae_time_0000_cpu',
    'resident_08ae_vector_137c_cpu',
    'resident_08ae_vector_13b1_cpu',
    'system_longmul_0a5b_cpu',
    'system_paramstr_16bc_cpu',
    'system_runtime_leaves_cpu',
    'system_string_move_leaves_cpu',
    'system_text_write_cpu',
)
ENTRY, END, SITE = 0x0211, 0x031F, 0x02FB
DIGEST = 'b4b09f211e63b7db646d1ba6c81681fd7111fec7955ab99c01db3d3a91397e03'
BASE = A.BASE
U3BD, PIECES = 0x5800, 0x5C00
STUB = BASE + 0x428
SP_MIN, SP_MAX = 0x021E, 0xFFF4
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CALLEE', 3: 'TRANSFER'}


class Diag(ctypes.Structure):
    _fields_ = [('calls', ctypes.c_uint), ('status', ctypes.c_int), ('tile', A.Diag15)]


def library(directory):
    path = Path(directory) / 'place0211.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared',
                    '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
                   + [str(ROOT / f'src/recovered/{s}.c') for s in SOURCES] + ['-o', str(path)], check=True)
    lib = ctypes.CDLL(str(path))
    f = lib.pr_u3bd_place_0211_bus_cpu
    f.argtypes = [ctypes.POINTER(A.Bus), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(A.Env15),
                  ctypes.POINTER(Diag)]
    f.restype = ctypes.c_int
    return f


def source():
    exe, ovr = ((ROOT / 'resources/DOS/POOLRAD' / n).read_bytes() for n in ('START.EXE', 'GAME.OVR'))
    unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x3BD]
    code = bytearray(ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']])
    check(sha256(code).hexdigest() == unit['code_sha256'], 'unit 3BDh code identity')
    body = bytes(code[ENTRY:END])
    check(unit['ovr_offset'] + ENTRY == 0x2EB08 and sha256(body).hexdigest() == DIGEST, '0211 identity')
    ins = {i.address: i for i in Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY)}
    check(len(ins) == 108 and sum(i.size for i in ins.values()) == len(body), 'decode covers the span')
    check([(a, i.mnemonic, i.op_str) for a, i in ins.items() if i.mnemonic in ('lcall', 'call', 'retf', 'ret')]
          == [(SITE, 'lcall', '0x428, 0x2a'), (0x031C, 'retf', '8')], 'one far call and RETF 8')
    check(not [i for i in ins.values() if i.mnemonic in ('int', 'in', 'out')], 'no INT or port access')
    check([f for f in unit['fixups'] if ENTRY <= f < END] == [SITE + 3], 'one call-segment fixup')
    for f in unit['fixups']:
        struct.pack_into('<H', code, f, (struct.unpack_from('<H', code, f)[0] + BASE) & 0xFFFF)
    callers = [s for s in range(len(code) - 4) if code[s] == 0x0E and code[s + 1] == 0xE8
               and (s + 4 + struct.unpack_from('<h', code, s + 2)[0]) & 0xFFFF == ENTRY]
    check(len(callers) == 18, f'18 PUSH CS / CALL +0211 sites, got {len(callers)}')
    code40c, fixups40c, _, body40c = A.source()
    with contextlib.redirect_stdout(io.StringIO()):
        image, sites = Q.load_image()
    return Q.relocate(image, sites, BASE), bytes(code), ins, code40c, fixups40c


def fixture(reloc, code, code40c, fixups40c, *, view=2, slice_=1, x=3, y=2, cols=2, rows=2, cursor=0x10,
            items=None, sp=0xE000, flags=0x0002, stub_loaded=True, seed=1):
    m, c15, envspec, keys, stubs = A.build(reloc, code40c, fixups40c, sp=0x9000, seed=seed)
    ds = c15.ds
    m[physical(U3BD, 0):physical(U3BD, 0) + len(code)] = code
    at = physical(STUB, 0x002A)
    m[at:at + 5] = bytes((0xEA,)) + struct.pack('<HH', 0x015D, A.OVSEG) if stub_loaded else b'\xcd\x3f\x00\x00\x00'
    for v in range(10):
        m[physical(ds, 0x0C8C + v)] = (cursor + 7 * v) & 255
        m[physical(ds, 0x0C96 + v)] = (cols + v) & 255
        m[physical(ds, 0x0CA0 + v)] = (rows + 2 * v) & 255
    m[physical(ds, 0x0C8C + view)] = cursor
    m[physical(ds, 0x0C96 + view)] = cols
    m[physical(ds, 0x0CA0 + view)] = rows
    put16(m, ds, 0x6A58, 0x0100)
    put16(m, ds, 0x6A5A, PIECES)
    for k in range(156 * 4):
        m[physical(PIECES, 0x0100 + k)] = 0
    for k, value in enumerate(items or ()):
        m[physical(PIECES, (0x0100 + (slice_ - 1) * 156 + ((cursor + k) & 255)) & 0xFFFF)] = value
    for k, w in enumerate((A.RETURN_TO[1], A.RETURN_TO[0], 0xA500 | view, 0x5A00 | slice_, (y & 255) | 0x3300,
                           (x & 255) | 0x4400)):
        put16(m, A.SS, (sp + 2 * k) & 0xFFFF, w)
    cpu = Cpu(0x1234, 0x3456, 0x5678, 0x789A, 0x9ABC, 0xBCDE, 0x7777, sp, U3BD, ENTRY, ds, 0x1111, A.SS, flags)
    return m, cpu, envspec, keys, stubs


def run_c(f, m, c, envspec, keys, stubs):
    keep = []
    q, env = Q.c_env(envspec, keep)
    key_env = K.KeyEnv(q, K.keyboard(env, keys, keep), None, 64)
    text = T.c_driver(stubs, False, keep)

    def pout(ctx, port, value, size, cs, ip):
        env.log.append(('out', port, value))
        return 0 if port in (0x3C4, 0x3C5) else 1

    def pin(ctx, port, size, cs, ip, value):
        return 1
    fo, fi = OUT_FN(pout), IN_FN(pin)
    keep += [fo, fi]
    ports = PortEnv(None, fo, fi)
    e = A.Env15(A.VideoEnv(q.video, None), text, key_env, 1 << 20)
    actual = Cpu.from_buffer_copy(c)
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    d = Diag()
    bus = A.Bus(ram, None, ctypes.pointer(ports), A.C8.WRITE_FN(), None)
    status = STATUS[f(ctypes.byref(bus), SIZE, ctypes.byref(actual), ctypes.byref(e), ctypes.byref(d))]
    return status, actual, bytes(ram), env, d


def run_original(name, m, c, envspec, keys, ins):
    frames = []
    entry_sp = c.sp

    def inspect(uc, R, cs, ip):
        if (cs, ip) == (A.OVSEG, 0x015D):
            sp = uc.reg_read(R.UC_X86_REG_SP)
            words = struct.unpack('<7H', bytes(uc.mem_read(physical(A.SS, sp), 14)))
            check(sp == (entry_sp - 0x1E) & 0xFFFF and words[:2] == (0x0300, U3BD), f'{name}: 015D entry frame {sp:04x} {words[:2]}')
            frames.append(words[2:])
        return False
    uc, backing, env, stop, seen, edges = A.run_unicorn(name, m, c, envspec, keys, ins, body=(U3BD, ENTRY, END),
                                                        extra=(U3BD, STUB, A.OVSEG), inspect=inspect)
    if stop == 'RETURN':
        check(uc.reg_read(A.REGISTERS[7]) & 0xFFFF == (entry_sp + 12) & 0xFFFF, f'{name}: RETF 8 cleanup')
    return uc, backing, env, stop, seen, edges, frames


def cases():
    grid = (0x10, 0, 0x2E, 0x80, 0xFF, 0x74, 0, 0xBA, 0x01)
    return [
        ('empty-rows', dict(rows=0, cols=3, items=grid)),
        ('empty-cols', dict(rows=3, cols=0, items=grid)),
        ('one-tile', dict(rows=1, cols=1, items=(0x10,))),
        ('one-zero', dict(rows=1, cols=1, items=(0,))),
        ('grid-3x3', dict(rows=3, cols=3, x=1, y=1, items=grid)),
        ('clip-low', dict(rows=4, cols=4, x=-2, y=-1, items=(1,) * 16)),
        ('clip-high', dict(rows=4, cols=4, x=9, y=9, items=(0x20,) * 16)),
        ('cursor-wrap', dict(rows=2, cols=2, cursor=0xFE, items=(0x11, 0x22, 0x33, 0x44))),
        ('slice-3', dict(slice_=3, rows=2, cols=2, view=7, items=(5, 6, 7, 8))),
        ('origin-sign', dict(rows=2, cols=3, x=0x80, y=0xFF, items=(9,) * 6)),
        ('low-sp', dict(sp=SP_MIN, rows=2, cols=2, items=(3, 4, 5, 6))),
        ('high-sp', dict(sp=SP_MAX, rows=2, cols=2, items=(3, 0, 5, 6))),
        ('flags-0ed7', dict(flags=0x0ED7, rows=2, cols=2, items=(7, 7, 7, 7))),
        ('flags-0602', dict(flags=0x0602, rows=1, cols=3, items=(1, 2, 3))),
        ('unloaded-stub', dict(rows=1, cols=1, items=(0x10,), stub_loaded=False)),
    ]


def differential(f):
    reloc, code, ins, code40c, fixups40c = source()
    stops, seen, edges, report, calls = {}, set(), set(), {}, 0
    for name, o in cases():
        m, c, envspec, keys, stubs = fixture(reloc, code, code40c, fixups40c, **o)
        uc, backing, uenv, ustop, s, e, frames = run_original(name, m, c, envspec, keys, ins)
        status, actual, ram, cenv, d = run_c(f, m, c, envspec, keys, stubs)
        want = {'RETURN': 'RETURN', 'OVERLAY': 'TRANSFER'}[ustop]
        check(status == want, f'{name}: C {status} original {ustop}')
        check(d.calls == len(frames), f'{name}: 015D calls C {d.calls} original {len(frames)}')
        A.compare_boundary(name, actual, ram, cenv, uc, backing, uenv)
        stops[ustop] = stops.get(ustop, 0) + 1
        seen |= s
        edges |= e
        calls += len(frames)
        report[name] = dict(stop=ustop, tile_calls=len(frames), args=[list(a) for a in frames][:4])
    for name, sp in (('lower-refused', SP_MIN - 1), ('upper-refused', SP_MAX + 1)):
        m, c, envspec, keys, stubs = fixture(reloc, code, code40c, fixups40c, sp=sp, items=(1,))
        status, actual, ram, cenv, d = run_c(f, m, c, envspec, keys, stubs)
        check((status, bytes(actual), ram, cenv.log, d.calls) == ('ARGUMENT', bytes(c), bytes(m), [], 0), name)
        report[name] = dict(stop=status, entry_sp=sp, unchanged=True)
    conds = {(a, t) for a, i in ins.items() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'
             for t in (a + i.size, int(i.op_str, 16))}
    check(seen == set(ins), f'starts missing {sorted(hex(a) for a in set(ins) - seen)}')
    check(conds <= edges, f'outcomes missing {sorted(conds - edges)}')
    return dict(starts=[len(seen), len(ins)], conditional_outcomes=[len(conds & edges), len(conds)], stops=stops,
                tile_calls=calls, cases=report, cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory(prefix='poolrad-place0211-') as directory:
        f = library(directory)
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        report = json.dumps(differential(f), sort_keys=True)
    if args.output:
        args.output.write_text(report + '\n')
    print(report)
    print('ROW_EXECUTED OVL_03BD_0211 PASS')


if __name__ == '__main__':
    main()
