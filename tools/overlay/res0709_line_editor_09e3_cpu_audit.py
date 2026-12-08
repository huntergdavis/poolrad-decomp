"""Original return and ReadKey stop parity for RES_0709_09E3."""
import argparse
import ctypes
from hashlib import sha256
from pathlib import Path
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import res0709_msgbox_0bf5_cpu_audit as prompt
from res0709_ega_reset_0000_cpu_audit import Cpu, ROOT, SIZE, REGISTERS, physical, put16

CHECKER_ROWS = ('RES_0709_09E3',)
ENTRY, END = 0x09E3, 0x0B66
BODY_SHA256 = '822b4aeac02e3396c177fbdb18187c6040862ec3595d7ffde16b8eb221565baf'
OUTPUT = (0x3200, 0x0200)
CASES = (
    ('enter', (13,), 40, b'', {0x0AF1}),
    ('escape', (27,), 40, b'', {0x0AF8}),
    ('type', (ord('a'), ord('b'), 13), 40, b'AB', {0x0A55, 0x0A9C, 0x0B31}),
    ('backspace', (8, ord('a'), ord('b'), 8, ord('c'), 13), 40, b'AC',
     {0x0AA5, 0x0AC4, 0x0AE6}),
    ('length-limit', (ord('a'), ord('b'), ord('c'), 13), 2, b'AB', {0x0A47, 0x0A9F}),
    ('ignored-key', (1, ord('z'), 27), 40, b'Z', {0x0AA1, 0x0AF8}),
)
# Use the same nonreturn environments as the credited 0BF5 prompt audit.
NONRETURN_CASES = (
    ('quit', dict(keys=(prompt.R.K['c'],), tail=b' STING', cur=2, saved=1),
     'EXIT', (prompt.BASE + prompt.SEG['system'], 0x00E9)),
    ('crt-break', dict(keys=(prompt.R.K['a'],), brk=1), 'BREAK', prompt.R.BREAK_AT),
)
SOURCES = [
    'src/recovered/resident_0899_quit_0000_cpu.c',
    'src/recovered/resident_08ae_driver_cpu.c',
    'src/recovered/resident_08ae_dispatch_00dc_cpu.c',
    'src/recovered/resident_08ae_entry_017b_cpu.c',
    'src/recovered/resident_08ae_vector_137c_cpu.c',
    'src/recovered/resident_08ae_vector_13b1_cpu.c',
    'src/recovered/resident_08ae_table_1742_cpu.c',
    'src/recovered/resident_08ae_table_17ae_cpu.c',
    'src/recovered/resident_08ae_byte_181a_cpu.c',
    'src/recovered/resident_08ae_delay_006c_cpu.c',
    'src/recovered/resident_08ae_time_0000_cpu.c',
    'src/recovered/dos_gettime_00a2_cpu.c',
    'src/recovered/system_longmul_0a5b_cpu.c',
    'src/recovered/dos_intr_000b_cpu.c',
    'src/recovered/memory_bus.c',
    'src/recovered/ega_hw.c',
    'src/recovered/resident_0899_readkey_0059_cpu.c',
    'src/recovered/crt_keypressed_02fd_cpu.c',
    'src/recovered/crt_readkey_030f_cpu.c',
    'src/recovered/system_paramstr_16bc_cpu.c',
    'src/recovered/system_runtime_leaves_cpu.c',
    'src/recovered/system_string_move_leaves_cpu.c',
    'src/recovered/resident_0709_space_05eb_cpu.c',
    'src/recovered/resident_0709_printer_0626_cpu.c',
    'src/recovered/resident_0709_glyph_01df_cpu.c',
    'src/recovered/system_strstore_fullstate_0b25.c',
    'src/recovered/resident_0709_line_editor_09e3_cpu.c',
    'src/recovered/system_string_leaves_cpu.c',
]


def library(directory):
    path = directory / 'r0709_09e3.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
                    '-O2', '-fPIC', '-shared', '-I', str(ROOT / 'include')] +
                   [str(ROOT / s) for s in SOURCES] + ['-o', str(path)], check=True)
    lib = ctypes.CDLL(str(path))
    entry = lib.pr_r0709_line_editor_09e3
    entry.argtypes = [ctypes.POINTER(prompt.Bus), ctypes.c_size_t, ctypes.POINTER(Cpu),
                      ctypes.POINTER(prompt.Env0BF5), ctypes.POINTER(prompt.Diag0BF5)]
    entry.restype = ctypes.c_int
    lib.pr_ega_reset.argtypes = [ctypes.POINTER(prompt.Ega)]
    return lib, entry


def run_c(lib, entry, memory, cpu, device_spec, keys):
    keep = []
    driver, environment = prompt.Q.c_env(device_spec, keep)
    blocking = prompt.R.keyboard(environment, keys, keep)

    def keyboard(ctx, before, after):
        if before[0].ax >> 8 != 1:
            return blocking(ctx, before, after)
        result = Cpu.from_buffer_copy(before[0])
        result.flags |= 0x40
        result.ip = (result.ip + 2) & 0xFFFF
        after[0] = result
        environment.log.append(('16', 1, None))
        return 0

    callback = prompt.R.KB_FN(keyboard)
    key_env = prompt.R.KeyEnv(driver, callback, None, 64)
    env = prompt.Env0BF5(key_env, 65536, 65536, 65536)
    actual = Cpu.from_buffer_copy(cpu)
    ram = (ctypes.c_uint8 * SIZE).from_buffer_copy(memory)
    ega = prompt.Ega()
    lib.pr_ega_reset(ctypes.byref(ega))
    for plane in range(4):
        ctypes.memset(ctypes.addressof(ega.plane[plane]), 0x31 + plane * 0x27, 65536)
    events, writes = [], []

    def out(ctx, port, value, size, cs, ip):
        events.append((port, value, size, cs, ip))
        return 0

    def write(ctx, offset, value):
        writes.append((offset, value))

    ports = prompt.E0.Env(None, prompt.E0.OUT_FN(out), prompt.E0.IN_FN())
    bus = prompt.Bus(ram, ctypes.pointer(ega), ctypes.pointer(ports), prompt.G.WRITE_FN(write), None)
    diag = prompt.Diag0BF5()
    status = entry(ctypes.byref(bus), SIZE, ctypes.byref(actual), ctypes.byref(env), ctypes.byref(diag))
    return status, actual, bytes(ram), environment, diag, events, writes, bytes(ega)


def differential(lib, entry):
    image, fixups = prompt.Q.load_image()
    segment = prompt.SEG['vid']
    body = image[segment * 16 + ENTRY:segment * 16 + END]
    assert len(body) == 387 and sha256(body).hexdigest() == BODY_SHA256
    decoded = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    starts = {i.address for i in decoded}
    assert len(starts) == 165 and sum(i.size for i in decoded) == len(body)
    assert [(i.address, i.op_str) for i in decoded if i.mnemonic == 'retf'] == [(0x0B63, '8')]
    relocated = prompt.Q.relocate(image, fixups, prompt.BASE)
    covered = set()
    totals = dict(keyboard=0, outs=0, writes=0)
    returning = [(name, dict(keys=keys), limit, output, required, 'RETURN', prompt.RETURN_TO)
                 for name, keys, limit, output, required in CASES]
    nonreturning = [(name, opts, 40, None, {0x0A2B}, stop, target)
                    for name, opts, stop, target in NONRETURN_CASES]
    for name, options, limit, output, required, want_stop, target in returning + nonreturning:
        memory, cpu, spec, keys = prompt.build(relocated, dict(msg=b'Test: ', **options))
        cpu.ip = ENTRY
        for index, value in enumerate((limit, 0x0E, 0x0100, prompt.MSG_SEG, OUTPUT[1], OUTPUT[0])):
            put16(memory, cpu.ss, cpu.sp + 4 + 2 * index, value)
        observed = []
        blocked = []

        def observe(oracle, cs, ip):
            if cs == cpu.cs and ENTRY <= ip < END:
                assert ip in starts
                observed.append(ip)
                if ip == 0x0A2B:
                    blocked.append(ip)

        original, backing, original_env, stop, _, _, device, outs, _, _ = prompt.run_unicorn(
            name, memory, cpu, spec, keys, set(), typeahead=False, observe=observe)
        status, actual, ram, actual_env, diag, out, writes, state = run_c(lib, entry, memory, cpu, spec, keys)
        assert stop == want_stop, (name, stop, want_stop)
        assert (actual.cs, actual.ip) == target, (name, (actual.cs, actual.ip), target)
        assert required <= set(observed) and len(blocked) == len(keys)
        if want_stop == 'RETURN':
            assert status == 0 and observed[-1] == 0x0B63 and actual.sp == cpu.sp + 12
        else:
            # Same numeric parent KEY status used by the 0BF5 shared ABI.
            assert prompt.STATUS.get(status) == 'KEY' and diag.site == 0x0A2B
            assert prompt.R.STATUS.get(diag.key_status) == want_stop
            assert observed[-1] == 0x0A2B
            assert {0x0A30, 0x0B5B, 0x0B63}.isdisjoint(observed)
        if name == 'length-limit':
            assert observed.count(0x0A47) == 3 and observed.count(0x0A55) == 2
        for (field, _), register in zip(Cpu._fields_, REGISTERS):
            want = original.reg_read(register) & 0xFFFF
            assert getattr(actual, field) == want, (name, field, hex(getattr(actual, field)), hex(want))
        expected_ram = bytes(backing)
        if ram != expected_ram:
            differences = [(hex(i), a, b) for i, (a, b) in enumerate(zip(ram, expected_ram)) if a != b]
            raise AssertionError((name, 'RAM differences', len(differences), differences[:12]))
        at = physical(*OUTPUT)
        assert out == outs and writes == device.writes and state == device.packed()
        assert actual_env.log == original_env.log
        if want_stop == 'RETURN':
            assert ram[at:at + len(output) + 1] == bytes([len(output)]) + output
            covered.update(observed)
            totals['keyboard'] += len(blocked)
            totals['outs'] += len(out)
            totals['writes'] += len(writes)
            print(f'{name}: exact outer RETF 8, {len(blocked)} keyboard calls, {len(set(observed))} starts', flush=True)
        else:
            assert ram[at:at + 41] == memory[at:at + 41]
            print(f'{name}: exact ReadKey {stop} at {target[0]:04X}:{target[1]:04X}; '
                  'parent KEY, no outer RETF or result write', flush=True)
    assert covered == starts and totals['keyboard'] == 18
    assert totals['outs'] > 0 and totals['writes'] > 0
    print(f"AGREE {len(CASES)} outer returns; 165/165 parent starts; "
          f"{totals['keyboard']} ReadKey entries, {totals['outs']} EGA OUTs, "
          f"{totals['writes']} VRAM write operands; {len(NONRETURN_CASES)} exact nonreturns", flush=True)


def main():
    parser = argparse.ArgumentParser()
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--compile-only', action='store_true')
    mode.add_argument('--unicorn', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='r0709-09e3-') as directory:
        lib, entry = library(Path(directory))
        if args.compile_only:
            print('CHECKER_BUILD_OK')
        else:
            differential(lib, entry)


if __name__ == '__main__':
    main()
