#!/usr/bin/env python3
"""U31:+0F4F (combat action decision) with every callee real on one EGA bus, against original bytes.

The original runs the U31 body, resident 00BA +17E3 (screen clear over 03F1 +0137), +0B73 with +2199, +2E03,
+2637 and the +2686 Guard (reset, StrLoad and the timed +1693 display) from their own bytes, in the shared
layout and device environment of the 2686/1693 audits (an independent Python EGA behind the aperture).
C runs pr_u31_decision_0f4f_bus_cpu. Compared unmasked: CPU14 including raw FLAGS, the full 1 MiB backing
RAM, ordered OUTs, ordered VRAM writes, the packed EGA state, and every reached callee's entry SP and far
return frame.

Inherited precondition (checker contract): +0B73's +2199 sidecar lookup walks the character's list (X+7Fh, links at
node +5/+7); its strict credit admits finite lists only. 0F4F adds no loop. Fixtures use nil, one-node and two-node
finite lists, never a cyclic one, and claim nothing about cyclic lists. Media and outputs stay under ignored resources/."""
import argparse
import contextlib
import ctypes
import io
import json
from hashlib import sha256
from pathlib import Path
import struct
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import UC_HOOK_CODE, UC_HOOK_INSN
from unicorn import x86_const as R

from overlay_inventory import find_units, parse_mz
from resident_loader_map import unpack
with contextlib.redirect_stdout(io.StringIO()):
    import res00ba_display_1693_cpu_audit as V
    import res00ba_guard_2686_cpu_audit as G
from res00ba_display_1693_cpu_audit import Cpu, Ega, Bus, Env, OUT_FN, IN_FN, WRITE_FN, ROOT, SIZE, REGISTERS, physical, put16, check

CHECKER_ROWS = ('OVL_0031_0F4F',)
SOURCES = (
    'overlay_u31_decision_0f4f_cpu',
    'resident_00ba_helpless_0b73_cpu',
    'resident_00ba_sidecar_lookup_2199_cpu',
    'resident_00ba_link_check_2e03_cpu',
    'resident_00ba_target_reset_2637_cpu',
    'resident_00ba_clear_17e3_cpu',
    'resident_03f1_clear_0137_cpu',
    'resident_0709_rect_fill_00b7_cpu',
    'resident_0709_page_select_00a0_cpu',
    'resident_0709_ega_reset_0000_cpu',
    'system_fillchar_bus_16a8_cpu',
    'memory_bus',
    'ega_hw',
    'resident_00ba_guard_2686_composed',
    'resident_00ba_guard_2686_cpu',
    'system_string_leaves_cpu',
    'resident_00ba_display_1693_cpu',
    'resident_0709_delay_wrapper_0dbe_cpu',
    'resident_a40_delay_029c_cpu',
    'resident_0709_printer_0626_cpu',
    'system_strstore_fullstate_0b25',
    'resident_0709_glyph_01df_cpu',
    'system_runtime_leaves_cpu',
)
ENTRY, END = 0x0F4F, 0x0FAE
DIGEST = '7b0ef9368366772a1226a45b22e166649d7313ad7918fca76400b4ab3d35c846'
U31, BA = G.DECISION, V.DISPLAY
CHAR, LINK, SIDE = G.CHAR, G.LINK, 0x4800
MEMBER, SIDE_OFF = 0x0800, 0x0230
SITES = {0x0F55: 0x17E3, 0x0F60: 0x0B73, 0x0F6F: 0x2E03, 0x0F8D: 0x2637, 0x0F9D: 0x2686}
LEAVES = ((0x0B73, 0x0BB8), (0x2199, 0x2208), (0x2E03, 0x2E46), (0x17E3, 0x1813))
CLEAR_CALLS = (0x17F9, 0x180C)
SP_MIN, SP_MAX = 0x018A, 0xFFF8
STATUS = {0: 'RETURN', 1: 'ARGUMENT', 2: 'CODE', 3: 'STOP', 4: 'TRANSFER'}


class Limits(ctypes.Structure):
    _fields_ = [('lookup_cap', ctypes.c_uint), ('clear_loopbacks', ctypes.c_size_t), ('rect_loopbacks', ctypes.c_size_t)]


def library(directory):
    path = Path(directory) / 'decision0f4f.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared',
                    '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
                   + [str(ROOT / f'src/recovered/{s}.c') for s in SOURCES] + ['-o', str(path)], check=True)
    lib = ctypes.CDLL(str(path))
    f = lib.pr_u31_decision_0f4f_bus_cpu
    f.argtypes = [ctypes.POINTER(Bus), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.POINTER(Limits), ctypes.c_void_p]
    f.restype = ctypes.c_int
    lib.pr_ega_reset.argtypes = [ctypes.POINTER(Ega)]
    return lib


def source():
    src = G.source()
    p = ROOT / 'resources/DOS/POOLRAD'
    exe, ovr = (p / 'START.EXE').read_bytes(), (p / 'GAME.OVR').read_bytes()
    image = bytes(unpack(exe)[0])
    unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x31]
    body = bytearray(ovr[unit['ovr_offset'] + ENTRY:unit['ovr_offset'] + END])
    check(sha256(body).hexdigest() == DIGEST, '0F4F identity')
    ins = {i.address: i for i in Cs(CS_ARCH_X86, CS_MODE_16).disasm(bytes(body), ENTRY)}
    check(len(ins) == 31 and sum(i.size for i in ins.values()) == len(body), '0F4F decode')
    check(ins[0x0FAB].mnemonic == 'retf' and ins[0x0FAB].op_str == '4', 'RETF 4')
    check([a for a, i in ins.items() if i.mnemonic == 'lcall'] == list(SITES), 'five far calls')
    check(not [a for a, i in ins.items() if i.mnemonic.startswith('j') and int(i.op_str, 16) <= a], 'no backedge')
    check([f for f in unit['fixups'] if ENTRY <= f < END] == [s + 3 for s in SITES], 'five call-segment fixups')
    for site, target in SITES.items():
        check(struct.unpack_from('<HH', body, site - ENTRY + 1) == (target, 0xBA), f'call {site:04X}')
        struct.pack_into('<H', body, site - ENTRY + 3, BA)
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    for site in (0x1F5, 0xA82, 0xB30, 0xC26, 0xD88):
        at = unit['ovr_offset'] + site - 1
        check([(i.mnemonic, i.op_str) for i in md.disasm(ovr[at:at + 4], site - 1)] == [('push', 'cs'), ('call', '0xf4f')],
              f'caller {site:04X}')
    leaves = {a: bytearray(image[physical(0xBA, a):physical(0xBA, b)]) for a, b in LEAVES}
    for site in CLEAR_CALLS:
        blob = leaves[0x17E3]
        check(blob[site - 0x17E3] == 0x9A and struct.unpack_from('<H', blob, site - 0x17E3 + 1)[0] == 0x0137, '17E3 clear call')
        struct.pack_into('<H', blob, site - 0x17E3 + 3, V.CLEAR)
    return src, bytes(body), ins, {a: bytes(b) for a, b in leaves.items()}


def fixture(ctx, *, effect=0, link=0, action=0, sp=0x8000, selector=5, flags=0x0002, factor=1, count=2):
    src, body, _, leaves = ctx
    m, c, endpoint, flag = G.fixture(src, sp=0x8000, factor=factor, count=count)
    m = bytearray(m)
    m[physical(U31, ENTRY):physical(U31, ENTRY) + len(body)] = body
    for a, blob in leaves.items():
        m[physical(BA, a):physical(BA, a) + len(blob)] = blob
    ds = c.ds
    m[physical(ds, 0x49F3)] = selector
    m[physical(ds, 0x286C):physical(ds, 0x286C) + 4] = bytes((0x33, 0x34, 0x35, 0x1F))
    put16(m, CHAR, MEMBER + 0x108, 0x1000)
    put16(m, CHAR, MEMBER + 0x10A, LINK)
    m[physical(LINK, 0x1000)] = 0x55
    m[physical(LINK, 0x1003)] = action
    # Finite lists only (inherited from +2199's credited contract): every pointer nil unless a case links it.
    for off in range(0x0200, 0x0300):
        m[physical(SIDE, off)] = 0
    for field in (0x7F, 0x81, 0xCC, 0xCE):
        put16(m, CHAR, MEMBER + field, 0)
    if effect:
        put16(m, CHAR, MEMBER + 0x7F, SIDE_OFF)
        put16(m, CHAR, MEMBER + 0x81, SIDE)
        m[physical(SIDE, SIDE_OFF)] = 0x33
        if effect == 2:                       # two nodes: a non-key head linked (+5/+7) to a key node
            m[physical(SIDE, SIDE_OFF)] = 0x40
            put16(m, SIDE, SIDE_OFF + 5, 0x0260)
            put16(m, SIDE, SIDE_OFF + 7, SIDE)
            m[physical(SIDE, 0x0260)] = 0x34
    if link:
        put16(m, CHAR, MEMBER + 0xCC, SIDE_OFF)
        put16(m, CHAR, MEMBER + 0xCE, SIDE)
        m[physical(SIDE, SIDE_OFF + 0x2E)] = 3
        m[physical(ds, 0x55BE)] = link
    c.cs, c.ip, c.sp, c.flags = U31, ENTRY, sp, flags
    for k, w in enumerate((endpoint[1], endpoint[0], MEMBER, CHAR)):
        put16(m, c.ss, (sp + 2 * k) & 0xFFFF, w)
    return bytes(m), c, endpoint


def original(ctx, m, c, endpoint):
    _, _, ins, _ = ctx
    device = V.PythonEga()
    uc, back = G.engine(m, c, device)
    events, frames, starts, edges = [], [], set(), set()
    s = dict(prev=None, done=False, steps=0)
    entry_sp = c.sp
    conds = {a for a, i in ins.items() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}

    def hook(em, address, size, user):
        cs, ip, sp = (em.reg_read(r) for r in (R.UC_X86_REG_CS, R.UC_X86_REG_IP, R.UC_X86_REG_SP))
        if (cs, ip) == endpoint:
            check(s['prev'] == 0x0FAB and sp == (entry_sp + 8) & 0xFFFF, 'outer RETF 4')
            s['done'] = True
            return em.emu_stop()
        if cs == U31:
            check(ip in ins, f'escape {ip:04X}')
            starts.add(ip)
            if s['prev'] in conds:
                edges.add((s['prev'], ip))
            s['prev'] = ip
        if cs == BA and ip in SITES.values():
            ret = struct.unpack('<HH', bytes(em.mem_read(physical(em.reg_read(R.UC_X86_REG_SS), sp), 4)))
            if ret[1] == U31:
                site = ret[0] - 5
                check(SITES.get(site) == ip, f'frame {site:04X}->{ip:04X}')
                frames.append((site, sp, ret))
        s['steps'] += 1
        if s['steps'] > 8000000:
            em.emu_stop()

    def out(em, port, size, value, user):
        events.append((port, value, size, em.reg_read(R.UC_X86_REG_CS), em.reg_read(R.UC_X86_REG_IP)))
        device.out(port, value, size)
    uc.hook_add(UC_HOOK_CODE, hook)
    uc.hook_add(UC_HOOK_INSN, out, None, 1, 0, R.UC_X86_INS_OUT)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=9000000)
    check(s['done'], 'original did not reach its return (ceiling or escape)')
    return bytes(back), G.cpu_out(uc), events, device.writes, device.packed(), starts, edges, frames


def candidate(lib, m, c):
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    ega = Ega()
    lib.pr_ega_reset(ctypes.byref(ega))
    for p in range(4):
        ctypes.memset(ctypes.addressof(ega.plane[p]), 0x31 + p * 0x27, 65536)
    events, writes = [], []

    def out(ctx, port, value, size, cs, ip):
        events.append((port, value, size, cs, ip))
        return 0
    out_fn, write_fn = OUT_FN(out), WRITE_FN(lambda _, off, v: writes.append((off, v)))
    env = Env(None, out_fn, IN_FN())
    bus = Bus(ram, ctypes.pointer(ega), ctypes.pointer(env), write_fn, None)
    after = Cpu.from_buffer_copy(c)
    limits = Limits(12, 65536, 65536)
    status = lib.pr_u31_decision_0f4f_bus_cpu(ctypes.byref(bus), SIZE, ctypes.byref(after), ctypes.byref(limits), None)
    return STATUS[status], bytes(ram), after, events, writes, bytes(ega)


def cases():
    out = []
    for effect in (0, 1):
        for link in (0, 1, 2):
            for action in (0, 1, 0xFF):
                out.append((f'e{effect}-l{link}-a{action:02x}', dict(effect=effect, link=link, action=action)))
    out += [('two-node-sidecar', dict(effect=2, action=1)), ('two-node-reset', dict(effect=2, link=1, action=0)),
            ('selector-other', dict(selector=0, action=1)), ('low-sp', dict(sp=SP_MIN, action=1)),
            ('high-sp', dict(sp=SP_MAX, action=0)), ('flags-0ed7', dict(flags=0x0ED7, action=1)),
            ('flags-0402', dict(flags=0x0402, link=1)), ('no-delay', dict(factor=0, action=1))]
    return out


def differential(lib):
    ctx = source()
    report, starts, edges, totals = {}, set(), set(), dict(outs=0, writes=0, guard=0, reset=0)
    for name, o in cases():
        m, c, endpoint = fixture(ctx, **o)
        ram, cpu, events, writes, ega, s, e, frames = original(ctx, m, c, endpoint)
        status, c_ram, c_cpu, c_events, c_writes, c_ega = candidate(lib, m, c)
        check(status == 'RETURN', f'{name}: C {status}')
        check(bytes(c_cpu) == bytes(cpu), f'{name}: CPU14/raw FLAGS')
        check(c_ram == ram, f'{name}: full backing RAM')
        check((c_events, c_writes, c_ega) == (events, writes, ega), f'{name}: EGA events or state')
        starts |= s
        edges |= e
        totals['outs'] += len(events)
        totals['writes'] += len(writes)
        kind = 'guard' if any(f[0] == 0x0F9D for f in frames) else 'reset'
        totals[kind] += 1
        report[name] = dict(frames=[f[0] for f in frames], outs=len(events), writes=len(writes), path=kind)
    for name, reg, value in (('lower-refused', 'sp', SP_MIN - 1), ('upper-refused', 'sp', SP_MAX + 1),
                             ('ds-refused', 'ds', 0x9001), ('ss-refused', 'ss', 0xA000), ('cs-refused', 'cs', 0xAFFF)):
        m, c, _ = fixture(ctx)
        setattr(c, reg, value)
        status, c_ram, c_cpu, c_events, c_writes, c_ega = candidate(lib, m, c)
        check((status, bytes(c_cpu), c_ram, c_events, c_writes) == ('ARGUMENT', bytes(c), m, [], []), name)
        check(c_ega == V.PythonEga().packed(), name)
        report[name] = dict(status=status, unchanged=True)
    ins = ctx[2]
    conds = {(a, t) for a, i in ins.items() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'
             for t in (a + i.size, int(i.op_str, 16))}
    check(starts == set(ins), f'starts missing {sorted(hex(a) for a in set(ins) - starts)}')
    check(conds <= edges, f'outcomes missing {sorted(conds - edges)}')
    return dict(starts=[len(starts), len(ins)], conditional_outcomes=[len(conds & edges), len(conds)], totals=totals,
                cases=report, cpu_words=14, ram_bytes=SIZE, flag_masks=0)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory(prefix='poolrad-decision0f4f-') as directory:
        lib = library(directory)
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        report = json.dumps(differential(lib), sort_keys=True)
    if args.output:
        args.output.write_text(report + '\n')
    print(report)
    print('ROW_EXECUTED OVL_0031_0F4F PASS')


if __name__ == '__main__':
    main()
