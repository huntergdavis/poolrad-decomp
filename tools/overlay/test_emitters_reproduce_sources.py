#!/usr/bin/env python3
"""Generated sources must stay reproducible by their emitters (the #1433 generator hazard).

#1433 hand-fixed the pinned MUL/AF flag rules in five generated files without changing
their emit_* generators, so re-running any emitter silently dropped the fixes. Two checks:

- media-free (runs in CI): every flag helper in a generated file appears verbatim in its
  emitter's template, so a hand edit to a helper without the template fails here;
- with the owner START.EXE under resources/: each emitter's own --check reproduces its
  .c and .h byte for byte. Without the media this suite FAILS with an explicit REFUSED
  diagnostic. Media-free CI explicitly reports NOT RUN and runs only the media-free
  cases below. tools/run_media_checks.sh is the required local reproduction gate.
"""
# NOT_A_ROW_CHECKER: checks that emit_* generators reproduce their committed outputs; it checks no registered row
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
OVERLAY = ROOT / "tools/overlay"
MEDIA = ROOT / "resources/DOS/POOLRAD/START.EXE"
EMITTERS = {
    "emit_ovl038_0400": "src/recovered/overlay_u38_handler_0400_cpu.c",
    "emit_ovl038_10de": "src/recovered/overlay_u38_10de_cpu.c",
    "emit_ovl038_0775": "src/recovered/overlay_u38_handler_0775_cpu.c",
    "emit_ovl038_09c0": "src/recovered/overlay_u38_handler_09c0_cpu.c",
    "emit_ovl038_0b1b": "src/recovered/overlay_u38_0b1b_cpu.c",
    "emit_ovl038_05eb": "src/recovered/overlay_u38_05eb_cpu.c",
    "emit_ovl038_070f": "src/recovered/overlay_u38_070f_cpu.c",
    "emit_ovl038_0c4b": "src/recovered/overlay_u38_0c4b_cpu.c",
    "emit_ovl03b6_0000": "src/recovered/overlay_u3b6_window_0000_cpu.c",
    "emit_ovl03b9_05d9": "src/recovered/overlay_u3b9_entry6_05d9_cpu.c",
    "emit_ovl03ce_00f1": "src/recovered/overlay_u3ce_tile_00f1_cpu.c",
    "emit_ovl03ce_04fc": "src/recovered/overlay_u3ce_sprite_04fc_cpu.c",
    "emit_ovl0025_0a74": "src/recovered/overlay_u25_store_hook_0a74_cpu.c",
    "emit_ovl0025_0c77": "src/recovered/overlay_u25_store_word_0c77_cpu.c",
    "emit_ovl001c_0def": "src/recovered/overlay_u1c_and_or_0def_cpu.c",
    "emit_ovl001c_0e5e": "src/recovered/overlay_u1c_gettable_0e5e_cpu.c",
    "emit_ovl001c_0ebc": "src/recovered/overlay_u1c_add_store_0ebc_cpu.c",
    "emit_ovl001c_0234": "src/recovered/overlay_u1c_random_0234_cpu.c",
    "emit_ovl001c_1435": "src/recovered/overlay_u1c_party_stats_1435_cpu.c",
    "emit_ovl005e_1351": "src/recovered/overlay_u5e_slot_minimum_1351_cpu.c",
    "emit_ovl0031_02eb": "src/recovered/overlay_u31_candidate_any_02eb_cpu.c",
    "emit_ovl001c_13d7": "src/recovered/overlay_u1c_store_frame_13d7_cpu.c",
    "emit_ovl001c_0126": "src/recovered/overlay_u1c_ecl_compare_0126_cpu.c",
    "emit_ovl001c_12c6": "src/recovered/overlay_u1c_party_strength_12c6_cpu.c",
    "emit_ovl001c_01a3": "src/recovered/overlay_u1c_arith_01a3_cpu.c",
    "emit_ovl001c_16c9": "src/recovered/overlay_u1c_surprise_16c9_cpu.c",
    "emit_ovl001c_1629": "src/recovered/overlay_u1c_party_surprise_1629_cpu.c",
    "emit_ovl001c_2c03": "src/recovered/overlay_u1c_record_search_2c03_cpu.c",
    "emit_ovl001c_0292": "src/recovered/overlay_u1c_save_word_0292_cpu.c",
    "emit_ovl03bd_0e08": "src/recovered/overlay_u3bd_wallset_0e08_cpu.c",
    "emit_ovl040c_003b": "src/recovered/overlay_u40c_symbols_003b_cpu.c",
    "emit_ovl040c_015d": "src/recovered/overlay_u40c_tile_015d_cpu.c",
    "emit_u1c_save_0292": "src/recovered/overlay_u1c_save_0292_cpu.c",
    "emit_u1c_save_table_0ebc": "src/recovered/overlay_u1c_save_table_0ebc_cpu.c",
    "emit_res03f1_box_0000": "src/recovered/resident_03f1_box_0000_cpu.c",
    "emit_res0464_blit_1951": "src/recovered/resident_0464_blit_1951_cpu.c",
    "emit_res0464_compose_08d4": "src/recovered/resident_0464_compose_08d4_cpu.c",
    "emit_res08ae_time_0000": "src/recovered/resident_08ae_time_0000_cpu.c",
    "emit_res0709_time_0c3f": "src/recovered/resident_0709_time_0c3f_cpu.c",
}
FLAG_HELPERS = ("mul16", "shift", "logic", "incdec", "szp")
HELPER = re.compile(r"^static [a-z0-9_ ]+\*?(" + "|".join(FLAG_HELPERS) + r")\(.*?^}\n", re.S | re.M)


class EmitterTest(unittest.TestCase):
    def test_emitter_set_is_pinned(self):
        found = {p.stem for p in OVERLAY.glob("emit_*.py") if p.stem != "emit_raw_cpu_c"}
        self.assertEqual(found, set(EMITTERS),
                         "a new emit_* generator needs an entry here (its output file)")

    def test_flag_helpers_in_outputs_come_from_templates(self):
        for emitter, output in EMITTERS.items():
            # a generator may keep its shared template in candidate_ecl_template.py
            generator = OVERLAY / f"{emitter}.py"
            template = generator.read_text()
            shared = OVERLAY / "candidate_ecl_template.py"
            if shared.exists():
                template += "\n" + shared.read_text()
            if emitter == "emit_res0709_time_0c3f":
                # This emitter uses the generated 08AE source as its template; that
                # source is itself checked against its own emitter above.
                template += "\n" + (ROOT / EMITTERS["emit_res08ae_time_0000"]).read_text()
            helpers = [m.group(0) for m in HELPER.finditer((ROOT / output).read_text())]
            self.assertTrue(helpers, f"{output}: no flag helper found, the pattern is stale")
            for body in helpers:
                with self.subTest(emitter=emitter, helper=body.split("(")[0].split()[-1]):
                    self.assertIn(body, template,
                                  f"{output} has a flag helper its emitter does not generate")

    def test_u1c_callee_status_contract_rejects_drift(self):
        with patch.object(sys, "path", [str(OVERLAY), *sys.path]):
            from callee_status_contract import render_call_statuses

        source = "static int call_slot_0136(void)\n{\n    CALLEE_STATUS\n}"
        calls = {0x25: "call_slot_0136"}
        wrapper = ("typedef enum { W_OK = 0, W_ARGUMENT, W_CALLEE, W_TRANSFER } wrapper_status;")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory)
            header = path / "overlay_u25_slot_value_0136.h"
            callee = ("typedef enum { PR_U25_SLOT_VALUE_OK, PR_U25_SLOT_VALUE_TRANSFER, "
                      "%s } pr_u25_slot_value_status;")
            header.write_text(callee % "PR_U25_SLOT_VALUE_LIMIT")

            def render(src=source, outer=wrapper):
                return render_call_statuses(src, outer, "wrapper_status", "W_", calls, path)

            self.assertIn("case PR_U25_SLOT_VALUE_LIMIT:", render())
            self.assertIn("case PR_U25_SLOT_VALUE_TRANSFER:\n        return stop(r, s, STATUS(TRANSFER));", render())
            with self.assertRaisesRegex(ValueError, "status adapters"):
                render(src="")
            with self.assertRaisesRegex(ValueError, "status adapters"):
                render(src=source + "\n" + source)
            with self.assertRaisesRegex(ValueError, "status adapters"):
                render(src=source.replace("call_slot_0136", "call_word_06af"))
            with self.assertRaisesRegex(ValueError, "TRANSFER"):
                render(outer=wrapper.replace("W_TRANSFER", "W_TRANSFER = 4"))
            header.write_text(callee % "PR_U25_SLOT_VALUE_EXIT")
            with self.assertRaisesRegex(ValueError, "EXIT has no status mapping"):
                render()
            header.write_text(callee % "PR_U25_SLOT_VALUE_NEW_STOP")
            with self.assertRaisesRegex(ValueError, "NEW_STOP has no status mapping"):
                render()

    def test_u1c_composed_transfer_probes(self):
        probe = ROOT / "tests/recovered/u1c_composed_transfer_probe.c"
        with tempfile.TemporaryDirectory() as directory:
            for entry in ("0e5e", "0def"):
                output = EMITTERS.get(f"emit_ovl001c_{entry}")
                if output is None:
                    continue
                with self.subTest(entry=entry):
                    binary = Path(directory) / entry
                    compile_probe = subprocess.run(
                        ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
                         "-I", str(ROOT / "include"), f"-DTEST_{entry.upper()}",
                         str(probe), str(ROOT / output), "-o", str(binary)],
                        capture_output=True, text=True, timeout=30)
                    self.assertEqual(compile_probe.returncode, 0, compile_probe.stdout + compile_probe.stderr)
                    result = subprocess.run([str(binary)], capture_output=True, text=True, timeout=10)
                    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                    self.assertIn("TRANSFER_PROBES PASS: RETURN control + 6 calls", result.stdout)

    def test_emitters_reproduce_outputs_with_media(self):
        if not MEDIA.is_file():
            self.fail("REFUSED: owner START.EXE missing under resources/DOS/POOLRAD/: "
                      "emitter --check NOT run; supply owner media to run this gate")
        for emitter in EMITTERS:
            with self.subTest(emitter=emitter):
                run = subprocess.run([sys.executable, f"{emitter}.py", "--check"], cwd=OVERLAY,
                                     capture_output=True, text=True, timeout=600)
                self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
                self.assertIn("EMIT_CHECK OK", run.stdout)


    def test_emitter_check_rejects_crlf(self):
        """CRLF in a generated .c must fail emitter --check (issue #2236, zero credit).

        emit_ovl001c_16c9.py compares read_bytes() against text.encode('utf-8'), so a
        CRLF-converted output cannot match the LF-only generated text. The file is
        restored in finally even if the assertion fails.
        """
        if not MEDIA.is_file():
            self.skipTest("owner START.EXE missing under resources/DOS/POOLRAD/: "
                          "emitter --check NOT run")
        emitter = "emit_ovl001c_16c9"
        output_c = ROOT / EMITTERS[emitter]
        original = output_c.read_bytes()
        try:
            output_c.write_bytes(original.replace(b"\n", b"\r\n"))
            run = subprocess.run([sys.executable, f"{emitter}.py", "--check"], cwd=OVERLAY,
                                 capture_output=True, text=True, timeout=600)
            self.assertEqual(run.returncode, 1, run.stdout + run.stderr)
            self.assertIn("EMIT_CHECK MISMATCH", run.stdout)
        finally:
            output_c.write_bytes(original)


class MissingMediaTest(unittest.TestCase):
    def test_missing_media_fails_before_any_emitter_runs(self):
        # An isolated absent path exercises the real test without moving shared media.
        with tempfile.TemporaryDirectory() as directory:
            with patch.object(sys.modules[__name__], "MEDIA", Path(directory) / "START.EXE"):
                with patch.object(subprocess, "run") as run:
                    case = EmitterTest("test_emitters_reproduce_outputs_with_media")
                    with self.assertRaisesRegex(AssertionError, "REFUSED:.*emitter --check NOT run"):
                        case.test_emitters_reproduce_outputs_with_media()
                    run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
