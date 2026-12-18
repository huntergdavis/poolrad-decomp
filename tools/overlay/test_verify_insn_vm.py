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
from unittest.mock import patch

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

# LES DI,ES:[DI-2]; RETF. Its 4-byte operand spans the 64 KiB offset boundary when DI is 0, 1 or 0xFFFF.
LES_CODE = bytes.fromhex("26c47dfecb")

# INT 21h then RETF: the INT is not probed, so the row must not PASS.
INT_CODE = bytes.fromhex("cd21cb")

# MOV AX,2; RETF: a non-branch row whose states=1 plan must really execute.
MOV_CODE = bytes.fromhex("b80200cb")

# REP STOSW; RETF: Unicorn must run the whole REP instruction, not just one iteration.
REP_CODE = bytes.fromhex("f3abcb")

# LCALL 0x0019:0x0020; RETF: the registered Borland stub jumps to unit 0x17 entry 0x0809.
STUB_CALL_CODE = bytes.fromhex("9a20001900cb")

# DIV byte ptr [0x2000]; RETF: the zero-filled synthetic data segment guarantees a divide fault.
DIV_ZERO_CODE = bytes.fromhex("f6360020cb")

# SHL AX,2; RETF: count 2 always exercises the architecturally undefined-OF mask.
SHIFT_CODE = bytes.fromhex("c1e002cb")


class SyntheticLoader:
    load_base = 0x1000

    def __init__(self, code_by_id):
        self.code_by_id = code_by_id

    def raw_function_bytes(self, row):
        return self.code_by_id[row["id"]]


def make_world_fn(code_by_id, ram_patches=()):
    def world(_rng, _loader, fn_row, _idx, _all_rows, _lib, case_spec=None):
        ram = bytearray(vuv.RAM_SIZE)
        for linear, data in ram_patches:
            ram[linear:linear + len(data)] = data
        off = int(fn_row["offset"], 16)
        code = code_by_id[fn_row["id"]]
        base = (RUNTIME_CS << 4) + off
        ram[base:base + len(code)] = code
        cpu = vuv.PrCpu(cs=RUNTIME_CS, ip=off, ds=0x3000, es=0x3800, ss=0x4000, sp=0x7E00, bp=0x7F80, flags=0x0202)
        return cpu, ram, vuv.PrEga(), [(RUNTIME_CS, SEG)], 0
    return world


def lift(tmp: Path, name: str, functions: dict, reloc_imm_offsets=()):
    """functions: {offset: code}. Returns (manifest_path, code_by_id, {id: body_c_path})."""
    cat = {"start_sha256": "0" * 64, "ovr_sha256": "1" * 64, "resident_image": b"", "ovr_bytes": b"",
           "stub_map": {}, "functions": {}}
    code_by_id = {}
    for off, code in functions.items():
        fid = f"OVL_{SEG:04X}_{off:04X}"
        cat["functions"][fid] = {"id": fid, "domain": "overlay", "seg": SEG, "offset": off, "file_offset": 0,
                                 "bound_bytes": len(code), "span": code,
                                 "reloc_imm_offsets": list(reloc_imm_offsets)}
        code_by_id[fid] = code
    split = tmp / name / "src"
    manifest = tmp / name / "m.json"
    luv.lift_batch(ids=sorted(code_by_id), batch_name=name, out_c=split / "reg.c", out_h=tmp / name / "inc" / f"{name}.h",
                   out_manifest=manifest, catalog=cat, emit_bus_wrapper=False, split_dir=split)
    doc = json.loads(manifest.read_text())
    bodies = {r["id"]: Path(r["c_source"]) for r in doc["functions"]}
    return manifest, code_by_id, bodies


def run(manifest, code_by_id, ram_patches=(), **kw):
    out = io.StringIO()
    res = viv.verify_manifest([manifest], extra_sources=["src/vm/pr_borland_rtl.c"], loader=SyntheticLoader(code_by_id),
                              world_fn=make_world_fn(code_by_id, ram_patches), out=out, **kw)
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

    def test_public_apis_reject_zero_states(self):
        with self.assertRaisesRegex(ValueError, "states must be at least 1"):
            viv.verify_manifest([], states=0)
        with self.assertRaisesRegex(ValueError, "states must be at least 1"):
            viv.probe_function(None, lib=None, stepper=None, loader=None, all_rows_by_addr={}, states=0, seed=0)

    def test_non_branch_row_with_one_state_executes_and_detects_a_mutant(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-one-state-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_one_state", {0x0000: MOV_CODE})
            mutate_case(bodies["OVL_00FE_0000"], 0x0000, "0x0002u", "0x0003u")
            res, text = run(manifest, code, states=1)
        row = res["rows"][0]
        self.assertEqual(row["status"], "FAIL", text)
        self.assertEqual(row["cases"], 2)
        self.assertEqual((row["starts_agree"], row["starts_disagree"]), (1, 1))
        self.assertTrue(row["disagreements"][0].startswith("0x0000 mov ax, 2: ax C=0x0003 original=0x0002"))

    def test_rep_string_runs_all_iterations_through_the_api(self):
        observed = []
        real_step = viv.OriginalStepper.step

        def recording_step(stepper, cpu, ram_img, ins, is_string, is_call):
            result = real_step(stepper, cpu, ram_img, ins, is_string, is_call)
            if is_string:
                observed.append((ins.mnemonic, cpu.cx, result[0]["cx"]))
            return result

        with tempfile.TemporaryDirectory(prefix="test-insn-rep-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_rep", {0x0000: REP_CODE})
            with patch.object(viv.OriginalStepper, "step", new=recording_step):
                res, text = run(manifest, code, states=4)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", text)
        self.assertEqual(row["cases"], 8)
        self.assertTrue(any(mn == "rep stosw" and before > 1 and after == 0 for mn, before, after in observed), observed)

    def test_far_call_follows_ea_stub_through_the_api(self):
        stub = bytes.fromhex("ea09080060")  # JMP FAR 0x6000:0x0809
        with tempfile.TemporaryDirectory(prefix="test-insn-stub-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_stub", {0x0000: STUB_CALL_CODE})
            base_world = make_world_fn(code, (((0x1019 << 4) + 0x0020, stub),))

            def world(rng, loader, fn_row, idx, all_rows, lib, case_spec=None):
                cpu, ram, ega, bindings, stop = base_world(rng, loader, fn_row, idx, all_rows, lib, case_spec)
                loaded = bytes.fromhex("9a20001910cb")  # stub segment 0x0019 + load base 0x1000
                base = (RUNTIME_CS << 4) + int(fn_row["offset"], 16)
                ram[base:base + len(loaded)] = loaded
                return cpu, ram, ega, bindings + [(0x6000, 0x0017)], stop

            out = io.StringIO()
            res = viv.verify_manifest([manifest], extra_sources=["src/vm/pr_borland_rtl.c"], loader=SyntheticLoader(code),
                                      world_fn=world, out=out, states=1)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", out.getvalue())
        self.assertEqual(row["cases_stub_followed"], 1)
        self.assertEqual(row["cases"], 2)

    def test_divide_fault_is_matched_through_the_api(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-div-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_div", {0x0000: DIV_ZERO_CODE})
            res, text = run(manifest, code, states=1)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", text)
        self.assertEqual(row["cases_both_divide_fault"], 1)
        self.assertEqual(row["cases"], 2)

    def test_shift_count_above_one_masks_of_through_the_api(self):
        with tempfile.TemporaryDirectory(prefix="test-insn-shift-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_shift", {0x0000: SHIFT_CODE})
            res, text = run(manifest, code, states=1)
        row = res["rows"][0]
        self.assertEqual(row["status"], "PASS", text)
        self.assertEqual(row["cases_of_masked"], 1)
        self.assertEqual(row["cases"], 2)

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

    def test_operand_crosses_wrap_recognises_far_pointer_word_string_and_leave_operands(self):
        def first(code):
            return luv.decode_cfg(code + b"\xcb", 0)[0]

        def cpu(**regs):
            return vuv.PrCpu(flags=0x0202, **regs)

        les = first(bytes.fromhex("26c47dfe"))              # les di, es:[di - 2]: four bytes at DI-2
        self.assertTrue(viv.operand_crosses_wrap(les, cpu(di=0x0000)))
        self.assertTrue(viv.operand_crosses_wrap(les, cpu(di=0x0001)))
        self.assertTrue(viv.operand_crosses_wrap(les, cpu(di=0xFFFF)))
        self.assertFalse(viv.operand_crosses_wrap(les, cpu(di=0x0002)))
        self.assertFalse(viv.operand_crosses_wrap(les, cpu(di=0xFFFE)))
        word = first(bytes.fromhex("8b07"))                 # mov ax, [bx]: two bytes at BX
        self.assertTrue(viv.operand_crosses_wrap(word, cpu(bx=0xFFFF)))
        self.assertFalse(viv.operand_crosses_wrap(word, cpu(bx=0xFFFE)))
        byte = first(bytes.fromhex("8a07"))                 # mov al, [bx]: one byte can never span
        self.assertFalse(viv.operand_crosses_wrap(byte, cpu(bx=0xFFFF)))
        movsw = first(bytes.fromhex("f3a5"))                # rep movsw
        self.assertTrue(viv.operand_crosses_wrap(movsw, cpu(si=0xFFFC, di=0x0100, cx=3)))
        self.assertFalse(viv.operand_crosses_wrap(movsw, cpu(si=0xFFFC, di=0x0100, cx=2)))
        down = vuv.PrCpu(flags=0x0202 | viv.DF, si=0x0002, di=0x0100, cx=3)
        self.assertTrue(viv.operand_crosses_wrap(movsw, down))
        self.assertFalse(viv.operand_crosses_wrap(first(bytes.fromhex("89e5")), cpu(bp=0xFFFF)))   # mov bp, sp: no memory

    def test_states_spanning_the_64k_wrap_are_redrawn_and_would_otherwise_fail(self):
        # ES is 0x3800 in the synthetic world. Offset 0 of ES and the byte just past its 64 KiB hold different data,
        # so a far-pointer read that spans the boundary differs between the 8086 wrap (pr_vm) and Unicorn.
        patches = ((0x38000, bytes.fromhex("11223344")), (0x48000, bytes.fromhex("55667788")))
        with tempfile.TemporaryDirectory(prefix="test-insn-wrap-") as tmp:
            manifest, code, _ = lift(Path(tmp), "insn_wrap", {0x0000: LES_CODE})
            res, text = run(manifest, code, ram_patches=patches, states=60)
            row = res["rows"][0]
            self.assertEqual(row["status"], "PASS", text)
            self.assertGreater(row["states_redrawn_wrap"], 0)
            with patch.object(viv, "operand_crosses_wrap", return_value=False):
                res, text = run(manifest, code, ram_patches=patches, states=60)
        row = res["rows"][0]
        self.assertEqual(row["status"], "FAIL", text)
        self.assertIn("0x0000 les di, ptr es:[di - 2]: es C=", row["disagreements"][0])

    def test_relocated_immediate_is_load_base_sum_even_when_a_binding_has_the_same_segment(self):
        # #2263: MOV DX,0x0068 with a relocation on its immediate. The file holds 0x0068; the loaded image holds
        # 0x0068 + load base. A binding whose canonical segment is also 0x0068 must not change the lifted value.
        raw = bytes.fromhex("ba6800cb")
        loaded = bytes.fromhex("ba6810cb")              # load base 0x1000 added by the loader
        with tempfile.TemporaryDirectory(prefix="test-insn-reloc-") as tmp:
            manifest, code, bodies = lift(Path(tmp), "insn_reloc", {0x0000: raw}, reloc_imm_offsets=[1])
            self.assertIn("(uint16_t)(0x0068u + vm->load_base)", bodies["OVL_00FE_0000"].read_text())

            def world(_rng, _loader, fn_row, _idx, _all_rows, _lib, case_spec=None):
                ram = bytearray(vuv.RAM_SIZE)
                ram[RUNTIME_CS << 4:(RUNTIME_CS << 4) + len(loaded)] = loaded
                cpu = vuv.PrCpu(cs=RUNTIME_CS, ip=0, ds=0x3000, es=0x3800, ss=0x4000, sp=0x7E00, bp=0x7F80, flags=0x0202)
                return cpu, ram, vuv.PrEga(), [(RUNTIME_CS, SEG), (0x7777, 0x0068)], 0

            out = io.StringIO()
            res = viv.verify_manifest([manifest], extra_sources=["src/vm/pr_borland_rtl.c"], loader=SyntheticLoader(code),
                                      world_fn=world, out=out, states=3)
        self.assertEqual(res["rows"][0]["status"], "PASS", out.getvalue())
        self.assertEqual(res["rows"][0]["starts_agree"], 2)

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
