#!/usr/bin/env python3
"""Original-byte, Batch 16a, and readable-C differential for U25 entry 18."""

import argparse
import collections
import ctypes as ct
import json
from pathlib import Path
import random
import struct

CHECKER_ROWS = ("OVL_0025_1A6F",)
ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "docs/re/vm_batch16a_manifest.json"
SOURCES = (
    "src/vm/pr_borland_rtl.c",
    "src/recovered/batch16a/vm_ovl_0025_1a6f_cpu.c",
    "src/recovered/overlay_u25_entry18_1a6f.c",
    "tests/recovered/overlay_u25_entry18_1a6f_oracle.c",
)
UNIT, ENTRY, END = 0x0025, 0x1A6F, 0x1CC3
EXPECTED_BOUNDARY_VISITS = 31
SYSTEM = 0x0AF8
STRCMP, STRLOAD, GETMEM, MOVE, STRSTORE = ((SYSTEM, off) for off in (0x0C10, 0x0B0B, 0x023F, 0x0A3F, 0x0B25))
OVERLAY = (0x03E9, 0x0034)
CALLS = {
    0x1AB3: STRCMP, 0x1AEB: STRLOAD, 0x1AF7: OVERLAY, 0x1B31: GETMEM, 0x1B4A: MOVE,
    0x1B75: STRSTORE, 0x1C14: GETMEM, 0x1C39: MOVE, 0x1C69: GETMEM, 0x1C8E: MOVE,
}
# Encoded target -> (resolved target, RETF cleanup, full argument frame size).
BOUNDARIES = {
    STRCMP: (STRCMP, 8, 8), STRLOAD: (STRLOAD, 4, 8), OVERLAY: ((0x03CE, 0x01C8), 8, 8),
    GETMEM: (GETMEM, 2, 2), MOVE: (MOVE, 10, 10), STRSTORE: (STRSTORE, 10, 10),
}
EXECUTED = (STRCMP, STRLOAD, MOVE, STRSTORE)
# mode byte, original list length, auxiliary chain length, overlay replaces head
CASES = {
    "nil-mark-only": (0, 0, 0, False),
    "mark-matches-and-misses": (0, 3, 0, False),
    "append-no-auxiliary": (1, 1, 0, False),
    "append-one-auxiliary": (0xFF, 2, 1, False),
    "append-reloaded-list-and-reverse-three": (0x80, 2, 3, True),
}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def rtl_symbol(target):
    return f"pr_vm_body_res_{target[0]:04x}_{target[1]:04x}"


def compile_only(obj_cache):
    # Media-free, including when Capstone and Unicorn are unavailable.
    import tempfile
    import vm_build_cache as vbc

    core = ("src/vm/pr_vm.c", "src/vm/pr_vm_harness.c", "src/recovered/memory_bus.c", "src/recovered/ega_hw.c")
    with tempfile.TemporaryDirectory() as scratch:
        so = Path(scratch) / "lib1a6f.so"
        vbc.build_shared_object(core + SOURCES, so, root=ROOT, cache_dir=obj_cache, workers=1)
        lib = ct.CDLL(str(so))
        for symbol in ("pr_test_u25_entry18_register", "pr_vm_harness_exec", *(rtl_symbol(t) for t in EXECUTED)):
            getattr(lib, symbol)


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
    decoded_calls = {i.address: tuple(int(n, 0) for n in i.op_str.split(",")) for i in insns if i.mnemonic == "lcall"}
    manifest_calls = {int(c["site"], 16): (int(c["target_seg"], 16), int(c["target_off"], 16)) for c in row["calls"]}
    need(len(original) == 596 and ENTRY + len(original) == END and len(starts) == 191, "body census")
    need(len(branches) == 6 and decoded_calls == manifest_calls == CALLS, "branch or call census")
    need(insns[-1].mnemonic == "retf" and int(insns[-1].op_str, 0) == 2, "wrong caller RETF")
    decode = Cs(CS_ARCH_X86, CS_MODE_16)
    rtl_rows = json.loads((ROOT / "docs/re/vm_borland_rtl_manifest.json").read_text())["functions"]
    rtl = {(int(r["canonical_seg"], 16), int(r["offset"], 16)): r for r in rtl_rows}
    for target, (resolved, pop, _) in BOUNDARIES.items():
        need(loader.stub_targets.get(target, target) == resolved, f"wrong stub resolution for {target}")
        if target == GETMEM:
            # Normal return only; the other path transfers to SYSTEM's error tail.
            code, off = loader.raw_function_bytes(rtl[target]), target[1]
            rets = [i for i in decode.disasm(code, off) if i.address == 0x024B]
        elif target == OVERLAY:
            seg, off = resolved
            code = loader.units[seg]["raw_code"][off:off + 820]
            rets = [i for i in luv.decode_cfg(code, off) if i.mnemonic == "retf"]
        else:
            code, off = loader.raw_function_bytes(rtl[target]), target[1]
            rets = [i for i in luv.decode_cfg(code, off) if i.mnemonic == "retf"]
        need(bool(rets) and all(i.mnemonic == "retf" and int(i.op_str, 0) == pop for i in rets),
             f"wrong RETF cleanup for {target}")

    lib = vuv.build_shared_library(SOURCES, [], obj_cache_dir=obj_cache, compile_jobs=1)
    lib.pr_test_u25_entry18_register.argtypes = [ct.c_int]
    lib.pr_test_u25_entry18_register.restype = ct.c_int
    services = {target: getattr(lib, rtl_symbol(target)) for target in EXECUTED}
    for fn in services.values():
        fn.argtypes = [ct.c_void_p]
        fn.restype = ct.c_int
    reg_map = (*vuv.UC_REGS, ("flags", UC_X86_REG_EFLAGS))
    rng = random.Random(0x251A6F)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, vuv.RAM_SIZE + 0x10000)
    mask = vuv.RAM_SIZE - 1
    observed_starts, observed_branches = set(), set()
    observed_sites = collections.Counter()
    hit, prev = None, None
    targets_by_address, original_log = {}, []

    def phys(seg, off):
        return ((seg << 4) + (off & 0xFFFF)) & mask

    def addr(pair):
        off, seg = pair
        return phys(seg, off)

    def read_regs():
        return {name: uc.reg_read(reg) & 0xFFFF for name, reg in reg_map}

    def write_regs(regs):
        for name, reg in reg_map:
            uc.reg_write(reg, regs[name])

    def boundary(target, regs, read8, write8, log, allocation_requests):
        ss, sp = regs["ss"], regs["sp"]
        _, pop, arg_size = BOUNDARIES[target]

        def word(delta):
            p = phys(ss, sp + delta)
            return read8(p) | (read8((p + 1) & mask) << 8)

        frame = tuple(word(delta) for delta in range(0, 4 + arg_size, 2))
        site = frame[0] - 5
        need(CALLS.get(site) == target and frame[1] == cpu.cs, f"{label}: wrong frame at {target}: {frame}")
        log.append((site, target, tuple(regs[name] for name, _ in reg_map), frame))
        if target in EXECUTED:
            return
        if target == GETMEM:
            index = len(allocation_requests)
            need(index < len(allocations), f"{label}: too many allocations")
            size = 0x11D if index == 0 else 0x3F
            need(frame[2] == size and regs["ax"] == size, f"{label}: wrong GetMem size at {site:04X}")
            allocation_requests.append(size)
            regs["ax"], regs["dx"] = allocations[index]  # DX:AX is the scripted result.
        else:
            if replace_head:
                p = phys(regs["ds"], 0x5D96)
                for i, b in enumerate(struct.pack("<HH", *nodes[3])):
                    write8(p + i, b)
            regs["ax"], regs["dx"] = 0xB7DE, 0x62A2
        regs["bx"], regs["cx"], regs["si"], regs["di"], regs["es"] = 0xB711, 0x8080, 0xCCC1, 0x3301, 0x3500
        regs["flags"] = 0x0683 if site & 1 else 0x0A12
        regs["sp"] = (sp + 4 + pop) & 0xFFFF
        regs["ip"], regs["cs"] = frame[:2]

    def on_code(_uc, address, _size, _data):
        nonlocal hit, prev
        if address in targets_by_address:
            target = targets_by_address[address]
            if target in EXECUTED:
                boundary(target, read_regs(), lambda p: uc.mem_read(p, 1)[0], None, original_log, original_requests)
            else:
                hit = target
                uc.emu_stop()
            return
        ip = address - (cpu.cs << 4)
        if not ENTRY <= ip < END:
            return
        observed_starts.add(ip)
        if prev in branches:
            taken, fall = branches[prev]
            need(ip in (taken, fall), f"{label}: wrong successor at {prev:04X}")
            observed_branches.add((prev, ip == taken))
        prev = ip

    uc.hook_add(UC_HOOK_CODE, on_code)
    for number, (label, (mode, old_count, aux_count, replace_head)) in enumerate(CASES.items()):
        cpu, ram, ega, bindings, stop = vuv.make_trial_world(rng, loader, row, number, {}, lib)
        ssbase, dsbase = cpu.ss << 4, cpu.ds << 4
        record_size, aux_size = 0x11D, 0x3F
        nodes = [(0x1000 + i * 0x400, 0x3600) for i in range(5)]
        aux = [(0x0500 + i * 0x80, 0x3D00) for i in range(aux_count)]
        allocations = [(0x2000 + i * 0x200, 0x3E00) for i in range(1 + aux_count)] if mode else []
        current, template = (0x0800, 0x3A00), (0x1200, 0x3C00)
        struct.pack_into("<H", ram, ssbase + cpu.sp + 4, 0xCF00 | mode)
        for off, ptr in ((0x49D6, current), (0x5D92, template), (0x5D96, nodes[0] if old_count else (0, 0))):
            struct.pack_into("<HH", ram, dsbase + off, *ptr)
        ram[dsbase + 0x6F83], ram[dsbase + 0x84D4] = 0xD2, 0x8E
        ram[addr(template):addr(template) + record_size] = rng.randbytes(record_size)
        ram[addr(template):addr(template) + 4] = b"\x03Abc"
        struct.pack_into("<HH", ram, addr(template) + 0xC8, *(aux[0] if aux else (0, 0)))
        for i, pair in enumerate(nodes):
            p = addr(pair)
            ram[p:p + record_size] = rng.randbytes(record_size)
            ram[p:p + 4] = b"\x03Abc" if not (i & 1) else b"\x03Abd"
            ram[p + 0x10D] = 0xA5
            nxt = nodes[i + 1] if i + 1 < old_count or i == 3 else (0, 0)
            struct.pack_into("<HH", ram, p + 0x104, *nxt)
        for i, pair in enumerate(aux):
            p = addr(pair)
            ram[p:p + aux_size] = rng.randbytes(aux_size)
            struct.pack_into("<HH", ram, p + 0x2A, *(aux[i + 1] if i + 1 < aux_count else (0, 0)))
        for i, pair in enumerate(allocations):
            p = addr(pair)
            ram[p:p + (aux_size if i else record_size)] = rng.randbytes(aux_size if i else record_size)
        cpu.flags = 0x0603 if number % 2 else 0x0202
        ram_init = bytes(ram)
        targets_by_address = {phys(seg + loader.load_base, off): (seg, off) for seg, off in BOUNDARIES}
        need(len(targets_by_address) == len(BOUNDARIES), "boundary address collision")
        original_log, original_requests, prev = [], [], None
        uc.mem_write(0, ram_init)
        uc.mem_write(vuv.RAM_SIZE, ram_init[:0x10000])
        write_regs({name: getattr(cpu, name) for name, _ in reg_map})
        pc = phys(cpu.cs, ENTRY)
        for _ in range(16):
            hit = None
            uc.emu_start(pc, stop, count=10000)
            if hit is None:
                break
            regs = read_regs()
            boundary(hit, regs, lambda p: uc.mem_read(p, 1)[0], lambda p, b: uc.mem_write(p, bytes((b,))),
                     original_log, original_requests)
            write_regs(regs)
            pc = phys(regs["cs"], regs["ip"])
        else:
            raise ValueError(f"{label}: too many boundary stops")
        final_regs = read_regs()
        need(phys(final_regs["cs"], final_regs["ip"]) == stop and final_regs["bp"] == cpu.bp and
             final_regs["sp"] == (cpu.sp + 6) & 0xFFFF, f"{label}: original failed to restore its entry frame")
        final_ram = bytes(uc.mem_read(0, vuv.RAM_SIZE))
        observed_sites.update(site for site, *_ in original_log)
        need(final_ram[dsbase + 0x84D4] == 1 and
             struct.unpack_from("<h", final_ram, addr(current) + 0x5CC)[0] == (mode - 256 if mode & 0x80 else mode),
             f"{label}: mode/dirty result")
        for i in range(old_count):
            need(final_ram[addr(nodes[i]) + 0x10D] == (0 if i & 1 else 0xA5), f"{label}: mark result")
        need(len(original_requests) == len(allocations), f"{label}: allocation count")
        if mode:
            tail = nodes[4 if replace_head else old_count - 1]
            need(struct.unpack_from("<HH", final_ram, addr(tail) + 0x104) == allocations[0], f"{label}: appended link")
            need(struct.unpack_from("<HH", final_ram, addr(allocations[0]) + 0xC8) ==
                 (allocations[-1] if aux else (0, 0)), f"{label}: auxiliary head")
            for i in range(1, len(allocations)):
                need(struct.unpack_from("<HH", final_ram, addr(allocations[i]) + 0x2A) ==
                     (allocations[i - 1] if i > 1 else (0, 0)), f"{label}: reversed auxiliary link {i}")

        for use_lift, kind in ((1, "Batch16a"), (0, "readable")):
            ram_c = (ct.c_uint8 * vuv.RAM_SIZE).from_buffer_copy(ram_init)
            cpu_c, ega_c = vuv.PrCpu.from_buffer_copy(cpu), vuv.PrEga.from_buffer_copy(ega)
            log, allocation_requests, errors = [], [], []

            def fallback(vm, seg, runtime_cs, ip, is_far, _ctx):
                try:
                    target = (seg, ip)
                    c = ct.cast(vm, ct.POINTER(vuv.PrCpu)).contents
                    need(is_far and c.cs == runtime_cs, f"{label}: wrong dispatch kind/segment for {target}")
                    regs = {name: getattr(c, name) for name, _ in reg_map}
                    boundary(target, regs, ram_c.__getitem__, ram_c.__setitem__, log, allocation_requests)
                    if target in services:
                        return services[target](vm)
                    for name, value in regs.items():
                        setattr(c, name, value)
                    return 0
                except Exception as exc:  # ctypes cannot propagate callback exceptions.
                    errors.append(str(exc))
                    return 1

            need(lib.pr_test_u25_entry18_register(use_lift) == 0, "checker registration")
            bindings_c = (vuv.PrBinding * len(bindings))(*(vuv.PrBinding(*b) for b in bindings))
            st = lib.pr_vm_harness_exec(UNIT, ENTRY, loader.load_base, bindings_c, len(bindings), ct.byref(cpu_c),
                                        ram_c, ct.byref(ega_c), None, None, 50000, vuv.FALLBACK_FN(fallback),
                                        None, vuv.INT_SERVICE_FN(0), None, None, None)
            need(st == 0 and not errors, f"{label}/{kind}: status {st}: {errors}")
            need(len(log) == len(original_log), f"{label}/{kind}: {len(log)} calls, expected {len(original_log)}")
            for expected, got in zip(original_log, log):
                need(expected == got, f"{label}/{kind}: boundary mismatch: expected {expected!r}, got {got!r}")
            for name, expected in final_regs.items():
                got = getattr(cpu_c, name)
                need(got == expected, f"{label}/{kind}: {name} is {got:04X}, expected {expected:04X}")
            got_ram = bytes(ram_c)
            if got_ram != final_ram:
                first = next(i for i, (a, b) in enumerate(zip(got_ram, final_ram)) if a != b)
                raise ValueError(f"{label}/{kind}: RAM {first:05X}: got {got_ram[first]:02X}, expected {final_ram[first]:02X}")
            need(bytes(ega_c) == bytes(ega), f"{label}/{kind}: unexpected EGA change")

    expected_branches = {(site, taken) for site in branches for taken in (True, False)}
    need(observed_starts == starts, f"missing caller starts: {sorted(starts - observed_starts)}")
    need(observed_branches == expected_branches, f"missing branch outcomes: {sorted(expected_branches - observed_branches)}")
    need(set(observed_sites) == set(CALLS), f"missing call sites: {sorted(set(CALLS) - observed_sites.keys())}")
    visits = sum(observed_sites.values())
    need(visits == EXPECTED_BOUNDARY_VISITS,
         f"boundary visit count: expected {EXPECTED_BOUNDARY_VISITS}, observed {visits}")
    print(f"THREE_WAY_OK: {len(CASES)} cases; {len(starts)}/191 starts; {len(observed_branches)}/12 outcomes; "
          f"{visits} boundary visits at {len(observed_sites)}/10 sites; full CPU/FLAGS/RAM; zero credit")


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
