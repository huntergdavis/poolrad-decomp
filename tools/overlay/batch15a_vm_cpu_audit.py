#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for five uncredited, uncovered pr_vm rows.

Rows: OVL_0038_165D, OVL_0038_1671, OVL_0038_1685, OVL_0038_170B, OVL_009E_0D63.

Batch 14's 278-row sweep listed undeclared software INT as the top blocker. This checker was
built after an INT-probe sweep over all 349 uncredited/uncovered rows: none of these rows reaches
a software INT, so no INT stub is installed here (an INT would still fail closed). Their
transitive overlay/near callees are lifted in the same batch as zero-credit deps, and
--auto-cover 250 is the default because the manifests carry no directed cases for them.
"""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("OVL_0038_165D", "OVL_0038_1671", "OVL_0038_1685", "OVL_0038_170B", "OVL_009E_0D63")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch15a/vm_ovl_0038_0058_cpu.c",
    "src/recovered/batch15a/vm_ovl_0038_1545_cpu.c",
    "src/recovered/batch15a/vm_ovl_0038_165d_cpu.c",
    "src/recovered/batch15a/vm_ovl_0038_1671_cpu.c",
    "src/recovered/batch15a/vm_ovl_0038_1685_cpu.c",
    "src/recovered/batch15a/vm_ovl_0038_170b_cpu.c",
    "src/recovered/batch15a/vm_ovl_009e_0160_cpu.c",
    "src/recovered/batch15a/vm_ovl_009e_02fa_cpu.c",
    "src/recovered/batch15a/vm_ovl_009e_0d63_cpu.c",
    "src/recovered/batch15a/vm_ovl_009e_0de3_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_0767_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_0973_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_1037_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_17e3_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_1816_cpu.c",
    "src/recovered/batch15a/vm_res_00ba_2199_cpu.c",
    "src/recovered/batch15a/vm_res_03f1_0137_cpu.c",
    "src/recovered/batch15a/vm_res_0709_00a0_cpu.c",
    "src/recovered/batch15a/vm_res_0709_00b7_cpu.c",
    "src/recovered/batch15a/vm_res_0709_01df_cpu.c",
    "src/recovered/batch15a/vm_res_0709_0626_cpu.c",
    "src/recovered/batch15a/vm_res_0709_0dbe_cpu.c",
    "src/recovered/batch15a/vm_res_0a40_029c_cpu.c",
    "src/recovered/batch15a_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch15a")
        getattr(lib, "pr_vm_harness_exec")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")
    parser.add_argument("--trials", type=int, default=1)
    parser.add_argument("--auto-cover", type=int, default=250)
    parser.add_argument("--workers", type=int, default=1)
    parser.add_argument("--obj-cache", type=Path, default=None)
    parser.add_argument("--require-full-coverage", action="store_true", default=True)
    args = parser.parse_args()

    if args.compile_only:
        compile_and_bind(obj_cache=args.obj_cache, workers=args.workers)
        print("CHECKER_BUILD_OK")
        return 0

    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import verify_unicorn_vm as vuv  # noqa: E402

    res = vuv.verify_manifest(
        [
            ROOT / "docs/re/vm_borland_rtl_manifest.json",
            ROOT / "docs/re/vm_batch15a_manifest.json",
        ],
        target_ids=set(CHECKER_ROWS),
        trials=args.trials,
        enforce_coverage=args.require_full_coverage,
        obj_cache_dir=args.obj_cache,
        workers=args.workers,
        auto_cover_budget=args.auto_cover,
    )
    print(f"UNICORN_VM_FIXTURES_AGREE: {res['functions_verified']} functions, {res['total_trials']} cases")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
