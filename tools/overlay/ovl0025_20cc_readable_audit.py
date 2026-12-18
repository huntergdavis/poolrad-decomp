#!/usr/bin/env python3
"""Three-way differential for U25 entry 24 with five scripted resident boundaries."""

import argparse
import collections
import ctypes as ct
import json
from pathlib import Path
import random
import struct

CHECKER_ROWS = ("OVL_0025_20CC",)
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_borland_rtl.c",
    "src/recovered/batch16a/vm_ovl_0025_20cc_cpu.c",
    "src/recovered/overlay_u25_entry24_20cc.c",
    "tests/recovered/overlay_u25_entry24_20cc_oracle.c",
)
UNIT, ENTRY, END = 0x0025, 0x20CC, 0x2215
STR, STRLOAD, STRCAT, STRSTORE = ((0x0AF8, off) for off in (0x1366, 0x0B0B, 0x0B98, 0x0B25))
PROMPT, PRINT, DAMAGE, CLEAR, DISPLAY = (0x0709, 0x0BF5), (0x0709, 0x0768), (0x00BA, 0x2228), (0x0709, 0x0DD3), (0x00BA, 0x0767)
CALLS = {
    0x20FA: STR, 0x211C: STRLOAD, 0x2126: STRCAT, 0x2130: STRCAT, 0x213F: STRSTORE,
    0x2151: STRLOAD, 0x215B: STRCAT, 0x2165: STRCAT, 0x2170: STRCAT, 0x217A: STRCAT,
    0x2189: STRSTORE, 0x21AD: STRLOAD, 0x21B2: PROMPT, 0x21DD: PRINT, 0x21EC: DAMAGE,
    0x21FD: CLEAR, 0x220A: DISPLAY,
}
# target -> (normal RETF ip, cleanup bytes, argument bytes inspected).
# StrLoad and StrCat leave the destination pair on the stack.
BOUNDARIES = {
    STR: (0x13AE, 12, 12), STRLOAD: (0x0B22, 4, 8), STRCAT: (0x0BC1, 4, 8), STRSTORE: (0x0B46, 10, 10),
    PROMPT: (0x0C3C, 6, 6), PRINT: (0x09E0, 16, 16), DAMAGE: (0x2323, 6, 6),
    CLEAR: (0x0F7F, 8, 8), DISPLAY: (0x08EA, 4, 4),
}
EXECUTED = (STR, STRLOAD, STRCAT, STRSTORE)
EXPECTED_VISITS = 44
# Record type, record limit, word argument, text row, record-name length.
CASES = {
    "type-six-short-circuit": (6, 0, 0xFFFF, 0xFF, 13),
    "amount-above-row-at-limit": (1, 22, 33, 0x16, 14),
    "amount-equal-row-above-limit": (5, 22, 32, 0x17, 15),
    "amount-zero-long-with-name-cap": (0, 0xFF, 0, 4, 255),
    "amount-high-bit-short-with-prompt": (0xFE, 0xFF, 0xFFFE, 0xFF, 1),
}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def rtl_symbol(target):
    return f"pr_vm_body_res_{target[0]:04x}_{target[1]:04x}"


def compile_only(obj_cache):
    import tempfile
    import vm_build_cache as vbc

    core = ("src/vm/pr_vm.c", "src/vm/pr_vm_harness.c", "src/recovered/memory_bus.c", "src/recovered/ega_hw.c")
    with tempfile.TemporaryDirectory() as scratch:
        so = Path(scratch) / "lib20cc.so"
        vbc.build_shared_object(core + SOURCES, so, root=ROOT, cache_dir=obj_cache, workers=1)
        lib = ct.CDLL(str(so))
        for name in ("pr_test_u25_entry24_register", "pr_vm_harness_exec", *(rtl_symbol(t) for t in EXECUTED)):
            getattr(lib, name)


def verify(obj_cache):
    import lift_unit_vm as luv
    import verify_unicorn_vm as vuv
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_EFLAGS

    loader = vuv.MediaImageLoader()
    rows = json.loads((ROOT / "docs/re/vm_batch16a_manifest.json").read_text())["functions"]
    row = next(r for r in rows if r["id"] == CHECKER_ROWS[0])
    original = loader.raw_function_bytes(row)
    insns = luv.decode_cfg(original, ENTRY)
    starts = {i.address for i in insns}
    branches = vuv._extract_branch_map(insns)
    decoded_calls = {i.address: tuple(int(n, 0) for n in i.op_str.split(",")) for i in insns if i.mnemonic == "lcall"}
    manifest_calls = {int(c["site"], 16): (int(c["target_seg"], 16), int(c["target_off"], 16)) for c in row["calls"]}
    need(len(original) == 329 and ENTRY + len(original) == END and len(starts) == 130, "body census")
    need(len(branches) == 3 and decoded_calls == manifest_calls == CALLS and set(CALLS.values()) == set(BOUNDARIES),
         "branch, call-site, or callee census")
    need(insns[-1].mnemonic == "retf" and int(insns[-1].op_str, 0) == 6, "caller RETF")
    decode = Cs(CS_ARCH_X86, CS_MODE_16)
    for (seg, off), (ret, pop, _) in BOUNDARIES.items():
        need(loader.stub_targets.get((seg, off)) is None, f"unexpected stub at {seg:04X}:{off:04X}")
        at = (seg << 4) + ret
        insn = next(decode.disasm(loader.unpacked_resident[at:at + 3], ret, count=1))
        need(insn.mnemonic == "retf" and int(insn.op_str, 0) == pop, f"wrong cleanup at {seg:04X}:{ret:04X}")

    lib = vuv.build_shared_library(SOURCES, [], obj_cache_dir=obj_cache, compile_jobs=1)
    lib.pr_test_u25_entry24_register.argtypes = [ct.c_int]
    lib.pr_test_u25_entry24_register.restype = ct.c_int
    services = {t: getattr(lib, rtl_symbol(t)) for t in EXECUTED}
    for fn in services.values():
        fn.argtypes = [ct.c_void_p]
        fn.restype = ct.c_int
    reg_map = (*vuv.UC_REGS, ("flags", UC_X86_REG_EFLAGS))
    rng = random.Random(0x2520CC)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, vuv.RAM_SIZE + 0x10000)
    mask = vuv.RAM_SIZE - 1
    observed_starts, observed_outcomes, observed_targets = set(), set(), set()
    observed_sites = collections.Counter()
    addresses = {((seg + loader.load_base) << 4) + off: (seg, off) for seg, off in BOUNDARIES}
    need(len(addresses) == len(BOUNDARIES), "boundary address collision")
    hit, previous = None, None
    original_log = []

    def phys(seg, off):
        return ((seg << 4) + (off & 0xFFFF)) & mask

    def get_regs():
        return {name: uc.reg_read(reg) & 0xFFFF for name, reg in reg_map}

    def set_regs(regs):
        for name, reg in reg_map:
            uc.reg_write(reg, regs[name])

    def pascal(read8, p):
        return bytes(read8((p + i) & mask) for i in range(1, read8(p) + 1))

    def boundary(target, regs, read8, write8, log):
        ss, sp = regs["ss"], regs["sp"]
        _, pop, arg_size = BOUNDARIES[target]

        def word(delta):
            p = phys(ss, sp + delta)
            return read8(p) | (read8((p + 1) & mask) << 8)

        frame = tuple(word(delta) for delta in range(0, 4 + arg_size, 2))
        site = frame[0] - 5
        need(CALLS.get(site) == target and frame[1] == cpu.cs, f"{label}: bad target/return pair at {target}")
        log.append((site, target, tuple(regs[name] for name, _ in reg_map), frame))
        if target == STR:
            need(frame[2] == 3 and frame[5:] == (0, amount, 0), f"{label}: Str maximum, width or value")
        if target in EXECUTED:
            return
        if target in (PROMPT, PRINT):
            expected = literal(0x20A9) if target == PROMPT else expected_message
            need(pascal(read8, phys(frame[3], frame[2])) == expected, f"{label}: incorrect string at {site:04X}")
        if target == PRINT:
            need(frame[4] & 0xFF == did_prompt and tuple(w & 0xFF for w in frame[5:]) == (0x0F, 0x16, 0x26, 0x11, 1),
                 f"{label}: printer arguments")
        if target == DAMAGE:
            need(frame[2] & 0xFF == amount & 0xFF and frame[3:] == (record_off, record_seg), f"{label}: damage arguments")
        if target == CLEAR:
            # Simulate only a changed late input to the next boundary, not drawing.
            for i, b in enumerate(struct.pack("<HH", *replacement)):
                write8(phys(regs["ds"], 0x5D92 + i), b)
        if target == DISPLAY:
            need(frame[2:] == replacement, f"{label}: late display pointer was not reloaded")
        regs["ax"], regs["bx"], regs["cx"], regs["dx"] = 0xA000 | (site & 0xFFF), 0xB711, 0x8080, 0x9040
        regs["si"], regs["di"], regs["es"] = 0xCCC1, 0x3301, 0x3500
        regs["flags"] = 0x0683 if site & 1 else 0x0A12
        regs["sp"] = (sp + 4 + pop) & 0xFFFF
        regs["ip"], regs["cs"] = frame[:2]

    def on_code(_uc, address, _size, _data):
        nonlocal hit, previous
        if address in addresses:
            target = addresses[address]
            if target in EXECUTED:
                boundary(target, get_regs(), lambda p: uc.mem_read(p, 1)[0], None, original_log)
            else:
                hit = target
                uc.emu_stop()
            return
        ip = address - (cpu.cs << 4)
        if not ENTRY <= ip < END:
            return
        observed_starts.add(ip)
        if previous in branches:
            taken, fall = branches[previous]
            need(ip in (taken, fall), f"{label}: wrong successor at {previous:04X}")
            observed_outcomes.add((previous, ip == taken))
        previous = ip

    uc.hook_add(UC_HOOK_CODE, on_code)
    for index, (label, (kind, limit, amount, row_value, name_length)) in enumerate(CASES.items()):
        cpu, ram, ega, bindings, stop = vuv.make_trial_world(rng, loader, row, index, {}, lib)
        record_off, record_seg = 0x1C00, 0x3800
        record = phys(record_seg, record_off)
        record_name = bytes(0x41 + i % 26 for i in range(name_length))
        ram[record:record + len(record_name) + 1] = bytes((len(record_name),)) + record_name
        ram[record + 0x10C], ram[record + 0x11B] = kind, limit
        struct.pack_into("<HHH", ram, phys(cpu.ss, cpu.sp + 4), record_off, record_seg, amount)
        ram[phys(cpu.ds, 0x5E24)], ram[phys(cpu.ds, 0x5E25)] = 0x12, row_value
        struct.pack_into("<HH", ram, phys(cpu.ds, 0x5D92), 0x2100, 0x3710)
        replacement = (0x3478, 0x3780)
        cpu.flags = 0x0203
        ram_init = bytes(ram)

        def literal(off):
            return pascal(ram_init.__getitem__, phys(cpu.cs, off))

        did_prompt = int(row_value > 0x16)
        number = str(amount).encode("ascii")[:3]  # Str width is zero; maximum length is three.
        suffix = literal(0x2089) + number + literal(0x2096) if limit + 10 >= amount else literal(0x2081)
        expected_message = (literal(0x207E) + record_name + suffix)[:255]
        original_log, previous = [], None
        uc.mem_write(0, ram_init)
        uc.mem_write(vuv.RAM_SIZE, ram_init[:0x10000])
        set_regs({name: getattr(cpu, name) for name, _ in reg_map})
        pc = phys(cpu.cs, ENTRY)
        for _ in range(6):
            hit = None
            uc.emu_start(pc, stop, count=10000)
            if hit is None:
                break
            regs = get_regs()
            boundary(hit, regs, lambda p: uc.mem_read(p, 1)[0], lambda p, b: uc.mem_write(p, bytes((b,))), original_log)
            set_regs(regs)
            pc = phys(regs["cs"], regs["ip"])
        else:
            raise ValueError(f"{label}: too many scripted boundaries")
        expected_regs = get_regs()
        need(phys(expected_regs["cs"], expected_regs["ip"]) == stop and expected_regs["bp"] == cpu.bp and
             expected_regs["sp"] == (cpu.sp + 10) & 0xFFFF, f"{label}: original failed to restore the far frame")
        expected_ram = bytes(uc.mem_read(0, vuv.RAM_SIZE))
        observed_sites.update(site for site, *_ in original_log)
        observed_targets.update(target for _, target, *_ in original_log)
        need(expected_ram[phys(cpu.ds, 0x5E24)] == (0x12 if kind == 6 else 0x26) and
             expected_ram[phys(cpu.ds, 0x5E25)] == (0x11 if kind != 6 and did_prompt else row_value),
             f"{label}: cursor result")
        need(kind != 6 or not original_log, f"{label}: early return unexpectedly called a callee")

        for use_lift, name in ((1, "Batch16a"), (0, "readable")):
            ram_c = (ct.c_uint8 * vuv.RAM_SIZE).from_buffer_copy(ram_init)
            cpu_c, ega_c = vuv.PrCpu.from_buffer_copy(cpu), vuv.PrEga.from_buffer_copy(ega)
            log, errors = [], []

            def fallback(vm, seg, runtime_cs, ip, is_far, _ctx):
                try:
                    target = (seg, ip)
                    c = ct.cast(vm, ct.POINTER(vuv.PrCpu)).contents
                    need(is_far and c.cs == runtime_cs, f"{label}: wrong call type/CS for {target}")
                    regs = {field: getattr(c, field) for field, _ in reg_map}
                    boundary(target, regs, ram_c.__getitem__, ram_c.__setitem__, log)
                    if target in services:
                        return services[target](vm)
                    for field, value in regs.items():
                        setattr(c, field, value)
                    return 0
                except Exception as exc:  # ctypes cannot propagate callback exceptions.
                    errors.append(str(exc))
                    return 1

            need(lib.pr_test_u25_entry24_register(use_lift) == 0, "checker registry failure")
            bindings_c = (vuv.PrBinding * len(bindings))(*(vuv.PrBinding(*b) for b in bindings))
            status = lib.pr_vm_harness_exec(UNIT, ENTRY, loader.load_base, bindings_c, len(bindings), ct.byref(cpu_c),
                                            ram_c, ct.byref(ega_c), None, None, 50000, vuv.FALLBACK_FN(fallback),
                                            None, vuv.INT_SERVICE_FN(0), None, None, None)
            need(status == 0 and not errors, f"{label}/{name}: status {status}, {errors}")
            need(len(log) == len(original_log), f"{label}/{name}: {len(log)} calls, expected {len(original_log)}")
            for expected, got in zip(original_log, log):
                need(expected == got, f"{label}/{name}: expected boundary {expected}, got {got}")
            for field, expected in expected_regs.items():
                got = getattr(cpu_c, field)
                need(got == expected, f"{label}/{name}: {field} {got:04X}, expected {expected:04X}")
            got_ram = bytes(ram_c)
            if got_ram != expected_ram:
                first = next(i for i, (a, b) in enumerate(zip(got_ram, expected_ram)) if a != b)
                raise ValueError(f"{label}/{name}: RAM {first:05X}: got {got_ram[first]:02X}, expected {expected_ram[first]:02X}")
            need(bytes(ega_c) == bytes(ega), f"{label}/{name}: unexpected EGA change")

    need(observed_starts == starts, f"missing instruction starts: {sorted(starts - observed_starts)}")
    expected_outcomes = {(site, taken) for site in branches for taken in (True, False)}
    need(observed_outcomes == expected_outcomes, f"missing branch outcomes: {sorted(expected_outcomes - observed_outcomes)}")
    need(set(observed_sites) == set(CALLS), f"missing call sites: {sorted(set(CALLS) - observed_sites.keys())}")
    need(observed_targets == set(BOUNDARIES), f"missing call targets: {sorted(set(BOUNDARIES) - observed_targets)}")
    visits = sum(observed_sites.values())
    need(visits == EXPECTED_VISITS, f"boundary visit count: expected {EXPECTED_VISITS}, observed {visits}")
    print(f"THREE_WAY_OK: {len(CASES)} cases; {len(starts)}/130 starts; {len(observed_outcomes)}/6 outcomes; "
          f"{visits} visits at {len(observed_sites)}/17 far sites and {len(observed_targets)}/9 targets; "
          "full CPU/FLAGS/RAM; zero credit")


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
