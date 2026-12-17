#!/usr/bin/env python3
"""Static-fact, per-instruction and whole-function Unicorn 8086 checker for GAME.OVR unit 0x3C6 +02D5.

The lifted body src/recovered/overlay_u3c6_02d5_cpu.c (OVL_03C6_02D5) is checked in three steps against the
owner media:

1. Static facts of the original body: bounds, SHA-256, instruction census, the three near calls, the one
   far call through overlay stub 03E9:0039, the two conditional branches, the single RETF 4 and the one
   relocation site. Any difference stops the run before the differential.
2. The per-instruction differential of tools/overlay/verify_insn_vm.py (docs/re/INSN_PROBE.md): every
   decoded instruction start must agree with the original on every injected state, and both outcomes of
   both conditional branches must be observed.

3. A whole-function oracle: the original and the committed, unmodified C body each run from the entry
   to the outer RETF. The four callees are intercepted at their entries on both sides and replaced by
   the same scripted stand-in, which records the CPU state and stack arguments it was entered with,
   applies the case's outputs and register clobbers, and returns as the real callee's RETF n does.
   Every interception, the final CPU state and all of RAM must agree, and the cases together must
   reach every instruction start and both outcomes of both branches from the entry.

No callee body runs in any step. docs/re/OVL_03C6_02D5_CPU.md lists the callees and their status; step 1
checks that each callee body in the media is the body main already records.
"""

import argparse
import collections
import csv
import ctypes as ct
import hashlib
import json
from pathlib import Path
import random
import struct
import sys
import tempfile

CHECKER_ROWS = ("OVL_03C6_02D5",)
ROOT = Path(__file__).resolve().parents[2]
RTL_MANIFEST = "docs/re/vm_borland_rtl_manifest.json"
MANIFEST = "docs/re/vm_ovl03c6_02d5_manifest.json"
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/overlay_u3c6_02d5_cpu.c",
)

UNIT = 0x03C6
ENTRY = 0x02D5
END = 0x03A0
BODY_BYTES = 203
BODY_SHA256 = "8d55da12dd956adfe6c2e2eee7859597616bc35cd4959614dd456162e489ff40"
INSTRUCTIONS = 87
MNEMONICS = {
    "mov": 31, "push": 21, "shl": 6, "les": 5, "xor": 5, "cwde": 4, "sub": 3, "call": 3, "lea": 2,
    "cmp": 1, "jbe": 1, "or": 1, "je": 1, "lcall": 1, "pop": 1, "retf": 1,
}
NEAR_CALLS = ((0x030F, 0x052B), (0x0325, 0x04BE), (0x0345, 0x071A))   # each preceded by PUSH CS
FAR_CALL = (0x0395, 0x03E9, 0x0039)                                   # site, stub segment, stub offset
FAR_CALL_TARGET = (0x03CE, 0x04FC)                                    # what that stub entry resolves to
BRANCHES = ((0x032C, "jbe", 0x039A), (0x034A, "je", 0x039A))
RETURN = (0x039D, "retf", "4")
RELOCATION_SITES = (0x0398,)                                          # the far call's segment word
ENTRY_STUB = (0x03E0, 0x0034)                                         # the stub entry that reaches this body

# Callees: id, canonical unit, entry, bytes its RETF pops, body bytes, body SHA-256, where main records that hash.
CALLEES = (
    ("OVL_03C6_052B", 0x03C6, 0x052B, 6, 446,
     "f3c419e8a8630c4fd23eaa3789a9c660a72fcf08186aa4c116645ad78000a761", "docs/re/vm_batch6a_manifest.json"),
    ("OVL_03C6_04BE", 0x03C6, 0x04BE, 12, 109,
     "bf1db9df7666fe7c5615d826c14442fd10e08f768289f65ebfd3ac10daf2027e", "docs/re/reviewed_function_identities.csv"),
    ("OVL_03C6_071A", 0x03C6, 0x071A, 6, 186,
     "97c632304df8ce07a32c07045300b149df14dbd48c88d52a96c51f61dfbb9b2c", "docs/re/reviewed_function_identities.csv"),
    ("OVL_03CE_04FC", 0x03CE, 0x04FC, 10, 324,
     "22e43a3087551f5396eac5786c4ce7aa528c2c99c67897bc273f760149ba91be", "docs/re/reviewed_function_identities.csv"),
)
WHOLE_SEED = 0x02D5C0DE


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_ovl03c6_02d5")
        getattr(lib, "pr_vm_harness_exec")


def check(condition, message):
    if not condition:
        raise SystemExit(f"STATIC_FACT_MISMATCH: {message}")


def static_facts():
    """Assert the pinned facts of the original body against the read-only media."""
    import lift_unit_vm as luv  # noqa: E402
    catalog = luv.load_binary_catalog()          # verifies the pinned START.EXE and GAME.OVR digests
    row = catalog["functions"]["OVL_03C6_02D5"]
    span = row["span"]
    check((row["seg"], row["offset"], row["bound_bytes"]) == (UNIT, ENTRY, BODY_BYTES), "unit, entry or bound")
    check(len(span) == BODY_BYTES and hashlib.sha256(span).hexdigest() == BODY_SHA256, "body SHA-256")
    insns = sorted(luv.decode_cfg(span, ENTRY), key=lambda i: i.address)
    check(len(insns) == INSTRUCTIONS, f"instruction count {len(insns)}")
    check(sum(i.size for i in insns) == BODY_BYTES and insns[-1].address + insns[-1].size == END,
          "instructions do not tile [02D5,03A0)")
    check(dict(collections.Counter(i.mnemonic for i in insns)) == MNEMONICS, "mnemonic census")
    by_addr = {i.address: i for i in insns}
    for site, target in NEAR_CALLS:
        ins = by_addr.get(site)
        check(ins is not None and ins.mnemonic == "call" and int(ins.op_str, 0) == target, f"near call at +{site:04X}")
        before = max(a for a in by_addr if a < site)
        check((by_addr[before].mnemonic, by_addr[before].op_str) == ("push", "cs"), f"PUSH CS before +{site:04X}")
    site, seg, off = FAR_CALL
    ins = by_addr.get(site)
    check(ins is not None and ins.mnemonic == "lcall"
          and [int(x, 0) for x in ins.op_str.split(",")] == [seg, off], "far call at +0395")
    check(catalog["stub_map"].get((seg, off)) == FAR_CALL_TARGET, "stub 03E9:0039 target")
    for site, mnemonic, target in BRANCHES:
        ins = by_addr.get(site)
        check(ins is not None and ins.mnemonic == mnemonic and int(ins.op_str, 0) == target, f"branch at +{site:04X}")
    site, mnemonic, operand = RETURN
    check((by_addr[site].mnemonic, by_addr[site].op_str) == (mnemonic, operand) and insns[-1].address == site, "RETF 4")
    check(tuple(ENTRY + o for o in row["reloc_imm_offsets"]) == RELOCATION_SITES, "relocation sites")
    check(catalog["stub_map"].get(ENTRY_STUB) == (UNIT, ENTRY), "entry stub 03E0:0034")

    # Each callee body in the media is the body main already records, and returns with the RETF n the stand-in uses.
    identities = {r["id"]: r for r in csv.DictReader((ROOT / "docs/re/reviewed_function_identities.csv").open())}
    batch6a = {f["id"]: f for f in json.loads((ROOT / "docs/re/vm_batch6a_manifest.json").read_text())["functions"]}
    for cid, unit, entry, pop, nbytes, sha, recorded_in in CALLEES:
        crow = catalog["functions"][cid]
        check((crow["seg"], crow["offset"], crow["bound_bytes"]) == (unit, entry, nbytes), f"{cid} unit, entry or bound")
        check(hashlib.sha256(crow["span"]).hexdigest() == sha, f"{cid} body SHA-256 in the media")
        if recorded_in.endswith("reviewed_function_identities.csv"):
            check((identities[cid]["body_sha256"], int(identities[cid]["body_bytes"])) == (sha, nbytes),
                  f"{cid} differs from the identity ledger")
        else:
            check((batch6a[cid]["code_sha256"], int(batch6a[cid]["code_bytes"])) == (sha, nbytes),
                  f"{cid} differs from the batch 6a manifest")
        returns = {(i.mnemonic, int(i.op_str, 0)) for i in luv.decode_cfg(crow["span"], entry)
                   if i.mnemonic in ("ret", "retf", "iret")}
        check(returns == {("retf", pop)}, f"{cid} returns {sorted(returns)}, not RETF {pop}")
    return (f"STATIC_FACTS_OK: {BODY_BYTES} bytes, {INSTRUCTIONS} instructions, 3 near calls, 1 far call, "
            f"2 conditional branches, RETF 4, 1 relocation site; 4 callee bodies match main's records")


ARITH_FLAGS = 0x08D5        # CF PF AF ZF SF OF
CLOBBERED = ("ax", "bx", "cx", "dx", "si", "di", "es")   # what a Turbo Pascal far procedure may destroy


def stand_in(name, pop, regs, rd16, wr8, script):
    """The scripted callee, identical for both sides. `regs` is a dict the caller reads back.

    Returns the interception record: the callee, every register and FLAGS at its entry, and its stack arguments.
    """
    sp_lin = ((regs["ss"] << 4) + regs["sp"]) & 0xFFFFF
    ret_ip, ret_cs = rd16(sp_lin), rd16(sp_lin + 2)
    args = tuple(rd16(sp_lin + 4 + 2 * k) for k in range(pop // 2))
    record = (name, tuple(sorted(regs.items())), args)
    plan = script[name]
    if name == "OVL_03C6_04BE":
        # Stack, low to high: off4, seg4, off3, seg3, Y, X. The callee stores through both far pointers.
        wr8(((args[3] << 4) + args[2]) & 0xFFFFF, plan["b3"])
        wr8(((args[1] << 4) + args[0]) & 0xFFFFF, plan["b4"])
    for reg, value in zip(CLOBBERED, plan["clobber"]):
        regs[reg] = value
    if "al" in plan:
        regs["ax"] = (regs["ax"] & 0xFF00) | plan["al"]
    regs["flags"] = (regs["flags"] & ~ARITH_FLAGS & 0xFFFF) | (plan["flags"] & ARITH_FLAGS)
    regs["sp"] = (regs["sp"] + 4 + pop) & 0xFFFF
    regs["cs"], regs["ip"] = ret_cs, ret_ip
    return record


def whole_function_cases(rng):
    """Directed cases for the three paths, then seeded random ones."""
    cases = []
    edge = (0x00, 0x01, 0x7F, 0x80, 0xFF)
    for path in ("return_after_04be", "return_after_071a", "far_call"):
        for k in range(12):
            cases.append({
                "path": path, "x": edge[k % 5], "y": edge[(k // 5 + k) % 5], "gx": edge[(k + 2) % 5], "gy": edge[(k + 3) % 5],
                "slot": 0 if path == "return_after_04be" else (1, 2, 7, 0x10, 0x3F, 0xFF)[k % 6],
                "al": 0 if path == "return_after_071a" else (0x01, 0x80, 0xFF)[k % 3],
            })
    for _ in range(64):
        path = rng.choice(("return_after_04be", "return_after_071a", "far_call", "far_call"))
        cases.append({
            "path": path, "x": rng.randrange(256), "y": rng.randrange(256), "gx": rng.randrange(256), "gy": rng.randrange(256),
            "slot": 0 if path == "return_after_04be" else rng.randrange(1, 256),
            "al": 0 if path == "return_after_071a" else rng.randrange(1, 256),
        })
    for case in cases:
        case["b4"] = rng.randrange(256)
        case["bytes"] = [rng.randrange(256) for _ in range(4)]      # DS:[604A+s], DS:[6092+s], q[+9], p[+BF]
        case["script"] = {cid: {"clobber": [rng.randrange(0x10000) for _ in CLOBBERED], "flags": rng.randrange(0x10000)}
                          for cid, *_ in CALLEES}
        case["script"]["OVL_03C6_04BE"].update(b3=case["slot"], b4=case["b4"])
        case["script"]["OVL_03C6_071A"]["al"] = case["al"]
    return cases


def whole_function(body_source=SOURCES[5], obj_cache=None):
    """Entry-to-return differential with the four callees intercepted at their entries. Returns the summary line."""
    import lift_unit_vm as luv  # noqa: E402
    import verify_unicorn_vm as vuv  # noqa: E402
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE  # noqa: E402
    import unicorn.x86_const as UX  # noqa: E402

    def fail(message):
        raise SystemExit(f"WHOLE_FUNCTION_MISMATCH: {message}")

    manifests = [json.loads((ROOT / RTL_MANIFEST).read_text()), json.loads((ROOT / MANIFEST).read_text())]
    row = manifests[1]["functions"][0]
    all_rows = {(int(f["canonical_seg"], 16), int(f["offset"], 16)): f for m in manifests for f in m["functions"]}
    lib = vuv.build_shared_library(["src/vm/pr_borland_rtl.c", body_source], ["pr_vm_register_ovl03c6_02d5"],
                                   obj_cache_dir=obj_cache)
    loader = vuv.MediaImageLoader()
    insns = luv.decode_cfg(loader.raw_function_bytes(row), ENTRY)
    starts = {i.address for i in insns}
    branch_map = vuv._extract_branch_map(insns)
    by_key = {(unit, entry): (cid, pop) for cid, unit, entry, pop, *_ in CALLEES}

    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, vuv.RAM_SIZE + 0x10000)
    state = {"cs": 0, "hit": None, "pending": None, "pcs": set(), "outcomes": set(), "intercepts": {}}

    def on_code(_uc, address, _size, _data):
        if address in state["intercepts"]:
            state["hit"] = state["intercepts"][address]
            _uc.emu_stop()
            return
        ip = address - (state["cs"] << 4)
        if ENTRY <= ip < END:
            if state["pending"] is not None:
                site, target, fall = state["pending"]
                state["pending"] = None
                if ip == target:
                    state["outcomes"].add((site, True))
                if ip == fall:
                    state["outcomes"].add((site, False))
            state["pcs"].add(ip)
            if ip in branch_map:
                state["pending"] = (ip, *branch_map[ip])

    uc.hook_add(UC_HOOK_CODE, on_code)
    rng = random.Random(WHOLE_SEED)
    cases = whole_function_cases(rng)
    paths = collections.Counter()
    interceptions = 0
    for number, case in enumerate(cases):
        cpu, ram, ega, bindings, stop_lin = vuv.make_trial_world(rng, loader, row, number, all_rows, lib)
        ds, es, ss, sp, s = cpu.ds << 4, cpu.es << 4, cpu.ss << 4, cpu.sp, case["slot"]
        struct.pack_into("<HH", ram, ss + sp + 4, case["y"] | (rng.randrange(256) << 8), case["x"] | (rng.randrange(256) << 8))
        g_off, g_seg = struct.unpack_from("<HH", ram, ds + 0x6716)
        ram[((g_seg << 4) + g_off + 2) & 0xFFFFF] = case["gx"]
        ram[((g_seg << 4) + g_off + 3) & 0xFFFFF] = case["gy"]
        struct.pack_into("<HH", ram, ds + 0x65B9 + 4 * s, 0x2000, cpu.es)        # slot record p at ES:2000
        struct.pack_into("<HH", ram, es + 0x2000 + 0x108, 0x2400, cpu.es)        # p[+108h] -> q at ES:2400
        ram[ds + 0x604A + s], ram[ds + 0x6092 + s], ram[es + 0x2400 + 9], ram[es + 0x2000 + 0xBF] = case["bytes"]
        ram_init = bytes(ram)
        runtime = {b: a for a, b in bindings}                                     # canonical unit -> runtime CS
        state.update(cs=cpu.cs, hit=None, pending=None)
        state["intercepts"] = {(runtime[unit] << 4) + entry: (unit, entry) for unit, entry in by_key}
        if len(state["intercepts"]) != len(CALLEES):
            fail(f"case {number}: callee entry addresses collide")

        # Original: run to the next interception or to the return sentinel.
        uc.mem_write(0, ram_init)
        uc.mem_write(vuv.RAM_SIZE, ram_init[:0x10000])
        for name, ucreg in vuv.UC_REGS:
            uc.reg_write(ucreg, getattr(cpu, name))
        uc.reg_write(UX.UC_X86_REG_EFLAGS, cpu.flags)
        original_log, pc_lin = [], (cpu.cs << 4) + cpu.ip
        for _ in range(len(CALLEES) + 1):
            state["hit"] = None
            uc.emu_start(pc_lin, stop_lin)
            if state["hit"] is None:
                break
            cid, pop = by_key[state["hit"]]
            regs = {name: uc.reg_read(ucreg) & 0xFFFF for name, ucreg in vuv.UC_REGS}
            regs["flags"] = uc.reg_read(UX.UC_X86_REG_EFLAGS) & 0xFFFF
            original_log.append(stand_in(
                cid, pop, regs, lambda a: struct.unpack("<H", bytes(uc.mem_read(a, 2)))[0],
                lambda a, v: uc.mem_write(a, bytes([v])), case["script"]))
            for name, ucreg in vuv.UC_REGS:
                uc.reg_write(ucreg, regs[name])
            uc.reg_write(UX.UC_X86_REG_EFLAGS, regs["flags"])
            pc_lin = (regs["cs"] << 4) + regs["ip"]
        else:
            fail(f"case {number}: the original made more than {len(CALLEES)} calls")
        o_regs = {name: uc.reg_read(ucreg) & 0xFFFF for name, ucreg in vuv.UC_REGS}
        o_flags = uc.reg_read(UX.UC_X86_REG_EFLAGS) & 0xFFFF
        if (o_regs["cs"] << 4) + o_regs["ip"] != stop_lin:
            fail(f"case {number}: the original did not reach the return sentinel")
        o_ram = bytes(uc.mem_read(0, vuv.RAM_SIZE))

        # Lifted C: the same stand-in, entered through pr_vm's unmapped-call hook.
        cpu_c = vuv.PrCpu()
        ct.memmove(ct.byref(cpu_c), ct.byref(cpu), ct.sizeof(vuv.PrCpu))
        ram_c = (ct.c_uint8 * vuv.RAM_SIZE).from_buffer_copy(ram_init)
        ega_c = vuv.PrEga()
        ct.memmove(ct.byref(ega_c), ct.byref(ega), ct.sizeof(vuv.PrEga))
        c_log, c_errors = [], []

        def on_unmapped(vm, canonical_seg, _target_cs, target_ip, _is_far, _ctx):
            try:
                if (canonical_seg, target_ip) not in by_key:
                    return 3
                cid, pop = by_key[(canonical_seg, target_ip)]
                vm_cpu = ct.cast(vm, ct.POINTER(vuv.PrCpu)).contents      # pr_vm begins with its pr_cpu
                regs = {name: getattr(vm_cpu, name) for name, _ in vuv.UC_REGS}
                regs["flags"] = vm_cpu.flags

                def wr8(a, v):
                    ram_c[a] = v
                c_log.append(stand_in(cid, pop, regs, lambda a: ram_c[a] | (ram_c[(a + 1) & 0xFFFFF] << 8), wr8, case["script"]))
                for name, _ in vuv.UC_REGS:
                    setattr(vm_cpu, name, regs[name])
                vm_cpu.flags = regs["flags"]
                return 0
            except Exception as exc:  # noqa: BLE001 - an exception cannot cross the ctypes callback
                c_errors.append(repr(exc))
                return 1

        bind_arr = (vuv.PrBinding * len(bindings))(*[vuv.PrBinding(a, b) for a, b in bindings])
        callee_seg, callee_off = ct.c_uint16(0), ct.c_uint16(0)
        rc = lib.pr_vm_harness_exec(
            ct.c_uint16(UNIT), ct.c_uint16(ENTRY), ct.c_uint16(loader.load_base), bind_arr, ct.c_size_t(len(bindings)),
            ct.byref(cpu_c), ram_c, ct.byref(ega_c), None, None, ct.c_uint64(100000),
            vuv.FALLBACK_FN(on_unmapped), None, vuv.INT_SERVICE_FN(0), None, ct.byref(callee_seg), ct.byref(callee_off))
        if c_errors or rc != 0:
            fail(f"case {number}: C returned status {rc} {c_errors} (callee {callee_seg.value:04X}:{callee_off.value:04X})")

        if c_log != original_log:
            for index, (c_rec, o_rec) in enumerate(zip(c_log, original_log)):
                if c_rec != o_rec:
                    fail(f"case {number}: interception {index} differs: C {c_rec[0]} args {c_rec[2]} vs original {o_rec[0]} args {o_rec[2]}"
                         + ("" if c_rec[1] == o_rec[1] else " (registers or FLAGS at entry differ)"))
            fail(f"case {number}: C made {len(c_log)} calls, the original {len(original_log)}")
        for name, _ in vuv.UC_REGS:
            if getattr(cpu_c, name) != o_regs[name]:
                fail(f"case {number}: final {name} C=0x{getattr(cpu_c, name):04X} original=0x{o_regs[name]:04X}")
        if cpu_c.flags != o_flags:
            fail(f"case {number}: final FLAGS C=0x{cpu_c.flags:04X} original=0x{o_flags:04X}")
        if bytes(ram_c) != o_ram:
            fail(f"case {number}: final RAM differs")
        if bytes(ega_c) != bytes(ega):
            fail(f"case {number}: C changed the EGA model")
        expected_calls = {"return_after_04be": 2, "return_after_071a": 3, "far_call": 4}[case["path"]]
        if len(original_log) != expected_calls or [r[0] for r in original_log] != [c[0] for c in CALLEES][:expected_calls]:
            fail(f"case {number}: path {case['path']} made calls {[r[0] for r in original_log]}")
        paths[case["path"]] += 1
        interceptions += len(original_log)

    expected_outcomes = {(site, taken) for site in branch_map for taken in (True, False)}
    if state["pcs"] != starts or state["outcomes"] != expected_outcomes:
        fail(f"coverage from the entry: {len(state['pcs'] & starts)}/{len(starts)} starts, "
             f"{len(state['outcomes'] & expected_outcomes)}/{len(expected_outcomes)} branch outcomes")
    return (f"WHOLE_FUNCTION_OK: {len(cases)} entry-to-return cases agree "
            f"({paths['return_after_04be']} return after +04BE, {paths['return_after_071a']} return after +071A, "
            f"{paths['far_call']} through the far call); {interceptions} callee interceptions compared; "
            f"{len(starts)}/{len(starts)} instruction starts and {len(expected_outcomes)}/{len(expected_outcomes)} "
            f"branch outcomes reached from the entry")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")
    parser.add_argument("--states", type=int, default=64, help="Random states per instruction, on top of the directed branch states")
    parser.add_argument("--workers", type=int, default=1)
    parser.add_argument("--obj-cache", type=Path, default=None)
    parser.add_argument("--report-json", type=Path, default=None)
    args = parser.parse_args()

    if args.compile_only:
        compile_and_bind(obj_cache=args.obj_cache, workers=args.workers)
        print("CHECKER_BUILD_OK")
        return 0

    manifest_sources = json.loads((ROOT / MANIFEST).read_text())["c_sources"]
    if list(SOURCES[5:]) != manifest_sources:
        raise SystemExit("SOURCES differs from the manifest c_sources; refusing to run")

    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    print(static_facts())
    import verify_insn_vm as viv  # noqa: E402

    res = viv.verify_manifest(
        [ROOT / RTL_MANIFEST, ROOT / MANIFEST],
        target_ids=set(CHECKER_ROWS),
        states=args.states,
        workers=args.workers,
        obj_cache_dir=args.obj_cache,
    )
    if args.report_json is not None:
        args.report_json.write_text(json.dumps(res, indent=1, sort_keys=True) + "\n")
    passed = [row["id"] for row in res["rows"] if row["status"] == "PASS"]
    if passed != list(CHECKER_ROWS):
        return 1
    print(whole_function(obj_cache=args.obj_cache))
    for row_id in passed:
        print(f"ROW_EXECUTED {row_id} PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
