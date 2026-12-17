#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: media-free unit tests for generic pr_vm factory infrastructure
"""Self-contained tests for lift_unit_vm (--split-dir, --check, CRLF negative) and
verify_unicorn_vm (branch-outcome tracking, static hints, cold/warm build-cache parity).
"""

import hashlib
import io
import json
import multiprocessing as mp
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from contextlib import redirect_stdout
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

    def test_parallel_pool_missing_symbol_surfaces_bounded_error_and_healthy_control(self):
        """Round-2 Blocker 3: missing pr_vm_registry_clear in parallel pool must fail fast without respawn loop,
        zero partial PASS, and zero orphan workers; healthy multi-worker synthetic control must PASS."""
        # Two tiny synthetic RETF functions (both 1 byte: CB = retf)
        retf_code = bytes.fromhex("cb")
        rows = []
        for idx, off in enumerate((0x0000, 0x0010)):
            rows.append({
                "id": f"OVL_00FD_{off:04X}",
                "domain": "overlay",
                "canonical_seg": "0x00FD",
                "offset": f"0x{off:04X}",
                "code_bytes": 1,
                "bound_bytes": 1,
                "instruction_count": 1,
                "code_sha256": hashlib.sha256(retf_code).hexdigest(),
                "ret_kind": "far",
                "retf_pop": 0,
                "calls": [],
            })

        class SyntheticLoader:
            load_base = 0x1000

            def raw_function_bytes(self, _row):
                return retf_code

        with tempfile.TemporaryDirectory(prefix="test-pool-r2-") as tmp:
            t = Path(tmp)
            # 1. Missing-symbol negative test: .so compiled without pr_vm_registry_clear
            bad_c = t / "missing_sym.c"
            bad_c.write_text("int unrelated_sym(void) { return 42; }\n")
            bad_so = t / "bad.so"
            subprocess.run(["gcc", "-shared", "-fPIC", str(bad_c), "-o", str(bad_so)], check=True)

            manifest_path = t / "m.json"
            manifest_path.write_text(json.dumps({
                "c_source": str(bad_c),
                "register_symbol": "pr_vm_register_synth_pool",
                "functions": rows,
            }))

            def fake_compile_bad(_srcs, out_so, **_kw):
                out_so.write_bytes(bad_so.read_bytes())
                return {"total_s": 0.0, "objects_hit": 0, "total_objects": 1}

            # Run in a bounded child process (timeout 10s) so an infinite respawn loop fails fast instead of hanging.
            buf = io.StringIO()
            t0 = time.monotonic()

            def run_missing_symbol():
                with patch.object(vuv, "MediaImageLoader", return_value=SyntheticLoader()), \
                     patch.object(vuv, "compile_shared_library", side_effect=fake_compile_bad):
                    vuv.verify_manifest([manifest_path], trials=1, workers=2, enforce_coverage=True)

            # Bounded execution via subprocess-like fork process with 10s join timeout.
            q = mp.get_context("fork").Queue()

            def _child_missing():
                os.setsid()
                out_capture = io.StringIO()
                try:
                    with redirect_stdout(out_capture):
                        run_missing_symbol()
                    q.put(("UNEXPECTED_PASS", out_capture.getvalue(), len(mp.active_children())))
                except BaseException as exc:
                    q.put((type(exc).__name__, str(exc), out_capture.getvalue(), len(mp.active_children())))

            proc = mp.get_context("fork").Process(target=_child_missing)
            proc.start()
            proc.join(timeout=10.0)
            if proc.is_alive():
                try:
                    os.killpg(proc.pid, signal.SIGKILL)
                except OSError:
                    proc.kill()
                proc.join(timeout=5.0)
                self.fail("Parallel pool timed out (worker initializer respawn loop on missing pr_vm_registry_clear)")
            dt = time.monotonic() - t0
            self.assertLess(dt, 10.0)
            res = q.get(timeout=2.0)
            self.assertEqual(res[0], "AttributeError", f"Expected AttributeError, got {res}")
            self.assertIn("pr_vm_registry_clear", res[1])
            self.assertEqual(res[2], "", f"Must not emit partial PASS stdout: {res[2]!r}")
            self.assertEqual(res[3], 0, f"Must not leave orphan worker processes: {res[3]}")

            # 2. Healthy multi-worker control: lift both synthetic RETF functions and verify with workers=2 vs workers=1.
            cat = {
                "start_sha256": "0" * 64,
                "ovr_sha256": "1" * 64,
                "resident_image": b"",
                "ovr_bytes": b"",
                "stub_map": {},
                "functions": {
                    r["id"]: {
                        "id": r["id"],
                        "domain": "overlay",
                        "seg": 0x00FD,
                        "offset": int(r["offset"], 16),
                        "file_offset": 0,
                        "bound_bytes": 1,
                        "span": retf_code,
                    }
                    for r in rows
                },
            }
            good_c = t / "good.c"
            good_h = t / "good.h"
            good_m = t / "good.json"
            luv.lift_batch(
                ids=[r["id"] for r in rows],
                batch_name="synth_pool_ok",
                out_c=good_c,
                out_h=good_h,
                out_manifest=good_m,
                catalog=cat,
                emit_bus_wrapper=False,
            )

            def fake_world_retf(_rng, _loader, fn_row, _idx, _all_rows, _lib, case_spec=None):
                ram = bytearray(vuv.RAM_SIZE)
                cs = 0x5000
                off = int(fn_row["offset"], 16)
                ss = 0x4000
                sp = 0x7E00
                ret_cs, ret_ip = vuv.SENTINEL_RET_CS, vuv.SENTINEL_RET_IP
                ram[(cs << 4) + off] = 0xCB
                ram[(ret_cs << 4) + ret_ip] = 0x90
                ram[(ss << 4) + sp:(ss << 4) + sp + 4] = ret_ip.to_bytes(2, "little") + ret_cs.to_bytes(2, "little")
                cpu = vuv.PrCpu(cs=cs, ip=off, ds=0x3000, es=0x3800, ss=ss, sp=sp, bp=0x7F80, flags=0x0202)
                ega = vuv.PrEga()
                return cpu, ram, ega, [(cs, 0x00FD)], (ret_cs << 4) + ret_ip

            out_w1 = io.StringIO()
            out_w2 = io.StringIO()
            with patch.object(vuv, "MediaImageLoader", return_value=SyntheticLoader()), \
                 patch.object(vuv, "make_trial_world", side_effect=fake_world_retf):
                with redirect_stdout(out_w1):
                    r1 = vuv.verify_manifest([good_m], extra_sources=["src/vm/pr_borland_rtl.c"], trials=2, workers=1, enforce_coverage=True)
                with redirect_stdout(out_w2):
                    r2 = vuv.verify_manifest([good_m], extra_sources=["src/vm/pr_borland_rtl.c"], trials=2, workers=2, enforce_coverage=True)
            self.assertEqual(r1["functions_verified"], 2)
            self.assertEqual(r2["functions_verified"], 2)
            self.assertEqual(r2["workers"], 2)
            self.assertEqual(out_w1.getvalue(), out_w2.getvalue())
            self.assertIn("ROW_EXECUTED OVL_00FD_0000 PASS", out_w2.getvalue())
            self.assertIn("ROW_EXECUTED OVL_00FD_0010 PASS", out_w2.getvalue())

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

    def test_relocation_segment_immediate_emits_load_base_sum(self):
        # A 2-byte immediate that sits on a loader relocation fixup is a segment
        # word: the binary stores the link-time segment and the loader adds the
        # load base at run time. The emitter must render that sum, not the literal
        # and not a binding lookup (#2263: a unit id can equal a stub segment).
        #   mov ax, 0x1234  (B8 34 12, imm at span offset 1) ; retf (CB)
        code = bytes.fromhex("b83412cb")
        insns = luv.decode_cfg(code, 0)
        meta = {
            "id": "OVL_0001_0000", "domain": "overlay", "seg": 0x01,
            "offset": 0, "file_offset": 0, "bound_bytes": len(code),
            "span": code, "reloc_imm_offsets": [1],
        }
        src, _ = luv.CFunctionEmitter(meta, insns).emit_function(emit_bus_wrapper=False)
        self.assertIn("vm->cpu.ax = (uint16_t)((uint16_t)(0x1234u + vm->load_base))", src)
        self.assertNotIn("0x1234u)", src)
        self.assertNotIn("pr_vm_runtime_cs", src)
        # Without the relocation marker the literal is emitted verbatim.
        meta_plain = dict(meta, reloc_imm_offsets=[])
        src_plain, _ = luv.CFunctionEmitter(meta_plain, insns).emit_function(emit_bus_wrapper=False)
        self.assertIn("vm->cpu.ax = (uint16_t)(0x1234u)", src_plain)
        self.assertNotIn("pr_vm_runtime_cs", src_plain)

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
