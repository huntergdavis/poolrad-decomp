#!/usr/bin/env python3
"""U3C6:0000 original-byte replay of the checked standalone leaf, through RETF 12."""
import argparse
import ctypes as C
import hashlib
import json
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ('OVL_03C6_0000',)
SOURCES = ('overlay_u3c6_table_pair_0000.c',)
OVR_SHA = '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
BODY_SHA = '05e4840e7db71675470a0c93a3741dafdde3f709d55970021096960a09506207'
SIZE = 1 << 20
CS, SS, DS = 0x3000, 0x5000, 0x7000
CPU_NAMES = 'ax bx cx dx si di bp sp cs ip ds es ss flags'.split()


class Cpu(C.Structure):
    _fields_ = [(n, C.c_uint16) for n in CPU_NAMES]


def physical(seg, off):
    return ((seg << 4) + (off & 0xffff)) % SIZE


def store(ram, seg, off, word):
    p = physical(seg, off)
    ram[p], ram[(p + 1) % SIZE] = word & 255, word >> 8


def frame(body, sp, shape, cell, dx, alias, flags):
    ram = bytearray(SIZE)
    ram[physical(CS, 0):physical(CS, len(body))] = body
    cpu = Cpu(0xcafe, 0xdead, 0xadd1, 0xbffe, 0x1234, 0x8765, 0xabcd, sp,
              CS, 0, DS, 0x8888, SS, flags)
    store(ram, SS, sp, 0x0501)
    store(ram, SS, sp + 2, 0x1040)
    first, second = (0x8000, 0x0111), (0x8100, 0x0211)
    index = 8 * shape + 2 * cell
    for disp, val in ((0x2844, dx), (0x2845, 0x93)):
        ram[physical(DS, index + disp)] = val
    if alias == 'changed-cell':
        first = SS, sp + 12
        ram[physical(DS, 0x2845 + 8 * shape + 2 * dx)] = 0x53
    elif alias == 'changed-shape':
        first = SS, sp + 14
        ram[physical(DS, 0x2845 + 8 * dx + 2 * cell)] = 0x77
    elif alias == 'second-table':
        first = DS, 0x2845 + index
    elif alias == 'shared-output':
        second = first
    elif alias == 'second-offset':
        first = SS, sp + 4
    elif alias == 'first-segment':
        second = SS, sp + 10
    elif alias == 'saved-bp':
        second = SS, sp - 2
    elif alias == 'local':
        first = SS, sp - 3
    elif alias == 'return-ip':
        second = SS, sp
    elif alias == 'return-cs':
        second = SS, sp + 2
    elif alias != 'none':
        raise ValueError(alias)
    for off, (seg, ptr) in ((4, second), (8, first)):
        store(ram, SS, sp + off, ptr)
        store(ram, SS, sp + off + 2, seg)
    store(ram, SS, sp + 12, cell)
    store(ram, SS, sp + 14, shape)
    return ram, cpu


def replay(model, body, case, starts, edges, ingress=None):
    import unicorn as u
    from unicorn import x86_const as x
    ram, cpu = frame(body, *case)
    if ingress:
        ram[physical(CS, 0x40b):physical(CS, 0x40b) + len(ingress)] = ingress
    emu = u.Uc(u.UC_ARCH_X86, u.UC_MODE_16)
    emu.mem_map(0, SIZE)
    emu.mem_write(0, bytes(ram))
    regs = [getattr(x, 'UC_X86_REG_' + ('EFLAGS' if n == 'flags' else n.upper()))
            for n in CPU_NAMES]
    for name, reg in zip(CPU_NAMES, regs):
        emu.reg_write(reg, getattr(cpu, name))
    if ingress:
        # Original PUSH CS; near CALL pushes the leaf return pair itself.
        emu.reg_write(x.UC_X86_REG_SP, cpu.sp + 4)
        emu.emu_start(physical(CS, 0x40b), physical(CS, 0), count=2)
        assert emu.reg_read(x.UC_X86_REG_IP) == 0
        assert emu.reg_read(x.UC_X86_REG_SP) == cpu.sp
        store(ram, SS, cpu.sp, 0x40f)
        store(ram, SS, cpu.sp + 2, CS)
        assert bytes(emu.mem_read(0, SIZE)) == ram
    trace = []

    def observe(uc, address, size, data):
        del address, size, data
        if trace and trace[-1] == 0x65:
            uc.emu_stop()
            return
        assert uc.reg_read(x.UC_X86_REG_CS) == CS
        trace.append(uc.reg_read(x.UC_X86_REG_IP))

    emu.hook_add(u.UC_HOOK_CODE, observe)
    emu.emu_start(physical(CS, 0), SIZE, count=64)
    assert trace[0] == 0 and trace[-1] == 0x65, case
    starts.update(trace)
    edges.update((a, b) for a, b in zip(trace, trace[1:]) if a in (0xe, 0x59))
    expected = bytes(emu.mem_read(0, SIZE))
    regs_expected = [emu.reg_read(reg) & 0xffff for reg in regs]
    out = (C.c_uint8 * SIZE).from_buffer(ram)
    assert model(out, SIZE, C.byref(cpu)) == 0
    assert ram == expected, (case, 'full RAM', next(i for i in range(SIZE) if ram[i] != expected[i]))
    for name, value in zip(CPU_NAMES, regs_expected):
        assert getattr(cpu, name) == value, (case, name, getattr(cpu, name), value)
    assert cpu.sp == ((case[0] + 16) & 0xffff)
    if ingress:
        assert (cpu.cs, cpu.ip) == (CS, 0x40f)
    return hashlib.sha256(expected + bytes(cpu)).digest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--compile-only', action='store_true')
    p.add_argument('--unicorn', action='store_true')
    args = p.parse_args()
    if not __debug__:
        p.error('assertions required')
    with tempfile.TemporaryDirectory() as tmp:
        so = Path(tmp) / 'leaf.so'
        subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-Wpedantic',
                        '-shared', '-fPIC', '-I', str(ROOT / 'include'),
                        *[str(ROOT / 'src/recovered' / s) for s in SOURCES],
                        '-o', str(so)], check=True)
        model = C.CDLL(str(so)).pr_u3c6_table_pair_0000_checked
        model.argtypes = (C.POINTER(C.c_uint8), C.c_size_t, C.POINTER(Cpu))
        model.restype = C.c_int
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        from capstone import Cs, CS_ARCH_X86, CS_MODE_16
        ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
        assert hashlib.sha256(ovr).hexdigest() == OVR_SHA
        body = ovr[0x3073a:0x307a2]
        assert hashlib.sha256(body).hexdigest() == BODY_SHA
        ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, 0))
        assert len(ins) == 41 and sum(i.size for i in ins) == 104
        assert ins[-1].mnemonic == 'retf' and ins[-1].address == 0x65
        cases = [(sp, sh, cell, dx, 'none', flags)
                 for sp in (4, 5, 0x8000, 0xffef, 0xfff0)
                 for (sh, cell, dx) in ((0, 1, 0), (1, 0, 0), (2, 1, 0x01),
                                        (3, 2, 0x7f), (4, 3, 0x80), (255, 255, 255))
                 for flags in (0x202, 0xed7)]
        cases += [(0x8021, 2, 1, dx, a, 0x602) for dx in (2, 0xa5)
                  for a in ('changed-cell', 'changed-shape', 'second-table',
                            'shared-output', 'second-offset', 'first-segment',
                            'saved-bp', 'local', 'return-ip', 'return-cs')]
        starts, edges = set(), set()
        digest = hashlib.sha256()
        for case in cases:
            digest.update(replay(model, body, case, starts, edges))
        ingress = ovr[0x3073a + 0x40b:0x3073a + 0x411]
        call = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(ingress, 0x40b))
        assert [(i.address, i.mnemonic, i.op_str) for i in call[:2]] == [
            (0x40b, 'push', 'cs'), (0x40c, 'call', '0')]
        for sh, dx in ((0, 0), (2, 0), (4, 0xff)):
            case = (0x8001, sh, 1, dx, 'none', 0x202)
            digest.update(replay(model, body, case, starts, edges, ingress))
        assert starts == {i.address for i in ins}
        assert edges == {(0xe, 0x10), (0xe, 0x12), (0x59, 0x5b), (0x59, 0x5f)}
        for sp in (0, 3, 0xfff1, 0xfff5, 0xffff):
            ram, cpu = frame(body, sp, 1, 0, 3, 'none', 0x202)
            old = bytes(ram), bytes(cpu)
            assert model((C.c_uint8 * SIZE).from_buffer(ram), SIZE, C.byref(cpu)) == 2
            assert (bytes(ram), bytes(cpu)) == old
        print(json.dumps(dict(cases=len(cases) + 3, original_caller_cases=3, starts=len(starts), branch_edges=len(edges),
                              atomic_sp_refusals=5, result_sha256=digest.hexdigest())))
        print('ROW_EXECUTED OVL_03C6_0000 PASS')


if __name__ == '__main__':
    main()
