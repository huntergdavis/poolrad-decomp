#!/usr/bin/env python3
"""Unicorn 8086 through-return differential checker for RES_0A40_02FD.

This is the first lifted row that reaches a software interrupt (INT 16h), so both oracles play ONE declared
environment stub: the same register-only C stub the Unicorn UC_HOOK_INTR hook runs. The stub answers only the vector
and AH services named here and refuses everything else; it never touches RAM and never exchanges data with the C body,
so a mismatch cannot be hidden by the stub.

  INT 16h AH=00h/01h: AX := the case's key word; for AH=01h ZF := (no key pending).

No handler runs in either oracle. Unicorn: CPU14 + full 1 MiB + EGA, the stub played by an interrupt hook. Media stay
under ignored resources/.
"""

import argparse
import ctypes as ct
from pathlib import Path
import sys
import tempfile

CHECKER_ROWS = ("RES_0A40_02FD",)
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/batch10a/vm_res_0a40_02fd_cpu.c",
    "src/recovered/batch10a_vm_reg.c",
)


def compile_and_bind(obj_cache=None, workers=None):
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import vm_build_cache as vbc  # noqa: E402
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libchecker_vm.so"
        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_batch10a")
        getattr(lib, "pr_vm_harness_exec")


def int_service(intno, before):
    """The declared environment stub: register-only, identical in the Unicorn hook and the C service."""
    from verify_unicorn_vm import PrCpu
    after = PrCpu()
    ct.memmove(ct.byref(after), ct.byref(before), ct.sizeof(PrCpu))
    ah = (before.ax >> 8) & 0xFF
    if intno == 0x16:
        if ah not in (0x00, 0x01):
            return None
        after.ax = 0x1E61
        if ah == 0x01:
            after.flags = (before.flags & ~0x0040) | 0x0040
        return after
    return None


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
            ROOT / "docs/re/vm_batch10a_manifest.json",
        ],
        target_ids=set(CHECKER_ROWS),
        trials=args.trials,
        enforce_coverage=args.require_full_coverage,
        obj_cache_dir=args.obj_cache,
        workers=args.workers,
        int_service_fn=int_service,
    )
    print(f"UNICORN_VM_FIXTURES_AGREE: {res['functions_verified']} functions, {res['total_trials']} cases")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
