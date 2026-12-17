#!/usr/bin/env python3
"""Per-instruction Unicorn 8086 differential checker for 73 uncredited, uncovered pr_vm overlay rows.

Rows: units 0x006C, 0x006F, 0x0075, 0x0077, 0x007D, 0x007F, 0x0086. Each row passes only when verify_insn_vm.py reports PASS for it: every decoded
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
    "OVL_006C_209F", "OVL_006C_29AE", "OVL_006C_306D", "OVL_006C_33E7", "OVL_006C_382D",
    "OVL_006C_42ED", "OVL_006F_0010", "OVL_006F_01B8", "OVL_006F_02AE", "OVL_006F_0482",
    "OVL_006F_069E", "OVL_006F_0AEC", "OVL_006F_1262", "OVL_006F_1602", "OVL_006F_1D58",
    "OVL_006F_22D5", "OVL_0075_0006", "OVL_0075_02A4", "OVL_0075_06B3", "OVL_0077_004A",
    "OVL_0077_0AB3", "OVL_0077_0D70", "OVL_0077_0EF8", "OVL_0077_14D0", "OVL_0077_1734",
    "OVL_0077_1A8A", "OVL_0077_1CEE", "OVL_0077_1F52", "OVL_0077_2156", "OVL_0077_24A7",
    "OVL_0077_299C", "OVL_007D_0000", "OVL_007D_0721", "OVL_007D_0871", "OVL_007D_0925",
    "OVL_007D_09E7", "OVL_007D_0B0A", "OVL_007D_0BB2", "OVL_007D_0C9A", "OVL_007F_0CEB",
    "OVL_007F_19B2", "OVL_0086_008A", "OVL_0086_08C3", "OVL_0086_0A91", "OVL_0086_0C20",
    "OVL_0086_0F4F", "OVL_0086_100F", "OVL_0086_1040", "OVL_0086_106B", "OVL_0086_10A7",
    "OVL_0086_10E9", "OVL_0086_1123", "OVL_0086_1162", "OVL_0086_1190", "OVL_0086_11DD",
    "OVL_0086_12A5", "OVL_0086_136E", "OVL_0086_13D8", "OVL_0086_1439", "OVL_0086_1499",
    "OVL_0086_14C7", "OVL_0086_151B", "OVL_0086_1658", "OVL_0086_17E9", "OVL_0086_1822",
    "OVL_0086_185B", "OVL_0086_190F", "OVL_0086_19C3", "OVL_0086_1A16", "OVL_0086_1A4F",
    "OVL_0086_1A8A", "OVL_0086_1ACC", "OVL_0086_1B11",
)
ROOT = Path(__file__).resolve().parents[2]
RTL_MANIFEST = "docs/re/vm_borland_rtl_manifest.json"
MANIFEST = "docs/re/vm_batch16c_manifest.json"
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch16c/vm_ovl_006c_209f_cpu.c",
    "src/recovered/batch16c/vm_ovl_006c_29ae_cpu.c",
    "src/recovered/batch16c/vm_ovl_006c_306d_cpu.c",
    "src/recovered/batch16c/vm_ovl_006c_33e7_cpu.c",
    "src/recovered/batch16c/vm_ovl_006c_382d_cpu.c",
    "src/recovered/batch16c/vm_ovl_006c_42ed_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_0010_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_01b8_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_02ae_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_0482_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_069e_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_0aec_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_1262_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_1602_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_1d58_cpu.c",
    "src/recovered/batch16c/vm_ovl_006f_22d5_cpu.c",
    "src/recovered/batch16c/vm_ovl_0075_0006_cpu.c",
    "src/recovered/batch16c/vm_ovl_0075_02a4_cpu.c",
    "src/recovered/batch16c/vm_ovl_0075_06b3_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_004a_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_0ab3_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_0d70_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_0ef8_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_14d0_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_1734_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_1a8a_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_1cee_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_1f52_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_2156_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_24a7_cpu.c",
    "src/recovered/batch16c/vm_ovl_0077_299c_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0000_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0721_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0871_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0925_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_09e7_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0b0a_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0bb2_cpu.c",
    "src/recovered/batch16c/vm_ovl_007d_0c9a_cpu.c",
    "src/recovered/batch16c/vm_ovl_007f_0ceb_cpu.c",
    "src/recovered/batch16c/vm_ovl_007f_19b2_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_008a_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_08c3_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_0a91_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_0c20_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_0f4f_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_100f_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1040_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_106b_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_10a7_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_10e9_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1123_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1162_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1190_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_11dd_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_12a5_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_136e_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_13d8_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1439_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1499_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_14c7_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_151b_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1658_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_17e9_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1822_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_185b_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_190f_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_19c3_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1a16_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1a4f_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1a8a_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1acc_cpu.c",
    "src/recovered/batch16c/vm_ovl_0086_1b11_cpu.c",
    "src/recovered/batch16c_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch16c")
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
