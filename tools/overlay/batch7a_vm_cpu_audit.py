#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for RES_00BA_0B73, RES_00BA_1037, RES_00BA_148B, RES_00BA_2433, RES_0464_1B52, RES_0802_094A, RES_0802_095D, RES_0899_0104, RES_0709_00A0."""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("RES_00BA_0B73", "RES_00BA_1037", "RES_00BA_148B", "RES_00BA_2433", "RES_0464_1B52", "RES_0802_094A", "RES_0802_095D", "RES_0899_0104", "RES_0709_00A0")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch7a/vm_res_00ba_2199_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c6_0be7_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c6_0c0f_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c6_0c37_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_0909_cpu.c",
    "src/recovered/batch7a/vm_res_00ba_23b7_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c6_0c5f_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c6_0000_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_057b_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_0422_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_002e_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_01a0_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_02cc_cpu.c",
    "src/recovered/batch7a/vm_ovl_03c2_0000_cpu.c",
    "src/recovered/batch7a/vm_res_00ba_0b73_cpu.c",
    "src/recovered/batch7a/vm_res_00ba_1037_cpu.c",
    "src/recovered/batch7a/vm_res_00ba_148b_cpu.c",
    "src/recovered/batch7a/vm_res_00ba_2433_cpu.c",
    "src/recovered/batch7a/vm_res_0464_1b52_cpu.c",
    "src/recovered/batch7a/vm_res_0802_094a_cpu.c",
    "src/recovered/batch7a/vm_res_0802_095d_cpu.c",
    "src/recovered/batch7a/vm_res_0899_0104_cpu.c",
    "src/recovered/batch7a/vm_res_0709_00a0_cpu.c",
    "src/recovered/batch7a_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch7a")
        getattr(lib, "pr_vm_harness_exec")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")
    parser.add_argument("--trials", type=int, default=16)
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
            ROOT / "docs/re/vm_batch7a_manifest.json",
        ],
        target_ids=set(CHECKER_ROWS),
        trials=args.trials,
        enforce_coverage=args.require_full_coverage,
        obj_cache_dir=args.obj_cache,
        workers=args.workers,
    )
    print(f"UNICORN_VM_FIXTURES_AGREE: {res['functions_verified']} functions, {res['total_trials']} cases")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
