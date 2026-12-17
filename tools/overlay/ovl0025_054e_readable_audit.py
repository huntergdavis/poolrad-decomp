#!/usr/bin/env python3
"""Compare the readable 054E and Batch 16a bodies with the original caller."""

import argparse
import collections
import ctypes as ct
import json
from pathlib import Path
import random
import struct

CHECKER_ROWS = ("OVL_0025_054E",)
ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "docs/re/vm_batch16a_manifest.json"
SOURCES = (
    "src/vm/pr_borland_rtl.c",
    "src/recovered/batch16a/vm_ovl_0025_054e_cpu.c",
    "src/recovered/overlay_u25_entry8_054e.c",
    "tests/recovered/overlay_u25_entry8_054e_oracle.c",
)
UNIT, ENTRY, END = 0x0025, 0x054E, 0x06AF
# Decoded direct calls: site -> (encoded segment, offset). Near CALL follows PUSH CS.
CALLS = {
    0x0567: (0x03CA, 0x0025), 0x0594: (0x03CA, 0x0025),
    0x05A3: (0x0AF8, 0x0B0B), 0x05B4: (0x03D0, 0x002A),
    0x05D5: (0x03D0, 0x0043), 0x05E4: (0x03D0, 0x0043),
    0x0652: (0x0AF8, 0x0B0B), 0x0663: (0x03D0, 0x002A),
    0x0683: (0x03D0, 0x0025), 0x0699: (UNIT, 0x0511),
}
STRLOAD = (0x0AF8, 0x0B0B)
# Target -> (resolved target, frame argument bytes consumed by RETF).
BOUNDARIES = {
    (0x03CA, 0x0025): ((0x03B4, 0x016D), 0),
    STRLOAD: (STRLOAD, 4),
    (0x03D0, 0x002A): ((0x03B9, 0x00A2), 12),
    (0x03D0, 0x0043): ((0x03B9, 0x0708), 6),
    (0x03D0, 0x0025): ((0x03B9, 0x0000), 10),
    (UNIT, 0x0511): ((UNIT, 0x0511), 4),
}
# Final RETF addresses for the resolved bodies, checked on owner media.
RET_ADDR = {
    (0x03B4, 0x016D): 0x029F, STRLOAD: 0x0B22, (0x03B9, 0x00A2): 0x048C,
    (0x03B9, 0x0708): 0x07BD, (0x03B9, 0x0000): 0x004D, (UNIT, 0x0511): 0x0541,
}
# Primary/secondary state, pending refresh, display mode, entry mode, lock,
# secondary enable, last byte, record word, and whether refresh replaces state ptr.
CASES = {
    "both-updates-ff":      (0, 0, 0, 1,   0, 0, 0, 0x00, 0x00FF, False),
    "pending-wide-value":  (0, 0, 1, 1,   0, 1, 1, 0xFF, 0x01FF, False),
    "other-display-mode":  (0, 0, 0, 2,   0, 0, 0, 0x00, 0x0033, False),
    "low-byte-overflow":   (1, 0, 0, 1, 255, 0, 0, 0x22, 0x0022, False),
    "already-current":     (0, 3, 1, 1,   0, 0, 0, 0x5A, 0x005A, False),
    "wide-lock-block":     (0, 1, 1, 1,   0, 1, 0, 0xFF, 0x01FF, False),
    "nonzero-to-ff":       (2, 2, 1, 1,   0, 1, 2, 0x12, 0x00FF, False),
    "reload-state-pointer": (1, 0, 0, 1,  0, 0, 0, 0x14, 0x0180, True),
    "locked-after-display": (3, 0, 1, 1,  0, 2, 0, 0x35, 0x0100, False),
}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def compile_only(obj_cache):
    # Real-media dependencies (including Python's Unicorn bindings) are not
    # required by hosted CI for this build/link check.
    import tempfile
    import vm_build_cache as vbc

    core = ("src/vm/pr_vm.c", "src/vm/pr_vm_harness.c", "src/recovered/memory_bus.c", "src/recovered/ega_hw.c")
    with tempfile.TemporaryDirectory() as scratch:
        so = Path(scratch) / "lib054e.so"
        vbc.build_shared_object(core + SOURCES, so, root=ROOT, cache_dir=obj_cache, workers=1)
        lib = ct.CDLL(str(so))
        for name in ("pr_test_u25_entry8_register", "pr_vm_harness_exec", "pr_vm_body_res_0af8_0b0b"):
            getattr(lib, name)


def verify(obj_cache):
    import lift_unit_vm as luv
    import verify_unicorn_vm as vuv
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_EFLAGS

    loader = vuv.MediaImageLoader()
    rows = json.loads(MANIFEST.read_text())["functions"]
    row = next(r for r in rows if r["id"] == CHECKER_ROWS[0])
    original = loader.raw_function_bytes(row)
    insns = luv.decode_cfg(original, ENTRY)
    starts = {insn.address for insn in insns}
    branches = vuv._extract_branch_map(insns)
    manifest_calls = {int(c["site"], 16): (int(c["target_seg"], 16), int(c["target_off"], 16))
                      for c in row["calls"]}
    need(len(original) == 353 and ENTRY + len(original) == END and len(starts) == 124, "body census")
    decoded_calls = {}
    for i, insn in enumerate(insns):
        if insn.mnemonic == "lcall":
            decoded_calls[insn.address] = tuple(int(operand, 0) for operand in insn.op_str.split(","))
        if insn.mnemonic == "call":
            prior = insns[i - 1]
            need(prior.mnemonic == "push" and prior.op_str == "cs", "near call lacks synthetic far frame")
            decoded_calls[insn.address] = (UNIT, int(insn.op_str, 0))
    need(len(branches) == 13 and decoded_calls == manifest_calls == CALLS, "branch/call census")
    need(insns[-1].mnemonic == "retf" and int(insns[-1].op_str, 0) == 10, "caller RETF")
    decode = Cs(CS_ARCH_X86, CS_MODE_16)
    for target, (resolved, pop) in BOUNDARIES.items():
        need(loader.stub_targets.get(target, target) == resolved, f"bad resolved target: {target}")
        seg, _ = resolved
        ret = RET_ADDR[resolved]
        if target == STRLOAD:
            code = loader.unpacked_resident
            offset = (seg << 4) + ret
        else:
            code = loader.units[seg]["raw_code"]
            offset = ret
        insn = next(decode.disasm(code[offset:offset + 3], ret, count=1))
        need(insn.mnemonic == "retf" and int(insn.op_str or "0", 0) == pop,
             f"wrong cleanup at {seg:04X}:{ret:04X}")

    lib = vuv.build_shared_library(SOURCES, [], obj_cache_dir=obj_cache, compile_jobs=1)
    lib.pr_test_u25_entry8_register.argtypes = [ct.c_int]
    lib.pr_test_u25_entry8_register.restype = ct.c_int
    lib.pr_vm_body_res_0af8_0b0b.argtypes = [ct.c_void_p]
    lib.pr_vm_body_res_0af8_0b0b.restype = ct.c_int
    reg_names = tuple(name for name, _ in vuv.UC_REGS) + ("flags",)
    rng = random.Random(0x25054E)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, vuv.RAM_SIZE + 0x10000)
    observed_starts, observed_branches = set(), set()
    observed_sites = collections.Counter()
    ram_mask = vuv.RAM_SIZE - 1

    def phys(seg, off):
        return ((seg << 4) + (off & 0xFFFF)) & ram_mask

    def uc_regs():
        return {name: uc.reg_read(reg) & 0xFFFF for name, reg in (*vuv.UC_REGS, ("flags", UC_X86_REG_EFLAGS))}

    def set_uc_regs(regs):
        for name, reg in (*vuv.UC_REGS, ("flags", UC_X86_REG_EFLAGS)):
            uc.reg_write(reg, regs[name])

    def enter_boundary(target, regs, rd8, wr8, log):
        def word(seg, off):
            address = phys(seg, off)
            return rd8(address) | (rd8((address + 1) & ram_mask) << 8)

        sp, ss = regs["sp"], regs["ss"]
        _, pop = BOUNDARIES[target]
        # StrLoad retains the destination pointer as well as consuming the source.
        arg_size = 8 if target == STRLOAD else pop
        frame = tuple(word(ss, sp + delta) for delta in range(0, 4 + arg_size, 2))
        site = frame[0] - (3 if target == (UNIT, 0x0511) else 5)
        need(CALLS.get(site) == target and frame[1] == cpu.cs,
             f"{label}: invalid boundary/frame through {target}: {frame}")
        log.append((site, target, tuple(regs[name] for name in reg_names), frame))
        if target == STRLOAD:
            return
        # Scripted overlay return, not a model: deliberately perturb AH, other
        # volatile registers, ES, and FLAGS. Optional refresh writes a new off
        # into the caller's far argument, leaving its segment unchanged.
        if replace_ptr and site == 0x0567:
            address = phys(ss, regs["bp"] + 6)
            wr8(address, 0x10)
            wr8((address + 1) & ram_mask, 0x01)
        regs["ax"] = 0xD000 | (site & 0x0FFF)
        regs["bx"] = 0xB000 | (site & 0x0FFF)
        regs["cx"], regs["dx"], regs["si"], regs["di"], regs["es"] = 0xE7F1, 0xA702, 0x0045, 0x0100, 0x3500
        regs["flags"] = 0x0683 if site & 1 else 0x0A12
        regs["sp"] = (sp + 4 + pop) & 0xFFFF
        regs["ip"], regs["cs"] = frame[:2]

    targets_by_address = {}
    original_log = []
    hit = None
    previous = None
    case_limit = 1000

    def on_code(_uc, address, _size, _data):
        nonlocal hit, previous
        if address in targets_by_address:
            target = targets_by_address[address]
            if target == STRLOAD:
                enter_boundary(target, uc_regs(), lambda a: uc.mem_read(a, 1)[0], None, original_log)
            else:
                hit = target
                uc.emu_stop()
            return
        ip = address - (cpu.cs << 4)
        if not ENTRY <= ip < END:
            return
        observed_starts.add(ip)
        if previous in branches:
            taken, fallthrough = branches[previous]
            need(ip in (taken, fallthrough), f"{label}: bad successor of {previous:04X}")
            observed_branches.add((previous, ip == taken))
        previous = ip

    uc.hook_add(UC_HOOK_CODE, on_code)
    for number, (label, fixture) in enumerate(CASES.items()):
        primary, secondary, pending, display_mode, mode, lock, enable, last, value, replace_ptr = fixture
        cpu, ram, ega, bindings, stop = vuv.make_trial_world(rng, loader, row, number, {}, lib)
        ssbase, dsbase = cpu.ss << 4, cpu.ds << 4
        # Distinct nonzero high bytes exercise callers that only overwrite AL.
        struct.pack_into("<HHHHH", ram, ssbase + cpu.sp + 4, 0x0100, cpu.ds, 0xF200 | mode, 0xC371, 0xD584)
        ram[dsbase + 0x100:dsbase + 0x102] = bytes((primary, secondary))
        ram[dsbase + 0x110:dsbase + 0x112] = bytes((0, 0))
        struct.pack_into("<HH", ram, dsbase + 0x49D6, 0x0300, cpu.es)
        struct.pack_into("<H", ram, phys(cpu.es, 0x0300 + 0x05C2), value)
        struct.pack_into("<HH", ram, dsbase + 0x6AC4, 0x4321, 0x3456)
        for off, byte in ((0x49FA, display_mode), (0x49F6, enable), (0x6AAC, pending), (0x84E9, lock),
                          (0x84EA, last), (0x84E0, 0xCE), (0x84E1, 0xCE), (0x84E3, 0xCE)):
            ram[dsbase + off] = byte
        cpu.flags = 0x0603 if number % 2 else 0x0202
        ram_init = bytes(ram)
        targets_by_address = {phys(cpu.cs if seg == UNIT else seg + loader.load_base, off): (seg, off)
                              for seg, off in BOUNDARIES}
        need(len(targets_by_address) == len(BOUNDARIES), "boundary address collision")
        uc.mem_write(0, ram_init)
        uc.mem_write(vuv.RAM_SIZE, ram_init[:0x10000])
        set_uc_regs({name: getattr(cpu, name) for name in reg_names})
        original_log, previous = [], None
        pc = phys(cpu.cs, ENTRY)
        for _ in range(len(CALLS) + 1):
            hit = None
            uc.emu_start(pc, stop, count=case_limit)
            if hit is None:
                break
            regs = uc_regs()
            enter_boundary(hit, regs, lambda a: uc.mem_read(a, 1)[0],
                           lambda a, v: uc.mem_write(a, bytes((v,))), original_log)
            set_uc_regs(regs)
            pc = phys(regs["cs"], regs["ip"])
        else:
            raise ValueError(f"{label}: too many boundary steps")
        original_regs = uc_regs()
        need(phys(original_regs["cs"], original_regs["ip"]) == stop and
             original_regs["sp"] == (cpu.sp + 14) & 0xFFFF and original_regs["bp"] == cpu.bp,
             f"{label}: original did not restore its far frame")
        expected_ram = bytes(uc.mem_read(0, vuv.RAM_SIZE))
        observed_sites.update(site for site, *_ in original_log)

        for use_lift, kind in ((1, "Batch16a"), (0, "readable")):
            log, errors = [], []
            ram_c = (ct.c_uint8 * vuv.RAM_SIZE).from_buffer_copy(ram_init)
            cpu_c = vuv.PrCpu.from_buffer_copy(cpu)
            ega_c = vuv.PrEga.from_buffer_copy(ega)

            def fallback(vm, seg, runtime_cs, ip, is_far, _ctx):
                try:
                    target = (seg, ip)
                    vm_cpu = ct.cast(vm, ct.POINTER(vuv.PrCpu)).contents
                    need(bool(is_far) == (target != (UNIT, 0x0511)) and vm_cpu.cs == runtime_cs,
                         f"{label}: wrong VM call type/CS for {target}")
                    regs = {name: getattr(vm_cpu, name) for name in reg_names}
                    enter_boundary(target, regs, ram_c.__getitem__, ram_c.__setitem__, log)
                    if target == STRLOAD:
                        return lib.pr_vm_body_res_0af8_0b0b(vm)
                    for name, value in regs.items():
                        setattr(vm_cpu, name, value)
                    return 0
                except Exception as exc:  # ctypes callbacks cannot propagate Python exceptions
                    errors.append(str(exc))
                    return 1

            need(lib.pr_test_u25_entry8_register(use_lift) == 0, "checker registry failure")
            bindings_c = (vuv.PrBinding * len(bindings))(*(vuv.PrBinding(*pair) for pair in bindings))
            status = lib.pr_vm_harness_exec(UNIT, ENTRY, loader.load_base, bindings_c, len(bindings),
                                            ct.byref(cpu_c), ram_c, ct.byref(ega_c), None, None, 10000,
                                            vuv.FALLBACK_FN(fallback), None, vuv.INT_SERVICE_FN(0), None, None, None)
            need(status == 0 and not errors, f"{label}/{kind}: status {status}, {errors}")
            need(len(log) == len(original_log), f"{label}/{kind}: wrong call count: {log}")
            for expected, actual in zip(original_log, log):
                need(expected == actual, f"{label}/{kind}: call: expected {expected}, got {actual}")
            for name, expected in original_regs.items():
                actual = getattr(cpu_c, name)
                need(actual == expected, f"{label}/{kind}: {name}: expected {expected:04X}, got {actual:04X}")
            actual_ram = bytes(ram_c)
            if actual_ram != expected_ram:
                first = next(i for i, (a, b) in enumerate(zip(actual_ram, expected_ram)) if a != b)
                raise ValueError(f"{label}/{kind}: RAM {first:05X}: expected {expected_ram[first]:02X}, got {actual_ram[first]:02X}")
            need(bytes(ega_c) == bytes(ega), f"{label}/{kind}: unexpected EGA state change")

    expected_branches = {(site, taken) for site in branches for taken in (True, False)}
    need(observed_starts == starts, f"missing starts: {sorted(starts - observed_starts)}")
    need(observed_branches == expected_branches, f"missing branch outcomes: {sorted(expected_branches - observed_branches)}")
    need(set(observed_sites) == set(CALLS), f"missing call sites: {sorted(set(CALLS) - observed_sites.keys())}")
    print(f"THREE_WAY_OK: {len(CASES)} cases; {len(starts)}/124 starts; {len(observed_branches)}/26 branch outcomes; "
          f"{sum(observed_sites.values())} boundaries across {len(observed_sites)}/10 sites; full CPU/FLAGS/RAM; zero credit")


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
