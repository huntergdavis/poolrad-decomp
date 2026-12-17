#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for Batch 15b pr_vm rows.

Registered rows (uncredited): OVL_0077_0608, OVL_03BD_0174.
Cross-check rows (OVL_006C_0000, OVL_0025_12FB) are already strict on main through their own hand audits. They are
verified in the same run as an independent VM differential, but are deliberately NOT in CHECKER_ROWS, so the
checker registry and docs/re/credit_evidence_kind.csv do not change.

The Batch 15b orphan sweep left these rows FAIL or TIMEOUT. Each failure was traced to the synthetic trial
world, not to the lifted code, and the manifest now carries the missing state (docs/re/BATCH15B_VM_CPU.md):
0608 declares its global far pointer DS:5D92; 006C_0000 runs on a TP6 heap (FreeMem's [HeapOrg, HeapPtr) and
offset 0/8 contract); 03BD_0174 draws into the natively measured 168x21 DS:4A20 object (DS:4A1E = 1); 12FB
runs its directed cases. Transitive non-RTL callees are lifted in the same batch as zero-credit deps.
--auto-cover defaults to 0: the directed cases and trials give full coverage, and 12FB's table walk has no
iteration bound, so an unbounded mutation can spin the original. Evidence only; no credit.
"""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("OVL_0077_0608", "OVL_03BD_0174")
CROSSCHECK_ROWS = ("OVL_006C_0000", "OVL_0025_12FB")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch15b/vm_ovl_0077_0608_cpu.c",
    "src/recovered/batch15b/vm_ovl_006c_0000_cpu.c",
    "src/recovered/batch15b/vm_ovl_03bd_0174_cpu.c",
    "src/recovered/batch15b/vm_ovl_0025_12fb_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_0000_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_01fb_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_0282_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_03a0_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_08ef_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_0973_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_0bb8_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_1037_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_1073_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_10e6_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_1168_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_11ea_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_1282_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_1325_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_13ab_cpu.c",
    "src/recovered/batch15b/vm_res_00ba_2199_cpu.c",
    "src/recovered/batch15b/vm_res_0709_01df_cpu.c",
    "src/recovered/batch15b/vm_res_0709_0626_cpu.c",
    "src/recovered/batch15b/vm_res_0464_2632_cpu.c",
    "src/recovered/batch15b/vm_rpro_046bb_cpu.c",
    "src/recovered/batch15b/vm_ovl_0025_06fb_cpu.c",
    "src/recovered/batch15b_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch15b")
        getattr(lib, "pr_vm_harness_exec")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")
    parser.add_argument("--trials", type=int, default=16)
    parser.add_argument("--auto-cover", type=int, default=0)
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
            ROOT / "docs/re/vm_batch15b_manifest.json",
        ],
        target_ids=set(CHECKER_ROWS) | set(CROSSCHECK_ROWS),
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
