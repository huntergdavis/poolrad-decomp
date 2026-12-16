#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for RPRO_03C3E, RPRO_03DA0, RPRO_03ED0, RPRO_04277, RPRO_046BB, RPRO_05AC4, RPRO_05B49, RPRO_05BD6, RPRO_0708A, RPRO_07090, RPRO_08012, RPRO_08988, RPRO_08ACC, RPRO_08CB2, RPRO_0A310."""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("RES_00BA_309E", "RES_03DA_0000", "RES_03ED_0000", "RES_03F1_0367", "RES_0464_007B", "RES_0464_1484", "RES_0464_1509", "RES_0464_1596", "RES_0464_2A4A", "RES_0709_0000", "RES_0709_0F82", "RES_0802_0968", "RES_0899_013C", "RES_08AE_01D2", "RES_0A31_0000")
TARGET_IDS = ("RPRO_03C3E", "RPRO_03DA0", "RPRO_03ED0", "RPRO_04277", "RPRO_046BB", "RPRO_05AC4", "RPRO_05B49", "RPRO_05BD6", "RPRO_0708A", "RPRO_07090", "RPRO_08012", "RPRO_08988", "RPRO_08ACC", "RPRO_08CB2", "RPRO_0A310")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch5a/vm_rpro_03c3e_cpu.c",
    "src/recovered/batch5a/vm_rpro_03da0_cpu.c",
    "src/recovered/batch5a/vm_rpro_03ed0_cpu.c",
    "src/recovered/batch5a/vm_rpro_04277_cpu.c",
    "src/recovered/batch5a/vm_rpro_046bb_cpu.c",
    "src/recovered/batch5a/vm_rpro_05ac4_cpu.c",
    "src/recovered/batch5a/vm_rpro_05b49_cpu.c",
    "src/recovered/batch5a/vm_rpro_05bd6_cpu.c",
    "src/recovered/batch5a/vm_rpro_0708a_cpu.c",
    "src/recovered/batch5a/vm_rpro_07090_cpu.c",
    "src/recovered/batch5a/vm_rpro_08012_cpu.c",
    "src/recovered/batch5a/vm_rpro_08988_cpu.c",
    "src/recovered/batch5a/vm_rpro_08acc_cpu.c",
    "src/recovered/batch5a/vm_rpro_08cb2_cpu.c",
    "src/recovered/batch5a/vm_rpro_0a310_cpu.c",
    "src/recovered/batch5a_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch5a")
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
            ROOT / "docs/re/vm_batch5a_manifest.json",
        ],
        target_ids=set(TARGET_IDS),
        trials=args.trials,
        enforce_coverage=args.require_full_coverage,
        obj_cache_dir=args.obj_cache,
        workers=args.workers,
    )
    print(f"UNICORN_VM_FIXTURES_AGREE: {res['functions_verified']} functions, {res['total_trials']} cases")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
