#!/usr/bin/env python3
"""Per-instruction Unicorn 8086 differential checker for 63 uncredited, uncovered pr_vm overlay rows.

Rows: units 0x0086, 0x009E, 0x03B0, 0x03B4, 0x03B6, 0x03B9, 0x03BD, 0x03C6, 0x03CE, 0x03D2. Each row passes only when verify_insn_vm.py reports PASS for it: every decoded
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
    "OVL_0086_1F41", "OVL_0086_206F", "OVL_0086_2217", "OVL_0086_225D", "OVL_0086_228A",
    "OVL_0086_232F", "OVL_0086_234C", "OVL_0086_2385", "OVL_0086_24D6", "OVL_0086_2540",
    "OVL_0086_2604", "OVL_0086_263D", "OVL_0086_266B", "OVL_0086_2764", "OVL_0086_2892",
    "OVL_0086_28BC", "OVL_0086_295B", "OVL_0086_2BB7", "OVL_0086_2C09", "OVL_0086_2C43",
    "OVL_0086_2E02", "OVL_0086_2E4D", "OVL_0086_2EE5", "OVL_0086_2F4D", "OVL_0086_2F99",
    "OVL_0086_2FD0", "OVL_0086_302A", "OVL_0086_3058", "OVL_0086_30A2", "OVL_0086_30D9",
    "OVL_0086_328A", "OVL_0086_331A", "OVL_009E_0026", "OVL_009E_0160", "OVL_009E_02FA",
    "OVL_009E_0AE7", "OVL_009E_0C4F", "OVL_009E_0CB7", "OVL_009E_0F06", "OVL_009E_0FD2",
    "OVL_009E_100A", "OVL_009E_1041", "OVL_009E_1081", "OVL_009E_1344", "OVL_009E_1656",
    "OVL_009E_175D", "OVL_009E_1869", "OVL_03B0_03BD", "OVL_03B0_0D9A", "OVL_03B0_10D1",
    "OVL_03B4_016D", "OVL_03B6_0207", "OVL_03B9_00A2", "OVL_03B9_04F9", "OVL_03BD_0000",
    "OVL_03BD_05FD", "OVL_03BD_10C7", "OVL_03C6_00E3", "OVL_03C6_0105", "OVL_03C6_0E11",
    "OVL_03CE_0022", "OVL_03CE_01C8", "OVL_03D2_0004",
)
ROOT = Path(__file__).resolve().parents[2]
RTL_MANIFEST = "docs/re/vm_borland_rtl_manifest.json"
MANIFEST = "docs/re/vm_batch16d_manifest.json"
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch16d/vm_ovl_0086_1f41_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_206f_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2217_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_225d_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_228a_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_232f_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_234c_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2385_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_24d6_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2540_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2604_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_263d_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_266b_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2764_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2892_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_28bc_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_295b_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2bb7_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2c09_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2c43_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2e02_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2e4d_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2ee5_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2f4d_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2f99_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_2fd0_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_302a_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_3058_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_30a2_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_30d9_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_328a_cpu.c",
    "src/recovered/batch16d/vm_ovl_0086_331a_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0026_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0160_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_02fa_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0ae7_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0c4f_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0cb7_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0f06_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_0fd2_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_100a_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_1041_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_1081_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_1344_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_1656_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_175d_cpu.c",
    "src/recovered/batch16d/vm_ovl_009e_1869_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b0_03bd_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b0_0d9a_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b0_10d1_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b4_016d_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b6_0207_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b9_00a2_cpu.c",
    "src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c",
    "src/recovered/batch16d/vm_ovl_03bd_0000_cpu.c",
    "src/recovered/batch16d/vm_ovl_03bd_05fd_cpu.c",
    "src/recovered/batch16d/vm_ovl_03bd_10c7_cpu.c",
    "src/recovered/batch16d/vm_ovl_03c6_00e3_cpu.c",
    "src/recovered/batch16d/vm_ovl_03c6_0105_cpu.c",
    "src/recovered/batch16d/vm_ovl_03c6_0e11_cpu.c",
    "src/recovered/batch16d/vm_ovl_03ce_0022_cpu.c",
    "src/recovered/batch16d/vm_ovl_03ce_01c8_cpu.c",
    "src/recovered/batch16d/vm_ovl_03d2_0004_cpu.c",
    "src/recovered/batch16d_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch16d")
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
