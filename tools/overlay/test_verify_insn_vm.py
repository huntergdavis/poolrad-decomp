#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: media-free unit tests for the per-instruction pr_vm differential
"""Self-contained tests for verify_insn_vm: a synthetic function passes, deliberately broken lifted
instructions in the MIDDLE of a function are reported at their own address, every conditional
branch mnemonic gets both outcomes, unprobed instructions keep a row from PASS, and the result
does not depend on the worker count. No game media is read.
"""

import io
import json
from pathlib import Path
import re
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import verify_insn_vm as viv  # noqa: E402
import verify_unicorn_vm as vuv  # noqa: E402

SEG = 0x00FE
RUNTIME_CS = 0x5000

#   0000: 55             push bp
#   0001: 89 E5          mov bp, sp
#   0003: 83 7E 06 00    cmp word ptr [bp + 6], 0
#   0007: 74 05          je 0x000E
#   0009: B8 01 00       mov ax, 1
#   000C: EB 03          jmp 0x0011
#   000E: B8 02 00       mov ax, 2
#   0011: 5D             pop bp
#   0012: CA 02 00       retf 2
BRANCH_CODE = bytes.fromhex("5589e5837e06007405b80100eb03b802005dca0200")

# Sixteen Jcc, then LOOP, JCXZ, LOOPNE, LOOPE; each jumps over one NOP. Ends in RETF.
ALL_BRANCH_CODE = b"".join(bytes((op, 0x01, 0x90)) for op in list(range(0x70, 0x80)) + [0xE2, 0xE3, 0xE0, 0xE1]) + b"\xcb"

# OUT DX,AL; OUT DX,AX; IN AL,DX; IN AX,DX; RETF: port events must match in order.
PORT_CODE = bytes.fromhex("eeefecedcb")

# INT 21h then RETF: the INT is not probed, so the row must not PASS.
INT_CODE = bytes.fromhex("cd21cb")


class SyntheticLoader:
    load_base = 0x1000

    def __init__(self, code_by_id):
        self.code_by_id = code_by_id

    def raw_function_bytes(self, row):
        return self.code_by_id[row["id"]]


def make_world_fn(code_by_id):
    def world(_rng, _loader, fn_row, _idx, _all_rows, _lib, case_spec=None):
        ram = bytearray(vuv.RAM_SIZE)
        off = int(fn_row["offset"], 16)
        code = code_by_id[fn_row["id"]]
        base = (RUNTIME_CS << 4) + off
        ram[base:base + len(code)] = code
        cpu = vuv.PrCpu(cs=RUNTIME_CS, ip=off, ds=0x3000, es=0x3800, ss=0x4000, sp=0x7E00, bp=0x7F80, flags=0x0202)
        return cpu, ram, vuv.PrEga(), [(RUNTIME_CS, SEG)], 0
    return world


def lift(tmp: Path, name: str, functions: dict):
    """functions: {offset: code}. Returns (manifest_path, code_by_id, {id: body_c_path})."""
    cat = {"start_sha256": "0" * 64, "ovr_sha256": "1" * 64, "resident_image": b"", "ovr_bytes": b"",
           "stub_map": {}, "functions": {}}
    code_by_id = {}
    for off, code in functions.items():
        fid = f"OVL_{SEG:04X}_{off:04X}"
        cat["functions"][fid] = {"id": fid, "domain": "overlay", "seg": SEG, "offset": off, "file_offset": 0,
                                 "bound_bytes": len(code), "span": code}
        code_by_id[fid] = code
    split = tmp / name / "src"
    manifest = tmp / name / "m.json"
    luv.lift_batch(ids=sorted(code_by_id), batch_name=name, out_c=split / "reg.c", out_h=tmp / name / "inc" / f"{name}.h",
                   out_manifest=manifest, catalog=cat, emit_bus_wrapper=False, split_dir=split)
    doc = json.loads(manifest.read_text())
    bodies = {r["id"]: Path(r["c_source"]) for r in doc["functions"]}
    return manifest, code_by_id, bodies


def run(manifest, code_by_id, **kw):
    out = io.StringIO()
    res = viv.verify_manifest([manifest], extra_sources=["src/vm/pr_borland_rtl.c"], loader=SyntheticLoader(code_by_id),
                              world_fn=make_world_fn(code_by_id), out=out, **kw)
    return res, out.getvalue()


def mutate_case(body: Path, address: int, old: str, new: str):
    """Change one token inside exactly one instruction case of a lifted body."""
    text = body.read_text()
    m = re.search(rf"        case 0x{address:04X}u:\n(?:.*\n)*?            (?:pc = [^\n]*; break;|return [^\n]*;)\n", text)
    assert m, f"case 0x{address:04X} not found"
    block = m.group(0)
    assert block.count(old) >= 1, f"{old!r} not in case 0x{address:04X}: {block!r}"
    body.write_text(text[:m.start()] + block.replace(old, new, 1) + text[m.end():])


class VerifyInsnVmTest(unittest.TestCase):
    def test_synthetic_function_passes_with_every_start_and_both_branch_outcomes(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-ok-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_ok", {0x0000: BRANCH_CODE})
            res, text = run(manifest, code, states=4)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", text)
        self.assertEqual((row["starts_agree"], row["instructions"]), (9, 9))
        self.assertEqual((row["branch_outcomes_seen"], row["branch_outcomes_expected"]), (2, 2))
        self.assertEqual(len(res["wrapped_sources"]), 1)
        self.assertIn("INSN_ROW OVL_00FE_0000 PASS starts=9/9 branch_outcomes=2/2 unprobed=0", text)

    def test_wrong_value_in_a_mid_function_instruction_is_reported_at_its_address(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-mut-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_mut", {0x0000: BRANCH_CODE})
            mutate_case(bodies["OVL_00FE_0000"], 0x000E, "0x0002u", "0x0003u")   # mov ax, 2 -> 3
            res, text = run(manifest, code, states=4)
        row = res["rows"][0]
        self.assertEqual(row["status"], "FAIL", text)
        self.assertEqual(row["starts_disagree"], 1)
        self.assertEqual(row["starts_agree"], 8)
        self.assertTrue(row["disagreements"][0].startswith("0x000E mov ax, 2: ax C=0x0003 original=0x0002"), row["disagreements"])

    def test_wrong_branch_target_is_reported_at_the_branch(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-br-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_br", {0x0000: BRANCH_CODE})
            mutate_case(bodies["OVL_00FE_0000"], 0x0007, "0x000Eu", "0x0011u")   # je 0x000E -> 0x0011
            res, text = run(manifest, code, states=2)
        row = res["rows"][0]
        self.assertEqual(row["status"], "FAIL", text)
        self.assertEqual(row["starts_disagree"], 1)
        self.assertIn("0x0007 je", row["disagreements"][0])
        self.assertIn("ip C=0x0011 original=0x000E", row["disagreements"][0])

    def test_every_conditional_branch_mnemonic_gets_both_outcomes_from_directed_states(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-jcc-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_jcc", {0x0000: ALL_BRANCH_CODE})
            res, text = run(manifest, code, states=1)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", text)
        self.assertEqual((row["branch_outcomes_seen"], row["branch_outcomes_expected"]), (40, 40))
        self.assertEqual(row["missing_branch_outcomes"], [])

    def test_port_instructions_are_probed_and_a_wrong_port_width_is_reported(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-io-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_io", {0x0000: PORT_CODE})
            res, text = run(manifest, code, states=3)
            self.assertEqual(res["rows"][0]["status"], "PASS", text)
            self.assertEqual(res["rows"][0]["starts_unprobed"], 0)
            body = bodies["OVL_00FE_0000"]
            before = body.read_text()
            m = re.search(r"        case 0x0000u:\n(?:.*\n)*?            pc = [^\n]*; break;\n", before)
            self.assertIsNotNone(m)
            broken = m.group(0).replace("pr_cpu_al(&vm->cpu)", "(uint8_t)(pr_cpu_al(&vm->cpu) ^ 1u)")
            self.assertNotEqual(broken, m.group(0), m.group(0))
            body.write_text(before[:m.start()] + broken + before[m.end():])
            res, text = run(manifest, code, states=3)
        row = res["rows"][0]
        self.assertEqual(row["status"], "FAIL", text)
        self.assertIn("0x0000 out dx, al: port events", row["disagreements"][0])

    def test_unprobed_instruction_makes_the_row_incomplete_and_the_cli_exit_nonzero(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-int-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_int", {0x0000: INT_CODE})
            res, text = run(manifest, code, states=2)
        row = res["rows"][0]
        self.assertEqual(row["status"], "INCOMPLETE", text)
        self.assertEqual(row["starts_unprobed"], 1)
        self.assertEqual(row["unprobed"], ["0x0000 int"])
        self.assertEqual(res["totals"]["PASS"], 0)

    def test_result_is_identical_for_one_and_two_workers(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-par-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_par", {0x0000: BRANCH_CODE, 0x0100: ALL_BRANCH_CODE})
            res1, text1 = run(manifest, code, states=2, workers=1)
            res2, text2 = run(manifest, code, states=2, workers=2)
        self.assertEqual(text1, text2)
        self.assertEqual(res1["rows"], res2["rows"])
        self.assertEqual(res2["workers"], 2)
        self.assertEqual(res1["totals"]["PASS"], 2)

    def test_non_dispatch_target_source_is_refused_and_empty_selection_is_refused(self):
        self.assertTrue(viv.is_generated_body("for (;;) {\n st = pr_vm_tick(vm, 1u);\n switch (pc) {\n"))
        self.assertFalse(viv.is_generated_body("st = pr_vm_tick(vm, 1u); /* no dispatch loop */"))
        self.assertFalse(viv.is_generated_body("int unrelated(void) { return 1; }"))
        with tempfile.TemporaryDirectory(prefix="test-insn-ref-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_ref", {0x0000: BRANCH_CODE})
            with self.assertRaisesRegex(ValueError, "absent from manifests"):
                run(manifest, code, target_ids={"OVL_00FE_7777"})
            body = bodies["OVL_00FE_0000"]
            body.write_text(body.read_text().replace("switch (pc)", "switch ((uint16_t)pc)"))
            with self.assertRaisesRegex(ValueError, "not a lift_unit_vm.py dispatch body"):
                run(manifest, code)

    def test_probe_header_only_touches_the_dispatch_tick(self):
        text = viv.PROBE_HEADER.read_text()
        self.assertEqual(text.count("#define "), 2)   # include guard + the tick macro
        self.assertIn("#define pr_vm_tick(vm, count) pr_vm_insn_probe_tick((vm), (count), &pc)", text)


if __name__ == "__main__":
    unittest.main()
