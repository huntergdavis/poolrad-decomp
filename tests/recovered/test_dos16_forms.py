#!/usr/bin/env python3
"""The forms a case file may declare in check_dos16_handlers.py.

Every form has a test that passes and tests that must fail for a wrong value, for a
wrong order, and for the form used without declaring it (Every.test_each_form...).

All machine code and C here is written for the test: no game files, no recovered routine.
Needs capstone, unicorn and a C compiler.
"""
import contextlib
import gc
from hashlib import sha256
import io
from pathlib import Path
import struct
import sys
import tempfile
import types
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dos16_handlers as C          # noqa: E402
import dos16_targets as T                 # noqa: E402

import unicorn                            # noqa: E402

_new_emulator = unicorn.Uc.__init__


def _collect_first(self, *args, **kwargs):
    """Each emulator takes 1 GB of address space and is freed only by the collector: two fit under a 3 GB limit."""
    gc.collect()
    _new_emulator(self, *args, **kwargs)


def setUpModule():
    gc.freeze()                          # the imported modules: not looked at again, so each collection is short
    unicorn.Uc.__init__ = _collect_first


def tearDownModule():
    unicorn.Uc.__init__ = _new_emulator
    gc.unfreeze()

ROW = "OVL_TEST_0040"
START = 0x40
DS = 0x30000                             # linear address of DS in layout 0
RETF = "retf(m, c, 0);"


def case(stop=None, pokes=(), **more):
    return dict({"seed": 1, "layout": 0, "pokes": [[0, at, value] for at, value in pokes], "al": {}, "stop": stop},
                **more)


def stored(cell, seg, off):
    """The bytes of "p := @routine": mov ax,off / mov dx,seg / mov [cell],ax / mov [cell+2],dx."""
    return b"\xb8" + struct.pack("<H", off) + b"\xba" + struct.pack("<H", seg) + b"\xa3" + struct.pack(
        "<H", cell) + b"\x89\x16" + struct.pack("<H", cell + 2)


def program_image(*pieces):
    """A resident image with (address, bytes) pieces, and an empty overlay file."""
    image = bytearray(0x800)
    for at, data in pieces:
        image[at:at + len(data)] = data
    return dict(resident=bytes(image), ovr=bytes(0x800))


def check(hexed, body, *, cases=None, calls=(), fixups=(), decls="", resident=False, around=(), stubs=(START,),
          image=None, **keys):
    """Run the checker's main() on one synthetic row; body is the C between the braces."""
    code = bytearray(0x200)
    machine = bytes.fromhex(hexed)
    code[START:START + len(machine)] = machine
    for at, value in around:
        data = bytes.fromhex(value)
        code[at:at + len(data)] = data
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder) / "row.c"
        source.write_text('#include "dos16.h"\n%s\nstatic void t(machine *m, cpu *c)\n{\n%s\n}\n'
                          "DOS16_HANDLER(pr_t, 0x0040u, t)\n" % (decls, body))
        row = dict(id=ROW, start=START, end=START + len(machine), sha256=sha256(machine).hexdigest(),
                   calls=[dict(c) for c in calls], fixups=[list(f) for f in fixups], source=str(source),
                   symbol="pr_t", cases=cases or [case()], **keys)
        row.update({"segment": 1} if resident else {"unit": 1})
        program = (bytes(code), [site for site, _ in fixups], None if resident else list(stubs))
        out = io.StringIO()
        with mock.patch.multiple(C, CHECKER_ROWS=(ROW,), load=lambda _: row, program=lambda _: program,
                                 whole_program=lambda: image or program_image()), \
                mock.patch.object(sys, "argv", ["check", ROW]), contextlib.redirect_stdout(out):
            C.main()
    return out.getvalue()


# the C stops with PR_DOS16_TRANSFER at the event: later calls are missing, or the end state or status differs
EARLY = "'calls'|final state|'status'"


class Forms(unittest.TestCase):
    def passes(self, *args, **kwargs):
        out = check(*args, **kwargs)
        self.assertIn("original-byte full-state parity", out)
        return out

    def refused(self, message, *args, **kwargs):
        with self.assertRaisesRegex(AssertionError, message):
            check(*args, **kwargs)


class NearReturn(Forms):
    # push ax; push bx; pop cx; pop dx; ret
    CODE = "5053595ac3"
    BODY = ("push16(m, c, c->ax); push16(m, c, c->bx);\n"
            "c->cx = pop16(m, c); c->dx = pop16(m, c); retn(m, c, 0);")

    def test_passes(self):
        self.passes(self.CODE, self.BODY, ret="ret")

    def test_wrong_value_fails(self):
        self.refused("final state", self.CODE, self.BODY.replace("retn(m, c, 0)", "retn(m, c, 2u)"), ret="ret")

    def test_wrong_order_fails(self):
        self.refused("final state", self.CODE, self.BODY.replace("c->cx = pop16(m, c); c->dx", "c->dx = pop16(m, c); c->cx"),
                     ret="ret")

    def test_undeclared_is_refused(self):
        self.refused("does not end in RETF", self.CODE, self.BODY)

    def test_refused_on_a_far_return(self):
        self.refused("does not declare", "b83412cb", "c->ax = 0x1234u; retf(m, c, 0);", ret="ret")

    def test_refused_when_one_path_returns_far(self):
        self.refused("does not declare", "7401c3cb", "retn(m, c, 0);", ret="ret")

    def test_unknown_kind(self):
        for kind in ("retf", "far"):
            with self.subTest(kind):
                self.refused("unknown ret", self.CODE, self.BODY, ret=kind)

    def test_a_jump_out_of_the_body(self):
        self.refused("a jump leaves the body", "eb10c3", "retn(m, c, 0);", ret="ret")

    def test_code_no_path_reaches_is_demanded(self):
        for keys in ({}, {"dead": [[0x42, 0x43]]}):                  # "dead" is not a form
            with self.subTest(keys):
                self.refused("not reached", "eb0140c3", "retn(m, c, 0);", ret="ret", **keys)


class InterruptReturn(Forms):
    CODE, BODY = "b83412cf", "c->ax = 0x1234u; iret(m, c);"

    def test_passes(self):
        self.passes(self.CODE, self.BODY, ret="iret", cases=[dict(case(), layout=n) for n in range(4)])

    def test_wrong_value_fails(self):
        self.refused("final state", self.CODE,
                     "wr16(m, c->ss, (uint16_t)(c->sp + 4u), (uint16_t)(rd16(m, c->ss, (uint16_t)(c->sp + 4u))"
                     " ^ 1u)); " + self.BODY, ret="iret")

    def test_wrong_order_fails(self):
        self.refused("final state", self.CODE,
                     "c->ax = 0x1234u; c->ip = pop16(m, c); c->flags = pop16(m, c); c->cs = pop16(m, c);", ret="iret")

    def test_undeclared_is_refused(self):
        self.refused("does not end in RETF", self.CODE, self.BODY)

    def test_refused_without_an_iret(self):
        self.refused("does not declare", "b83412cb", self.BODY, ret="iret")
        self.refused("does not declare", "b83412cbcf", self.BODY, ret="iret")     # retf before it


HALT_CALL = {"seg": 0x0AF8, "off": 0x00E9, "far": 1, "load": 0x2345, "args": 0}


class NoReturn(Forms):
    # mov byte [100h],7; mov ax,1; lcall 0AF8:00E9
    CODE = "c606000107b801009ae900f80a"
    BODY = ("wr8(m, c->ds, 0x100u, 7u); c->ax = 1u; "
            "dos16_call_noreturn(m, c, 0x0AF8u, 0x00E9u, 0x004Du);")
    KEYS = dict(calls=[HALT_CALL], fixups=[(0x4B, 0x2345)], ret="noreturn")

    def test_passes(self):
        self.passes(self.CODE, self.BODY, cases=[case(), case(stop=1)], **self.KEYS)

    def test_wrong_value_fails(self):
        self.refused("state at call", self.CODE, self.BODY.replace("c->ax = 1u", "c->ax = 2u"), **self.KEYS)

    def test_wrong_order_fails(self):
        self.refused("state at call", self.CODE,
                     self.BODY.replace("wr8(m, c->ds, 0x100u, 7u); ", "") + " wr8(m, c->ds, 0x100u, 7u);", **self.KEYS)

    def test_undeclared_is_refused(self):
        self.refused("does not end in RETF", self.CODE, self.BODY, calls=[HALT_CALL], fixups=[(0x4B, 0x2345)])

    def test_refused_on_a_call_that_is_not_the_halt(self):
        other = dict(HALT_CALL, off=0x00E8)
        self.refused("no call of the Halt", self.CODE.replace("9ae900", "9ae800"), self.BODY,
                     **dict(self.KEYS, calls=[other]))

    def test_refused_when_a_path_returns(self):
        self.refused("does not declare", "7501cb" + self.CODE, self.BODY,
                     **dict(self.KEYS, fixups=[(0x4E, 0x2345)]))


class Out(Forms):
    CODE = "b005e642b006e643cb"                  # mov al,5; out 42h,al; mov al,6; out 43h,al; retf
    FIRST = "set_al(c, 5u); if (!dos16_out8(m, c, 0x42u, 0x42u, 0x44u)) return;\n"
    SECOND = "set_al(c, 6u); if (!dos16_out8(m, c, 0x43u, 0x46u, 0x48u)) return;\n"
    BODY = FIRST + SECOND + RETF

    def test_passes(self):
        self.passes(self.CODE, self.BODY, events=["out"], cases=[case(), case(stop=1), case(stop=2)])

    def test_wrong_value_fails(self):
        for good, bad in (("0x43u, 0x46u", "0x44u, 0x46u"), ("set_al(c, 6u)", "set_al(c, 9u)")):
            with self.subTest(bad):
                self.refused("call', 2", self.CODE, self.BODY.replace(good, bad), events=["out"])

    def test_wrong_order_fails(self):
        self.refused("call', 1", self.CODE, self.SECOND + self.FIRST + RETF, events=["out"])

    def test_undeclared_is_refused(self):
        self.refused("events must list", self.CODE, self.BODY)

    def test_missing_port_write_fails(self):
        self.refused("case", "eecb", RETF, events=["out"])

    def test_port_from_dx(self):
        self.passes("eecb", "if (!dos16_out8(m, c, c->dx, 0x40u, 0x41u)) return;\n" + RETF, events=["out"])


    def test_wrong_next_address_fails(self):
        for good, bad in (("0x42u, 0x44u", "0x42u, 0x45u"), ("0x46u, 0x48u", "0x46u, 0x49u")):
            with self.subTest(bad):
                self.refused(EARLY, self.CODE, self.BODY.replace(good, bad), events=["out"])


class In(Forms):
    CODE = "e4608ad8e461cb"                      # in al,60h; mov bl,al; in al,61h; retf
    FIRST = "if (!dos16_in8(m, c, 0x60u, 0x40u, 0x42u)) return;\nset_bl(c, get_al(c));\n"
    SECOND = "if (!dos16_in8(m, c, 0x61u, 0x44u, 0x46u)) return;\n"
    BODY = FIRST + SECOND + RETF

    def test_passes(self):
        self.passes(self.CODE, self.BODY, events=["in"], cases=[case(al={"1": 0x5A, "2": 0xA5})])

    def test_wrong_value_fails(self):
        self.refused("call', 1", self.CODE, self.BODY.replace("0x60u", "0x62u"), events=["in"])

    def test_wrong_order_fails(self):
        self.refused("call', 1", self.CODE,
                     self.SECOND.replace("0x61u, 0x44u, 0x46u", "0x61u, 0x40u, 0x42u") +
                     self.FIRST.replace("0x60u, 0x40u, 0x42u", "0x60u, 0x44u, 0x46u") + RETF, events=["in"])

    def test_undeclared_is_refused(self):
        self.refused("events must list", self.CODE, self.BODY)


    def test_wrong_next_address_fails(self):
        for good, bad in (("0x40u, 0x42u", "0x40u, 0x43u"), ("0x44u, 0x46u", "0x44u, 0x45u")):
            with self.subTest(bad):
                self.refused(EARLY, self.CODE, self.BODY.replace(good, bad), events=["in"])


class Interrupt(Forms):
    # mov byte [100h],1; mov ah,2; int 21h; mov bx,7; int 10h; retf
    CODE = "c606000101b402cd21bb0700cd10cb"
    FIRST = ("wr8(m, c->ds, 0x100u, 1u); set_ah(c, 2u);\n"
             "if (!dos16_int(m, c, 0x21u, 0x47u, 0x49u)) return;\n")
    SECOND = "c->bx = 7u; if (!dos16_int(m, c, 0x10u, 0x4Cu, 0x4Eu)) return;\n"
    BODY = FIRST + SECOND + RETF

    def test_passes(self):
        self.passes(self.CODE, self.BODY, events=["int"], cases=[case(), case(stop=1), case(stop=2)])

    def test_wrong_value_fails(self):
        for good, bad, at in (("set_ah(c, 2u)", "set_ah(c, 3u)", "1"), ("c->bx = 7u", "c->bx = 8u", "2"),
                              ("0x100u, 1u", "0x100u, 2u", "1"), ("0x10u, 0x4Cu", "0x11u, 0x4Cu", "2")):
            with self.subTest(bad):                  # a register, memory, the number
                self.refused("call', " + at, self.CODE, self.BODY.replace(good, bad), events=["int"])

    def test_wrong_order_fails(self):
        self.refused("call', 1", self.CODE, self.BODY.replace("0x21u", "0x99u").replace("0x10u", "0x21u")
                     .replace("0x99u", "0x10u"), events=["int"])

    def test_undeclared_is_refused(self):
        self.refused("events must list", self.CODE, self.BODY)


    def test_wrong_next_address_fails(self):
        for good, bad in (("0x47u, 0x49u", "0x47u, 0x4Au"), ("0x4Cu, 0x4Eu", "0x4Cu, 0x50u")):
            with self.subTest(bad):
                self.refused(EARLY, self.CODE, self.BODY.replace(good, bad), events=["int"])


class ReturnedByInterrupt(Forms):
    """A case sets what an INT returns; here the routine tests AL and takes one of two ways."""
    # int 16h; cmp al,0; je done; mov [100h],bx; done: retf
    CODE = "cd163c007404891e0001cb"
    BODY = ("if (!dos16_int(m, c, 0x16u, 0x40u, 0x42u)) return;\n"
            "cmp8(c, get_al(c), 0u);\n"
            "if (!flag_z(c)) wr16(m, c->ds, 0x100u, c->bx);\n" + RETF)
    CASES = [case(int={"1": {"ax": 0, "flags": 0x0202}}), case(int={"1": {"ax": 1, "bx": 0x1234, "es": 5}})]

    def run_it(self, body=None, **changed):
        return (self.CODE, body or self.BODY), dict(dict(events=["int"], cases=self.CASES), **changed)

    def test_passes(self):
        args, keys = self.run_it()
        self.passes(*args, **keys)

    def test_wrong_value_fails(self):
        args, keys = self.run_it(self.BODY.replace("0x100u, c->bx", "0x100u, 0x1234u + 1u"))
        self.refused("final state", *args, **keys)

    def test_wrong_order_fails(self):
        args, keys = self.run_it("cmp8(c, get_al(c), 0u);\n" + self.BODY.replace("cmp8(c, get_al(c), 0u);\n", ""))
        self.refused("state at call|final state", *args, **keys)

    def test_undeclared_is_refused(self):
        """Values for an event that is not a returning INT, or for what an INT cannot return."""
        for values in ({"2": {"ax": 1}}, {"0": {"ax": 1}}):
            with self.subTest(values):
                args, keys = self.run_it(cases=[case(int=values), self.CASES[1]])
                self.refused("no INT that returns", *args, **keys)
        for values in ({"bp": 1}, {"sp": 1}, {"cs": 1}, {"ax": 0x10000}, {"flags": 0x0100}):
            with self.subTest(values):
                args, keys = self.run_it(cases=[case(int={"1": values}), self.CASES[1]])
                self.refused("cannot return|FLAGS image", *args, **keys)
        self.refused("no INT that returns", "eecb", "if (!dos16_out8(m, c, c->dx, 0x40u, 0x41u)) return;\n" + RETF,
                     events=["out"], cases=[case(int={"1": {"ax": 1}})])

    def test_both_outcomes_are_needed(self):
        args, keys = self.run_it(cases=self.CASES[:1])
        self.refused("not reached", *args, **keys)


class ProgramEnds(Forms):
    # mov byte [101h],9; cmp byte [100h],0; jne done; mov ax,4C07h; int 21h; done: retf
    CODE = "c606010109803e000100" "7505" "b8074c" "cd21" "cb"
    BODY = ("wr8(m, c->ds, 0x101u, 9u);\n"
            "cmp8(c, rd8(m, c->ds, 0x100u), 0u);\n"
            "if (flag_z(c)) { c->ax = 0x4C07u; dos16_int(m, c, 0x21u, 0x4Fu, 0x51u); return; }\n" + RETF)
    CASES = [case(pokes=[(DS + 0x100, "00")]), case(pokes=[(DS + 0x100, "01")])]

    def run_it(self, body=None, **changed):
        return (self.CODE, body or self.BODY), dict(dict(events=["int"], cases=self.CASES), **changed)

    def test_passes(self):
        args, keys = self.run_it(cases=self.CASES + [dict(self.CASES[0], stop=1)])
        self.passes(*args, **keys)

    def test_wrong_value_fails(self):
        args, keys = self.run_it(self.BODY.replace("0x4C07u", "0x4C08u"))
        self.refused("state at call", *args, **keys)

    def test_wrong_order_fails(self):
        body = self.BODY.replace("wr8(m, c->ds, 0x101u, 9u);\n", "").replace(
            "0x4Fu, 0x51u);", "0x4Fu, 0x51u); wr8(m, c->ds, 0x101u, 9u);")
        args, keys = self.run_it(body)
        self.refused("case", *args, **keys)

    def test_undeclared_is_refused(self):
        args, keys = self.run_it(events=[])
        self.refused("events must list", *args, **keys)

    def test_a_c_that_goes_on_after_the_exit_fails(self):
        body = self.BODY.replace("dos16_int(m, c, 0x21u, 0x4Fu, 0x51u); return;",
                                 "if (!dos16_event(m, c, PR_DOS16_EVENT_INT, 0x21u, 0x4Fu, 0x51u)) return;")
        args, keys = self.run_it(body)
        self.refused("case", *args, **keys)

    def test_wrong_next_address_at_the_exit_fails(self):
        args, keys = self.run_it(self.BODY.replace("0x4Fu, 0x51u", "0x4Fu, 0x53u"))
        self.refused(EARLY, *args, **keys)

    def test_each_ending_call(self):
        for load, number, call in (("b407", "cd20", "set_ah(c, 7u); dos16_int(m, c, 0x20u, 0x42u, 0x44u);"),
                                   ("b400", "cd21", "set_ah(c, 0u); dos16_int(m, c, 0x21u, 0x42u, 0x44u);"),
                                   ("b44c", "cd21", "set_ah(c, 0x4Cu); dos16_int(m, c, 0x21u, 0x42u, 0x44u);")):
            # the RETF behind the call never runs, so the row cannot pass: the run ended
            with self.subTest(load + number):
                self.refused("not reached.*0x44", load + number + "cb", call, events=["int"])

    def test_stay_resident_is_refused(self):
        for code in ("cd27cb", "b431cd21cb"):
            with self.subTest(code):
                self.refused("stays resident", code, RETF, events=["int"])


class FarJump(Forms):
    # cmp byte [100h],0; je done; mov byte [200h],1; jmp far cs:[10h]; done: iret
    CODE = "803e000100740a" "c606000201" "2eff2e1000" "cf"
    BODY = ("cmp8(c, rd8(m, c->ds, 0x100u), 0u);\n"
            "if (!flag_z(c)) { wr8(m, c->ds, 0x200u, 1u); dos16_jmp_far(m, c, c->cs, 0x10u, 0x4Cu); return; }\n"
            "iret(m, c);")
    CASES = [case(pokes=[(DS + 0x100, "00")]), case(pokes=[(DS + 0x100, "01"), (0xF0010, "34120050")])]
    KEYS = dict(ret="iret", events=["ljmp"], cases=CASES)

    def test_passes(self):
        self.passes(self.CODE, self.BODY, **dict(self.KEYS, cases=self.CASES + [dict(self.CASES[1], stop=1)]))

    def test_wrong_value_fails(self):
        self.refused("case", self.CODE, self.BODY.replace("0x10u, 0x4Cu", "0x12u, 0x4Cu"), **self.KEYS)

    def test_wrong_order_fails(self):
        self.refused("state at call", self.CODE, self.BODY.replace(
            "wr8(m, c->ds, 0x200u, 1u); dos16_jmp_far(m, c, c->cs, 0x10u, 0x4Cu);",
            "dos16_jmp_far(m, c, c->cs, 0x10u, 0x4Cu); wr8(m, c->ds, 0x200u, 1u);"), **self.KEYS)

    def test_undeclared_is_refused(self):
        self.refused("events must list", self.CODE, self.BODY, ret="iret", cases=self.CASES)

    def test_refused_without_a_far_jump(self):
        self.refused("events must list", "cf", "iret(m, c);", ret="iret", events=["ljmp"])


class Events(Forms):
    def test_refused_when_the_list_differs(self):
        for events in (["int", "out"], ["out", "in"], ["in", "int", "out"], []):
            with self.subTest(events):
                self.refused("events must list", Out.CODE, Out.BODY, events=events)

    def test_refused_on_a_routine_without_events(self):
        self.refused("events must list", "cb", RETF, events=["out"])
        self.refused("events must list", "cb", RETF, events=[])

    def test_refused_for_what_the_c_cannot_say(self):
        self.refused("only 8-bit", "efcb", RETF, events=["out"])        # out dx,ax
        self.refused("only 8-bit", "e560cb", RETF, events=["in"])       # in ax,60h
        self.refused("not supported", "eecccb", RETF, events=["out"])   # int3
        self.refused("not supported", "6ecb", RETF)                     # outsb


class IndirectCall(Forms):
    CODE = "ff1e0001ff1e0401cb"                              # lcall [100h]; lcall [104h]; retf
    FIRST = "if (!dos16_call_pointer(m, c, c->ds, 0x100u, 0x44u)) return;\n"
    SECOND = "if (!dos16_call_pointer(m, c, c->ds, 0x104u, 0x48u)) return;\n"
    BODY = FIRST + SECOND + RETF
    ENTRIES = [{"seg": 0, "off": at, "far": 1, "indirect": 1, "load": 0, "args": 0} for at in (START, START + 4)]
    CASES = [case(pokes=[(DS + 0x100, "1000005022220060")], **more) for more in ({}, {"stop": 2})]
    RETF0 = bytes.fromhex("5589e55dcb")

    def run_it(self, body=None, **changed):
        return (self.CODE, body or self.BODY), dict(dict(calls=self.ENTRIES, cases=self.CASES), **changed)

    def test_passes(self):
        args, keys = self.run_it()
        self.assertIn("args 0 NOT KNOWN, from the case file: no fixed pointer", self.passes(*args, **keys))

    def test_wrong_value_fails(self):
        args, keys = self.run_it(self.BODY.replace("0x104u", "0x102u"))
        self.refused("call', 2", *args, **keys)

    def test_wrong_order_fails(self):
        args, keys = self.run_it(self.SECOND.replace("0x48u", "0x44u") + self.FIRST.replace("0x44u", "0x48u") + RETF)
        self.refused("call', 1", *args, **keys)

    def test_undeclared_is_refused(self):
        args, keys = self.run_it(calls=[])
        self.refused("indirect calls", *args, **keys)

    def test_refused_where_there_is_no_indirect_call(self):
        for calls in (self.ENTRIES + [dict(self.ENTRIES[0], off=START + 1)], [dict(self.ENTRIES[0], off=START + 1)]):
            args, keys = self.run_it(calls=calls)
            self.refused("indirect calls", *args, **keys)
        self.refused("indirect calls", "cb", RETF, calls=self.ENTRIES[:1])

    def test_refused_with_a_segment_or_a_wrong_mark(self):
        for change in ({"seg": 5}, {"indirect": 0}, {"far": 0}, {"load": 1}):
            with self.subTest(change):
                args, keys = self.run_it(calls=[dict(self.ENTRIES[0], **change), self.ENTRIES[1]])
                self.refused("", *args, **keys)

    def test_near_call_through_a_pointer_is_not_supported(self):
        self.refused("near call through a pointer", "ff160001cb", RETF)     # call [100h]

    def test_args_are_compared_with_the_stored_target(self):
        image = program_image((0, stored(0x100, 0x20, 0)), (0x200, self.RETF0))
        args, keys = self.run_it(image=image)
        self.assertIn("args 0 = RETF n of 1 stored target(s) 0020:0000", self.passes(*args, **keys))

    def test_args_that_differ_from_the_target_fail(self):
        for target in ("5589e55dca0200", "5589e55dc3", "5589e57401cb5dca0400"):
            with self.subTest(target):
                image = program_image((0, stored(0x104, 0x20, 0)), (0x200, bytes.fromhex(target)))
                args, keys = self.run_it(image=image)
                self.refused("does not end in RETF 0", *args, **keys)

    def test_every_stored_target_counts(self):
        image = program_image((0, stored(0x100, 0x20, 0)), (0x20, stored(0x100, 0x30, 0)), (0x200, self.RETF0),
                              (0x300, bytes.fromhex("5589e55dca0200")))
        args, keys = self.run_it(image=image)
        self.refused("does not end in RETF 0", *args, **keys)


class Targets(unittest.TestCase):
    """dos16_targets: where a stored pointer leads, and which cells a call reads."""
    OVR = bytes(16) + bytes.fromhex("5589e55dca0600") + bytes(9) + bytes.fromhex("5589e5ffe0")

    def program(self):
        header = b"\xcd\x3f\x00\x00" + struct.pack("<IHHH", 16, 32, 0, 2)
        stubs = b"\xcd\x3f\x00\x00\x00\xcd\x3f\x10\x00\x00"
        image = bytearray(0x400)
        image[0x100:0x100 + len(header)] = header
        image[0x120:0x120 + len(stubs)] = stubs
        image[0x200:0x204] = bytes.fromhex("b8010090")
        return dict(resident=bytes(image), ovr=self.OVR)

    def test_a_stub_leads_into_its_unit(self):
        self.assertEqual(T.follow(self.program(), 0x10, 32), ({("retf", 6)}, 0))

    def test_what_cannot_be_followed_is_said(self):
        program = self.program()
        self.assertIn("cannot all be followed", T.follow(program, 0x10, 37)[1])       # JMP AX
        self.assertIn("no Pascal prologue", T.follow(program, 0x20, 0)[1])
        image = bytearray(program["resident"])
        image[0x300:0x302] = b"\xcd\x3f"
        self.assertIn("not a stub", T.follow(dict(program, resident=bytes(image)), 0x30, 0)[1])

    def cells(self, hexed, image):
        insn = next(T.decoder().disasm(bytes.fromhex(hexed), 0))
        return T.cells_of(insn, T.stores(image), image)

    def test_cells_of_a_table(self):
        pieces = [(16 * k, stored(0x100 + 4 * k, 0x20, k)) for k in (0, 1, 2, 4)]
        image = program_image(*pieces)
        self.assertEqual(self.cells("ff1e0001", image)[0], [0x100])
        self.assertEqual(self.cells("ff9d0001", image)[0], [0x100, 0x104, 0x108])     # up to the gap
        called = program_image(*pieces, (0x200, bytes.fromhex("ff1e0001")))
        cells, note = self.cells("ff9d0001", called)                                  # slot 0 is its own variable
        self.assertEqual(cells, [0x104, 0x108])
        self.assertIn("slot 0", note)


class BareNearCall(Forms):
    CODE = "e80d00" "b80100" "e81700" "cb"             # call 50h; mov ax,1; call 60h; retf
    DECLS = "DOS16_CALL_NEAR_RET(0050)\nDOS16_CALL_NEAR_RET(0060)"
    FIRST = "if (!call_near_0050(m, c, 0x43u)) return;\n"
    BODY = FIRST + "c->ax = 1u;\nif (!call_near_0060(m, c, 0x49u)) return;\n" + RETF
    ENTRIES = [{"seg": 0, "off": at, "far": 0, "load": 0, "args": 0, "near_true": 1} for at in (0x50, 0x60)]

    def run_it(self, body=None, callee="c3", code=None, **entry):
        return (code or self.CODE, body or self.BODY), dict(
            decls=self.DECLS, calls=[dict(self.ENTRIES[0], **entry), self.ENTRIES[1]],
            around=[(0x50, callee), (0x60, "c3")], cases=[case(), case(stop=1)])

    def test_passes(self):
        args, keys = self.run_it()
        self.passes(*args, **keys)

    def test_wrong_value_fails(self):
        args, keys = self.run_it(self.BODY.replace("c->ax = 1u", "c->ax = 2u"))
        self.refused("call', 2", *args, **keys)

    def test_wrong_order_fails(self):
        args, keys = self.run_it("c->ax = 1u;\nif (!call_near_0060(m, c, 0x43u)) return;\n"
                                 "if (!call_near_0050(m, c, 0x49u)) return;\n" + RETF)
        self.refused("call', 1", *args, **keys)

    def test_undeclared_is_refused(self):
        self.refused("", self.CODE, self.BODY, decls=self.DECLS,        # the stub pops a CS that was not pushed
                     calls=[{k: v for k, v in e.items() if k != "near_true"} for e in self.ENTRIES],
                     around=[(0x50, "c3"), (0x60, "c3")])

    def test_refused_when_the_callee_returns_far_or_other_bytes(self):
        for callee in ("cb", "c20200", "7401c3cb", "ffe0"):
            with self.subTest(callee):
                args, keys = self.run_it(callee=callee)
                self.refused("does not end in RET", *args, **keys)

    def test_refused_after_push_cs(self):
        args, keys = self.run_it(code="0ee80c00b80100e81600cb")
        self.refused("after PUSH CS", *args, **keys)

    def test_refused_on_a_far_entry_or_a_wrong_mark(self):
        for change in ({"far": 1}, {"near_true": 2}):
            with self.subTest(change):
                args, keys = self.run_it(**change)
                self.refused("near_true is for a near call", *args, **keys)


class NearCalleeWithATable(Forms):
    """A near_true callee that leaves through a jump table: the call names the table."""
    CODE = "e80d00cb"                                               # call 50h; retf
    DECLS = "DOS16_CALL_NEAR_RET(0050)"
    BODY = "if (!call_near_0050(m, c, 0x43u)) return;\n" + RETF
    # jmp [bx+20h]; ret
    AROUND = [(0x50, "ffa72000c3"), (0x20, "5400")]
    TABLE = [[0x50, 0x20, 1, [0x54]]]

    def run_it(self, table=None, around=None, resident=True, **more):
        entry = dict({"seg": 0, "off": 0x50, "far": 0, "load": 0, "args": 0, "near_true": 1}, **more)
        if table is not False:
            entry["jtabs"] = table or self.TABLE
        return (self.CODE, self.BODY), dict(decls=self.DECLS, calls=[entry], resident=resident,
                                            around=around or self.AROUND)

    def refused_with(self, message, **changed):
        args, keys = self.run_it(**changed)
        self.refused(message, *args, **keys)

    def test_passes(self):
        args, keys = self.run_it()
        self.passes(*args, **keys)

    def test_refused_without_the_table(self):
        self.refused_with("does not end in RET", table=False)

    def test_refused_on_a_wrong_table(self):
        self.refused_with("table in the bytes differs", table=[[0x50, 0x20, 1, [0x55]]])
        self.refused_with("no jump through memory", table=[[0x54, 0x20, 1, [0x54]]])

    def test_refused_when_a_target_returns_otherwise(self):
        self.refused_with("does not end in RET", around=[(0x50, "ffa72000cb"), (0x20, "5400")])

    def test_refused_for_an_overlay_routine(self):
        self.refused_with("jtabs is not called for", resident=False)


class JumpTable(Forms):
    # mov bx,[100h]; jmp [bx+20h]; mov al,1; retf; mov al,2; retf
    CODE = "8b1e0001ffa72000b001cbb002cb"
    BODY = ("c->bx = rd16(m, c->ds, 0x100u);\n"
            "switch (rd16(m, c->ds, (uint16_t)(c->bx + 0x20u))) {\n"
            "case 0x48: set_al(c, 1u); break;\ncase 0x4B: set_al(c, 2u); break;\ndefault: return;\n}\n" + RETF)
    TABLE = [[0x44, 0x20, 2, [0x48, 0x4B]]]
    AROUND = [(0x20, "48004b00")]

    def cases(self, index="0000", table="48004b00"):
        return [case(pokes=[(DS + 0x20, table), (DS + 0x100, index)]),
                case(pokes=[(DS + 0x20, table), (DS + 0x100, "0200")])]

    def run_it(self, **changed):
        return dict(dict(resident=True, around=self.AROUND, jtabs=self.TABLE, cases=self.cases()), **changed)

    def test_passes(self):
        self.passes(self.CODE, self.BODY, **self.run_it())

    def test_wrong_value_fails(self):
        self.refused("final state", self.CODE, self.BODY.replace("set_al(c, 2u)", "set_al(c, 3u)"), **self.run_it())

    def test_wrong_order_fails(self):
        """The same two targets the other way round, in the C or in the case file."""
        self.refused("final state", self.CODE, self.BODY.replace("case 0x48", "case 0x99").replace(
            "case 0x4B", "case 0x48").replace("case 0x99", "case 0x4B"), **self.run_it())
        self.refused("table in the bytes differs", self.CODE, self.BODY,
                     **self.run_it(jtabs=[[0x44, 0x20, 2, [0x4B, 0x48]]]))

    def test_undeclared_is_refused(self):
        self.refused("without a table", self.CODE, self.BODY, resident=True, around=self.AROUND, cases=self.cases())

    def test_refused_when_the_table_is_not_in_the_bytes(self):
        self.refused("table in the bytes differs", self.CODE, self.BODY,
                     **self.run_it(jtabs=[[0x44, 0x20, 3, [0x48, 0x4B]]]))
        self.refused("does not index this table", self.CODE, self.BODY,
                     **self.run_it(jtabs=[[0x44, 0x22, 2, [0x48, 0x4B]]]))

    def test_refused_where_there_is_no_such_jump(self):
        self.refused("without a table", self.CODE, self.BODY, **self.run_it(jtabs=[[0x40, 0x20, 2, [0x48, 0x4B]]]))
        self.refused("no jump through memory", self.CODE, self.BODY,
                     **self.run_it(jtabs=self.TABLE + [[0x40, 0x20, 2, [0x48, 0x4B]]]))
        self.refused("jtabs is not called for", "cb", RETF, resident=True, jtabs=[])

    def test_refused_for_an_overlay_routine(self):
        self.refused("jtabs is not called for", self.CODE, self.BODY, **self.run_it(resident=False))

    def test_case_with_another_table_or_index_fails(self):
        self.refused("table differs", self.CODE, self.BODY, **self.run_it(cases=self.cases(table="4b004800")))
        self.refused("outside its table", self.CODE, self.BODY, **self.run_it(cases=self.cases(index="0400")))


class LongRun(Forms):
    # mov cx,12000; nop; loop; mov byte [100h],1; mov byte [100h],2; retf
    CODE = "b9e02e90e2fdc606000101c606000102cb"
    FIRST, SECOND = "wr8(m, c->ds, 0x100u, 1u);\n", "wr8(m, c->ds, 0x100u, 2u);\n"
    BODY = "c->cx = 0u;\n" + FIRST + SECOND + RETF
    REASON = "A test loop."

    def test_passes(self):
        self.passes(self.CODE, self.BODY, long_run=self.REASON)

    def test_wrong_value_fails(self):
        self.refused("final state", self.CODE, self.BODY.replace("c->cx = 0u", "c->cx = 1u"), long_run=self.REASON)

    def test_wrong_order_fails(self):
        self.refused("final state", self.CODE, "c->cx = 0u;\n" + self.SECOND + self.FIRST + RETF,
                     long_run=self.REASON)

    def test_undeclared_is_refused(self):
        self.refused("", self.CODE, self.BODY)

    def test_the_fixed_limit_still_stops_a_case(self):
        self.refused("", "b9c07590e2fdcb", "c->cx = 0u;\n" + RETF, long_run=self.REASON)     # 30144 turns
        self.assertEqual(C.long_run_limit({"long_run": "x"}), 30000)

    def test_a_number_cannot_be_chosen(self):
        self.refused("", self.CODE, self.BODY, instruction_limit=10 ** 6, instruction_limit_reason="x")

    def test_refused_without_a_reason(self):
        for reason in ("", " ", 30000, True):
            with self.subTest(reason):
                self.refused("long_run needs its reason", self.CODE, self.BODY, long_run=reason)

    def test_refused_when_no_case_needs_it(self):
        self.refused("not called for", "cb", RETF, long_run=self.REASON)


class UnitHeader(unittest.TestCase):
    """program() takes the header from the expanded START.EXE only for a unit that find_units does not list."""
    PIN = {"exe_sha256": sha256(b"MZ").hexdigest(), "offset": 3 * 16}
    UNIT, OVR = 3, bytes(8) + b"\x55\x89\xe5\x5d\xcb" + struct.pack("<H", 2) + bytes(8)

    def image(self, mark=b"\xcd\x3f", offset=8, stub=b"\xcd\x3f"):
        image = bytearray(0x100)
        at = self.UNIT * 16
        image[at:at + 14] = mark + b"\0\0" + struct.pack("<IHHH", offset, 5, 2, 1)
        image[at + 32:at + 37] = stub + struct.pack("<H", 0) + b"\0"
        return bytes(image)

    def test_header_is_read(self):
        self.assertEqual(C.resident_unit(self.image(), self.OVR, self.UNIT),
                         dict(ovr_offset=8, code_size=5, fixups=[2], entries=[0]))

    def test_bad_headers(self):
        for image, message in ((self.image(mark=b"\0\0"), "no unit header"),
                               (self.image(offset=1000), "bad unit header"),
                               (self.image(stub=b"\0\0"), "bad unit stubs")):
            with self.subTest(message), self.assertRaisesRegex(AssertionError, message):
                C.resident_unit(image, self.OVR, self.UNIT)

    def program(self, listed, **keys):
        found = [dict(stub_para=n, ovr_offset=8, code_size=5, fixups=[], entries=[0]) for n in listed]
        fake = {"overlay_inventory": types.SimpleNamespace(find_units=lambda *_: found,
                                                           parse_mz=lambda _: {"header_bytes": 0}),
                "resident_loader_map": types.SimpleNamespace(unpack=lambda _: (self.image(),),
                                                             relocations=None)}
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / "GAME.OVR").write_bytes(self.OVR)
            (Path(folder) / "START.EXE").write_bytes(b"MZ")
            with mock.patch.multiple(C, DOS=Path(folder), OVR_SHA=sha256(self.OVR).hexdigest(),
                                     EXE_SHA=sha256(b"MZ").hexdigest()), mock.patch.dict(sys.modules, fake):
                return C.program(dict(id=ROW, unit=self.UNIT, **keys))

    def test_passes(self):
        self.assertEqual(self.program([], unit_header=self.PIN)[1], [2])

    def refused_header(self, message, listed=(), **keys):
        with self.assertRaisesRegex(AssertionError, message):
            self.program(list(listed), **keys)

    def test_wrong_value_fails(self):
        for change in ({"exe_sha256": "0" * 64}, {"offset": 4 * 16}, {"more": 1}):
            with self.subTest(change):
                self.refused_header("another START.EXE or offset", unit_header=dict(self.PIN, **change))
        self.refused_header("another START.EXE or offset", unit_header="resident")

    def test_wrong_order_fails(self):
        swapped = {"exe_sha256": self.PIN["offset"], "offset": self.PIN["exe_sha256"]}
        self.refused_header("another START.EXE or offset", unit_header=swapped)

    def test_undeclared_is_refused(self):
        self.refused_header("does not list the unit")

    def test_key_refused_for_a_listed_unit(self):
        self.refused_header("not called for", listed=[self.UNIT], unit_header=self.PIN)


class Every(unittest.TestCase):
    FORMS = (NearReturn, InterruptReturn, NoReturn, Out, In, Interrupt, ReturnedByInterrupt, ProgramEnds, FarJump,
             IndirectCall, BareNearCall, JumpTable, LongRun, UnitHeader)

    def test_each_form_has_the_four_tests(self):
        for form in self.FORMS:
            for name in ("test_passes", "test_wrong_value_fails", "test_wrong_order_fails",
                         "test_undeclared_is_refused"):
                with self.subTest(form=form.__name__, test=name):
                    self.assertTrue(callable(getattr(form, name, None)))


if __name__ == "__main__":
    unittest.main()
