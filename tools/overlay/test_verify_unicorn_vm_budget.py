#!/usr/bin/env python3
"""Zero-media tests for the verify_unicorn_vm execution caps.

A case that exceeds the original's instruction cap, or the C model's step budget, must FAIL as TIMEOUT. It must never
PASS, and the auto-cover pass must never skip it. A case that finishes under the caps must behave exactly as before.
"""

import hashlib
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import verify_unicorn_vm as vuv  # noqa: E402

CS = 0x5000
# 0000: EB FE   jmp 0x0000   (never returns)
SPIN_CODE = bytes.fromhex("ebfe")
# 0000: 55 push bp / 0001: B9 64 00 mov cx,100 / 0004: E2 FE loop 0x0004 / 0006: 5D pop bp / 0007: CB retf
LOOP_CODE = bytes.fromhex("55b96400e2fe5dcb")


def _world_for(code, canonical_seg):
    def fake_world(_rng, _loader, _fn_row, _idx, _all_rows, _lib, case_spec=None):
        ram = bytearray(vuv.RAM_SIZE)
        ram[CS << 4:(CS << 4) + len(code)] = code
        s_phys = (vuv.SENTINEL_RET_CS << 4) + vuv.SENTINEL_RET_IP
        ram[s_phys] = 0x90
        struct.pack_into("<HH", ram, (0x4000 << 4) + 0x7E00, vuv.SENTINEL_RET_IP, vuv.SENTINEL_RET_CS)
        cpu = vuv.PrCpu(cs=CS, ip=0, ds=0x3000, es=0x3800, ss=0x4000, sp=0x7E00, bp=0x7F80, flags=0x0202)
        return cpu, ram, vuv.PrEga(), [(CS, canonical_seg)], s_phys
    return fake_world


class _Loader:
    load_base = 0x1000

    def __init__(self, code):
        self.code = code

    def raw_function_bytes(self, _row):
        return self.code


class ExecutionCapTest(unittest.TestCase):
    def _spin_row(self):
        return {
            "id": "OVL_00FD_0000", "domain": "overlay", "canonical_seg": "0x00FD", "offset": "0x0000",
            "code_bytes": len(SPIN_CODE), "bound_bytes": len(SPIN_CODE), "instruction_count": 1,
            "code_sha256": hashlib.sha256(SPIN_CODE).hexdigest(), "ret_kind": "far", "retf_pop": 0, "calls": [],
        }

    def _run_spin(self, trials, auto_cover):
        row = self._spin_row()
        runner = vuv.ReusableUnicorn16(None)
        with patch.object(vuv, "make_trial_world", side_effect=_world_for(SPIN_CODE, 0x00FD)):
            with self.assertRaises(vuv.ExecutionBudgetExhaustedError) as ctx:
                vuv._verify_one_function(
                    row, all_rows_by_addr={(0x00FD, 0): row}, loader=_Loader(SPIN_CODE), lib=None, runner=runner,
                    corpus_records=[], trials=trials, seed=1, enforce_coverage=True, auto_cover_budget=auto_cover,
                    insn_cap=1000,
                )
        return str(ctx.exception), runner

    def test_instruction_cap_fails_a_trial_case_as_timeout(self):
        msg, runner = self._run_spin(trials=1, auto_cover=0)
        self.assertIn("TIMEOUT: original exceeded the instruction cap (1000)", msg)
        self.assertNotIsInstance(vuv.ExecutionBudgetExhaustedError(msg), vuv.OriginalPreReturnStopError)
        self.assertEqual(runner.observed_body_pcs, set())  # nothing from the capped case is committed

    def test_instruction_cap_fails_an_autocover_case_instead_of_skipping_it(self):
        msg, runner = self._run_spin(trials=0, auto_cover=3)
        self.assertIn("[autocover_0]: TIMEOUT: original exceeded the instruction cap (1000)", msg)
        self.assertEqual(runner.observed_body_pcs, set())

    def test_c_step_budget_fails_as_timeout_and_defaults_pass_unchanged(self):
        cat = {
            "start_sha256": "0" * 64, "ovr_sha256": "1" * 64, "resident_image": b"", "ovr_bytes": b"", "stub_map": {},
            "functions": {"OVL_00FF_0000": {
                "id": "OVL_00FF_0000", "domain": "overlay", "seg": 0x00FF, "offset": 0x0000, "file_offset": 0,
                "bound_bytes": len(LOOP_CODE), "span": LOOP_CODE}},
        }
        with tempfile.TemporaryDirectory(prefix="test-insn-cap-") as tmp:
            t = Path(tmp)
            doc = luv.lift_batch(ids=["OVL_00FF_0000"], batch_name="synth_cap", out_c=t / "src" / "reg.c",
                                 out_h=t / "inc" / "synth.h", out_manifest=t / "m.json", catalog=cat,
                                 emit_bus_wrapper=False, split_dir=t / "src")
            lib = vuv.build_shared_library(["src/vm/pr_borland_rtl.c", *doc["c_sources"]], [doc["register_symbol"]],
                                           include_dirs=[ROOT / "include", t / "inc"])
            row = doc["functions"][0]

            def run(**caps):
                runner = vuv.ReusableUnicorn16(lib)
                with patch.object(vuv, "make_trial_world", side_effect=_world_for(LOOP_CODE, 0x00FF)):
                    return vuv._verify_one_function(
                        row, all_rows_by_addr={(0x00FF, 0): row}, loader=_Loader(LOOP_CODE), lib=lib, runner=runner,
                        corpus_records=[], trials=1, seed=1, enforce_coverage=True, **caps)

            # The original takes 1 + 1 + 100 + 1 + 1 = 104 instructions; C ticks once per instruction (pr_vm_tick).
            with self.assertRaises(vuv.ExecutionBudgetExhaustedError) as ctx:
                run(c_step_budget=50)
            self.assertIn("TIMEOUT: C model exceeded the step budget (50) after the original returned", str(ctx.exception))

            with self.assertRaises(vuv.ExecutionBudgetExhaustedError) as ctx:
                run(insn_cap=50)
            self.assertIn("TIMEOUT: original exceeded the instruction cap (50)", str(ctx.exception))

            summary, line, _ = run()  # defaults: both caps far above 104
            self.assertEqual(summary["status"], "PASS")
            self.assertEqual((summary["observed_starts"], summary["expected_starts"]), (5, 5))
            self.assertEqual(line, "ROW_EXECUTED OVL_00FF_0000 PASS")
            summary0, _, _ = run(insn_cap=0, c_step_budget=0)  # caps disabled: the pre-cap behaviour
            self.assertEqual(summary0, summary)


if __name__ == "__main__":
    unittest.main()
