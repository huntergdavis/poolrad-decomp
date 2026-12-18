#!/usr/bin/env python3
"""Compare the readable U25 leaf, Batch 4b lift, and original owner bytes."""

import argparse
import ctypes as ct
import json
from pathlib import Path
import struct

CHECKER_ROWS = ("OVL_0025_2215",)
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/recovered/batch4b/vm_ovl_0025_2215_cpu.c",
    "src/recovered/overlay_u25_entry0_2215.c",
    "tests/recovered/overlay_u25_entry0_2215_oracle.c",
)
UNIT, ENTRY = 0x0025, 0x2215
EXPECTED_CALL_SITES = 0
DECODE = ((0x2215, "push", "bp"), (0x2216, "mov", "bp, sp"),
          (0x2218, "pop", "bp"), (0x2219, "retf", ""))
# Entry SS, SP, BP, FLAGS, then the saved far CS:IP.
CASES = (
    (0x3800, 0x7E00, 0x45B6, 0x0202, 0x0F00, 0x00F0),
    (0x3700, 0x0184, 0x00FF, 0x0ED7, 0x1800, 0x1290),
    (0x3800, 0x0000, 0x5AA5, 0x0603, 0x2000, 0x0400),  # PUSH wraps to FFFE.
    (0x3800, 0xFFFC, 0xFFFF, 0x0892, 0x2200, 0x0280),  # RETF wraps SP to zero.
)


def need(condition, message):
    if not condition:
        raise ValueError(message)


def compile_only(obj_cache):
    import tempfile
    import vm_build_cache as vbc

    core = ("src/vm/pr_vm.c", "src/vm/pr_vm_harness.c", "src/recovered/memory_bus.c", "src/recovered/ega_hw.c")
    with tempfile.TemporaryDirectory() as scratch:
        so = Path(scratch) / "lib2215.so"
        vbc.build_shared_object(core + SOURCES, so, root=ROOT, cache_dir=obj_cache, workers=1)
        lib = ct.CDLL(str(so))
        for name in ("pr_test_u25_entry0_2215_register", "pr_vm_harness_exec"):
            getattr(lib, name)


def verify(obj_cache):
    import lift_unit_vm as luv
    import verify_unicorn_vm as vuv
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_EFLAGS

    loader = vuv.MediaImageLoader()
    rows = json.loads((ROOT / "docs/re/vm_batch4b_manifest.json").read_text())["functions"]
    row = next(r for r in rows if r["id"] == CHECKER_ROWS[0])
    original = loader.raw_function_bytes(row)
    insns = luv.decode_cfg(original, ENTRY)
    need(len(original) == 5 and tuple((i.address, i.mnemonic, i.op_str) for i in insns) == DECODE, "wrong leaf decode")
    calls = sum(i.mnemonic in {"call", "lcall"} for i in insns)
    need(calls == EXPECTED_CALL_SITES and row["calls"] == [] and row["retf_pop"] == 0, "wrong boundary census")

    lib = vuv.build_shared_library(SOURCES, [], obj_cache_dir=obj_cache, compile_jobs=1)
    lib.pr_test_u25_entry0_2215_register.argtypes = [ct.c_int]
    lib.pr_test_u25_entry0_2215_register.restype = ct.c_int
    reg_map = (*vuv.UC_REGS, ("flags", UC_X86_REG_EFLAGS))
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, vuv.RAM_SIZE + 0x10000)
    observed = []
    uc.hook_add(UC_HOOK_CODE, lambda _uc, addr, _size, _data: observed.append(addr))

    for index, (ss, sp, bp, flags, ret_cs, ret_ip) in enumerate(CASES, 1):
        ram = bytearray(bytes(range(256)) * (vuv.RAM_SIZE // 256))
        bindings = loader.populate_base_ram(ram, (UNIT,))
        cs = loader.units[UNIT]["arena_cs"]
        entry, stop = (cs << 4) + ENTRY, (ret_cs << 4) + ret_ip
        need(ram[entry:entry + len(original)] == original, "loaded leaf differs from the pinned original")
        stack = ss << 4
        saved_bp = stack + ((sp - 2) & 0xFFFF)
        struct.pack_into("<HH", ram, stack + sp, ret_ip, ret_cs)
        struct.pack_into("<H", ram, saved_bp, bp ^ 0xFFFF)
        initial_ram = bytes(ram)

        cpu_in = vuv.PrCpu(ax=0xA0C1, bx=0xBC00, cx=0xFFAE, dx=0x9876, si=0xABD0, di=0x459D,
                           bp=bp, sp=sp, cs=cs, ip=ENTRY, ds=0x3000, es=0x3200, ss=ss, flags=flags)
        initial_regs = {name: getattr(cpu_in, name) for name, _ in reg_map}
        expected_regs = {**initial_regs, "cs": ret_cs, "ip": ret_ip, "sp": (sp + 4) & 0xFFFF}
        struct.pack_into("<H", ram, saved_bp, bp)
        expected_ram = bytes(ram)

        uc.mem_write(0, initial_ram)
        for name, reg in reg_map:
            uc.reg_write(reg, initial_regs[name])
        observed.clear()
        uc.emu_start(entry, stop, count=8)
        need(observed == [(cs << 4) + ip for ip, *_ in DECODE], f"case {index}/original: instruction path")
        got_regs = {name: uc.reg_read(reg) & 0xFFFF for name, reg in reg_map}
        need(got_regs == expected_regs, f"case {index}/original: far return or CPU/FLAGS")
        original_ram = bytes(uc.mem_read(0, vuv.RAM_SIZE))
        need(original_ram == expected_ram, f"case {index}/original: RAM differs outside predicted saved BP")

        for use_lift, kind in ((1, "Batch4b"), (0, "readable")):
            need(lib.pr_test_u25_entry0_2215_register(use_lift) == 0, "checker registry failure")
            cpu_c = vuv.PrCpu.from_buffer_copy(cpu_in)
            ram_c = (ct.c_uint8 * vuv.RAM_SIZE).from_buffer_copy(initial_ram)
            binding_arr = (vuv.PrBinding * len(bindings))(*(vuv.PrBinding(*pair) for pair in bindings))
            attempted_calls = []

            def unexpected_call(_vm, seg, _runtime_cs, ip, _is_far, _ctx):
                attempted_calls.append((seg, ip))
                return 3  # PR_VM_ERR_UNMAPPED_CALL

            status = lib.pr_vm_harness_exec(UNIT, ENTRY, loader.load_base, binding_arr, len(bindings),
                                            ct.byref(cpu_c), ram_c, None, None, None, 100,
                                            vuv.FALLBACK_FN(unexpected_call), None, vuv.INT_SERVICE_FN(0),
                                            None, None, None)
            need(status == 0 and len(attempted_calls) == EXPECTED_CALL_SITES,
                 f"case {index}/{kind}: status {status}, unexpected calls {attempted_calls}")
            for name, expected in got_regs.items():
                got = getattr(cpu_c, name)
                need(got == expected, f"case {index}/{kind}: {name} {got:04X}, expected {expected:04X}")
            need(struct.unpack_from("<H", ram_c, saved_bp)[0] == bp, f"case {index}/{kind}: missing saved BP word")
            need(bytes(ram_c) == original_ram, f"case {index}/{kind}: RAM differs")

    print(f"THREE_WAY_OK: {len(CASES)} cases; {len(DECODE)}/4 starts in every case; {calls} call sites; "
          f"{len(CASES)}/{len(CASES)} saved-BP writes; plain RETF; full CPU/FLAGS/RAM; zero credit")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--obj-cache", type=Path)
    args = parser.parse_args()
    if args.compile_only:
        compile_only(args.obj_cache)
        print("CHECKER_BUILD_OK")
    else:
        verify(args.obj_cache)
        print(f"ROW_EXECUTED {CHECKER_ROWS[0]} PASS")


if __name__ == "__main__":
    main()
