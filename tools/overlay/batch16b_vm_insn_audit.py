#!/usr/bin/env python3
"""Per-instruction Unicorn 8086 differential checker for 87 uncredited, uncovered pr_vm overlay rows.

Rows: units 0x0038, 0x005E, 0x0068, 0x006A, 0x006C. Each row passes only when verify_insn_vm.py reports PASS for it: every decoded
instruction start agrees with the original on every injected state, both outcomes of every conditional
branch are observed, and no instruction is left unprobed (docs/re/INSN_PROBE.md). No callee is lifted
in this batch: a call is compared at the callee's entry, so the rows need no closure.
"""

import argparse
import ctypes as ct
import json
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = (
    "OVL_0038_07E0", "OVL_0038_0A65", "OVL_0038_0B1B", "OVL_0038_0BCF", "OVL_0038_0FAC",
    "OVL_0038_1086", "OVL_0038_1168", "OVL_0038_12FB", "OVL_0038_1399", "OVL_0038_14EB",
    "OVL_0038_1545", "OVL_0038_15EB", "OVL_0038_1699", "OVL_0038_16BB", "OVL_0038_176F",
    "OVL_0038_18B5", "OVL_0038_1935", "OVL_0038_19D9", "OVL_0038_1A19", "OVL_0038_1A4C",
    "OVL_0038_1AAA", "OVL_0038_1BA8", "OVL_0038_1CAD", "OVL_0038_1E77", "OVL_0038_2122",
    "OVL_0038_23A4", "OVL_0038_23C2", "OVL_0038_23EC", "OVL_0038_2556", "OVL_0038_2610",
    "OVL_0038_2730", "OVL_0038_2866", "OVL_0038_28BF", "OVL_0038_2BC8", "OVL_0038_2C1C",
    "OVL_0038_2EDA", "OVL_0038_2F57", "OVL_0038_30A5", "OVL_005E_0000", "OVL_005E_0123",
    "OVL_005E_0191", "OVL_005E_02F9", "OVL_005E_0627", "OVL_005E_0712", "OVL_005E_08B2",
    "OVL_005E_0C6A", "OVL_005E_0D23", "OVL_005E_0E82", "OVL_005E_1085", "OVL_005E_116A",
    "OVL_005E_1406", "OVL_005E_1884", "OVL_005E_1E16", "OVL_005E_20C3", "OVL_005E_2414",
    "OVL_005E_26B0", "OVL_005E_2908", "OVL_005E_2998", "OVL_005E_2AA0", "OVL_005E_2C3D",
    "OVL_005E_2DFA", "OVL_005E_3389", "OVL_005E_3558", "OVL_005E_37E4", "OVL_005E_39D2",
    "OVL_005E_3A86", "OVL_005E_3B93", "OVL_0068_073B", "OVL_0068_0818", "OVL_0068_0989",
    "OVL_0068_0D6D", "OVL_006A_036C", "OVL_006A_04A1", "OVL_006A_05A4", "OVL_006A_077A",
    "OVL_006A_090A", "OVL_006A_0B5B", "OVL_006A_0FBC", "OVL_006A_13F1", "OVL_006A_1780",
    "OVL_006A_18E5", "OVL_006A_1A97", "OVL_006A_1C59", "OVL_006A_1E6F", "OVL_006C_0161",
    "OVL_006C_056C", "OVL_006C_1F37",
)
ROOT = Path(__file__).resolve().parents[2]
RTL_MANIFEST = "docs/re/vm_borland_rtl_manifest.json"
MANIFEST = "docs/re/vm_batch16b_manifest.json"
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch16b/vm_ovl_0038_07e0_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_0a65_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_0b1b_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_0bcf_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_0fac_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1086_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1168_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_12fb_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1399_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_14eb_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1545_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_15eb_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1699_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_16bb_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_176f_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_18b5_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1935_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_19d9_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1a19_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1a4c_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1aaa_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1ba8_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1cad_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_1e77_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2122_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_23a4_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_23c2_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_23ec_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2556_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2610_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2730_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2866_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_28bf_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2bc8_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2c1c_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2eda_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_2f57_cpu.c",
    "src/recovered/batch16b/vm_ovl_0038_30a5_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0000_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0123_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0191_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_02f9_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0627_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0712_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_08b2_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0c6a_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0d23_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_0e82_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_1085_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_116a_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_1406_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_1884_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_1e16_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_20c3_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2414_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_26b0_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2908_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2998_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2aa0_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2c3d_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_2dfa_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_3389_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_3558_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_37e4_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_39d2_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_3a86_cpu.c",
    "src/recovered/batch16b/vm_ovl_005e_3b93_cpu.c",
    "src/recovered/batch16b/vm_ovl_0068_073b_cpu.c",
    "src/recovered/batch16b/vm_ovl_0068_0818_cpu.c",
    "src/recovered/batch16b/vm_ovl_0068_0989_cpu.c",
    "src/recovered/batch16b/vm_ovl_0068_0d6d_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_036c_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_04a1_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_05a4_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_077a_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_090a_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_0b5b_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_0fbc_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_13f1_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_1780_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_18e5_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_1a97_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_1c59_cpu.c",
    "src/recovered/batch16b/vm_ovl_006a_1e6f_cpu.c",
    "src/recovered/batch16b/vm_ovl_006c_0161_cpu.c",
    "src/recovered/batch16b/vm_ovl_006c_056c_cpu.c",
    "src/recovered/batch16b/vm_ovl_006c_1f37_cpu.c",
    "src/recovered/batch16b_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch16b")
        getattr(lib, "pr_vm_harness_exec")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")
    parser.add_argument("--states", type=int, default=6)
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
    totals = res["totals"]
    print(f"INSN_PROBE_ROWS: {len(passed)} of {len(CHECKER_ROWS)} rows PASS; "
          f"{totals['starts_agree']}/{totals['instructions']} instruction starts agree; "
          f"{totals['branch_outcomes_seen']}/{totals['branch_outcomes_expected']} branch outcomes; {totals['cases']} cases")
    return 0 if len(passed) == len(CHECKER_ROWS) else 1


if __name__ == "__main__":
    raise SystemExit(main())
