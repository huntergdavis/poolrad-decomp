#!/usr/bin/env python3
"""Per-instruction Unicorn 8086 differential checker for 89 uncredited, uncovered pr_vm overlay rows.

Rows: units 0x0017, 0x0019, 0x001C, 0x001E, 0x0020, 0x0023, 0x0025, 0x002F, 0x0031, 0x0033, 0x0036, 0x0038. Each row passes only when verify_insn_vm.py reports PASS for it: every decoded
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
    "OVL_0017_0000", "OVL_0017_0206", "OVL_0017_0627", "OVL_0019_00FD", "OVL_001C_0001",
    "OVL_001C_03B4", "OVL_001C_0450", "OVL_001C_0817", "OVL_001C_0856", "OVL_001C_0951",
    "OVL_001C_0994", "OVL_001C_0BD1", "OVL_001C_0C74", "OVL_001C_0F08", "OVL_001C_10D1",
    "OVL_001C_179B", "OVL_001C_19B0", "OVL_001C_1DB1", "OVL_001C_1EF8", "OVL_001C_25CB",
    "OVL_001C_2775", "OVL_001C_2AA2", "OVL_001C_2AC1", "OVL_001C_2B33", "OVL_001C_2B7E",
    "OVL_001C_2CCF", "OVL_001C_2DD3", "OVL_001C_2E10", "OVL_001C_2F2D", "OVL_001C_31B4",
    "OVL_001C_32F8", "OVL_001E_0013", "OVL_001E_00BF", "OVL_001E_0249", "OVL_001E_02ED",
    "OVL_001E_0401", "OVL_001E_0510", "OVL_001E_0751", "OVL_001E_083A", "OVL_001E_0928",
    "OVL_001E_09D7", "OVL_001E_0D09", "OVL_0020_0000", "OVL_0020_04C9", "OVL_0020_0916",
    "OVL_0020_0B14", "OVL_0020_0C06", "OVL_0020_0D38", "OVL_0020_0ECD", "OVL_0020_12E8",
    "OVL_0020_1527", "OVL_0023_0030", "OVL_0023_0361", "OVL_0023_053E", "OVL_0025_0511",
    "OVL_0025_054E", "OVL_0025_1684", "OVL_0025_1788", "OVL_0025_1A6F", "OVL_0025_20CC",
    "OVL_002F_0000", "OVL_002F_007A", "OVL_002F_01F6", "OVL_002F_031A", "OVL_002F_0666",
    "OVL_002F_0880", "OVL_002F_09DF", "OVL_002F_0D45", "OVL_002F_0E45", "OVL_002F_0FFF",
    "OVL_002F_10F6", "OVL_0031_000F", "OVL_0031_0203", "OVL_0031_03E4", "OVL_0031_0545",
    "OVL_0031_07F2", "OVL_0031_0B3C", "OVL_0031_0FC1", "OVL_0031_10D7", "OVL_0031_13CA",
    "OVL_0033_1244", "OVL_0033_19F5", "OVL_0033_1E31", "OVL_0036_002D", "OVL_0038_0058",
    "OVL_0038_017F", "OVL_0038_0233", "OVL_0038_05EB", "OVL_0038_070F",
)
ROOT = Path(__file__).resolve().parents[2]
RTL_MANIFEST = "docs/re/vm_borland_rtl_manifest.json"
MANIFEST = "docs/re/vm_batch16a_manifest.json"
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch16a/vm_ovl_0017_0000_cpu.c",
    "src/recovered/batch16a/vm_ovl_0017_0206_cpu.c",
    "src/recovered/batch16a/vm_ovl_0017_0627_cpu.c",
    "src/recovered/batch16a/vm_ovl_0019_00fd_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0001_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_03b4_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0450_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0817_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0856_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0951_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0994_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0bd1_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0c74_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_0f08_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_10d1_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_179b_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_19b0_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_1db1_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_1ef8_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_25cb_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2775_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2aa2_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2ac1_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2b33_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2b7e_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2ccf_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2dd3_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2e10_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_2f2d_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_31b4_cpu.c",
    "src/recovered/batch16a/vm_ovl_001c_32f8_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0013_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_00bf_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0249_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_02ed_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0401_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0510_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0751_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_083a_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0928_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_09d7_cpu.c",
    "src/recovered/batch16a/vm_ovl_001e_0d09_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0000_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_04c9_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0916_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0b14_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0c06_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0d38_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_0ecd_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_12e8_cpu.c",
    "src/recovered/batch16a/vm_ovl_0020_1527_cpu.c",
    "src/recovered/batch16a/vm_ovl_0023_0030_cpu.c",
    "src/recovered/batch16a/vm_ovl_0023_0361_cpu.c",
    "src/recovered/batch16a/vm_ovl_0023_053e_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_0511_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_054e_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_1684_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_1788_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_1a6f_cpu.c",
    "src/recovered/batch16a/vm_ovl_0025_20cc_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0000_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_007a_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_01f6_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_031a_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0666_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0880_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_09df_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0d45_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0e45_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_0fff_cpu.c",
    "src/recovered/batch16a/vm_ovl_002f_10f6_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_000f_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_0203_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_03e4_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_0545_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_07f2_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_0b3c_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_0fc1_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_10d7_cpu.c",
    "src/recovered/batch16a/vm_ovl_0031_13ca_cpu.c",
    "src/recovered/batch16a/vm_ovl_0033_1244_cpu.c",
    "src/recovered/batch16a/vm_ovl_0033_19f5_cpu.c",
    "src/recovered/batch16a/vm_ovl_0033_1e31_cpu.c",
    "src/recovered/batch16a/vm_ovl_0036_002d_cpu.c",
    "src/recovered/batch16a/vm_ovl_0038_0058_cpu.c",
    "src/recovered/batch16a/vm_ovl_0038_017f_cpu.c",
    "src/recovered/batch16a/vm_ovl_0038_0233_cpu.c",
    "src/recovered/batch16a/vm_ovl_0038_05eb_cpu.c",
    "src/recovered/batch16a/vm_ovl_0038_070f_cpu.c",
    "src/recovered/batch16a_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch16a")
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
