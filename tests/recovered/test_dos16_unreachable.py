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
            at += 1 + (2 if line[0] in ("e8", "e9") else 1)
        elif line.endswith(":"):
            labels[line[:-1]] = at
        else:
            at += len(bytes.fromhex(line))
    code = bytearray()
    for line in lines:
        if isinstance(line, tuple):
            size = 2 if line[0] in ("e8", "e9") else 1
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


def dead_block(reached=()):
    """A block behind a jump, with calls in it, and a jump back to a second one behind another jump.

    reached is put in front of the first jump, where it runs.
    """
    return assemble(PUSH, FRAME, SUB, *reached, ("eb", "on"),
                    "back:", "fe46ff",
                    "on:", CALL, "ran:", ("eb", "out"),
                    "gone:", CALL, "after:", "b00e", "inner:", CALL, "807eff03", ("74", "last"), ("eb", "back"),
                    "last:", CALL,
                    "out:", POP, RETF)


def addresses(body, low, high):
    """The instruction addresses in [low, high)."""
    return [i.address for i in U.decoder().disasm(body, START) if low <= i.address < high]


class DeadBlocks(unittest.TestCase):
    def test_the_whole_block_is_proved_calls_and_all(self):
        body, labels = dead_block()
        wanted = addresses(body, labels["back"], labels["on"]) + addresses(body, labels["gone"], labels["out"])
        self.assertEqual(prove(body, [entry(body, a) for a in wanted])[0], set(wanted))

    def refused(self, body, at):
        with self.assertRaisesRegex(AssertionError, "a path reaches it"):
            prove(body, [entry(body, at)])

    def test_behind_a_call_that_runs(self):
        body, labels = dead_block()
        self.refused(body, labels["ran"])

    def test_a_jump_into_the_block(self):
        for label in ("back", "gone", "after", "last"):
            with self.subTest(label):
                body, labels = dead_block(reached=(("74", label),))
                self.refused(body, labels[label])
                if label != "back":                                   # what follows the jump target runs too
                    self.refused(body, labels["inner"] if label != "last" else labels["out"] - 5)

    def test_a_near_call_into_the_block_that_runs(self):
        body, labels = dead_block(reached=(("e8", "inner"),))
        self.refused(body, labels["inner"])

    def test_a_near_call_inside_the_block_reaches_nothing(self):
        body, labels = assemble(PUSH, FRAME, ("e9", "out"), "gone:", ("e8", "more"), "more:", "90",
                                "out:", POP, RETF)
        self.assertEqual(prove(body, [entry(body, labels["more"])])[0], {labels["more"]})

    def test_a_neighbour_that_jumps_into_the_block(self):
        body, labels = dead_block()
        behind = START + len(body) + 3                                # the neighbour's first instruction
        jump = b"\xeb" + (labels["after"] - behind - 2).to_bytes(1, "little", signed=True)
        code, words = unit(body, after=jump)
        with self.assertRaisesRegex(AssertionError, "a path reaches it"):
            prove(body, [entry(body, labels["after"])], code=code, stubs=words + [START + len(body)])


class DeadBlocksAndWords(unittest.TestCase):
    """The two starting rules together: a call counts only where a path gets to it, and a word is such a path."""

    def prove_with_word(self, at, listed):
        body, labels = dead_block()
        code, words = unit(body, after=b"\xb8" + labels[at].to_bytes(2, "little"))    # mov ax,<address>
        return prove(body, [entry(body, labels[listed])], code=code, stubs=words + [START + len(body)]), labels

    def test_a_word_for_the_block_refuses_it(self):
        for at, listed in (("back", "back"), ("gone", "after"), ("after", "inner")):
            with self.subTest(at):
                with self.assertRaisesRegex(AssertionError, "a path reaches it"):
                    self.prove_with_word(at, listed)

    def test_a_word_for_the_live_part_leaves_the_block_dead(self):
        (out, _), labels = self.prove_with_word("on", "gone")
        self.assertEqual(out, {labels["gone"]})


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


def calls_a_helper(helper_to, mnemonic="e9"):
    """A guard routine that first calls a helper at unit offset 5; the helper has no prologue.

    helper_to names where the helper jumps: "cmp", "jbe", or None for a plain RET.
    """
    body, at = assemble(PUSH, FRAME, SUB, "call:", "e80000", "b000", "cmp:", "3a46ff", "jbe:", ("76", "on"),
                        "dead:", ("e9", "out"), "on:", "c646fe01", "out:", POP, RETF)
    body = bytearray(body)
    body[at["call"] - START + 1:at["call"] - START + 3] = (5 - (at["call"] + 3)).to_bytes(2, "little", signed=True)
    helper = b"\xc3" if helper_to is None else b"\xe9" + (at[helper_to] - 8).to_bytes(2, "little", signed=True)
    return bytes(body), at, unit(bytes(body), before=helper)[0]


class ReviewFindings(unittest.TestCase):
    """What two reviews of the first version got accepted although the address can run, or could not be followed."""

    def setUp(self):
        self.body, self.at = byte_guard()
        self.cmp = self.at["dead"] - 5                                   # cmp al,[bp-1], before the jbe

    def refused(self, message, code=None, stubs=None, body=None, dead=None):
        body = body or self.body
        with self.assertRaisesRegex(AssertionError, message):
            prove(body, [entry(body, dead or self.at["dead"])], code=code, stubs=stubs)

    def after(self, hexed):
        return unit(self.body, after=bytes.fromhex(hexed))[0]

    def behind(self):
        """The address of the first byte of "after" in unit()."""
        return START + len(self.body) + 3

    def test_helper_without_prologue_jumps_back_to_the_compare(self):
        body, at, code = calls_a_helper("cmp")
        self.refused("a path reaches it", code=code, body=body, dead=at["dead"])

    def test_helper_without_prologue_jumps_back_to_the_jump(self):
        body, at, code = calls_a_helper("jbe")
        self.refused("a path reaches it", code=code, body=body, dead=at["dead"])

    def test_helper_without_prologue_that_only_returns_is_accepted(self):
        body, at, code = calls_a_helper(None)
        self.assertEqual(prove(body, [entry(body, at["dead"])], code=code)[0], {at["dead"]})

    def test_far_transfer_through_memory_elsewhere(self):
        for hexed in ("ff1e0001", "ff2e0001", "26ff1f"):                  # lcall [100h], ljmp [100h], lcall es:[bx]
            with self.subTest(hexed):
                self.refused("far transfer through memory", code=self.after(hexed))

    def test_direct_far_transfer_with_an_offset_inside_the_routine(self):
        inside = (self.cmp + 1).to_bytes(2, "little").hex()             # not an instruction start
        for hexed in ("ea" + inside + "0010", "9a" + inside + "0010"):
            with self.subTest(hexed):
                self.refused("offset inside the routine", code=self.after(hexed))

    def test_direct_far_transfer_elsewhere_is_accepted(self):
        prove(self.body, [entry(self.body, self.at["dead"])], code=self.after("9a0002f80a"))

    def test_stub_word_is_an_interior_address_plus_800h(self):
        self.refused("800h", stubs=[0, START, self.cmp + 0x800])

    def test_instructions_of_later_processors(self):
        for hexed in ("66cf", "0f05", "0f34", "0f35", "0f07", "c7f80000"):
            with self.subTest(hexed):
                body = assemble(PUSH, FRAME, hexed, POP, RETF)[0]
                with self.assertRaisesRegex(AssertionError, "later processor"):
                    U.walk(body, START)

    def test_32_bit_jump_or_call_in_bytes_the_decode_skips(self):
        for opcode, size in (("66e9", 6), ("66e8", 6), ("660f84", 7)):
            with self.subTest(opcode):
                start = self.behind() + 1                                 # behind a ret
                rel = (self.at["dead"] - (start + size)).to_bytes(4, "little", signed=True)
                self.refused("a path reaches it", code=self.after("c3" + opcode + rel.hex()))


class WordsThatNameTheRoutine(unittest.TestCase):
    """A push / ret or a table can go to an address that stands as a word: it is walked from, with all unknown."""

    def setUp(self):
        self.body, self.at = byte_guard()
        dead = self.at["dead"]
        self.where = {"mov al,0": dead - 7, "the compare": dead - 5, "the jump": dead - 2, "past the guard": self.at["on"]}

    def pushed(self, at):
        """A unit whose neighbour does push <at> / ret."""
        return unit(self.body, after=b"\x68" + at.to_bytes(2, "little") + b"\xc3")[0]

    def tabled(self, at):
        return unit(self.body)[0] + at.to_bytes(2, "little")

    def test_accepted_where_the_guard_still_holds_from_there(self):
        for name in ("mov al,0", "past the guard"):
            for made in (self.pushed, self.tabled):
                with self.subTest(name, how=made.__name__):
                    addresses, lines = prove(self.body, [entry(self.body, self.at["dead"])],
                                             code=made(self.where[name]))
                    self.assertEqual(addresses, {self.at["dead"]})
                    self.assertIn("%#x" % self.where[name], lines[0])

    def test_refused_for_the_guards_own_compare_or_jump(self):
        for name in ("the compare", "the jump"):
            for made in (self.pushed, self.tabled):
                with self.subTest(name, how=made.__name__):
                    with self.assertRaisesRegex(AssertionError, "a path reaches it"):
                        prove(self.body, [entry(self.body, self.at["dead"])], code=made(self.where[name]))

    def test_a_word_in_the_routines_own_bytes_counts(self):
        """mov cx,<address> in front of the guard: a neighbour can read that word through CS."""
        plain, at = byte_guard(load="b90000b000")
        for name, target, holds in (("the jump", at["dead"] - 2, False), ("mov al,0", at["dead"] - 7, True)):
            with self.subTest(name):
                body = byte_guard(load="b9" + target.to_bytes(2, "little").hex() + "b000")[0]
                if holds:
                    prove(body, [entry(body, at["dead"])])
                else:
                    with self.assertRaisesRegex(AssertionError, "a path reaches it"):
                        prove(body, [entry(body, at["dead"])])

    def test_a_word_for_the_middle_of_an_instruction_is_no_start(self):
        """What stays open: such a jump is not followed."""
        prove(self.body, [entry(self.body, self.at["dead"])], code=self.pushed(self.where["the compare"] + 1))


def jump_to(at, hexed, width, target):
    """The bytes of a near jump or call that stand at `at` and go to target."""
    head = bytes.fromhex(hexed)
    return head + (target - (at + len(head) + width)).to_bytes(width, "little", signed=True)


FORMS = (("e9", 2), ("e8", 2), ("0f86", 2), ("eb", 1), ("76", 1), ("e2", 1),
         ("66e9", 4), ("66e8", 4), ("660f86", 4), ("662ee9", 4), ("6667e9", 4), ("66f3e9", 4), ("66672ee8", 4))


class JumpsThatOutsideBytesForm(unittest.TestCase):
    """A near jump or call in any bytes outside the routine names its target, walked or not."""

    def setUp(self):
        self.body, self.at = byte_guard()
        dead = self.at["dead"]
        self.move, self.compare, self.jump, self.on = dead - 7, dead - 5, dead - 2, self.at["on"]

    def behind_a_return(self, hexed, width, target):
        made = unit(self.body)[0]
        return made + b"\xc3" + jump_to(len(made) + 1, hexed, width, target)

    def refused(self, code, stubs=None):
        with self.assertRaisesRegex(AssertionError, "a path reaches it"):
            prove(self.body, [entry(self.body, self.at["dead"])], code=code, stubs=stubs)

    def accepted(self, code):
        self.assertEqual(prove(self.body, [entry(self.body, self.at["dead"])], code=code)[0], {self.at["dead"]})

    def test_refused_for_the_guards_compare_or_jump(self):
        for hexed, width in FORMS:
            for name, target in (("compare", self.compare), ("jump", self.jump)):
                with self.subTest(hexed, to=name):
                    self.refused(self.behind_a_return(hexed, width, target))

    def test_accepted_where_the_guard_still_holds_from_there(self):
        for hexed, width in FORMS:
            for name, target in (("mov al,0", self.move), ("past the guard", self.on)):
                with self.subTest(hexed, to=name):
                    self.accepted(self.behind_a_return(hexed, width, target))

    def test_code_that_runs_but_is_not_walked(self):
        """A neighbour returns to a place with no prologue, which sets al and jumps to the guard's jump."""
        head = len(unit(self.body)[0]) - 2                            # the neighbour's first instruction
        for name, way, size in (("push / ret", lambda h: b"\x68" + h + b"\xc3", 4),
                                ("push cs / push / retf", lambda h: b"\x0e\x68" + h + b"\xcb", 5),
                                ("mov ax / push ax / ret", lambda h: b"\xb8" + h + b"\x50\xc3", 5)):
            with self.subTest(name):
                there = head + size + 2                               # behind pop bp / retf
                ran = bytes.fromhex("b0053c00") + jump_to(there + 4, "e9", 2, self.jump)
                self.refused(unit(self.body, after=way(there.to_bytes(2, "little")))[0] + ran)

    def test_the_middle_of_an_instruction_stays_open(self):
        self.accepted(self.behind_a_return("e9", 2, self.compare + 1))


class PathsThatLeaveTheUnit(unittest.TestCase):
    def setUp(self):
        self.body, self.at = byte_guard()

    def refused(self, code):
        with self.assertRaisesRegex(AssertionError, "leaves the unit"):
            prove(self.body, [entry(self.body, self.at["dead"])], code=code)

    def test_a_jump_beyond_the_unit(self):
        self.refused(unit(self.body, after=bytes.fromhex("e90010"))[0])

    def test_running_off_the_end(self):
        self.refused(unit(self.body)[0][:-2])                        # the neighbour has no pop bp / retf


class PushedBytes(unittest.TestCase):
    """push imm8 pushes the sign-extended byte: push / ret goes there without the address standing as a word."""

    def test_the_guards_compare_as_a_pushed_byte(self):
        body, at = byte_guard()
        compare = at["dead"] - 5
        self.assertLess(compare, 0x80)
        code = unit(body, after=bytes((0x6A, compare, 0xC3)))[0]
        with self.assertRaisesRegex(AssertionError, "a path reaches it"):
            prove(body, [entry(body, at["dead"])], code=code)

    def test_a_negative_byte_names_an_address_near_the_top(self):
        code = bytes.fromhex("6a90c3") + bytes(0x10)
        self.assertEqual(U.words_inside(code, 0xFF80, 0xFFA0, {0xFF90: None}), [0xFF90])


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
                    self.refused("a path reaches it" if label == "dead" else "leads into it", code=self.after(opcode, self.at[label]))

    def test_bytes_the_decode_skips(self):
        hidden = bytes.fromhex("c3") + b"\xe9" + ((self.at["dead"] - (START + len(self.body) + 7))).to_bytes(
            2, "little", signed=True)
        self.refused("a path reaches it", code=unit(self.body, after=hidden)[0])

    def test_table_holds_the_address(self):
        table = bytes.fromhex("c3") + self.at["dead"].to_bytes(2, "little")
        self.refused("a path reaches it", code=unit(self.body, after=table)[0])

    def test_indirect_jump_elsewhere_in_the_unit(self):
        self.refused("indirect jump or call in the unit", code=unit(self.body, after=bytes.fromhex("ffe0"))[0])

    def test_neighbour_may_call_the_routine_itself(self):
        prove(self.body, [self.entry], code=self.after("e8", START))


LOADED = 0x1000                            # the paragraph at which runs() puts a unit
DATA, OTHER = 0x5000, 0x5100               # two places a pointer parameter can point to


def word16(value):
    return (value & 0xFFFF).to_bytes(2, "little").hex()


def runs(code, at, al=0, bx=0, zf=False, memory=(), arguments=(), limit=300):
    """The offsets of the unit that execute from `at`, on the emulator: what makes a refusal here a right one."""
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UcError
    from unicorn import x86_const as x86
    machine = Uc(UC_ARCH_X86, UC_MODE_16)
    machine.mem_map(0, 0x100000)
    base = LOADED * 16
    machine.mem_write(base, code)
    for address, data in memory:
        machine.mem_write(address, data)
    for name, value in (("CS", LOADED), ("SS", 0x3000), ("SP", 0x1000), ("DS", DATA), ("AX", al), ("BX", bx),
                        ("BP", 0x1100), ("EFLAGS", 0x42 if zf else 0x02)):
        machine.reg_write(getattr(x86, "UC_X86_REG_" + name), value)
    for k, value in enumerate(arguments):                         # behind the far return address: [bp+6] and on
        machine.mem_write(0x30000 + 0x1004 + 2 * k, value.to_bytes(2, "little"))
    seen = set()

    def step(uc, address, _size, _user):
        if uc.mem_read(address, 2) == bytearray(2):               # nothing was put here
            uc.emu_stop()
        elif base <= address < base + len(code):
            seen.add(address - base)

    machine.hook_add(UC_HOOK_CODE, step)
    try:
        machine.emu_start(base + at, 0xFFFFF, count=limit)
    except UcError:
        pass
    return seen


class Fact(unittest.TestCase):
    def accepted(self, body, at, code=None, stubs=None, assumptions=()):
        """Accepted, and on exactly these assumptions: prove() refuses any other list."""
        listed = {"assumptions": list(assumptions)} if assumptions else {}
        out, lines = prove(body, [entry(body, at, **listed)], code=code, stubs=stubs)
        self.assertEqual(out, {at})
        self.assertEqual(any("proved under assumption" in line for line in lines), bool(assumptions))

    def refused(self, body, at, message="a path reaches it", code=None, stubs=None):
        with self.assertRaisesRegex(AssertionError, message):
            prove(body, [entry(body, at)], code=code, stubs=stubs)


class ResidentFarCalls(Fact):
    """A far call into a resident segment does not enter the unit."""

    def calling(self, segment):
        """A neighbour that calls segment:offset, the offset inside the routine. It points into "mov bx,07EBh",
        where the bytes are "jmp +7" to the listed address; no instruction starts there, so no word rule sees it."""
        body, at = byte_guard(load="bbeb07" "b000")
        offset = at["dead"] - 9
        self.assertEqual(body[offset - START:offset - START + 2], bytes.fromhex("eb07"))
        return body, at["dead"], unit(body, after=bytes.fromhex("9a" + word16(offset) + word16(segment)))[0]

    def test_a_call_into_a_resident_segment_with_that_offset_is_not_a_way_in(self):
        for segment in U.RESIDENT_SEGMENTS:
            with self.subTest(hex(segment)):
                body, dead, code = self.calling(segment)
                self.accepted(body, dead, code=code)

    def test_a_call_into_the_unit_is_still_refused(self):
        body, dead, code = self.calling(LOADED)
        self.assertIn(dead, runs(code, START + len(body)))        # the neighbour really gets there
        self.refused(body, dead, "a far transfer names an offset inside the routine", code=code)

    def test_any_other_segment_and_a_stub_segment_are_judged_by_the_offset(self):
        for segment in (0x001C, 0x00BB, 0x0000):
            with self.subTest(hex(segment)):
                body, dead, code = self.calling(segment)
                self.refused(body, dead, "a far transfer names an offset inside the routine", code=code)


class DisplacementWords(Fact):
    """The two bytes of a jump's displacement name no address."""

    def jumping(self, more=b"", target=None):
        """A neighbour whose jmp has the listed address as its displacement; `more` is a further neighbour."""
        body, at = byte_guard()
        dead = at["dead"]
        jump = bytes.fromhex("e9" + word16(dead)) + b"\x90" * dead + bytes.fromhex("5dcb")
        displacement = START + len(body) + 3 + 1                  # behind the neighbour's prologue and the opcode
        return body, dead, unit(body, after=jump + more(displacement) if more else jump)[0], displacement

    def test_a_displacement_that_reads_like_the_address_is_none(self):
        body, dead, code, displacement = self.jumping()
        self.assertEqual(code[displacement:displacement + 2], dead.to_bytes(2, "little"))
        self.accepted(body, dead, code=code, assumptions=(1,))

    def test_the_same_value_pushed_is_an_address(self):
        body, at = byte_guard()
        dead = at["dead"]
        code = unit(body, after=bytes.fromhex("68" + word16(dead) + "c3"))[0]
        self.assertIn(dead, runs(code, START + len(body)))
        self.refused(body, dead, code=code)

    def test_a_displacement_that_code_reads_and_returns_to_is_an_address(self):
        for name, read, registers in (("push cs:[at it]", lambda at: "2eff36" + word16(at), {}),
                                      ("push cs:[bx]", lambda at: "2eff37", {"bx": None})):
            with self.subTest(name):
                body, dead, code, displacement = self.jumping(
                    lambda at, read=read: bytes.fromhex("5589e5" + read(at) + "c3"))
                second = len(code) - len(bytes.fromhex("5589e5" + read(0) + "c3")) - 2
                registers = {k: displacement for k in registers}
                self.assertIn(dead, runs(code, second, **registers))
                self.refused(body, dead, code=code)


    def test_a_displacement_that_a_word_names_is_an_address(self):
        """The word is the displacement's own place, not the listed address."""
        for named, accepted in ((False, True), (True, False)):
            with self.subTest(named):
                body, dead, code, _ = self.jumping(
                    lambda p, named=named: bytes.fromhex("5589e5" "b8" + word16(p if named else 0x7777) + "5dcb"))
                if accepted:
                    self.accepted(body, dead, code=code, assumptions=(1,))
                else:
                    self.refused(body, dead, code=code)

    def test_read_through_cs_with_no_address_or_a_copy_of_cs(self):
        for name, read in (("xlatb", lambda p: "bb" + word16(p - 5) + "b006" "2ed7" "88c4" "b005" "2ed7" "50c3"),
                           ("push cs / pop es", lambda p: "0e07" "bb" + word16(p - 5) + "26ff7705" "c3"),
                           ("mov ax,cs / mov es,ax", lambda p: "8cc88ec0" "bb" + word16(p - 5) + "26ff7705" "c3")):
            with self.subTest(name):
                body, dead, code, displacement = self.jumping(
                    lambda at, read=read: bytes.fromhex("5589e5" + read(at)))
                second = len(code) - 2 - len(bytes.fromhex("5589e5" + read(0)))
                self.assertIn(dead, runs(code, second))
                self.refused(body, dead, code=code)


    def test_bytes_that_are_also_decoded_as_an_instruction_are_no_displacement(self):
        """A further neighbour jumps into the displacement: then the two bytes are code of their own too."""
        body, at = byte_guard()
        dead = at["dead"]
        jump = bytes.fromhex("e9" + word16(dead)) + b"\x90" * dead + bytes.fromhex("5dcb")
        displacement = START + len(body) + 3 + 1
        into = START + len(body) + 3 + len(jump) + 3                  # behind the second prologue
        back = bytes.fromhex("5589e5" "e9") + (displacement - (into + 3)).to_bytes(2, "little", signed=True)
        code = unit(body, after=jump + back)[0]
        self.refused(body, dead, code=code)


class StringConstants(Fact):
    """Bytes of a string that code hands to a string routine form no jump. The last two bytes of TEXT are
    "u;", which reads as the jne into the guard's compare."""
    TEXT = b"Pay me or u;"
    BEHIND = 5                                                     # where unit() puts what stands before START
    PASS = bytes.fromhex("bf0500" "0e57")                          # mov di,5 / push cs / push di
    DONE = bytes.fromhex("be0000")                                # mov si,0: 0B98 can leave SI inside the text
    TAKE = PASS + bytes.fromhex("9a980bf80a") + DONE               # and lcall 0AF8:0B98

    def with_text(self, after, text=None):
        body, at = byte_guard()
        text = self.TEXT if text is None else text
        code = unit(body, before=bytes((len(text),)) + text, after=after)[0]
        jne = self.BEHIND + 1 + len(text) - 2
        self.assertEqual((jne + 2 + code[jne + 1]) & 0xFFFF, at["dead"] - 5)
        return body, at["dead"], code, jne

    def test_text_that_code_passes_to_a_string_routine_forms_no_jump(self):
        for routine in U.STRING_ROUTINES:
            with self.subTest(routine.hex()):
                body, dead, code, _ = self.with_text(self.PASS + routine + self.DONE)
                self.accepted(body, dead, code=code, assumptions=(2,))

    def test_bytes_that_nobody_passes_to_a_string_routine_still_form_a_jump(self):
        for name, after in (("not passed at all", b"\x90"), ("passed to another routine", self.PASS + bytes.fromhex("9ae900f80a")),
                            ("only pushed", self.PASS)):
            with self.subTest(name):
                body, dead, code, _ = self.with_text(after)
                self.refused(body, dead, code=code)

    def test_a_pointer_pushed_and_returned_to_runs_the_text(self):
        """mov di,x / push cs / push di / retf: it looks like a string being passed, and jumps to it."""
        body, dead, code, _ = self.with_text(self.PASS + b"\xcb", text=b"@@@@uA")     # inc ax ... then jne
        behind = START + len(body) + 3
        self.assertIn(dead, runs(code, behind))
        self.refused(body, dead, code=code)

    def test_text_that_code_also_runs_is_code(self):
        body, at = byte_guard()
        behind = START + len(body) + 3                             # the neighbour's first instruction
        jne = self.BEHIND + 1 + len(self.TEXT) - 2
        jump = b"\xe9" + (jne - (behind + len(self.TAKE) + 3)).to_bytes(2, "little", signed=True)
        body, dead, code, jne = self.with_text(self.TAKE + jump)
        self.assertIn(dead, runs(code, behind + len(self.TAKE), al=5))
        self.refused(body, dead, code=code)

    def test_text_that_a_word_points_into_can_be_returned_to(self):
        jne = self.BEHIND + 1 + len(self.TEXT) - 2
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("68" + word16(jne) + "c3"))
        behind = START + len(body) + 3 + len(self.TAKE)
        self.assertIn(dead, runs(code, behind, al=5))
        self.refused(body, dead, code=code)

    def test_what_is_not_printable_is_not_a_text(self):
        body, dead, code, _ = self.with_text(self.TAKE, text=b"\x01" + self.TEXT[1:])
        self.refused(body, dead, code=code)


def masked(mask):
    """mov al,[bp+6] / and al,mask / cmp al,0Fh / je / cmp al,0Eh / jbe: the jmp behind the jbe."""
    return assemble(PUSH, FRAME, "8a4606", "24" + mask, "3c0f", ("74", "out"), "3c0e", ("76", "out"),
                    "dead:", "90", "out:", POP, RETF)


class MaskedAl(Fact):
    """and al,imm leaves in AL only the bits of imm."""

    def test_above_the_mask_is_nothing(self):
        body, labels = masked("0f")
        self.accepted(body, labels["dead"])

    def test_refused_when_the_mask_lets_more_through_or_the_instruction_is_another(self):
        for name, body, labels in (("and al,1Fh", *masked("1f")),
                                   ("or al,0Fh", *assemble(PUSH, FRAME, "8a4606", "0c10", "3c0f", ("74", "out"),
                                                           "3c0e", ("76", "out"), "dead:", "90",
                                                           "out:", POP, RETF))):
            with self.subTest(name):
                code = unit(body)[0]
                self.assertIn(labels["dead"], runs(code, START, arguments=(0x1F,)))
                self.refused(body, labels["dead"])

    def test_and_leaves_no_flags_of_an_older_compare(self):
        body, labels = assemble(PUSH, FRAME, "b001", "3c03", "2400", ("74", "dead"), ("eb", "out"),
                                "dead:", "90", "out:", POP, RETF)
        self.assertIn(labels["dead"], runs(unit(body)[0], START))
        self.refused(body, labels["dead"])

    def test_and_changes_ax_with_al(self):
        body, labels = assemble(PUSH, FRAME, "8b4606", "3d0501", ("75", "out"), "2400", "3d0001", ("74", "dead"),
                                ("eb", "out"), "dead:", "90", "out:", POP, RETF)
        self.assertIn(labels["dead"], runs(unit(body)[0], START, arguments=(0x105,)))
        self.refused(body, labels["dead"])


class StringAddressUsedOnce(StringConstants):
    """The address goes to the string routine and nowhere else, and nothing decoded leads into the text."""
    CALLEE = bytes.fromhex("5589e51e8b76068e5e088a041f5dca0400")     # reads the string, leaves DI as it was

    def at_b98(self):
        return ((0x0AF8 * 16 + 0x0B98, self.CALLEE),)

    def test_pushed_a_second_time_after_the_call(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("0e57cb"), text=b"@@@@uA")
        behind = START + len(body) + 3
        self.assertIn(dead, runs(code, behind, memory=self.at_b98()))
        self.refused(body, dead, code=code)

    def test_di_read_after_the_call(self):
        for name, after in (("mov ax,di", "89f8"), ("push di on one side of a jump", "7401" "57"),
                            ("another overlay's routine called", "9a00001c00" "57")):
            with self.subTest(name):
                body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex(after))
                self.refused(body, dead, code=code)

    def test_di_written_first_is_no_second_use(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("bf000057"))
        self.accepted(body, dead, code=code, assumptions=(2,))

    def test_passed_twice(self):
        body, dead, code, _ = self.with_text(self.TAKE + self.TAKE)
        self.refused(body, dead, code=code)

    def behind_a_nop(self, after):
        """A nop, the literal at offset 6, and a neighbour; the literal's last two bytes are the jne."""
        body, at = byte_guard()
        text = b"@@@@u" + bytes((at["dead"] - 5 - (6 + 1 + 4 + 2),))
        take = bytes.fromhex("bf0600" "0e57") + U.STRING_ROUTINES[1] + self.DONE
        code = unit(body, before=b"\x90" + bytes((len(text),)) + text, after=take + after)[0]
        return body, at["dead"], code, take

    def test_code_that_runs_on_into_the_text(self):
        body, dead, code, take = self.behind_a_nop(bytes.fromhex("68" "0500" "c3"))     # push the nop / ret
        self.assertIn(dead, runs(code, START + len(body) + 3, memory=self.at_b98()))
        self.refused(body, dead, code=code)

    def test_a_text_that_a_routine_without_a_stub_runs(self):
        """A neighbour with a prologue that only a push / ret reaches, and it jumps into the literal."""
        body, at = byte_guard()
        text = b"@@@@u" + bytes((at["dead"] - 5 - (5 + 1 + 4 + 2),))
        take = bytes.fromhex("bf0500" "0e57") + U.STRING_ROUTINES[1] + self.DONE
        behind = START + len(body) + 3
        q = behind + len(take) + 4                                    # past "push q / ret"
        jump = bytes.fromhex("5589e5" "e9") + (5 - (q + 6)).to_bytes(2, "little", signed=True)
        code = unit(body, before=bytes((len(text),)) + text,
                    after=take + bytes.fromhex("68" + word16(q) + "c3") + jump)[0]
        self.assertIn(at["dead"], runs(code, behind, memory=self.at_b98()))
        self.refused(body, at["dead"], code=code)

    def test_a_jump_that_starts_in_the_text_and_ends_behind_it_counts(self):
        """The last character is "u", a jne whose displacement is the byte behind the literal."""
        body, at = byte_guard()
        text = b"Pay me or u"
        opcode_at = self.BEHIND + len(text)
        rel = (at["dead"] - 5 - (opcode_at + 2)).to_bytes(1, "little", signed=True)
        code = unit(body, before=bytes((len(text),)) + text + rel, after=self.TAKE)[0]
        self.refused(body, at["dead"], code=code)

    def test_a_jump_that_no_walk_reaches_goes_into_the_text(self):
        for opcode, size in (("eb", 2), ("e9", 3)):
            with self.subTest(opcode):
                body, at = byte_guard()
                text = b"@@@@u" + bytes((at["dead"] - 5 - (5 + 1 + 4 + 2),))
                take = bytes.fromhex("bf0500" "0e57") + U.STRING_ROUTINES[1] + self.DONE
                length = len(unit(body, after=take + bytes.fromhex("680000c3"))[0])        # q, behind the unit
                after = take + bytes.fromhex("68" + word16(length) + "c3")
                code = unit(body, before=bytes((len(text),)) + text, after=after)[0]
                jump = bytes.fromhex(opcode) + (5 - (length + size)).to_bytes(size - 1, "little", signed=True)
                self.assertIn(at["dead"], runs(code + jump, START + len(body) + 3, memory=self.at_b98()))
                self.refused(body, at["dead"], code=code + jump)

    def test_jump_shaped_operand_bytes_of_walked_code_are_no_jump(self):
        """mov ax,imm with "jmp text" in the immediate: the middle of an instruction, left open as for any target.
        The same two bytes where no walk goes are refused."""
        body, at = byte_guard()
        behind = START + len(body) + 3 + len(self.TAKE)
        for name, before, accepted in (("in an instruction", b"\xb8", True), ("behind a return", b"\xcb", False)):
            with self.subTest(name):
                jump = b"\xeb" + (self.BEHIND + 2 - (behind + 3)).to_bytes(1, "little", signed=True)
                body, dead, code, _ = self.with_text(self.TAKE + before + jump)
                if accepted:
                    self.accepted(body, dead, code=code, assumptions=(2,))
                else:
                    self.refused(body, dead, "may jump|a path reaches it", code=code)


class StringAddressKept(StringConstants):
    """Ways the first rules missed to keep or reach a text (third review)."""
    B98 = 0x0AF8 * 16 + 0x0B98
    # Reads the string and leaves SI inside it, as 0AF8:0B98 does when the two strings are too long together.
    KEEPS_SI = bytes.fromhex("5589e51ec576065f" "5dca0400".replace("5f", "1f"))

    def test_a_prefix_turns_the_text_fact_off(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("6631c0"))
        self.refused(body, dead, code=code)

    def test_a_dropped_text_takes_the_texts_behind_it_along(self):
        """Two literals; a jump that no walk reaches enters the first, which runs on into the second."""
        body, at = byte_guard()
        first = b"\x04@@@@"
        second_at = self.BEHIND + len(first)
        second = b"\x06@@@@u" + bytes(((at["dead"] - 5 - (second_at + 7)) & 0xFF,))
        takes = b"".join(bytes.fromhex("bf" + word16(x) + "0e57") + U.STRING_ROUTINES[1] + self.DONE
                         for x in (self.BEHIND, second_at))
        q = START + len(body) + 3 + len(takes) + 4
        jump = b"\xe9" + (self.BEHIND - (q + 3)).to_bytes(2, "little", signed=True)
        code = unit(body, before=first + second, after=takes + bytes.fromhex("68" + word16(q) + "c3") + jump)[0]
        self.assertIn(at["dead"], runs(code, START + len(body) + 3, al=5,
                                       memory=((self.B98, StringAddressUsedOnce.CALLEE),)))
        self.refused(body, at["dead"], code=code)

    def test_si_left_inside_the_text_is_pushed_and_returned_to(self):
        take = self.PASS + U.STRING_ROUTINES[1]
        body, dead, code, _ = self.with_text(take + bytes.fromhex("0e56cb"), text=b"@@@@uA")
        self.assertIn(dead, runs(code, START + len(body) + 3, memory=((self.B98, self.KEEPS_SI),)))
        self.refused(body, dead, code=code)

    def test_si_live_after_the_call_that_can_cut_the_copy_short(self):
        for name, after in (("read", "89f0"), ("a resident routine called", "9a0000ba00" "be0000"),
                            ("another call", "9a00001c00"), ("a return", "")):
            with self.subTest(name):
                body, dead, code, _ = self.with_text(self.PASS + U.STRING_ROUTINES[1] + bytes.fromhex(after))
                self.refused(body, dead, code=code)

    def test_si_behind_a_whole_copy(self):
        """After 0AF8:0B0B SI is behind the literal: a call or return is no use of it, reading it is."""
        take = self.PASS + U.STRING_ROUTINES[0]
        for name, after, accepted in (("a resident call", "9a0000ba00", True), ("read", "89f0", False),
                                      ("read behind a resident call", "9a0000ba00" "56", False)):
            with self.subTest(name):
                body, dead, code, _ = self.with_text(take + bytes.fromhex(after))
                if accepted:
                    self.accepted(body, dead, code=code, assumptions=(2,))
                else:
                    self.refused(body, dead, code=code)

    def test_an_instruction_that_only_seems_to_write_di(self):
        """bsf di,ax with AX = 0 leaves DI as it was."""
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("31c0" "0fbcf8" "57" "c3"), text=b"@@@@uA")
        self.assertFalse(U.kept_nowhere(code, code.index(self.TAKE) + len(self.TAKE), False))
        self.refused(body, dead, code=code)

    def test_a_call_that_is_not_resident_ends_the_path_with_di_live(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("9a00001c00" "bf0000"))
        self.refused(body, dead, code=code)

    def test_an_indirect_jump_leaves_with_di(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("ffe0" "bf0000"))
        self.assertFalse(U.kept_nowhere(code, code.index(self.TAKE) + len(self.TAKE), False))

    def test_a_jump_is_followed_to_its_target(self):
        """jmp over a "mov di,0" to "push di"."""
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("eb03" "bf0000" "57"))
        self.refused(body, dead, code=code)

    def test_di_read_behind_a_resident_call(self):
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("9a0000ba00" "57"))
        self.refused(body, dead, code=code)
        body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex("9a0000ba00" "bf000057"))
        self.accepted(body, dead, code=code, assumptions=(2,))

    def test_a_far_jump_leaves_with_di(self):
        for target in ("ea00001c00", "ea0000ba00"):
            with self.subTest(target):
                body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex(target + "bf0000"))
                self.refused(body, dead, code=code)

    def test_di_read_as_edi_or_by_pusha(self):
        for name, after in (("pusha", "60bf00006157"), ("push edi", "6657bf000057"), ("mov eax,edi", "6689f8bf0000")):
            with self.subTest(name):
                body, dead, code, _ = self.with_text(self.TAKE + bytes.fromhex(after))
                self.refused(body, dead, code=code)
                self.assertFalse(U.kept_nowhere(code, code.index(self.TAKE) + len(self.TAKE), False))


class FlagsAndPointersLoadedAgain(Fact):
    """Two guards that a second review found without a test."""

    def test_mov_al_leaves_no_flags_of_an_older_compare(self):
        body, labels = assemble(PUSH, FRAME, "8a4606", "3c03", "b001", ("74", "dead"), ("eb", "out"),
                                "dead:", "90", "out:", POP, RETF)
        self.assertIn(labels["dead"], runs(unit(body)[0], START, arguments=(3,)))
        self.refused(body, labels["dead"])

    def test_the_second_load_reached_without_the_first_keeps_nothing(self):
        """A jmp to the second les with DI = 5 compared; after the les DI is the pointer's offset."""
        body, labels = assemble(PUSH, FRAME, "bf0500", "83ff05", ("75", "out"), ("eb", "again"),
                                "load:", "c47e06", "first:", "26807d2e49", "jump:", ("75", "out"),
                                "again:", "c47e06", "second:", "26807d2e1c", "83ff05", ("75", "dead"), ("eb", "out"),
                                "dead:", "b001", "out:", POP, RETF)
        self.assertIn(labels["dead"], runs(unit(body)[0], START, arguments=(6, DATA)))
        with mock.patch.dict(U.SAME_BYTE, {ROW: guard_of(body, labels)}):
            self.refused(body, labels["dead"])


class CsStaysPut(DisplacementWords):
    """The displacement fact is off unless the unit's code leaves CS where compiled code has it. Each program
    gets ES = CS in another way, reads the displacement and returns to it. A program that needs a far frame is
    called the way compiled code does it: push cs / call."""
    FRAME = "5589e5"
    CALLER = FRAME + "0ee80200" "5dcb"                    # and the procedure behind it

    @staticmethod
    def near(p):
        """mov bx,p-2 / push word es:[bx+2] / ret: the word at p, which no word of the unit names."""
        return "bb" + word16(p - 2) + "26ff7702" "c3"

    @staticmethod
    def far(p):
        """The same with "push es" first and retf, for a procedure that leaves by retf."""
        return "bb" + word16(p - 2) + "06" "26ff7702" "cb"

    def check(self, helper, stubs=(), runs_it=True, memory=()):
        body, dead, code, displacement = self.jumping(lambda p: bytes.fromhex(helper(p)))
        first = len(code) - 2 - len(bytes.fromhex(helper(0)))
        if runs_it:
            self.assertIn(dead, runs(code, first, memory=memory))
        self.refused(body, dead, code=code, stubs=[0, START] + [first + x for x in stubs] if stubs else None)

    def test_popped_back_from_under_a_string_pointer(self):
        self.check(lambda p: self.FRAME + "0e575f07" + self.near(p))
        self.check(lambda p: self.FRAME + "bf0000" + "0e575f07" + self.near(p))

    def test_a_callee_that_loads_its_return_segment(self):
        self.check(lambda p: self.CALLER + self.FRAME + "8e4604" + self.far(p))             # mov es,[bp+4]

    def test_a_callee_that_copies_sp(self):
        # mov bx,sp / add bx,4 / mov es,ss:[bx]
        self.check(lambda p: self.CALLER + self.FRAME + "89e3" "83c304" "368e07" + self.far(p))

    def test_a_callee_that_reads_it_through_the_stack_segment(self):
        # A nested procedure: mov di,[bp] (the parent's frame) / mov es,ss:[di+4].
        self.check(lambda p: self.CALLER + self.FRAME + "e80200" "5dcb" + self.FRAME + "8b7e00" "368e4504" + self.far(p))

    def test_a_callee_that_pops_it_with_nothing_pushed(self):
        # xor cx,cx, then three pops, each at once the source of an add; CX ends as the segment.
        self.check(lambda p: self.CALLER + self.FRAME + "31c9" "58" "01c3" "58" "01c3" "5a" "01d1" "8ec1" + self.far(p))

    def test_a_callee_that_pops_it_into_a_segment_register(self):
        """Three pushes pay for the count, a callee takes the words away (ret 6), and the pops reach the frame."""
        self.check(lambda p: self.CALLER + self.FRAME + "505050" "e80c00" "5b" "58" "07" + self.far(p) + "c20600")

    def test_a_callee_that_does_not_leave_by_retf(self):
        self.check(lambda p: self.CALLER + self.FRAME + "8e4604" + self.near(p), runs_it=False)

    def test_a_push_cs_call_that_no_walk_reaches(self):
        """The caller stands behind a return; the procedure it calls reads [bp+4] and returns near."""
        self.check(lambda p: "0ee80200" "5dcb" + self.FRAME + "8e4604" + self.near(p))

    def test_a_far_procedure_that_a_stub_leads_to(self):
        """lcall through the own stub pushes CS just the same."""
        body, dead, code, displacement = self.jumping(lambda p: bytes.fromhex(self.FRAME + "8e4604" + self.far(p)))
        first = len(code) - 2 - len(bytes.fromhex(self.FRAME + "8e4604" + self.far(0)))
        self.refused(body, dead, code=code, stubs=[0, START, first])

    def test_a_near_call_of_something_without_a_frame(self):
        self.check(lambda p: self.CALLER + "58" "07" "50" + self.far(p))

    def test_a_stub_that_leads_to_no_frame(self):
        self.check(lambda p: "5807" + self.near(p), stubs=(0,), runs_it=False)

    def test_prefixed_push_cs_and_long_reads_through_cs(self):
        self.check(lambda p: self.FRAME + "660e0758" + self.near(p))
        self.check(lambda p: self.FRAME + "2e66a1" + word16(p - 3) + "66c1e81850c3")
        self.check(lambda p: self.FRAME + "2ec41e" + word16(p - 2) + "06c3")

    def test_sp_copied_on_the_way_to_a_string_call(self):
        """mov di,0 / push cs / push di / mov bx,sp / add bx,2 / mov es,ss:[bx] / lcall: CS is under the pointer."""
        self.check(lambda p: self.FRAME + "bf0000" "0e57" "89e3" "83c302" "368e07" "9a0000ba00" + self.near(p),
                   memory=((0x00BA * 16, bytes.fromhex("ca0400")),))

    def test_push_cs_for_nothing_compiled_code_does(self):
        self.check(lambda p: self.FRAME + "0e" "89e3" "368e07" + self.near(p))

    def test_a_string_pointer_that_no_constant_is_behind(self):
        """mov di,ax / push cs / push di / lcall: an offset that is calculated."""
        body, dead, code, _ = self.jumping(lambda p: bytes.fromhex(self.FRAME + "89c7" "0e57" "9a0000ba00" "5dcb"))
        self.refused(body, dead, code=code)

    def test_a_prefix_anywhere_in_the_walked_code_turns_the_fact_off(self):
        for added, assumptions in (("", (1,)), ("6631c0", None)):               # xor eax,eax
            with self.subTest(added):
                body, dead, code, _ = self.jumping(lambda p: bytes.fromhex(self.FRAME + added + "5dcb"))
                if assumptions:
                    self.accepted(body, dead, code=code, assumptions=assumptions)
                else:
                    self.refused(body, dead, code=code)

    def test_compiled_pops_keep_the_fact(self):
        """push ax ... pop dx / add ax,dx, as compiled code keeps a value over a call."""
        body, dead, code, _ = self.jumping(lambda p: bytes.fromhex(self.FRAME + "50b001509a0000ba005a01d0" "5dcb"))
        self.accepted(body, dead, code=code, assumptions=(1,))


class LoadedAgain(Fact):
    """What a compare said of a register says nothing of the value that is loaded into it next."""

    def test_les_after_a_compare_of_di(self):
        for name, first, then, second, di in (
                ("cmp di,0 / les / jne / cmp di,1", "31ff" "83ff00", "75", "83ff01", 1),
                ("cmp di,5 / les / jne / cmp di,6", "bf0500" "83ff05", "75", "83ff06", 6)):
            with self.subTest(name):
                body, labels = assemble(PUSH, FRAME, first, "c47e06", (then, "out"), second,
                                        ("75" if di == 1 else "74", "out" if di == 1 else "dead"),
                                        *([] if di == 1 else [("eb", "out")]), "dead:", "90", "out:", POP, RETF)
                self.assertIn(labels["dead"], runs(unit(body)[0], START, arguments=(di, DATA)))
                self.refused(body, labels["dead"])


def two_reads(between="c47e06", load="c47e06", lead=()):
    """les / cmp byte es:[di+2Eh],49h / jne / les / cmp byte es:[di+2Eh],1Ch / je dead, as at OVL_0077_1CEE
    +1D1A..1D27; `between` stands where the second les does and `lead` before the first."""
    return assemble(PUSH, FRAME, *lead, "load:", load, "first:", "26807d2e49", "jump:", ("75", "out"), "again:",
                    *([between] if between else []), "second:", "26807d2e1c", ("74", "dead"), ("eb", "out"),
                    "dead:", "b001", "out:", POP, RETF)


def guard_of(body, labels):
    """What SAME_BYTE says for two_reads()."""
    def at(label, size):
        return labels[label], body[labels[label] - START:labels[label] - START + size].hex()
    return at("load", 3), at("first", 5), at("jump", 2), at("again", 3), at("second", 5)


class SameByteTwice(Fact):
    """Assumption 3: between the two compares of OVL_0077_1CEE neither the byte nor the pointer changes."""
    MEMORY = ((DATA * 16 + 0x2E, b"\x49"), (OTHER * 16 + 0x2E, b"\x1c"),
              (0x00BA * 16, bytes.fromhex("26c6452e1c" "cb")))        # a routine that writes 1Ch there
    ARGUMENTS = (0, DATA, 0, OTHER)                                  # [bp+6] and [bp+0Ah]

    def guarded(self, row=ROW):
        return mock.patch.dict(U.SAME_BYTE, {row: guard_of(*two_reads())})

    def reaches(self, body, labels):
        return labels["dead"] in runs(unit(body)[0], START, memory=self.MEMORY, arguments=self.ARGUMENTS)

    def test_the_ruled_row_and_its_instructions(self):
        self.assertEqual(U.SAME_BYTE, {"OVL_0077_1CEE": (
            (0x1D1A, "c47e06"), (0x1D1D, "26807d2e49"), (0x1D22, "750a"), (0x1D24, "c47e06"), (0x1D27, "26807d2e1c"))})

    def test_accepted_for_the_row_that_is_named(self):
        body, labels = two_reads()
        self.assertFalse(self.reaches(body, labels))
        with self.guarded():
            self.accepted(body, labels["dead"], assumptions=(3,))

    def test_refused_for_any_other_row(self):
        body, labels = two_reads()
        self.refused(body, labels["dead"])
        with self.guarded("OVL_OTHER_0000"):
            self.refused(body, labels["dead"])

    def test_refused_with_another_instruction_between_the_reads(self):
        for name, between in (("a store", "26c6452e1c" "c47e06"), ("a call that writes", "9a0000ba00" "c47e06"),
                              ("a store instead of the les", "26c6452e1c"), ("les of another slot", "c47e0a"),
                              ("les of another register", "c45e06"), ("a jmp", "eb00" "c47e06"),
                              ("a compare", "3c00" "c47e06"), ("the pointer replaced", "b80051" "894608" "c47e06")):
            with self.subTest(name), self.guarded():
                body, labels = two_reads(between)
                self.refused(body, labels["dead"])

    def test_a_store_on_the_way_back_to_the_second_load(self):
        body, labels = assemble(PUSH, FRAME, "load:", "c47e06", "first:", "26807d2e49", "jump:", ("75", "out"),
                                "again:", "c47e06", "second:", "26807d2e1c", ("74", "dead"), "26c6452e1c",
                                ("eb", "again"), "dead:", "b001", "out:", POP, RETF)
        self.assertTrue(self.reaches(body, labels))
        with mock.patch.dict(U.SAME_BYTE, {ROW: guard_of(body, labels)}):
            self.refused(body, labels["dead"])

    def test_refused_with_a_way_back_to_the_second_load(self):
        """Nothing is written on the way, yet only the ruled order is allowed."""
        for name, back in (("jmp", ("eb", "again")), ("jne", ("75", "again"))):
            with self.subTest(name):
                body, labels = assemble(PUSH, FRAME, "load:", "c47e06", "first:", "26807d2e49", "jump:", ("75", "out"),
                                        "again:", "c47e06", "second:", "26807d2e1c", ("74", "dead"), back,
                                        "dead:", "b001", "out:", POP, RETF)
                self.assertFalse(self.reaches(body, labels))
                with mock.patch.dict(U.SAME_BYTE, {ROW: guard_of(body, labels)}):
                    self.refused(body, labels["dead"])

    def test_what_the_walk_carries(self):
        """The states themselves: two checks that another one backs up in every accept or refuse above."""
        body, labels = two_reads()
        states = U.walk(body, START, (), guard_of(body, labels))[0]
        self.assertEqual(states[labels["jump"]][1][0], U.FAR_BYTE)
        self.assertIsNone(states[labels["second"]][1])          # the second load leaves no compare's flags
        body, labels = two_reads(lead=("837e0600", ("75", "load"), "c47e0a", ("eb", "first")))
        states = U.walk(body, START, (), guard_of(body, labels))[0]
        self.assertNotIn(U.FAR_BYTE, states[labels["jump"]][1])  # not every way in loaded the pointer: no byte read

    def test_refused_in_a_unit_with_a_prefix(self):
        body, labels = two_reads()
        code, stubs = unit(body, after=bytes.fromhex("6631c0"))
        with self.guarded():
            self.refused(body, labels["dead"], code=code, stubs=stubs)

    def test_a_way_to_the_first_read_that_loaded_another_pointer(self):
        """The same five instructions, entered at the first read with ES:DI from [bp+0Ah]."""
        body, labels = two_reads(lead=("837e0600", ("75", "load"), "c47e0a", ("eb", "first")))
        self.assertIn(labels["dead"], runs(unit(body)[0], START, memory=((DATA * 16 + 0x2E, b"\x1c"),
                      (OTHER * 16 + 0x2E, b"\x49")), arguments=(0, DATA, 0, OTHER)))
        with mock.patch.dict(U.SAME_BYTE, {ROW: guard_of(body, labels)}):
            self.refused(body, labels["dead"])


class ListedAssumptions(Fact):
    """An entry says what its proof rests on, and the proof checks it."""

    def test_only_the_list_that_the_proof_needs(self):
        displaced = DisplacementWords("test_the_same_value_pushed_is_an_address")
        body, dead, code, _ = displaced.jumping()
        for listed in ([], [2], [1, 2]):
            with self.subTest(listed), self.assertRaisesRegex(AssertionError, "does not list the assumptions"):
                prove(body, [entry(body, dead, **({"assumptions": listed} if listed else {}))], code=code)
        lines = prove(body, [entry(body, dead, assumptions=[1])], code=code)[1]
        self.assertIn("%s %#x can never run, proved under assumption 1: " % (ROW, dead), "\n".join(lines))
        self.assertIn("  assumption 1: " + U.ASSUMPTIONS[1], lines)

    def test_an_entry_that_rests_on_none_lists_none(self):
        body, at = byte_guard()
        self.accepted(body, at["dead"])
        with self.assertRaisesRegex(AssertionError, "does not list the assumptions"):
            prove(body, [entry(body, at["dead"], assumptions=[1])])


class OwnersFilesForTheFacts(unittest.TestCase):
    """What RESIDENT_SEGMENTS and STRING_ROUTINES take for granted, on the owner's files; skipped without them."""

    def test_the_string_routines_load_di_and_si_themselves(self):
        if not (C.DOS / "START.EXE").is_file():
            self.skipTest("needs the owner's files")
        sys.path.insert(0, str(C.ROOT / "tools/overlay"))
        from resident_loader_map import unpack
        image = bytes(unpack((C.DOS / "START.EXE").read_bytes())[0])
        for call in U.STRING_ROUTINES:
            at = int.from_bytes(call[3:5], "little") * 16 + int.from_bytes(call[1:3], "little")
            self.assertEqual(image[at:at + 13], bytes.fromhex("fc" "8bdc" "8cda" "36c47f08" "36c57704"), call.hex())

    def test_the_segments_hold_no_stub_and_every_far_transfer_to_them_is_relocated(self):
        if not all((C.DOS / name).is_file() for name in ("START.EXE", "GAME.OVR")):
            self.skipTest("needs the owner's files")
        sys.path.insert(0, str(C.ROOT / "tools/overlay"))
        from overlay_inventory import find_units, parse_mz
        from resident_loader_map import unpack
        exe, ovr = (C.DOS / "START.EXE").read_bytes(), (C.DOS / "GAME.OVR").read_bytes()
        image = bytes(unpack(exe)[0])
        found = 0
        for u in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr):
            code = ovr[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]
            for a, i in U.code_outside(code, 0, 0, u["entries"], {}).items():
                if i.mnemonic in ("lcall", "ljmp") and "[" not in i.op_str:
                    segment, offset = (int(x, 0) for x in i.op_str.replace(":", ",").split(",")[:2])
                    if segment in U.RESIDENT_SEGMENTS:
                        found += 1
                        target = segment * 16 + offset
                        self.assertLess(target + 1, len(image), (u["stub_para"], hex(a)))
                        self.assertNotEqual(image[target:target + 2], b"\xcd\x3f", (u["stub_para"], hex(a)))
                        self.assertIn(a + 3, u["fixups"], (u["stub_para"], hex(a)))
        self.assertGreater(found, 100)


class OwnersFilesForTheTexts(unittest.TestCase):
    """Unit 007Fh of the pinned GAME.OVR: jump-shaped bytes across the end of one literal enter the next."""

    def test_no_text_stays_behind_one_that_was_dropped(self):
        if not all((C.DOS / name).is_file() for name in ("START.EXE", "GAME.OVR")):
            self.skipTest("needs the owner's files")
        sys.path.insert(0, str(C.ROOT / "tools/overlay"))
        from overlay_inventory import find_units, parse_mz
        exe, ovr = (C.DOS / "START.EXE").read_bytes(), (C.DOS / "GAME.OVR").read_bytes()
        u = next(x for x in find_units(exe[parse_mz(exe)["header_bytes"]:], ovr) if x["stub_para"] == 0x007F)
        code = ovr[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]
        walked = U.code_outside(code, 0, 0, u["entries"], {})
        texts = U.strings(code, 0, 0, walked)
        self.assertNotIn(0x18F8, [x for x, _ in texts])
        self.assertNotIn(0x18FE, [x for x, _ in texts])
        shut = {a + i.size for a, i in walked.items() if i.mnemonic.split()[-1] in U.RETURNS + ("jmp", "ljmp")}
        for x, _ in texts:
            self.assertTrue(x in shut or x in [stop for _, stop in texts], hex(x))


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
                             *(([dict(good, assumptions=a)], "assumptions are numbers") for a in
                               ([], [9], [2, 1], [1, 1], [True], "1")),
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

        def compare(_row, _image, _stubs, _model, number, case, reached, synthetic):
            reached.update(instructions - {dead})
            if case["stop"] and stopped_runs_it:
                reached.add(dead)

        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "list.json"
            path.write_text(json.dumps([entry(body, dead, **dict(changed))]))
            out = io.StringIO()
            # The synthetic one-row registry has no A-LIMITED entries.
            with mock.patch.multiple(C, CHECKER_ROWS=(ROW,), load=lambda _: row, build=lambda *_: {ROW: None},
                                     original=lambda _: (body, {}), compare=compare,
                                     program=lambda _: (code, [], stubs)), \
                    mock.patch.object(C, "load_batch_unrun", return_value={}), \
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


class BatchUnrun(unittest.TestCase):
    instructions = frozenset({0x100, 0x101, 0x102})
    unrun = frozenset({0x102})

    def check_scope(self, reached, *, unrun=unrun, never=frozenset(), stopped=frozenset(), returned=1):
        C.require_registered_coverage(ROW, self.instructions, returned, reached, never, stopped, unrun)

    def test_real_manifest_uses_real_registration(self):
        rid = "OVL_0033_1577"
        self.assertEqual(C.load_batch_unrun(C.CHECKER_ROWS)[rid], frozenset({0x17B6, 0x1823}))
        with self.assertRaises(AssertionError):
            C.load_batch_unrun(tuple(row for row in C.CHECKER_ROWS if row != rid))

    def test_exact_returning_gap_passes_even_if_a_stopped_case_runs_it(self):
        for stopped in (frozenset(), self.unrun):
            with self.subTest(stopped=stopped):
                self.check_scope({0x100, 0x101}, stopped=stopped)

    def test_stale_gap_is_rejected_if_now_reached(self):
        with self.assertRaisesRegex(AssertionError, "returning-path gap changed"):
            self.check_scope(self.instructions)

    def test_named_start_missing_from_routine_is_rejected(self):
        with self.assertRaisesRegex(AssertionError, "returning-path gap changed"):
            self.check_scope({0x100, 0x101}, unrun={0x103})

    def test_extra_unnamed_gap_is_rejected(self):
        with self.assertRaisesRegex(AssertionError, "returning-path gap changed"):
            self.check_scope({0x100})

    def test_named_gap_cannot_overlap_proved_unreachable(self):
        with self.assertRaisesRegex(AssertionError, "do not mix unrun test scope and proved unreachable"):
            self.check_scope({0x100, 0x101}, never=self.unrun)

    def test_exact_gap_still_requires_a_returning_case(self):
        with self.assertRaisesRegex(AssertionError, "no case runs to the end"):
            self.check_scope(set(), unrun=self.instructions, returned=0)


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
