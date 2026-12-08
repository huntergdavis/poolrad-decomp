"""Loaded-entry original-byte parity for U0025:+1DF0."""
from collections import Counter
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack
import ctypes as c
import sys
import argparse
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/overlay'))
from overlay_inventory import find_units, parse_mz
from pinned_shift_flags import LastFlagWriter, declared_flags_split
from resident_loader_map import unpack as expand
from u77_275b_cpu_audit import Cpu, REGISTERS, physical, SIZE

import res00ba_sidecar_remove_1509_cpu_audit as R1509

CHECKER_ROWS = ('OVL_0025_1DF0',)

RETURN, TRANSFER = (0x6c00, 0x100), (0x6c00, 0x140)
BYTE_PTR = c.POINTER(c.c_uint8)
HOST = c.CFUNCTYPE(c.c_int, c.c_void_p, BYTE_PTR, c.c_size_t, c.POINTER(Cpu))
SOURCES = (
    "resident_0899_quit_0000_cpu.c",
    "resident_08ae_driver_cpu.c",
    "resident_08ae_dispatch_00dc_cpu.c",
    "resident_08ae_entry_017b_cpu.c",
    "resident_08ae_vector_137c_cpu.c",
    "resident_08ae_vector_13b1_cpu.c",
    "resident_08ae_table_1742_cpu.c",
    "resident_08ae_table_17ae_cpu.c",
    "resident_08ae_byte_181a_cpu.c",
    "resident_08ae_delay_006c_cpu.c",
    "resident_08ae_time_0000_cpu.c",
    "dos_gettime_00a2_cpu.c",
    "system_longmul_0a5b_cpu.c",
    "dos_intr_000b_cpu.c",
    "memory_bus.c",
    "ega_hw.c",
    "resident_0899_readkey_0059_cpu.c",
    "crt_keypressed_02fd_cpu.c",
    "crt_readkey_030f_cpu.c",
    "system_paramstr_16bc_cpu.c",
    "system_runtime_leaves_cpu.c",
    "system_string_move_leaves_cpu.c",
    "resident_0709_msgbox_0bf5_cpu.c",
    "resident_0709_space_05eb_cpu.c",
    "resident_0709_printer_0626_cpu.c",
    "resident_0709_glyph_01df_cpu.c",
    "system_strstore_fullstate_0b25.c",
    "system_string_leaves_cpu.c",
    "system_freemem_0254_cpu.c",
    "resident_00ba_sidecar_remove_1509_cpu.c",
    "overlay_u25_item_loss_1df0_cpu.c",
    "overlay_u9e_entry8_fullstate_compose_0de3.c",
    "overlay_u9e_entry8_fullstate_prefix_0de3.c",
    "overlay_u9e_entry8_fullstate_postcall_0e13.c",
    "overlay_u9e_entry8_fullstate_loop_0e05.c",
    "overlay_u9e_entry8_fullstate_tail_0e1f.c",
    "overlay_u9e_entry8_system_call_0e0e.c",
    "system_random_fullstate_11c0.c",
    "system_seed_fullstate_120f.c",
)

def library(directory):
    output = Path(directory) / '1df0.so'
    subprocess.run(
        ['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2',
         '-fPIC', '-shared', '-Wl,--no-undefined', '-I', str(ROOT / 'include')]
        + [str(ROOT / 'src/recovered' / name) for name in SOURCES]
        + ['-o', str(output)], check=True)
    return c.CDLL(str(output))


def bind(lib):
    global run_model, raw_remove
    run_model = lib.pr_u25_item_loss_1df0_cpu
    run_model.argtypes = [BYTE_PTR, c.c_size_t, c.POINTER(Cpu), c.c_uint, HOST, c.c_void_p]
    run_model.restype = c.c_int
    raw_remove = lib.pr_res_00ba_sidecar_remove_1509_cpu
    raw_remove.argtypes = [
        c.POINTER(R1509.M.Bus), c.c_size_t, c.POINTER(R1509.Cpu),
        c.POINTER(c.c_size_t), c.POINTER(R1509.Env1509), c.POINTER(R1509.Diag1509),
    ]
    raw_remove.restype = c.c_int


def load_media():
    global MEDIA, EXE, OVR, START, END, UNIT, BODY, decode, STARTS, units, dice_base, DICE, RESIDENT, SYSTEM
    MEDIA = ROOT / "resources/DOS/POOLRAD"
    EXE, OVR = ((MEDIA / name).read_bytes() for name in ('START.EXE', 'GAME.OVR'))
    assert sha256(EXE).hexdigest() == 'd825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd'
    assert sha256(OVR).hexdigest() == '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
    START,END,UNIT=0x1df0,0x1ea6,0x74d3
    BODY=OVR[UNIT+START:UNIT+END]
    assert sha256(BODY).hexdigest()=='15e39f6c11da1bdd86619b293cb1595c4d754f65e9f85b909d459098d113e03a'
    decode=Cs(CS_ARCH_X86,CS_MODE_16)
    STARTS={i.address for i in decode.disasm(BODY,START)}
    assert len(STARTS)==62 and BODY[-3:]==bytes.fromhex('ca0600')
    units=find_units(EXE[parse_mz(EXE)['header_bytes']:],OVR)
    dice_base=next(u['ovr_offset'] for u in units if u['stub_para']==0x9e)
    DICE=OVR[dice_base+0xde3:dice_base+0xe2e]
    assert sha256(DICE).hexdigest()=='7df225682ebb94351984048ef7a4fdccc8de60f9ef2450751a696fde74c583ba'
    RESIDENT=bytes(expand(EXE)[0])
    assert EXE[0x4da:0x4df]==RESIDENT[0x339:0x33e]==bytes.fromhex('cd3ff01d00')
    for at,fixup,operand in ((0x2b76,0x4445,0x1e33),(0x2bc3,0x4449,0x1e80)):
        assert OVR[at:at+5]==bytes.fromhex('9a89002b00')
        assert unpack('<H',OVR[fixup:fixup+2])==(operand,)
    SYSTEM=RESIDENT[physical(0xaf8,0x11c0):physical(0xaf8,0x1247)]


@dataclass(frozen=True)
class Case:
    name: str
    seed: int = 0
    chance: int = 100
    values: tuple = (10,30,256,0)
    limit: int = 16
    action: str = ''
    cs: int = 0x5000
    ds: int = 0x2000
    ss: int = 0x3000
    sp: int = 0x7ff4
    stub: int = 0xb0
    dice: int = 0x5800
    system: int = 0xaf8
    release: int = 0xba
    flags: int = 0x202

def read(ram, seg, off, count):
    at = physical(seg, off)
    return bytes(ram[(at + i) % SIZE] for i in range(count))


def write(ram, seg, off, data):
    at = physical(seg, off)
    for i, value in enumerate(data):
        ram[(at + i) % SIZE] = value


def put(ram, seg, off, *words):
    write(ram, seg, off, pack('<' + 'H' * len(words), *words))


def seed_at(ram, ds):
    return int.from_bytes(read(ram, ds, 0x4428, 4), 'little')


def fixture(case):
    ram=bytearray(SIZE)
    write(ram,case.cs,START,BODY)
    write(ram,case.dice,0xde3,DICE)
    write(ram,case.system,0x11c0,SYSTEM)
    put(ram,case.cs,0x1e62,case.stub)
    put(ram,case.cs,0x1e8f,case.release)
    put(ram,case.dice,0xe11,case.system)
    if case.action=='cold-stub':
        write(ram,case.stub,0x48,bytes.fromhex('cd3fe30d00'))
    else:
        write(ram,case.stub,0x48,b'\xea'+pack('<HH',0xde3,case.dice))
    bad={'bad-dice':0x1e5f,'bad-release':0x1e8c}.get(case.action)
    if bad is not None:
        write(ram,case.cs,bad,b'\x90')
    cpu=Cpu(0x9187,0xa98e,0x19e3,0x89c9,0x633c,0x712f,0x5277,case.sp,
            case.cs,START,case.ds,0x2100,case.ss,case.flags)
    put(ram,cpu.ss,cpu.sp,RETURN[1],RETURN[0],0x1200,0x4400,0xa500|case.chance)
    write(ram,cpu.ds,0x4428,pack('<I',case.seed))
    if case.values:
        put(ram,0x4400,0x12c8,0x2200,0x4600)
    for i,value in enumerate(case.values):
        off=0x2200+0x60*i
        put(ram,0x4600,off+0x37,value)
        if i+1<len(case.values):
            put(ram,0x4600,off+0x2a,off+0x60,0x4600)
        elif case.action=='cycle':
            put(ram,0x4600,off+0x2a,0x2200,0x4600)
    if case.action == "real-removal":
        install_removal_fixture(case, ram)
    return ram,cpu

def install_removal_fixture(case, ram):
    origin, top, end = R1509.HEAP_ORG, R1509.HEAP_TOP, R1509.HEAP_END
    node, off = R1509.node_at(0)
    put(ram, case.ds, 0x4400, origin[1], origin[0], top[1], top[0],
        end[1], end[0], top[1], top[0], 0, 0)
    put(ram, 0x4400, 0x12c8, off, node)
    for index, item_value in enumerate(case.values):
        current_seg, current_off = R1509.node_at(index)
        next_seg, next_off = (
            R1509.node_at(index + 1) if index + 1 < len(case.values) else (0, 0))
        put(ram, current_seg, current_off + 0x2a, next_off, next_seg)
        put(ram, current_seg, current_off + 0x37, item_value)
    for seg, start, end in ((case.release, 0x1509, 0x15f7), (case.system, 0, 0x11c0)):
        write(ram, seg, start, RESIDENT[physical(seg,start):physical(seg,end)])


def mock(case,cpu,ram,trace):
    assert (cpu.cs,cpu.ip)==(case.release,0x1509)
    frame=unpack('<6H',read(ram,cpu.ss,cpu.sp,12))
    assert frame[:2]==(0x1e91,case.cs)
    off,seg=unpack('<HH',read(ram,cpu.ss,cpu.bp-5,4))
    assert frame[2:]==(off,seg,0x1200,0x4400)
    assert cpu.ax&255<=read(ram,cpu.ss,cpu.bp+10,1)[0]
    trace.append((frame,bytes(cpu)))
    if case.action=='host-stop':
        cpu.ax=0xdead
        return 1
    cpu.ip,cpu.cs=(TRANSFER[1],TRANSFER[0]) if case.action=='host-transfer' else frame[:2]
    cpu.sp=(cpu.sp+12)&0xffff
    cpu.ax=0xa273
    cpu.flags^=0x0855
    if case.action=='mutate-link':
        put(ram,seg,off+0x2a,0,0)
    if case.action=='mutate-saved-link':
        put(ram,cpu.ss,cpu.bp-9,0,0)
    if case.action=='stack-relocate':
        old=read(ram,cpu.ss,cpu.bp-10,22)
        cpu.ss,cpu.bp,cpu.sp=0x3700,0x5100,0x50f6
        write(ram,cpu.ss,cpu.bp-10,old)
    if case.action=='next-roll-frame':
        cpu.sp=39
    if case.action=='next-local-frame':
        cpu.bp=8
    return 0

def snapshot(uc):
    return Cpu(*(uc.reg_read(reg) for reg, _ in REGISTERS))


def reference(case, initial, entry):
    ram = bytearray(initial)
    backing = (c.c_uint8 * SIZE).from_buffer(ram)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    for base in (0, SIZE):
        uc.mem_map_ptr(base, SIZE, 7, c.addressof(backing))
    for reg, field in REGISTERS:
        uc.reg_write(reg, getattr(entry, field))
    trace, starts, result, visits, seed_steps = [], set(), {}, Counter(), []
    writer = LastFlagWriter()
    bad_at={'bad-dice':0x1e5f,'bad-release':0x1e8c}.get(case.action)
    returns={
        (case.system,0x1244):('seed',(case.system,0x11c3)),
        (case.system,0x11d3):('Random',(case.dice,0xe13)),
        (case.dice,0xe2b):('dice',(case.cs,0x1e64)),
    }

    def finish(status):
        result['status'] = status
        uc.emu_stop()

    def hook(emu, address, _size, _opaque):
        cpu = snapshot(emu)
        at = cpu.cs, cpu.ip
        pending = result.pop('after-ret', None)
        if pending:
            name, expected = pending
            if name == 'seed':
                before = result.pop('seed-before')
                after = seed_at(ram, cpu.ds)
                assert after == (before * 0x08088405 + 1) & 0xffffffff, (case.name, before, after)
                seed_steps.append((before, after))
            if at != expected:
                result['transfer'] = name
                finish(4)
                return
        if at in returns:
            result['after-ret'] = returns[at]
        if case.action == 'id-high-alias' and at == (RETURN[0], 0x0101):
            finish(0)
            return
        if at in (RETURN, TRANSFER):
            finish(0 if at == RETURN or case.action == 'host-relocates-return' else 4)
            return
        if cpu.cs == case.cs and cpu.ip in STARTS:
            if cpu.ip == bad_at:
                finish(2)
                return
            starts.add(cpu.ip)
            if cpu.ip==0x1e14:
                if visits['items']==case.limit:
                    finish(9)
                    return
                visits['items']+=1
            if (cpu.ip==0x1e59 and case.action=='next-roll-frame' and trace) or (
                cpu.ip==0x1e91 and case.action=='next-local-frame' and trace):
                finish(8)
                return
        if at==(case.stub,0x48) and case.action=='cold-stub':
            finish(7)
            return
        if at==(case.dice,0xde3):
            visits['dice']+=1
            frame=unpack('<4H',read(ram,cpu.ss,cpu.sp,8))
            assert frame[:2]==(0x1e64,case.cs) and [w&255 for w in frame[2:]]==[100,1]
        if at==(case.system,0x11c0):
            visits['Random']+=1
        if at==(case.system,0x120f):
            result['seed-before']=seed_at(ram,cpu.ds)
        if case.action == 'real-removal' and at == (case.cs, 0x1e64):
            result.setdefault('real-rolls', []).append(cpu.ax & 255)
        if at == (case.release, 0x1509):
            if case.action == 'real-removal':
                visits['real-removal'] += 1
                seg, off = R1509.node_at(len(case.values) - 1)
                frame = unpack('<6H', read(ram, cpu.ss, cpu.sp, 12))
                assert frame == (0x1e91, case.cs, off, seg, 0x1200, 0x4400)
                return
            if case.action == 'no-host':
                finish(3)
                return
            stopped = mock(case, cpu, ram, trace)
            writer.reset()
            for reg, field in REGISTERS:
                emu.reg_write(reg, getattr(cpu, field))
            if stopped:
                finish(3)
            return
        if case.action == 'real-removal':
            if at == (case.release, 0x15cd):
                visits['predecessor-write'] += 1
            if at == (case.system, 0x0254):
                visits['real-FreeMem'] += 1
            if at == (case.cs, 0x1e91) and len(trace) < visits['real-removal']:
                trace.append((bytes(cpu), sha256(ram).hexdigest()))
        writer.step(emu, address)

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(physical(entry.cs, START), 2 * SIZE, count=60000)
    assert 'status' in result, (case.name, snapshot(uc).cs, snapshot(uc).ip)
    writer.finish(uc)
    return result, snapshot(uc), bytes(ram), trace, starts, visits, writer, seed_steps


def compare(case):
    initial, entry = fixture(case)
    result, expected, expected_ram, expected_trace, starts, visits, writer, seed_steps = reference(case, initial, entry)
    ram = (c.c_uint8 * SIZE).from_buffer_copy(initial)
    cpu = Cpu.from_buffer_copy(bytes(entry))
    trace, exceptions = [], []

    @HOST
    def host(_ctx, _ram, size, state):
        try:
            assert size == SIZE
            if case.action == "real-removal":
                assert state.contents.ip == 0x1509
                env = R1509.Env1509()
                env.freemem_steps = 65536
                bus = R1509.M.Bus()
                bus.ram = c.cast(ram, BYTE_PTR)
                left = c.c_size_t(200000)
                diag = R1509.Diag1509()
                code = raw_remove(c.byref(bus), SIZE, c.cast(state,c.POINTER(R1509.Cpu)),
                                  c.byref(left), c.byref(env), c.byref(diag))
                assert code == 0 and state.contents.ip == 0x1e91, (code, diag.site)
                trace.append((bytes(state.contents), sha256(ram).hexdigest()))
                return 0
            return mock(case, state.contents, ram, trace)
        except Exception as exc:
            exceptions.append(exc)
            return 1

    actual = run_model(ram, SIZE, c.byref(cpu), case.limit, HOST() if case.action == 'no-host' else host, None)
    if exceptions:
        raise exceptions[0]
    assert actual == result['status'], (case.name, actual, result, hex(cpu.cs), hex(cpu.ip))
    fields = [(field, hex(getattr(cpu, field)), hex(getattr(expected, field))) for _, field in REGISTERS
              if getattr(cpu, field) != getattr(expected, field)]
    if fields and result.get('transfer') == 'Random' and writer.rule == 'div':
        assert fields == [('flags', hex(cpu.flags), hex(expected.flags))]
        assert declared_flags_split(cpu.flags, expected.flags, writer) is None
        assert writer.last == (physical(case.system, 0x11d0), 'div')
        visits['pinned-DIV-compare'] += 1
        result['pinned-div-flags'] = (f'{cpu.flags:04x}', f'{expected.flags:04x}')
    else:
        assert not fields, (case.name, result, fields, writer.last)
    got = bytes(ram)
    if got != expected_ram:
        delta = [(hex(i), a, b) for i, (a, b) in enumerate(zip(got, expected_ram)) if a != b]
        raise AssertionError((case.name, len(delta), delta[:12]))
    assert trace == expected_trace, case.name
    if case.action == "real-removal":
        assert len(trace) == visits['real-removal'] == visits['real-FreeMem'] == 1
        if len(case.values) == 2:
            head_seg, head_off = R1509.node_at(0)
            tail_seg, tail_off = R1509.node_at(1)
            assert result['real-rolls'] == [57, 30]
            assert visits['items'] == visits['dice'] == visits['Random'] == 2
            assert visits['predecessor-write'] == 1
            assert read(ram, 0x4400, 0x12c8, 4) == pack('<HH', head_off, head_seg)
            assert read(initial, head_seg, head_off + 0x2a, 4) == pack('<HH', tail_off, tail_seg)
            assert read(ram, head_seg, head_off + 0x2a, 4) == bytes(4)
            assert read(ram, case.ds, 0x440c, 4) == pack('<HH', tail_off, tail_seg)
        else:
            assert read(ram, 0x4400, 0x12c8, 4) == bytes(4)
        assert read(ram, case.ds, 0x440c, 4) != read(initial, case.ds, 0x440c, 4)
        print('child CPU/FLAGS and full RAM matched:', trace[0][1])
        print('parent CPU/FLAGS and full RAM matched:', sha256(got).hexdigest())
    print(case.name, result, 'starts', len(starts), 'frames', len(trace), dict(visits),
          'seeds', [(f'{a:08x}', f'{b:08x}') for a, b in seed_steps])
    return starts, len(trace), visits, (result['face'] & 0xff) if 'face' in result else None


def run_cases():
    cases=[Case('mixed'),Case('empty',values=()),Case('zero-chance',chance=0),
           Case('cost-24',values=(24,)),Case('cost-25',values=(25,)),
           Case('cost-255',values=(255,)),Case('cost-256',values=(256,)),
           Case('cost-ffff',values=(65535,)),Case('chance-50',chance=50,values=(25,)),
           Case('chance-51',chance=51,values=(25,)),Case('chance-90',chance=90,values=(256,)),
           Case('chance-91',chance=91,values=(256,)),Case('equal-roll',chance=1,values=(0,)),
           Case('successive-penalties',chance=255,values=(25,256,25,256,0)),
           Case('limit-zero',limit=0),Case('exact-limit',limit=4),
           Case('cycle',chance=0,values=(0,),limit=4,action='cycle'),
           Case('minimum',sp=0x34),Case('maximum',sp=0xfff6),Case('A20',ss=0xffff,sp=0x34),
           Case('relocated',cs=0x5300,ss=0x3500,ds=0x2500,stub=0x5a00,
                dice=0x5b00,system=0x5c00,release=0x5d00)]
    cases += [Case(n,action=n) for n in ('mutate-link','mutate-saved-link','stack-relocate',
        'next-roll-frame','next-local-frame','host-stop','host-transfer','no-host',
        'cold-stub','bad-dice','bad-release')]
    reached,frames,totals=set(),0,Counter()
    for case in cases:
        seen,n,calls,_=compare(case)
        reached.update(seen)
        frames+=n
        totals.update(calls)
    assert reached==STARTS, STARTS-reached
    assert (len(cases), len(reached), frames) == (32, 62, 24)
    print('LEGACY (synthetic removal)', len(cases), len(reached), frames, dict(totals))
    real_starts, real_frames, _, _ = compare(Case(
        'real-removal-first', values=(0,), action='real-removal'))
    assert (len(real_starts), real_frames) == (45, 1)
    compare(Case('real-removal-second', seed=1, chance=50, values=(0, 0),
                 action='real-removal'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        bind(library(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        if args.unicorn:
            load_media()
            run_cases()
            print('ROW_EXECUTED OVL_0025_1DF0 PASS')


if __name__ == '__main__':
    main()
