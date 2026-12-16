#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for OVL_03B9_0000, OVL_03B9_0050, OVL_03B9_0070, OVL_03B9_0697, RES_00BA_08EF."""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("OVL_03B9_0697", "RES_00BA_08EF")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch4c/vm_res_0464_0d71_cpu.c",
    "src/recovered/batch4c/vm_res_0464_1b52_cpu.c",
    "src/recovered/batch4c/vm_res_0464_1951_cpu.c",
    "src/recovered/batch4c/vm_res_00ba_1037_cpu.c",
    "src/recovered/batch4c/vm_res_0709_0626_cpu.c",
    "src/recovered/batch4c/vm_res_0709_01df_cpu.c",
    "src/recovered/batch4c/vm_ovl_03b9_0000_cpu.c",
    "src/recovered/batch4c/vm_ovl_03b9_0050_cpu.c",
    "src/recovered/batch4c/vm_ovl_03b9_0070_cpu.c",
    "src/recovered/batch4c/vm_ovl_03b9_0697_cpu.c",
    "src/recovered/batch4c/vm_res_00ba_08ef_cpu.c",
    "src/recovered/batch4c_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch4c")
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
            ROOT / "docs/re/vm_batch4c_manifest.json",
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
