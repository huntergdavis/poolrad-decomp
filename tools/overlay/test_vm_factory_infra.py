#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: media-free unit tests for generic pr_vm factory infrastructure
"""Self-contained tests for lift_unit_vm (--split-dir, --check, CRLF negative) and
verify_unicorn_vm (branch-outcome tracking, static hints, cold/warm build-cache parity).
"""

import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import verify_unicorn_vm as vuv  # noqa: E402


# Tiny 16-bit x86 synthetic function (valid, zero game media):
#   0000: 55             push bp
#   0001: 89 E5          mov bp, sp
#   0003: 83 7E 06 00    cmp word ptr [bp + 6], 0
#   0007: 74 05          je 0x000E
#   0009: B8 01 00       mov ax, 1
#   000C: EB 03          jmp 0x0011
#   000E: B8 02 00       mov ax, 2
#   0011: 5D             pop bp
#   0012: CA 02 00       retf 2
SYNTHETIC_BRANCH_CODE = bytes.fromhex("5589e5837e06007405b80100eb03b802005dca0200")


class VmFactoryInfraTest(unittest.TestCase):
    def _synthetic_catalog(self):
        return {
            "start_sha256": "0" * 64,
            "ovr_sha256": "1" * 64,
            "resident_image": b"",
            "ovr_bytes": b"",
            "stub_map": {},
            "functions": {
                "OVL_00FF_0000": {
                    "id": "OVL_00FF_0000",
                    "domain": "overlay",
                    "seg": 0x00FF,
                    "offset": 0x0000,
                    "file_offset": 0,
                    "bound_bytes": len(SYNTHETIC_BRANCH_CODE),
                    "span": SYNTHETIC_BRANCH_CODE,
                }
            },
        }

    def test_split_dir_and_byte_exact_check_rejects_crlf(self):
        cat = self._synthetic_catalog()
        with tempfile.TemporaryDirectory(prefix="test-lift-split-") as tmp:
            t = Path(tmp)
            split_dir = t / "src"
            out_c = split_dir / "reg.c"
            out_h = t / "inc" / "synth.h"
            out_m = t / "synth.json"
            doc = luv.lift_batch(
                ids=["OVL_00FF_0000"],
                batch_name="synth_test",
                out_c=out_c,
                out_h=out_h,
                out_manifest=out_m,
                catalog=cat,
                emit_bus_wrapper=False,
                split_dir=split_dir,
            )
            self.assertEqual(doc["count"], 1)
            self.assertEqual(len(doc["c_sources"]), 2)
            fn_c = split_dir / "vm_ovl_00ff_0000_cpu.c"
            self.assertTrue(fn_c.is_file())
            self.assertNotIn(b"\r\n", fn_c.read_bytes())
            self.assertNotIn(b"\r\n", out_h.read_bytes())

            # Positive byte-exact check passes.
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 0)

            # CRLF mutation in .c MUST fail with exit code 1.
            orig_c = fn_c.read_bytes()
            fn_c.write_bytes(orig_c.replace(b"\n", b"\r\n"))
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)
            fn_c.write_bytes(orig_c)

            # CRLF mutation in .h MUST fail with exit code 1.
            orig_h = out_h.read_bytes()
            out_h.write_bytes(orig_h.replace(b"\n", b"\r\n"))
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)
            out_h.write_bytes(orig_h)

            # Missing file MUST fail with exit code 1.
            fn_c.unlink()
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)

    def test_branch_map_and_static_hints(self):
        insns = luv.decode_cfg(SYNTHETIC_BRANCH_CODE, 0x0000)
        bmap = vuv._extract_branch_map(insns)
        # Single JE at 0x0007 -> target 0x000E, fallthrough 0x0009
        self.assertEqual(bmap, {0x0007: (0x000E, 0x0009)})
        imms, bp_args, ds_offs = vuv._extract_static_hints(insns, {"ret_kind": "far"})
        self.assertIn(0, imms)
        self.assertIn(1, imms)
        self.assertIn((4, 2), bp_args)  # [BP+6] -> entry [SP+4], size 2
        self.assertEqual(ds_offs, [])

    def test_split_compile_cold_warm_and_register_symbol(self):
        cat = self._synthetic_catalog()
        with tempfile.TemporaryDirectory(prefix="test-lift-compile-") as tmp:
            t = Path(tmp)
            split_dir = t / "src"
            out_c = split_dir / "reg.c"
            out_h = t / "inc" / "synth.h"
            out_m = t / "synth.json"
            cache = t / "objcache"
            doc = luv.lift_batch(
                ids=["OVL_00FF_0000"],
                batch_name="synth_compile",
                out_c=out_c,
                out_h=out_h,
                out_manifest=out_m,
                catalog=cat,
                emit_bus_wrapper=False,
                split_dir=split_dir,
            )
            sources = ["src/vm/pr_borland_rtl.c", *doc["c_sources"]]
            inc_dirs = [ROOT / "include", out_h.parent]
            lib1, st1 = vuv.build_shared_library(
                sources,
                [doc["register_symbol"]],
                obj_cache_dir=cache,
                compile_jobs=2,
                include_dirs=inc_dirs,
                return_stats=True,
            )
            self.assertEqual(st1["objects_hit"], 0)
            self.assertGreater(st1["objects_compiled"], 0)
            self.assertTrue(hasattr(lib1, doc["register_symbol"]))

            lib2, st2 = vuv.build_shared_library(
                sources,
                [doc["register_symbol"]],
                obj_cache_dir=cache,
                compile_jobs=2,
                include_dirs=inc_dirs,
                return_stats=True,
            )
            self.assertEqual(st2["objects_compiled"], 0)
            self.assertEqual(st2["objects_hit"], st1["total_objects"])
            self.assertTrue(hasattr(lib2, doc["register_symbol"]))


if __name__ == "__main__":
    unittest.main()
