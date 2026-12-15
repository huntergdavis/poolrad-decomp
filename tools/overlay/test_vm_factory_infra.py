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

    def test_check_manifest_rejects_divergent_c_sources_and_preserves_legacy(self):
        """Blocker 5: check_manifest_outputs must validate actual c_sources and per-row split paths."""
        cat = self._synthetic_catalog()
        with tempfile.TemporaryDirectory(prefix="test-manifest-csources-") as tmp:
            t = Path(tmp)
            split_dir = t / "src"
            out_c = split_dir / "reg.c"
            out_h = t / "inc" / "synth.h"
            out_m = t / "synth.json"
            luv.lift_batch(
                ids=["OVL_00FF_0000"],
                batch_name="synth_csources",
                out_c=out_c,
                out_h=out_h,
                out_manifest=out_m,
                catalog=cat,
                emit_bus_wrapper=False,
                split_dir=split_dir,
            )
            orig_doc = json.loads(out_m.read_text())
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 0)

            # 1. Exact R2 reproducer: replace doc['c_sources'][0] with absent.c -> MUST fail (rc=1).
            bad1 = json.loads(json.dumps(orig_doc))
            bad1["c_sources"][0] = "absent.c"
            out_m.write_text(json.dumps(bad1, indent=2) + "\n")
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)

            # 2. Reordering doc['c_sources'] -> MUST fail (rc=1).
            bad2 = json.loads(json.dumps(orig_doc))
            bad2["c_sources"] = list(reversed(bad2["c_sources"]))
            out_m.write_text(json.dumps(bad2, indent=2) + "\n")
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)

            # 3. Divergent per-row split c_source -> MUST fail (rc=1).
            bad3 = json.loads(json.dumps(orig_doc))
            bad3["functions"][0]["c_source"] = "wrong_row.c"
            out_m.write_text(json.dumps(bad3, indent=2) + "\n")
            self.assertEqual(luv.check_manifest_outputs(out_m, catalog=cat), 1)

            # 4. Legacy single-source manifest without c_sources key -> MUST still pass (rc=0).
            leg_c = t / "legacy" / "leg.c"
            leg_h = t / "legacy" / "leg.h"
            leg_m = t / "legacy" / "leg.json"
            luv.lift_batch(
                ids=["OVL_00FF_0000"],
                batch_name="synth_legacy",
                out_c=leg_c,
                out_h=leg_h,
                out_manifest=leg_m,
                catalog=cat,
                emit_bus_wrapper=False,
            )
            leg_doc = json.loads(leg_m.read_text())
            leg_doc.pop("c_sources", None)
            leg_m.write_text(json.dumps(leg_doc, indent=2) + "\n")
            self.assertEqual(luv.check_manifest_outputs(leg_m, catalog=cat), 0)

    def test_autocover_pre_return_stop_does_not_commit_coverage_or_pass_zero_cases(self):
        """Blocker 4: live NOP;HLT stopping before sentinel with trials=0, auto_cover=1, lib=None must FAIL."""
        # 0000: 90 (nop), 0001: f4 (hlt)
        nop_hlt = bytes.fromhex("90f4")
        fn_row = {
            "id": "OVL_00FE_0000",
            "domain": "overlay",
            "canonical_seg": "0x00FE",
            "offset": "0x0000",
            "code_bytes": len(nop_hlt),
            "bound_bytes": len(nop_hlt),
            "instruction_count": 2,
            "code_sha256": hashlib.sha256(nop_hlt).hexdigest(),
            "ret_kind": "far",
            "retf_pop": 0,
            "calls": [],
        }

        class DummyLoader:
            load_base = 0x1000

            def raw_function_bytes(self, _row):
                return nop_hlt

        def fake_world(_rng, _loader, _fn_row, _idx, _all_rows, _lib, case_spec=None):
            ram = bytearray(vuv.RAM_SIZE)
            cs = 0x5000
            phys = cs << 4
            ram[phys:phys + len(nop_hlt)] = nop_hlt
            ram[phys + len(nop_hlt)] = 0x90
            cpu = vuv.PrCpu(cs=cs, ip=0, ds=0x3000, es=0x3800, ss=0x4000, sp=0x7E00, bp=0x7F80, flags=0x0202)
            ega = vuv.PrEga()
            # Stop address is strictly beyond HLT (at phys+0x10 vs post-HLT phys+2),
            # so Unicorn halts before reaching stop_lin.
            return cpu, ram, ega, [(cs, 0x00FE)], phys + 0x10

        runner = vuv.ReusableUnicorn16(None)
        with patch.object(vuv, "make_trial_world", side_effect=fake_world):
            with self.assertRaisesRegex(AssertionError, "zero compared cases"):
                vuv._verify_one_function(
                    fn_row,
                    all_rows_by_addr={(0x00FE, 0x0000): fn_row},
                    loader=DummyLoader(),
                    lib=None,
                    runner=runner,
                    corpus_records=[],
                    trials=0,
                    seed=1,
                    enforce_coverage=True,
                    auto_cover_budget=1,
                )
        # Unicorn really executed both NOP and HLT in _run_body_pcs,
        # yet unverified PCs MUST NOT be committed to observed_body_pcs.
        self.assertEqual(runner._run_body_pcs, {0, 1})
        self.assertEqual(runner.observed_body_pcs, set())
        self.assertEqual(runner.observed_branch_outcomes, set())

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
