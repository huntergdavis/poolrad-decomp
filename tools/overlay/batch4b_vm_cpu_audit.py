#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for OVL_0017_0809, OVL_0019_0359, OVL_001C_3508, OVL_001E_0F32, OVL_0020_1671, OVL_0023_0798, OVL_0025_2215, OVL_002F_127A, OVL_0031_1922, OVL_0033_1F8D, OVL_0036_0615, OVL_0038_38A9, OVL_005E_3C6D, OVL_0068_10A7, OVL_006A_1FD9, OVL_006C_4454, OVL_006F_23E0, OVL_0075_08F6, OVL_0077_2B0D, OVL_007D_0E60, OVL_007F_2256, OVL_0086_3092, OVL_0086_37B0, OVL_009B_045E, OVL_009E_1932, OVL_03B0_1245, OVL_03B4_02A0, OVL_03B6_0283, OVL_03B9_07C0, OVL_03BD_1206, OVL_03C2_0BD9, OVL_03C6_12FB, OVL_03CE_0640, OVL_03D2_00F7, OVL_040C_02AD, RES_0802_0356."""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("OVL_0017_0809", "OVL_0019_0359", "OVL_001C_3508", "OVL_001E_0F32", "OVL_0020_1671", "OVL_0023_0798", "OVL_0025_2215", "OVL_002F_127A", "OVL_0031_1922", "OVL_0033_1F8D", "OVL_0036_0615", "OVL_0038_38A9", "OVL_005E_3C6D", "OVL_0068_10A7", "OVL_006A_1FD9", "OVL_006C_4454", "OVL_006F_23E0", "OVL_0075_08F6", "OVL_0077_2B0D", "OVL_007D_0E60", "OVL_007F_2256", "OVL_0086_3092", "OVL_0086_37B0", "OVL_009B_045E", "OVL_009E_1932", "OVL_03B0_1245", "OVL_03B4_02A0", "OVL_03B6_0283", "OVL_03B9_07C0", "OVL_03BD_1206", "OVL_03C2_0BD9", "OVL_03C6_12FB", "OVL_03CE_0640", "OVL_03D2_00F7", "OVL_040C_02AD", "RES_0802_0356")
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch4b/vm_ovl_0017_0809_cpu.c",
    "src/recovered/batch4b/vm_ovl_0019_0359_cpu.c",
    "src/recovered/batch4b/vm_ovl_001c_3508_cpu.c",
    "src/recovered/batch4b/vm_ovl_001e_0f32_cpu.c",
    "src/recovered/batch4b/vm_ovl_0020_1671_cpu.c",
    "src/recovered/batch4b/vm_ovl_0023_0798_cpu.c",
    "src/recovered/batch4b/vm_ovl_0025_2215_cpu.c",
    "src/recovered/batch4b/vm_ovl_002f_127a_cpu.c",
    "src/recovered/batch4b/vm_ovl_0031_1922_cpu.c",
    "src/recovered/batch4b/vm_ovl_0033_1f8d_cpu.c",
    "src/recovered/batch4b/vm_ovl_0036_0615_cpu.c",
    "src/recovered/batch4b/vm_ovl_0038_38a9_cpu.c",
    "src/recovered/batch4b/vm_ovl_005e_3c6d_cpu.c",
    "src/recovered/batch4b/vm_ovl_0068_10a7_cpu.c",
    "src/recovered/batch4b/vm_ovl_006a_1fd9_cpu.c",
    "src/recovered/batch4b/vm_ovl_006c_4454_cpu.c",
    "src/recovered/batch4b/vm_ovl_006f_23e0_cpu.c",
    "src/recovered/batch4b/vm_ovl_0075_08f6_cpu.c",
    "src/recovered/batch4b/vm_ovl_0077_2b0d_cpu.c",
    "src/recovered/batch4b/vm_ovl_007d_0e60_cpu.c",
    "src/recovered/batch4b/vm_ovl_007f_2256_cpu.c",
    "src/recovered/batch4b/vm_ovl_0086_3092_cpu.c",
    "src/recovered/batch4b/vm_ovl_0086_37b0_cpu.c",
    "src/recovered/batch4b/vm_ovl_009b_045e_cpu.c",
    "src/recovered/batch4b/vm_ovl_009e_1932_cpu.c",
    "src/recovered/batch4b/vm_ovl_03b0_1245_cpu.c",
    "src/recovered/batch4b/vm_ovl_03b4_02a0_cpu.c",
    "src/recovered/batch4b/vm_ovl_03b6_0283_cpu.c",
    "src/recovered/batch4b/vm_ovl_03b9_07c0_cpu.c",
    "src/recovered/batch4b/vm_ovl_03bd_1206_cpu.c",
    "src/recovered/batch4b/vm_ovl_03c2_0bd9_cpu.c",
    "src/recovered/batch4b/vm_ovl_03c6_12fb_cpu.c",
    "src/recovered/batch4b/vm_ovl_03ce_0640_cpu.c",
    "src/recovered/batch4b/vm_ovl_03d2_00f7_cpu.c",
    "src/recovered/batch4b/vm_ovl_040c_02ad_cpu.c",
    "src/recovered/batch4b/vm_res_0802_0356_cpu.c",
    "src/recovered/batch4b_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch4b")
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
            ROOT / "docs/re/vm_batch4b_manifest.json",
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
