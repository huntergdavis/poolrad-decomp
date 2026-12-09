#!/usr/bin/env python3
"""Raw U77:+189D replay through the relocated BA:1509 / FreeMem closure."""
import argparse
import ctypes as c
import json
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UcError, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_CS, UC_X86_REG_IP

from overlay_inventory import find_units, parse_mz
import res00ba_sidecar_remove_1509_cpu_audit as removal

CHECKER_ROWS = ('OVL_0077_189D',)
ROOT = Path(__file__).resolve().parents[2]
MEDIA = ROOT / 'resources/DOS/POOLRAD'
SIZE = 1 << 20
ENTRY, END, CALL, RESUME = 0x189D, 0x1A77, 0x1A13, 0x1A18
BASE, CS, SS = removal.BASE, 0x7800, 0x6000
RES, SYS = BASE + removal.RES, BASE + removal.SEG['system']
RETURN = (0x7000, 0x0100)
SP_MIN, SP_MAX = 0x021C, 0xFFF7
Cpu, REGISTERS = removal.Cpu, removal.REGISTERS
FIELDS = (0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x36, 0x37, 0x38, 0x3C, 0x3D, 0x3E)
# The three field comparisons load the same current node on both sides.
EXCLUDED = {(0x19AF, 0x19B1), (0x19CF, 0x19D1), (0x19E2, 0x1A58)}
# Keep compiler inputs literal for exact registered source selection.
SOURCES = (
    'resident_0899_quit_0000_cpu',
    'resident_08ae_driver_cpu',
    'resident_08ae_dispatch_00dc_cpu',
    'resident_08ae_entry_017b_cpu',
    'resident_08ae_vector_137c_cpu',
    'resident_08ae_vector_13b1_cpu',
    'resident_08ae_table_1742_cpu',
    'resident_08ae_table_17ae_cpu',
    'resident_08ae_byte_181a_cpu',
    'resident_08ae_delay_006c_cpu',
    'resident_08ae_time_0000_cpu',
    'dos_gettime_00a2_cpu',
    'system_longmul_0a5b_cpu',
    'dos_intr_000b_cpu',
    'memory_bus',
    'ega_hw',
    'resident_0899_readkey_0059_cpu',
    'crt_keypressed_02fd_cpu',
    'crt_readkey_030f_cpu',
    'system_paramstr_16bc_cpu',
    'system_runtime_leaves_cpu',
    'system_string_move_leaves_cpu',
    'resident_0709_msgbox_0bf5_cpu',
    'resident_0709_space_05eb_cpu',
    'resident_0709_printer_0626_cpu',
    'resident_0709_glyph_01df_cpu',
    'system_strstore_fullstate_0b25',
    'system_string_leaves_cpu',
    'system_freemem_0254_cpu',
    'resident_00ba_sidecar_remove_1509_cpu',
    'overlay_u77_stack_189d',
    'overlay_u77_stack_189d_cpu',
)


class Env(c.Structure):
    _fields_ = [('max_nodes', c.c_size_t), ('removal_budget', c.c_size_t),
                ('removal', removal.Env1509)]


class Diag(c.Structure):
    _fields_ = [('removal_status', c.c_int), ('removal', removal.Diag1509)]


def compile_model(directory):
    path = Path(directory) / 'join.so'
    subprocess.run(['cc', '-std=c11', '-O2', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
                    '-fPIC', '-shared', '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
                   + [str(ROOT / f'src/recovered/{source}.c') for source in SOURCES]
                   + ['-o', str(path)], check=True)
    lib = c.CDLL(str(path))
    model = lib.pr_u77_stack_189d_cpu
    model.argtypes = [c.POINTER(c.c_uint8), c.c_size_t, c.POINTER(Cpu),
                      c.POINTER(Env), c.POINTER(Diag)]
    model.restype = c.c_int
    return model


def source():
    exe = (MEDIA / 'START.EXE').read_bytes()
    ovr = (MEDIA / 'GAME.OVR').read_bytes()
    assert sha256(ovr).hexdigest() == '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
    unit = next(u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)
                if u['stub_para'] == 0x77)
    start = unit['ovr_offset'] + ENTRY
    assert start == 141527
    body = ovr[start:start + END - ENTRY]
    assert sha256(body).hexdigest() == '0a9c119606497ff144da91e7b4340f80842319c6ccc6ea719951cabb9a4d16d2'
    instructions = tuple(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    assert len(instructions) == 154 and instructions[-1].address == 0x1A74
    assert (instructions[-1].mnemonic, instructions[-1].op_str) == ('retf', '4')
    assert [(i.address, i.op_str) for i in instructions if i.mnemonic == 'lcall'] == [(CALL, '0xba, 0x1509')]
    assert [x for x in unit['fixups'] if ENTRY <= x < END] == [CALL + 3]
    assert unpack_from('<H', body, CALL + 3 - ENTRY)[0] == removal.RES
    relocated = bytearray(body)
    relocated[CALL + 3 - ENTRY:CALL + 5 - ENTRY] = pack('<H', RES)
    image, sites = removal.Q.load_image()
    removal.source(image, sites)
    return relocated, instructions, removal.Q.relocate(image, sites, BASE)


def physical(seg, off):
    return ((seg << 4) + off) & (SIZE - 1)


def words(ram, seg, off, *values):
    pos = physical(seg, off)
    ram[pos:pos + 2 * len(values)] = pack('<' + 'H' * len(values), *values)


def fixture(body, image, *, order=(0, 1), counts=(100, 50, 50, 50),
            mismatch=None, sp=0x8000, same_segment=False, flags=0x0202):
    m = bytearray(SIZE)
    m[BASE << 4:(BASE << 4) + len(image)] = image
    m[(CS << 4) + ENTRY:(CS << 4) + END] = body
    ds = BASE + removal.SEG['data']
    char_seg, char_off = removal.CHAR
    nodes = [removal.node_at(k) for k in range(len(counts))]
    if same_segment:
        nodes[1] = (nodes[0][0], 0x40)
    origin, top, end = removal.HEAP_ORG, removal.HEAP_TOP, removal.HEAP_END
    words(m, ds, 0x4400, origin[1], origin[0], top[1], top[0],
          end[1], end[0], top[1], top[0], 0, 0)
    words(m, ds, 0x5D92, char_off, char_seg)
    head = nodes[order[0]] if order else (0, 0)
    words(m, char_seg, char_off + 0xC8, head[1], head[0])
    for n, (seg, off) in enumerate(nodes):
        for field in FIELDS:
            m[physical(seg, off + field)] = 1 if field == 0x3C else (field * 7 + 3) & 255
        m[physical(seg, off + 0x39)] = counts[n]
        nxt = nodes[order[order.index(n) + 1]] if n in order[:-1] else (0, 0)
        words(m, seg, off + 0x2A, nxt[1], nxt[0])
    if mismatch is not None:
        n, field, value = mismatch
        m[physical(nodes[n][0], nodes[n][1] + field)] = value
    words(m, SS, sp, RETURN[1], RETURN[0], nodes[0][1], nodes[0][0])
    cpu = Cpu(0xABCD, 0x3456, 0x5678, 0x789A, 0x9ABC, 0xBCDE,
              0x7777, sp, CS, ENTRY, ds, 0x1111, SS, flags)
    return m, cpu


def run_original(memory, cpu):
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    backing = (c.c_uint8 * SIZE).from_buffer_copy(memory)
    for base in (0, SIZE):
        emu.mem_map_ptr(base, SIZE, 7, c.addressof(backing))
    for (name, _), reg in zip(Cpu._fields_, REGISTERS):
        emu.reg_write(reg, getattr(cpu, name))
    seen, edges, transfers = set(), set(), []
    prior = None
    returned = False

    def observe(uc, address, size, user):
        nonlocal prior, returned
        del address, size, user
        seg, ip = uc.reg_read(UC_X86_REG_CS), uc.reg_read(UC_X86_REG_IP)
        if (seg, ip) == RETURN:
            assert prior == 0x1A74
            returned = True
            uc.emu_stop()
        elif seg == CS and ENTRY <= ip < END:
            seen.add(ip)
            if prior is not None:
                edges.add((prior, ip))
            prior = ip
        elif seg == RES and 0x1509 <= ip < 0x15F7:
            if ip == 0x1509:
                assert prior == CALL
                transfers.append('BA:1509')
            elif ip == 0x15F4:
                transfers.append('BA:RETF8')
        elif seg == SYS:
            if ip == 0x0254:
                transfers.append('SYSTEM:FreeMem')
        else:
            raise AssertionError(f'unexpected original execution at {seg:04X}:{ip:04X}')

    emu.hook_add(UC_HOOK_CODE, observe)
    try:
        emu.emu_start(physical(cpu.cs, cpu.ip), 2 * SIZE, count=250000)
    except UcError as exc:
        seg, ip = emu.reg_read(UC_X86_REG_CS), emu.reg_read(UC_X86_REG_IP)
        raise AssertionError(f'original emulator stop at {seg:04X}:{ip:04X}, transfers={transfers}: {exc}') from exc
    assert returned, 'original did not execute its outer RETF'
    after = tuple(emu.reg_read(reg) & 0xFFFF for reg in REGISTERS)
    return after, bytes(backing), seen, edges, transfers


def expected_edges(instructions):
    edges = set()
    for ins in instructions:
        nxt = ins.address + ins.size
        if ins.mnemonic.startswith('j'):
            edges.add((ins.address, int(ins.op_str, 16)))
        if ins.mnemonic not in ('jmp', 'retf'):
            edges.add((ins.address, nxt))
    return edges


def differential(model):
    body, instructions, image = source()
    cases = [
        ('empty', {'order': ()}, 0), ('target-only', {'order': (0,)}, 0),
        ('head-removal', {'order': (1, 0)}, 1), ('tail-removal', {}, 1),
        ('middle-removal', {'order': (0, 1, 2), 'counts': (100, 50, 0)}, 1),
        ('two-removals', {'order': (0, 1, 2)}, 2),
        ('zero-current', {'counts': (100, 0)}, 0),
        ('sum-255', {'counts': (200, 55)}, 1),
        ('first-overflow', {'counts': (200, 56)}, 0),
        ('overflow-then-merge', {'order': (0, 1, 2), 'counts': (250, 20, 10)}, 1),
        # A non-normalized same-segment pointer may be compared, but is
        # not a legal FreeMem operand. Exercise that edge without freeing it.
        ('same-segment-overflow', {'same_segment': True, 'counts': (250, 20)}, 0),
        ('minimum-sp', {'sp': SP_MIN, 'flags': 0x0AD7}, 1),
        ('maximum-sp', {'sp': SP_MAX}, 1),
        ('field-3c-gate', {'mismatch': (1, 0x3C, 2)}, 0),
        ('self-3c-diff', {'mismatch': (1, 0x3C, 0)}, 1),
        ('self-3d-diff', {'mismatch': (1, 0x3D, 0xEE)}, 1),
        ('self-3e-diff', {'mismatch': (1, 0x3E, 0xEE)}, 1),
    ]
    cases += [(f'mismatch-{field:02x}', {'mismatch': (1, field, 0xEE)}, 0)
              for field in FIELDS[:9]]
    env = Env(1000, 200000)
    env.removal.freemem_steps = 65536
    all_starts, all_edges = set(), set()
    receipts = {}
    for label, options, removed in cases:
        memory, cpu = fixture(body, image, **options)
        sp = cpu.sp
        try:
            expected, original_ram, seen, edges, transfers = run_original(memory, cpu)
        except AssertionError as exc:
            raise AssertionError(f'{label}: {exc}') from exc
        assert transfers == ['BA:1509', 'SYSTEM:FreeMem', 'BA:RETF8'] * removed, (label, transfers)
        assert expected[7:10] == (sp + 8, *RETURN), (label, expected)
        ram = (c.c_uint8 * SIZE).from_buffer_copy(memory)
        diagnostic = Diag()
        status = model(ram, SIZE, c.byref(cpu), c.byref(env), c.byref(diagnostic))
        assert status == 0 and diagnostic.removal_status == (0 if removed else -1), (label, status, diagnostic.removal_status)
        actual = tuple(getattr(cpu, name) for name, _ in Cpu._fields_)
        assert actual == expected, (label, 'CPU14/raw FLAGS', actual, expected)
        candidate_ram = bytes(ram)
        if candidate_ram != original_ram:
            diff = [(hex(i), a, b) for i, (a, b) in enumerate(zip(candidate_ram, original_ram)) if a != b]
            raise AssertionError((label, 'RAM', diff[:16], len(diff)))
        all_starts.update(seen)
        all_edges.update(edges)
        receipts[label] = {'removed': removed, 'entry_sp': hex(sp), 'return_sp': hex(cpu.sp),
                           'raw_flags': hex(cpu.flags)}
    starts = {ins.address for ins in instructions}
    edges = expected_edges(instructions)
    assert all_starts == starts - {0x19B1, 0x19D1}, (starts - all_starts, all_starts - starts)
    # Both unreachable JMPs also lack their outgoing edge to +1A58.
    missing = EXCLUDED | {(0x19B1, 0x1A58), (0x19D1, 0x1A58)}
    assert all_edges == edges - missing, (edges - all_edges, all_edges - edges)
    memory, cpu = fixture(body, image, sp=SP_MIN - 1)
    original, _, _, _, transfers = run_original(memory, cpu)
    assert original[7:10] == (SP_MIN + 7, *RETURN) and transfers
    for sp in (SP_MIN - 1, SP_MAX + 1):
        memory, cpu = fixture(body, image, sp=sp)
        ram = (c.c_uint8 * SIZE).from_buffer_copy(memory)
        initial = bytes(cpu)
        diagnostic = Diag()
        assert model(ram, SIZE, c.byref(cpu), c.byref(env), c.byref(diagnostic)) == 1, hex(sp)
        assert bytes(cpu) == initial and bytes(ram) == memory, hex(sp)
    return {'exact_returns': len(cases), 'real_removals': sum(x[2] for x in cases),
            'starts': [len(all_starts), len(starts - {0x19B1, 0x19D1})],
            'edges': [len(all_edges), len(edges - missing)], 'cases': receipts,
            'unreachable_starts': ['19B1', '19D1'],
            'excluded_edges': [[hex(a), hex(b)] for a, b in sorted(missing)],
            'sp_excluded': hex(SP_MIN - 1), 'sp_excluded_original_returned': True,
            'sp_upper_excluded': hex(SP_MAX + 1), 'sp_upper_excluded_cpu_ram_unchanged': True}


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    with tempfile.TemporaryDirectory(prefix='u77-189d-') as tmp:
        model = compile_model(tmp)
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        report = json.dumps(differential(model), sort_keys=True)
    if args.output:
        args.output.write_text(report + '\n')
    print(report)
    print('ROW_EXECUTED OVL_0077_189D PASS')


if __name__ == '__main__':
    main()
