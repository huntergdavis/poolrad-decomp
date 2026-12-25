#!/usr/bin/env python3
"""The list of instructions that can never run: right entries pass, wrong ones fail.

All machine code here is written for the test. Needs capstone and unicorn, no game files.
"""
import contextlib
from hashlib import sha256
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dos16_handlers as C          # noqa: E402
import dos16_unreachable as U             # noqa: E402

ROW = "OVL_TEST_0040"
START = 0x40


def assemble(*lines, start=START):
    """(bytes, {label: address}). A line is hex, a "label:", or (opcode, label) for a relative jump."""
    labels, at = {}, start
    for line in lines:
        if isinstance(line, tuple):
            at += 1 + (2 if line[0] == "e9" else 1)
        elif line.endswith(":"):
            labels[line[:-1]] = at
        else:
            at += len(bytes.fromhex(line))
    code = bytearray()
    for line in lines:
        if isinstance(line, tuple):
            size = 2 if line[0] == "e9" else 1
            rel = labels[line[1]] - (start + len(code) + 1 + size)
            code += bytes.fromhex(line[0]) + rel.to_bytes(size, "little", signed=True)
        elif not line.endswith(":"):
            code += bytes.fromhex(line)
    return bytes(code), labels


PUSH, FRAME, SUB, POP, RETF = "55", "89e5", "83ec04", "5d", "cb"
CALL = "9a00000000"                        # lcall 0:0
STORE = "268905"                           # mov es:[di], ax


def byte_guard(load="b000", compare="3a46ff", extra=()):
    """mov al,0 / cmp al,[bp-1] / jbe: the jmp after the jbe never runs."""
    return assemble(PUSH, FRAME, SUB, CALL, load, *extra, compare, ("76", "on"), "dead:", ("e9", "out"),
                    "on:", "c646fe01", "out:", POP, RETF)


def word_guard(between=(), second=()):
    """A 32-bit test for > 0 in a loop, then one for < 0: after it [bp+8] is never > 0."""
    return assemble(PUSH, FRAME,
                    "loop:", "837e0800", ("7f", "body"), ("7d", "low"), *between, ("eb", "done"),
                    "low:", "837e0600", ("77", "body"), *second, ("eb", "done"),
                    "body:", CALL, ("eb", "loop"),
                    "done:", "837e0800", ("7c", "neg"), ("7e", "zero"), "dead:", ("e9", "out"),
                    "zero:", "837e0600", ("72", "neg"), ("eb", "out"),
                    "neg:", "90",
                    "out:", POP, RETF)


def entry(body, at, **changed):
    size = next(U.decoder().disasm(body[at - START:], at)).size
    out = dict(routine=ROW, address="%#x" % at, bytes=body[at - START:at - START + size].hex(),
               routine_sha256=sha256(body).hexdigest(), proof=U.KIND, reason="A test.")
    out.update(changed)
    return out


def unit(body, before=b"", after=b""):
    """A unit with the routine at START, a neighbour on each side, and its stub words."""
    head = bytearray(bytes.fromhex("5589e55dcb"))
    head += before + b"\x90" * (START - len(head) - len(before))
    tail = bytes.fromhex("5589e5") + after + bytes.fromhex("5dcb")
    return bytes(head) + body + tail, [0, START]


def prove(body, entries, code=None, stubs=None, digest=None):
    made, words = unit(body)
    return U.prove(entries, START, START + len(body), digest or sha256(body).hexdigest(),
                   code or made, words if stubs is None else stubs)


class RightEntries(unittest.TestCase):
    def test_byte_guard(self):
        body, at = byte_guard()
        addresses, lines = prove(body, [entry(body, at["dead"])])
        self.assertEqual(addresses, {at["dead"]})
        self.assertIn("1 x 256 = 256 combinations, 256 jump, 0 do not", "\n".join(lines))

    def test_word_guard_in_a_loop_over_all_values(self):
        body, at = word_guard()
        addresses, lines = prove(body, [entry(body, at["dead"])])
        self.assertEqual(addresses, {at["dead"]})
        text = "\n".join(lines)
        self.assertIn("65536 x 1 = 65536 combinations", text)
        self.assertIn("never goes there", text)


class ReachableAddresses(unittest.TestCase):
    def refused(self, made, message="a path reaches it"):
        body, at = made
        with self.assertRaisesRegex(AssertionError, message):
            prove(body, [entry(body, at["dead"])])

    def test_plainly_reachable(self):
        body, at = word_guard()
        with self.assertRaisesRegex(AssertionError, "a path reaches it"):
            prove(body, [entry(body, at["neg"])])

    def test_hard_to_reach_one_caller_value_in_65536(self):
        self.refused(assemble(PUSH, FRAME, "817e063412", ("75", "out"), "dead:", "90", "out:", POP, RETF))

    def test_hard_to_reach_guard_on_what_a_caller_passes(self):
        self.refused(byte_guard(load="b001"))
        self.refused(byte_guard(load="8a4606"))          # mov al,[bp+6]

    def test_a_call_after_the_value_was_loaded(self):
        self.refused(byte_guard(extra=(CALL,)))

    def test_a_call_or_a_store_between_the_compares(self):
        for change in (CALL, STORE, "c746080100", "ff4608"):
            with self.subTest(change):
                self.refused(word_guard(between=(change,)))
                self.refused(word_guard(second=(change,)))

    def test_a_second_way_in(self):
        body, at = assemble(PUSH, FRAME, "837e0600", ("74", "dead"), "b000", "3a46ff", ("76", "out"),
                            "dead:", "90", "out:", POP, RETF)
        self.refused((body, at))

    def test_reachable_only_after_a_loop_has_gone_round(self):
        self.refused(assemble(PUSH, FRAME, "b000", "top:", "3c01", ("74", "dead"), "b001", ("eb", "top"),
                              "dead:", "90", POP, RETF))


class WhatTheWalkRefuses(unittest.TestCase):
    def refused(self, lines, message):
        body, at = assemble(PUSH, FRAME, *lines, "dead:", "90", POP, RETF)
        with self.assertRaisesRegex(AssertionError, message):
            U.walk(body, START)

    def test_indirect_jump_and_calls(self):
        for hexed in ("ffe0", "ffd0", "ff5e06"):          # jmp ax, call ax, lcall [bp+6]
            with self.subTest(hexed):
                self.refused((hexed,), "indirect jump or call")

    def test_computed_return(self):
        self.refused(("50", "c3"), "only return")          # push ax; ret

    def test_prefixed_return(self):
        self.refused(("50", "f3c3"), "with a prefix")      # push ax; rep ret

    def test_32_bit_compare(self):
        self.refused(("663d01000000",), "not 8 or 16 bits")

    def test_jump_into_an_instruction(self):
        self.refused(("eb01", "b800e9"), "enters an instruction")


class WrongEntries(unittest.TestCase):
    def setUp(self):
        self.body, self.at = byte_guard()
        self.dead = self.at["dead"]

    def refused(self, message, **changed):
        with self.assertRaisesRegex(AssertionError, message):
            prove(self.body, [entry(self.body, self.dead, **changed)])

    def test_wrong_byte(self):
        right = entry(self.body, self.dead)["bytes"]
        self.refused("instruction bytes differ", bytes=right[:-1] + ("1" if right[-1] == "0" else "0"))

    def test_wrong_routine_hash_in_the_entry(self):
        self.refused("routine hash changed", routine_sha256="0" * 64)

    def test_routine_changed_under_its_case_file(self):
        with self.assertRaisesRegex(AssertionError, "not the one in its case file"):
            prove(self.body, [entry(self.body, self.dead)], digest="0" * 64)

    def test_no_instruction_there(self):
        for address in (self.dead + 1, START + len(self.body)):
            with self.subTest(address):
                self.refused("not needed", address="%#x" % address)


class OtherWaysIn(unittest.TestCase):
    def setUp(self):
        self.body, self.at = byte_guard()
        self.entry = entry(self.body, self.at["dead"])

    def refused(self, message, code=None, stubs=None):
        with self.assertRaisesRegex(AssertionError, message):
            prove(self.body, [self.entry], code=code, stubs=stubs)

    def after(self, opcode, target):
        """The unit with a neighbour that jumps or calls to target."""
        at = START + len(self.body) + 3
        size = 1 if opcode in ("eb", "74") else 2
        rel = (target - (at + 1 + size)).to_bytes(size, "little", signed=True)
        return unit(self.body, after=bytes.fromhex(opcode) + rel)[0]

    def test_stub_enters_the_routine(self):
        for word in (self.at["dead"], self.at["on"]):
            with self.subTest(word):
                self.refused("an overlay stub enters", stubs=[0, START, word])

    def test_a_neighbour_jumps_or_calls_into_it(self):
        for opcode in ("e9", "e8", "eb", "74"):
            for label in ("dead", "on"):
                with self.subTest(opcode=opcode, label=label):
                    self.refused("leads into it|may jump to the address", code=self.after(opcode, self.at[label]))

    def test_bytes_the_decode_skips(self):
        hidden = bytes.fromhex("c3") + b"\xe9" + ((self.at["dead"] - (START + len(self.body) + 7))).to_bytes(
            2, "little", signed=True)
        self.refused("may jump to the address", code=unit(self.body, after=hidden)[0])

    def test_table_holds_the_address(self):
        table = bytes.fromhex("c3") + self.at["dead"].to_bytes(2, "little")
        self.refused("a word in the unit holds the address", code=unit(self.body, after=table)[0])

    def test_indirect_jump_elsewhere_in_the_unit(self):
        self.refused("indirect jump or call in the unit", code=unit(self.body, after=bytes.fromhex("ffe0"))[0])

    def test_neighbour_may_call_the_routine_itself(self):
        prove(self.body, [self.entry], code=self.after("e8", START))


class Demand(unittest.TestCase):
    """require_coverage takes exactly the proved addresses out, and no case may run one."""
    BODY = {0x10, 0x11, 0x13}

    def test_listed_address_leaves_the_demand(self):
        C.require_coverage("row", self.BODY, 1, {0x10, 0x11}, {0x13})

    def test_others_are_still_demanded(self):
        with self.assertRaisesRegex(AssertionError, "0x11"):
            C.require_coverage("row", self.BODY, 1, {0x10}, {0x13})

    def test_a_case_runs_it(self):
        with self.assertRaisesRegex(AssertionError, "a case runs it"):
            C.require_coverage("row", self.BODY, 1, set(self.BODY), {0x13})

    def test_a_stopped_case_runs_it(self):
        with self.assertRaisesRegex(AssertionError, "a case runs it"):
            C.require_coverage("row", self.BODY, 1, {0x10, 0x11}, {0x13}, {0x13})

    def test_not_in_the_routine(self):
        with self.assertRaisesRegex(AssertionError, "not an instruction of the routine"):
            C.require_coverage("row", self.BODY, 1, set(self.BODY), {0x40})


class List(unittest.TestCase):
    def load(self, entries):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "list.json"
            path.write_text(json.dumps(entries))
            return U.load_list((ROW,), path)

    def test_the_committed_list_names_only_routines_the_checker_runs(self):
        U.load_list(C.CHECKER_ROWS)

    def test_bad_lists(self):
        body, at = byte_guard()
        good = entry(body, at["dead"])
        self.assertEqual(self.load([good]), {ROW: [good]})
        for bad, message in (([dict(good, routine="OVL_NONE_0000")], "does not run"),
                             ([dict(good, proof="trust me")], "unknown kind"),
                             ([good, dict(good)], "listed twice"),
                             ([dict(good, reason="")], "exactly these text fields"),
                             ([{k: v for k, v in good.items() if k != "bytes"}], "exactly these text fields")):
            with self.subTest(message), self.assertRaisesRegex(AssertionError, message):
                self.load(bad)


class Checker(unittest.TestCase):
    """main() proves the entry, and watches every case for the address. The emulator and C are replaced."""

    def run_main(self, stopped_runs_it=False, changed=()):
        body, at = byte_guard()
        dead = at["dead"]
        instructions = {i.address for i in U.decoder().disasm(body, START)}
        row = dict(id=ROW, unit=1, start=START, end=START + len(body), sha256=sha256(body).hexdigest(),
                   cases=[{"stop": None}, {"stop": 1}])
        code, stubs = unit(body)

        def compare(_row, _image, _stubs, _model, number, case, reached):
            reached.update(instructions - {dead})
            if case["stop"] and stopped_runs_it:
                reached.add(dead)

        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "list.json"
            path.write_text(json.dumps([entry(body, dead, **dict(changed))]))
            out = io.StringIO()
            with mock.patch.multiple(C, CHECKER_ROWS=(ROW,), load=lambda _: row, build=lambda *_: {ROW: None},
                                     original=lambda _: (body, {}), compare=compare,
                                     program=lambda _: (code, [], stubs)), \
                    mock.patch.object(U, "LIST", path), mock.patch.object(sys, "argv", ["check", ROW]), \
                    contextlib.redirect_stdout(out):
                C.main()
        return out.getvalue()

    def test_passes_and_shows_the_number(self):
        text = self.run_main()
        self.assertIn("can never run", text)
        self.assertIn("instructions reached, 1 listed as never run", text)

    def test_stopped_case_runs_the_address(self):
        with self.assertRaisesRegex(AssertionError, "a case runs it"):
            self.run_main(stopped_runs_it=True)

    def test_wrong_entry_stops_the_row(self):
        with self.assertRaisesRegex(AssertionError, "routine hash changed"):
            self.run_main(changed=(("routine_sha256", "0" * 64),))


class Jumps(unittest.TestCase):
    def test_taken_agrees_with_the_emulator(self):
        from unicorn import Uc, UC_ARCH_X86, UC_MODE_16
        from unicorn import x86_const as x86
        opcodes = dict(zip(("jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja", "js", "jns", "jp", "jnp",
                            "jl", "jge", "jle", "jg"), range(0x70, 0x80)))
        self.assertEqual(set(opcodes), set(U.JCC))
        for bits, cmp in ((8, "38d8"), (16, "39d8")):     # cmp al,bl and cmp ax,bx
            top, sign = (1 << bits) - 1, 1 << (bits - 1)
            values = (0, 1, 2, 3, 0x0F, 0x10, sign - 2, sign - 1, sign, sign + 1, top - 1, top)
            for name, opcode in opcodes.items():
                emu = Uc(UC_ARCH_X86, UC_MODE_16)
                emu.mem_map(0, 0x1000)
                emu.mem_write(0x100, bytes.fromhex(cmp) + bytes((opcode, 0x10)))
                for a in values:
                    for b in values:
                        emu.reg_write(x86.UC_X86_REG_AX, a)
                        emu.reg_write(x86.UC_X86_REG_BX, b)
                        emu.emu_start(0x100, 0x1000, count=2)
                        self.assertEqual(emu.reg_read(x86.UC_X86_REG_IP) == 0x114, U.taken(name, a, b, bits),
                                         (name, hex(a), hex(b), bits))


if __name__ == "__main__":
    unittest.main()
