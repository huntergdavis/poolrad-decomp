#!/usr/bin/env python3
"""Static-fact and per-instruction Unicorn 8086 checker for GAME.OVR unit 0x3C6 +02D5 (OVL_03C6_02D5).

The lifted body src/recovered/overlay_u3c6_02d5_cpu.c is checked in two steps against the owner media:

1. Static facts of the original body: bounds, SHA-256, instruction census, the three near calls, the one
   far call through overlay stub 03E9:0039, the two conditional branches, the single RETF 4 and the one
   relocation site. Any difference stops the run before the differential.
2. The per-instruction differential of tools/overlay/verify_insn_vm.py (docs/re/INSN_PROBE.md): every
   decoded instruction start must agree with the original on every injected state, and both outcomes of
   both conditional branches must be observed.

No callee is lifted here. A call is compared at the callee's entry; docs/re/OVL_03C6_02D5_CPU.md lists
the callees and their status.
"""

import argparse
import collections
import ctypes as ct
import hashlib
import json
from pathlib import Path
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
    return (f"STATIC_FACTS_OK: {BODY_BYTES} bytes, {INSTRUCTIONS} instructions, 3 near calls, 1 far call, "
            f"2 conditional branches, RETF 4, 1 relocation site")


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
    for row_id in passed:
        print(f"ROW_EXECUTED {row_id} PASS")
    return 0 if passed == list(CHECKER_ROWS) else 1


if __name__ == "__main__":
    raise SystemExit(main())
