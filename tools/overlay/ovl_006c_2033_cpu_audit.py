#!/usr/bin/env python3
"""Original-byte full-state parity for GAME.OVR unit 0x06C [2033,206E) (59 B / 23 instructions).

The low branch runs through loaded 0085:002F to real U77:0901; the high
branch runs the expanded resident 00BA:0973. Both must return through
the original caller's RETF 4. Compare raw CPU14, full ordinary RAM backing,
ordered OUTs/VRAM operands and EGA state (independent MMIO oracle).
No substituted callee return, native-activation or intermediate FLAGS claim."""
import argparse
import ctypes
import json
import random
import struct
import u77_party_0901_cpu_audit as party
from res00ba_display_1693_cpu_audit import PythonEga
import subprocess
import tempfile
from hashlib import sha256
from pathlib import Path

import resident_0973_cpu_audit as R
import res0709_printer_0626_cpu_audit as P
from capstone import CS_ARCH_X86, CS_MODE_16, Cs
from overlay_inventory import find_units, parse_mz
from u86_procvars_3413_audit import Cpu, ROOT, SIZE, EXE_SHA, OVR_SHA, REGISTERS, physical, put16

CHECKER_ROWS = ('OVL_006C_2033',)

LOADED_SEG = 0x0078            # unit 0x06C loaded memory segment (inventory: next descriptor)
RUN_SEG = 0x7800               # the differential runs a relocated copy: the body has no CS-relative
                               # data, and 0x0078:2033 would overlap the resident image held at load 0
ENTRY, END, RETF = 0x2033, 0x206E, 0x206B
CALL_LOW, CALL_HIGH = 0x204C, 0x2065
BODY_SHA = '9d2095e546eea202d4fc5b9e42490735020536df5b63fe1e0dd6a85a715d9add'
RESIDENT_ALLOWED = (0x00BA, 0x0AF8, 0x0709)
NODE_WORD = 0x1000             # [bp+6]: word offset in SS of the node record
RETURN = (0x9001, 0x7000)      # caller frame far address the body returns to

check = R.check


def source():
    exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
    ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
    check(len(exe) == 65231 and sha256(exe).hexdigest() == EXE_SHA, 'START.EXE provenance differs')
    check(sha256(ovr).hexdigest() == OVR_SHA, 'GAME.OVR provenance differs')
    spec, image = R.source()                     # validates the composed resident spans
    unit = next(u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr) if u['stub_para'] == 0x6C)
    check(unit['memory_segment'] == LOADED_SEG, 'unit 0x6C memory segment differs')
    start = unit['ovr_offset'] + ENTRY
    body = ovr[start:start + (END - ENTRY)]
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    ins = list(md.disasm(body, ENTRY))
    check(len(body) == END - ENTRY and sha256(body).hexdigest() == BODY_SHA, 'OVL_006C_2033 extent differs')
    check(len(ins) == 23 and sum(i.size for i in ins) == len(body), 'OVL_006C_2033 instruction count differs')
    check([(i.address, i.mnemonic, i.op_str) for i in ins if 'call' in i.mnemonic] ==
          [(CALL_LOW, 'lcall', '0x85, 0x2f'), (CALL_HIGH, 'lcall', '0xba, 0x973')], 'call sites differ')
    check([(i.address, i.op_str) for i in ins if i.mnemonic.startswith('j')] ==
          [(0x203E, '0x2053'), (0x2051, '0x206a')], 'branch structure differs')
    check([(i.address, i.op_str) for i in ins if i.mnemonic == 'retf'] == [(RETF, '4')], 'return differs')
    check(not [i for i in ins if i.mnemonic in ('in', 'out', 'int')], 'body performs I/O')
    conditional = {i.address: (i.address + i.size, int(i.op_str, 16))
                   for i in ins if i.mnemonic.startswith('j') and i.mnemonic != 'jmp'}
    print(f'OVL_006C_2033 ({len(body)} bytes / {len(ins)} instructions) sha {sha256(body).hexdigest()}')
    child = next(u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr) if u['stub_para'] == 0x77)
    check(child['memory_segment'] == 0x85 and child['entries'][(0x2F - 0x20) // 5] == 0x901, 'loaded child slot identity')
    blob = ovr[child['ovr_offset']+0x8F8:child['ovr_offset']+0xA4C]
    check(sha256(blob[9:]).hexdigest() == '5c88f5a5a192ccfaa0d5df8d6d3b610e129845c73c049c6249b32c2bf9ce3a87', 'child body')
    check(all(site+3 in child['fixups'] for site in party.SITES), 'child segment fixups')
    tail = ovr[start+len(body):unit['ovr_offset']+0x209F]
    check(len(tail) == 49 and sha256(tail).hexdigest() == '8311199a1347408b36326630759e96136645970f77ba1c6654166bacdcc3246a', 'literal tail')
    callers = ovr[unit['ovr_offset']+0x209F:unit['ovr_offset']+0x29AE]
    sites = [i.address for i in md.disasm(callers, 0x209F) if i.mnemonic == 'call' and i.op_str == '0x2033']
    check(sites == [0x211E, 0x212A, 0x2176, 0x24A9, 0x27BD, 0x28CB], 'Modify Character ingresses')
    check(all(site+3 in unit['fixups'] for site in (CALL_LOW, CALL_HIGH)), 'parent fixups')
    return dict(body=body, child=blob, callers=callers, instructions=len(ins), sha=BODY_SHA, conditional=conditional,
                starts=[i.address for i in ins]), image


def library(directory):
    path = directory / 'u6c.so'
    # The stock source mapper reads this compiler argv. Keep the local build
    # closed rather than selecting every source imported by an oracle helper.
    sources = ('overlay_u6c_2033_cpu.c', 'resident_00ba_0973_cpu.c',
               'overlay_u77_party_0901_cpu.c', 'resident_03f1_clear_0137_cpu.c',
               'resident_0709_rect_fill_00b7_cpu.c', 'resident_0709_page_select_00a0_cpu.c',
               'resident_0709_ega_reset_0000_cpu.c', 'system_fillchar_bus_16a8_cpu.c',
               'memory_bus.c', 'ega_hw.c', 'resident_0709_printer_0626_cpu.c',
               'system_strstore_fullstate_0b25.c', 'resident_0709_glyph_01df_cpu.c',
               'system_runtime_leaves_cpu.c', 'resident_00ba_byte_string_1037_cpu.c',
               'system_str_1366_cpu.c', 'system_string_leaves_cpu.c')
    built = subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I', str(ROOT / 'include'),
                            *[str(ROOT / 'src/recovered' / s) for s in sources], '-o', str(path)],
                          capture_output=True, text=True)
    check(built.returncode == 0, built.stderr[-2000:])
    lib = ctypes.CDLL(str(path))
    lib.pr_ega_reset.argtypes = [ctypes.POINTER(P.Ega)]
    f = lib.pr_ovl_006c_2033_composed
    f.argtypes = [ctypes.POINTER(P.Bus), ctypes.c_size_t, ctypes.POINTER(Cpu), ctypes.c_void_p, ctypes.c_void_p]
    f.restype = ctypes.c_int
    return lib, f


def build(name, *, first=0x10, arg2=0, node_word=NODE_WORD, sp=0x8000, flags=0x0202,
          node_seg=R.NODE_SEG, node_off=R.NODE_OFF):
    spec, image = SOURCE
    m = bytearray([0xA5]) * SIZE
    m[0:len(image)] = image
    body = spec['body']
    m[physical(RUN_SEG, ENTRY):physical(RUN_SEG, ENTRY) + len(body)] = body
    # The child runs at 9000h; its original far operands are the load-zero
    # resident bindings. The stub maps one authenticated slot to that body.
    start = physical(party.CS, 0x8F8)
    m[start:start + len(spec['child'])] = spec['child']
    stub = physical(0x85, 0x2f)
    m[stub:stub + 5] = struct.pack('<BHH', 0xea, 0x901, party.CS)
    # the composed resident world, exactly as the accepted 0973 differential sets it
    put16(m, R.DS, 0x4A16, 0xA000); put16(m, R.DS, 0x4A18, 0xA200)
    put16(m, R.DS, 0x5E20, R.FONT_OFF); put16(m, R.DS, 0x5E22, R.FONT_SEG)
    for j in range(2048):
        m[physical(R.FONT_SEG, R.FONT_OFF + j)] = ((j * 37 + (j >> 3) * 13) ^ 0xA6) & 255
    for j, v in enumerate((1, 2, 4, 8)):
        m[physical(R.DS, 0x25C9 + j)] = v
    for j, v in enumerate((0, 0x5555, 0xAAAA, 0xFFFF)):
        put16(m, R.DS, 0x25CD + 2 * j, v)
    for j in range(256):
        m[physical(R.DS, 0x25D5 + j)] = j % 4
    for j in range(8):
        put16(m, R.DS, 0x25E5 + 2 * j, 0xC000 >> (2 * j))
    m[physical(R.DS, 0x5E24)], m[physical(R.DS, 0x5E25)] = 1, 1
    m[physical(R.DS, 0x4A00)] = 0; m[physical(R.DS, 0x49E2)] = 0
    put16(m, R.DS, 0x84FC, 2); m[0x400] = 0x42
    m[physical(R.DS, 0x4A1E)] = 1
    m[physical(R.DS, 0x4A1A)] = 1
    m[physical(node_seg, node_off + 0x10 + first)] = 18 if first == 0 else 7
    m[physical(node_seg, node_off + 0x16)] = 100
    # the active far pointer the else branch hands to 0973
    put16(m, R.DS, 0x5D92, node_off); put16(m, R.DS, 0x5D94, node_seg)
    # the node bytes 0973 reads, and the byte this body compares
    m[physical(node_seg, (node_off + 0x11B) & 0xFFFF)] = rng_byte(name, 0x11B)
    m[physical(node_seg, (node_off + 0x32) & 0xFFFF)] = rng_byte(name, 0x32)
    m[physical(R.SS, (node_word - 0x0D) & 0xFFFF)] = first
    # the caller frame: far return, then two argument words
    put16(m, R.SS, sp, RETURN[0])
    put16(m, R.SS, (sp + 2) & 0xFFFF, RETURN[1])
    put16(m, R.SS, (sp + 4) & 0xFFFF, node_word)
    put16(m, R.SS, (sp + 6) & 0xFFFF, 0xA500 | arg2)
    c = Cpu(0x1234, 0x3456, 0x5678, 0x789A, 0x9ABC, 0xBCDE, 0x7777, sp, RUN_SEG, ENTRY,
            R.DS, 0x1111, R.SS, (flags | 0x0002) & ~0x0100)
    return m, c


def rng_byte(name, offset):
    return random.Random(f'OVL_006C_2033/{name}/{offset:04X}').randrange(256)


def caller_entry(start):
    """Execute original selector assignment, arguments, PUSH CS and near CALL."""
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16
    m, c = build(f'caller-{start:x}')
    at = physical(RUN_SEG, 0x209F)
    m[at:at+len(SOURCE[0]['callers'])] = SOURCE[0]['callers']
    c.bp, c.ip = NODE_WORD, start
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, SIZE); uc.mem_write(0, bytes(m))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS): uc.reg_write(reg, getattr(c, n))
    uc.emu_start(physical(RUN_SEG, start), physical(RUN_SEG, ENTRY), count=8)
    entered = Cpu(*(uc.reg_read(reg) & 65535 for reg in REGISTERS))
    check((entered.cs, entered.ip, entered.sp) == (RUN_SEG, ENTRY, c.sp-8), 'original caller entry')
    return bytes(uc.mem_read(0, SIZE)), entered


def run_original(name, m, c, spec, return_to):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INSN
    from unicorn import x86_const as Reg
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    device = PythonEga()
    def rd(em, off, size, user):
        return sum(device.read((off+j)&65535) << (8*j) for j in range(size))
    def wr(em, off, size, value, user):
        for j in range(size): device.write((off+j)&65535, (value >> (8*j)) & 255)
    for base in (0, SIZE):
        uc.mem_map_ptr(base, 0xA0000, 7, ctypes.addressof(backing))
        uc.mmio_map(base+0xA0000, 65536, rd, None, wr, None)
        uc.mem_map_ptr(base+0xB0000, 0x50000, 7, ctypes.addressof(backing)+0xB0000)
    for (n, _), r in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(r, getattr(c, n))
    st = dict(stop=None, returned=False, slot=False, child=False, error=None)
    seen, edges, events = set(), set(), []
    prev = [None]

    def stop(value):
        st['stop'] = value
        uc.emu_stop()

    def hook(em, address, size, user):
        cs, ip = uc.reg_read(Reg.UC_X86_REG_CS), uc.reg_read(Reg.UC_X86_REG_IP)
        if (cs, ip) == return_to:
            st['returned'] = True
            return stop(0)
        if (cs, ip) == (0x85, 0x2f): st['slot'] = True
        if (cs, ip) == (party.CS, 0x901): st['child'] = True
        if cs not in (RUN_SEG, 0x85, party.CS, 0x03f1) + RESIDENT_ALLOWED:
            st['error'] = (cs, ip)
            return stop(99)
        if cs == RUN_SEG and ip in spec['starts']:
            if prev[0] in spec['conditional'] and prev[0] != ip:
                edges.add((prev[0], ip))
            seen.add(ip)
            prev[0] = ip if spec['conditional'] else None
        else:
            prev[0] = None
        return None

    def out(em, port, size, value, user):
        events.append((port, value, size, em.reg_read(Reg.UC_X86_REG_CS), em.reg_read(Reg.UC_X86_REG_IP)))
        device.out(port, value, size)

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.hook_add(UC_HOOK_INSN, out, None, 1, 0, Reg.UC_X86_INS_OUT)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=3_000_000)
    check(st['error'] is None and st['stop'] is not None, f'original did not stop cleanly: {name} {st}')
    final = {n: uc.reg_read(r) & 0xFFFF for (n, _), r in zip(Cpu._fields_, REGISTERS)}
    return bytes(backing), final, seen, edges, events, device.writes, device.packed(), st


def run_c(f, lib, m, c):
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    ega = P.Ega()
    lib.pr_ega_reset(ctypes.byref(ega))
    for p in range(4):
        ctypes.memset(ctypes.addressof(ega.plane[p]), 0x31 + p * 0x27, 65536)
    events, writes = [], []

    def out(ctx, port, value, size, cs, ip):
        events.append((port, value, size, cs, ip))
        return 0

    def wr(ctx, off, value):
        writes.append((off, value))

    env = P.Env(None, P.OUT_FN(out), P.IN_FN())
    bus = P.Bus(ram, ctypes.pointer(ega), ctypes.pointer(env), P.WRITE_FN(wr), None)
    c2 = Cpu(*[getattr(c, n) for n, _ in Cpu._fields_])
    status = f(ctypes.byref(bus), SIZE, ctypes.byref(c2), None, None)
    return status, bytes(ram), events, writes, bytes(ega), c2


def compare(name, m, c, spec, lib, f, return_to):
    expected, final, seen, edges, events, writes, planes, st = run_original(name, m, c, spec, return_to)
    status, actual, aevents, awrites, ega, c2 = run_c(f, lib, m, c)
    check(st['returned'] and status == 0, f'{name}: C status {status} vs original return')
    check(st['slot'] == st['child'] == (0x2051 in seen) == (CALL_LOW in seen), 'low branch must really return')
    check(planes == ega, f'EGA state {name}')
    diffs = [] if actual == expected else [i for i in range(SIZE) if actual[i] != expected[i]]
    if diffs:
        raise ValueError(f'RAM mismatch {name}: {[(hex(d), actual[d], expected[d]) for d in diffs[:16]]} '
                         f'({len(diffs)} bytes) CPU={ {n: (getattr(c2, n), final[n]) for n, _ in Cpu._fields_ if getattr(c2, n) != final[n]} }')
    for n, _ in Cpu._fields_:
        check(getattr(c2, n) == final[n], f'CPU mismatch {name}/{n}: {getattr(c2, n):04x}/{final[n]:04x}')
    check(aevents == events, f'OUT mismatch {name}: {aevents[:4]} / {events[:4]}')
    check(awrites == writes, f'VRAM mismatch {name}: {awrites[:4]} / {writes[:4]} ({len(awrites)}/{len(writes)})')
    return seen, edges, len(events), len(writes), st['child']


def cases(quick=False):
    out = []
    for first in (0, 1, 5, 6, 7, 0x80, 0xFF):
        for arg2 in (0, 0x12):
            out.append((f'first{first:02x}-arg{arg2:02x}', dict(first=first, arg2=arg2)))
    out += [('arg-ff', dict(first=0x10, arg2=0xFF)),
            ('arg-01', dict(first=0x10, arg2=0x01)),
            ('node-seg-7000', dict(first=0x10, node_seg=0x7000)),
            ('node-off-wrap', dict(first=0x10, node_off=0xFFF0)),
            ('node-word-wrap', dict(first=0x10, node_word=0x0005)),
            ('sp-8100', dict(first=0x10, sp=0x8100)),
            ('sp-0f00', dict(first=0x10, sp=0x0F00))]
    out += [(f'row-{row}', dict(first=row, arg2=1, flags=0x8D7)) for row in (2, 3, 4)]
    out += [(f'edge-{sp}-{first}', dict(sp=sp, first=first)) for sp in (0x30A, 0x30B, 0xFFF8) for first in (0, 6)]
    if quick:
        out = [out[0], out[6], out[-1]]
    return out


SOURCE = None


def main():
    global SOURCE
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compile-only', action='store_true', help='build and bind the candidate library only; no media')
    parser.add_argument('--unicorn', action='store_true')
    parser.add_argument('--quick', action='store_true')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='poolrad-006c-') as folder:
        lib, f = library(Path(folder))
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        spec, image = source()
        SOURCE = (spec, image)
        report = dict(target='OVL_006C_2033', bytes=len(spec['body']), instructions=spec['instructions'],
                      sha256=spec['sha'], cases=0, ram_bytes=SIZE, cpu_words=14)
        seen, edges, outs, vram, low = set(), set(), 0, 0, 0
        def frames():
            for name, opts in cases(args.quick):
                yield name, build(name, **opts), (RETURN[1], RETURN[0])
            for start, resume in ((0x2115, 0x2121), (0x2121, 0x212D)):
                yield f'caller-{start:04x}', caller_entry(start), (RUN_SEG, resume)
        for name, (m, c), return_to in frames():
            s, e, o, w, took_low = compare(name, m, c, spec, lib, f, return_to)
            seen |= s; edges |= e; outs += o; vram += w; report['cases'] += 1
            low += int(took_low)
        outcomes = {(a, b) for a, dests in spec['conditional'].items() for b in dests}
        uncovered_starts = [f'{ip:04X}' for ip in sorted(set(spec['starts']) - seen)]
        uncovered_outcomes = [f'{a:04X}->{b:04X}' for a, b in sorted(outcomes - edges)]
        check(not uncovered_starts, f'uncovered starts: {uncovered_starts}')
        for reg, value in (('sp', 0x309), ('sp', 0xFFF9), ('ds', 0x9001), ('ss', 0xAFFF)):
            ram, cpu = build('excluded', first=1)
            setattr(cpu, reg, value)
            status, actual, events, writes, ega, after = run_c(f, lib, ram, cpu)
            check(status == 1 and actual == ram and bytes(after) == bytes(cpu) and not events and not writes
                  and ega == PythonEga().packed(), f'non-atomic {reg} refusal: {value:04x}')
        check(not uncovered_outcomes, f'uncovered conditional outcomes: {uncovered_outcomes}')
        report.update(caller_starts=len(seen), caller_starts_total=len(spec['starts']), caller_outcomes=len(edges),
                      uncovered_starts=uncovered_starts,
                      excluded_sp_cases=2, excluded_segment_cases=2,
                      uncovered_outcomes=uncovered_outcomes,
                      out_events=outs, vram_write_operands=vram, low_child_returns=low, caller_ingress_frames=2)
        for row in CHECKER_ROWS:
            print(f'ROW_EXECUTED {row} PASS')
        text = json.dumps(report, indent=1, sort_keys=True)
        if args.output:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(text + '\n')
        print(text)


if __name__ == '__main__':
    main()
