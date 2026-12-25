#!/usr/bin/env python3
"""The forms a case file may declare in check_dos16_handlers.py: each passes when the bytes call for it,
is refused when they do not, and a wrong C fails.

All machine code and C here is written for the test: no game files, no recovered routine.
Needs capstone, unicorn and a C compiler.
"""
import contextlib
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

ROW = "OVL_TEST_0040"
START = 0x40
DS = 0x30000                             # linear address of DS in layout 0
RETF = "retf(m, c, 0);"


def case(stop=None, pokes=()):
    return {"seed": 1, "layout": 0, "pokes": [[0, at, value] for at, value in pokes], "al": {}, "stop": stop}


def check(hexed, body, *, cases=None, calls=(), fixups=(), decls="", resident=False, around=(), stubs=(START,),
          **keys):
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
        with mock.patch.multiple(C, CHECKER_ROWS=(ROW,), load=lambda _: row, program=lambda _: program), \
                mock.patch.object(sys, "argv", ["check", ROW]), contextlib.redirect_stdout(out):
            C.main()
    return out.getvalue()


class Forms(unittest.TestCase):
    def passes(self, *args, **kwargs):
        self.assertIn("original-byte full-state parity", check(*args, **kwargs))

    def refused(self, message, *args, **kwargs):
        with self.assertRaisesRegex(AssertionError, message):
            check(*args, **kwargs)


class NearReturn(Forms):
    CODE, BODY = "b83412c3", "c->ax = 0x1234u; retn(m, c, 0);"     # mov ax; ret

    def test_passes(self):
        self.passes(self.CODE, self.BODY, ret="ret")

    def test_not_without_the_key(self):
        self.refused("", self.CODE, self.BODY)

    def test_refused_on_a_far_return(self):
        self.refused("does not declare", "b83412cb", "c->ax = 0x1234u; retf(m, c, 0);", ret="ret")

    def test_refused_when_one_path_returns_far(self):
        self.refused("does not declare", "7401c3cb", "retn(m, c, 0);", ret="ret")

    def test_unknown_kind(self):
        for kind in ("retf", "far"):
            with self.subTest(kind):
                self.refused("unknown ret", self.CODE, self.BODY, ret=kind)


class InterruptReturn(Forms):
    CODE, BODY = "b83412cf", "c->ax = 0x1234u; iret(m, c);"

    def test_passes_in_every_layout(self):
        self.passes(self.CODE, self.BODY, ret="iret", cases=[dict(case(), layout=n) for n in range(4)])

    def test_refused_without_a_reachable_iret(self):
        for code in ("b83412cb", "b83412cbcf"):                     # retf, and an IRET behind it
            with self.subTest(code):
                self.refused("does not declare", code, self.BODY, ret="iret")

    def test_not_without_the_key(self):
        self.refused("", self.CODE, self.BODY)

    def test_wrong_flags_image_fails(self):
        self.refused("final state", self.CODE,
                     "wr16(m, c->ss, (uint16_t)(c->sp + 4u), (uint16_t)(rd16(m, c->ss, (uint16_t)(c->sp + 4u))"
                     " ^ 1u)); " + self.BODY, ret="iret")


HALT_CALL = {"seg": 0x0AF8, "off": 0x00E9, "far": 1, "load": 0x2345, "args": 0}


class NoReturn(Forms):
    CODE = "b801009ae900f80a"                                       # mov ax,1; lcall 0AF8:00E9
    BODY = "c->ax = 1u; dos16_call_noreturn(m, c, 0x0AF8u, 0x00E9u, 0x0048u);"
    ROW = dict(calls=[HALT_CALL], fixups=[(0x46, 0x2345)], ret="noreturn")

    def test_passes_and_stops_at_the_halt(self):
        self.passes(self.CODE, self.BODY, cases=[case(), case(stop=1)], **self.ROW)

    def test_refused_on_a_call_that_is_not_the_halt(self):
        other = dict(HALT_CALL, off=0x00E8)
        self.refused("leaves the body", "b801009ae800f80a", self.BODY,
                     **dict(self.ROW, calls=[other]))

    def test_refused_when_a_path_returns(self):
        self.refused("does not declare", "7501cb" + self.CODE, self.BODY,
                     **dict(self.ROW, fixups=[(0x49, 0x2345)]))

    def test_not_without_the_key(self):
        keys = dict(self.ROW)
        del keys["ret"]
        self.refused("", self.CODE, self.BODY, **keys)


class Events(Forms):
    CODE = "b005e642e461cd21cb"                  # mov al,5; out 42h,al; in al,61h; int 21h; retf
    BODY = ("set_al(c, 5u);\n"
            "if (!dos16_out8(m, c, 0x42u, 0x42u, 0x44u)) return;\n"
            "if (!dos16_in8(m, c, 0x61u, 0x44u, 0x46u)) return;\n"
            "if (!dos16_int(m, c, 0x21u, 0x46u, 0x48u)) return;\n" + RETF)
    KEYS = ["in", "int", "out"]

    def test_passes_with_a_stop_at_each_event(self):
        self.passes(self.CODE, self.BODY, events=self.KEYS, cases=[case()] + [case(stop=n) for n in (1, 2, 3)])

    def test_refused_without_the_key(self):
        self.refused("events must list", self.CODE, self.BODY)

    def test_refused_when_the_list_differs(self):
        for events in (["int", "out"], ["in", "int", "ljmp", "out"], []):
            with self.subTest(events):
                self.refused("events must list", self.CODE, self.BODY, events=events)

    def test_refused_on_a_routine_without_events(self):
        self.refused("events must list", "cb", RETF, events=["out"])
        self.refused("events must list", "cb", RETF, events=[])

    def test_refused_for_what_the_c_cannot_say(self):
        self.refused("only 8-bit", "efcb", RETF, events=["out"])        # out dx,ax
        self.refused("only 8-bit", "e560cb", RETF, events=["in"])       # in ax,60h
        self.refused("not supported", "eecccb", RETF, events=["out"])   # int3
        self.refused("not supported", "6ecb", RETF)                     # outsb

    def test_port_from_dx(self):
        self.passes("eecb", "if (!dos16_out8(m, c, c->dx, 0x40u, 0x41u)) return;\n" + RETF, events=["out"])

    def test_wrong_port_fails(self):
        self.refused("'call', 1", self.CODE, self.BODY.replace("0x42u, 0x42u", "0x43u, 0x42u"), events=self.KEYS)

    def test_missing_event_fails(self):
        self.refused("case", "eecb", RETF, events=["out"])


class FarJump(Forms):
    # cmp byte [100h],0; je done; jmp far cs:[10h]; done: iret
    CODE = "803e00010074052eff2e1000cf"
    BODY = ("cmp8(c, rd8(m, c->ds, 0x100u), 0u);\n"
            "if (!flag_z(c)) { dos16_jmp_far(m, c, c->cs, 0x10u, 0x47u); return; }\niret(m, c);")
    CASES = [case(pokes=[(DS + 0x100, "00")]), case(pokes=[(DS + 0x100, "01"), (0xF0010, "34120050")])]

    def test_passes(self):
        self.passes(self.CODE, self.BODY, ret="iret", events=["ljmp"], cases=self.CASES + [
            dict(self.CASES[1], stop=1)])

    def test_refused_without_the_key(self):
        self.refused("events must list", self.CODE, self.BODY, ret="iret", cases=self.CASES)

    def test_refused_without_a_far_jump(self):
        self.refused("events must list", "cf", "iret(m, c);", ret="iret", events=["ljmp"])

    def test_wrong_pointer_fails(self):
        self.refused("case", self.CODE, self.BODY.replace("0x10u, 0x47u", "0x12u, 0x47u"), ret="iret",
                     events=["ljmp"], cases=self.CASES)


class IndirectCall(Forms):
    CODE = "ff1e0001cb"                                                # lcall [100h]; retf
    BODY = "if (!dos16_call_pointer(m, c, c->ds, 0x100u, 0x44u)) return;\n" + RETF
    ENTRY = {"seg": 0, "off": START, "far": 1, "indirect": 1, "load": 0, "args": 0}
    CASES = [case(pokes=[(DS + 0x100, "1000005022220060")]), case(pokes=[(DS + 0x100, "1000005022220060")], stop=1)]

    def test_passes(self):
        self.passes(self.CODE, self.BODY, calls=[self.ENTRY], cases=self.CASES)

    def test_refused_without_the_entry(self):
        self.refused("indirect calls", self.CODE, self.BODY, cases=self.CASES)

    def test_refused_where_there_is_no_indirect_call(self):
        self.refused("indirect calls", self.CODE, self.BODY, calls=[dict(self.ENTRY, off=START + 4)])
        self.refused("indirect calls", "cb", RETF, calls=[self.ENTRY])
        self.refused("indirect calls", self.CODE, self.BODY, calls=[self.ENTRY, dict(self.ENTRY, off=START + 1)])

    def test_refused_with_a_segment_or_a_wrong_mark(self):
        for change in ({"seg": 5}, {"indirect": 0}, {"far": 0}, {"load": 1}):
            with self.subTest(change):
                self.refused("", self.CODE, self.BODY, calls=[dict(self.ENTRY, **change)], cases=self.CASES)

    def test_near_call_through_a_pointer_is_not_supported(self):
        self.refused("near call through a pointer", "ff160001cb", RETF)     # call [100h]

    def test_wrong_target_fails(self):
        self.refused("'call', 1", self.CODE, self.BODY.replace("0x100u", "0x104u"), calls=[self.ENTRY],
                     cases=self.CASES)


class BareNearCall(Forms):
    CODE = "e80d00cb"                                               # call 50h; retf
    DECLS = "DOS16_CALL_NEAR_RET(0050)"
    BODY = "if (!call_near_0050(m, c, 0x43u)) return;\n" + RETF
    ENTRY = {"seg": 0, "off": 0x50, "far": 0, "load": 0, "args": 0, "near_true": 1}

    def run_it(self, callee="c3", code=None, **entry):
        return (code or self.CODE, self.BODY), dict(decls=self.DECLS, calls=[dict(self.ENTRY, **entry)],
                                                    around=[(0x50, callee)], cases=[case(), case(stop=1)])

    def test_passes(self):
        args, keys = self.run_it()
        self.passes(*args, **keys)

    def test_refused_when_the_callee_returns_far_or_other_bytes(self):
        for callee in ("cb", "c20200", "7401c3cb"):
            with self.subTest(callee):
                args, keys = self.run_it(callee)
                self.refused("does not end in RET", *args, **keys)

    def test_refused_after_push_cs(self):
        args, keys = self.run_it(code="0ee80c00cb")
        self.refused("after PUSH CS", *args, **keys)

    def test_refused_on_a_far_entry_or_a_wrong_mark(self):
        for change in ({"far": 1}, {"near_true": 2}):
            with self.subTest(change):
                args, keys = self.run_it(**change)
                self.refused("near_true is for a near call", *args, **keys)

    def test_without_the_mark_the_stack_differs(self):
        self.refused("", self.CODE, self.BODY, decls=self.DECLS,       # the stub pops a CS that was not pushed
                     calls=[{k: v for k, v in self.ENTRY.items() if k != "near_true"}], around=[(0x50, "c3")])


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

    def test_refused_when_the_table_is_not_in_the_bytes(self):
        self.refused("table in the bytes differs", self.CODE, self.BODY,
                     **self.run_it(jtabs=[[0x44, 0x20, 2, [0x4B, 0x48]]]))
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


class DeadBytes(Forms):
    # push bp; mov bp,sp; jmp +2; inc ax; inc ax; pop bp; retf
    CODE = "5589e5eb0240405dcb"
    BODY = "push16(m, c, c->bp); c->bp = c->sp; c->bp = pop16(m, c);\n" + RETF
    DEAD = [[0x45, 0x47]]

    def test_passes(self):
        self.passes(self.CODE, self.BODY, dead=self.DEAD)

    def test_not_without_the_key(self):
        self.refused("not reached", self.CODE, self.BODY)

    def test_refused_unless_exactly_the_unreached_bytes(self):
        for dead in ([[0x45, 0x46]], [[0x45, 0x47], [0x47, 0x48]], []):
            with self.subTest(dead):
                self.refused("exactly the declared", self.CODE, self.BODY, dead=dead)
        self.refused("exactly the declared", "cb", RETF, dead=self.DEAD)

    def test_refused_when_something_else_leads_there(self):
        self.refused("overlay stub enters", self.CODE, self.BODY, dead=self.DEAD, stubs=(START, 0x45))
        self.refused("leads into it", self.CODE, self.BODY, dead=self.DEAD,           # a neighbour jumps in
                     around=[(0x60, "5589e5ebe05dcb")], stubs=(START, 0x60))

    def test_refused_when_a_call_of_the_routine_enters_it(self):
        self.refused("a call enters", "5589e5eb0240400ee8f9ff5dcb", self.BODY, dead=self.DEAD,
                     calls=[{"seg": 0, "off": 0x45, "far": 0, "load": 0, "args": 0}])

    def test_refused_without_the_plain_epilogue(self):
        self.refused("follows pop bp", "eb02404050cb", RETF, dead=[[0x42, 0x44]])      # push ax; retf

    def test_refused_in_a_resident_routine(self):
        self.refused("no dead bytes in a resident", self.CODE, self.BODY, dead=self.DEAD, resident=True)


class InstructionLimit(Forms):
    CODE = "b9e02e90e2fdcb"                                 # mov cx,12000; nop; loop; retf
    BODY = "c->cx = 0u;\n" + RETF
    KEYS = {"instruction_limit": 30000, "instruction_limit_reason": "A test loop."}

    def test_passes(self):
        self.passes(self.CODE, self.BODY, **self.KEYS)

    def test_not_without_the_key(self):
        self.refused("", self.CODE, self.BODY)

    def test_the_limit_still_stops_a_case(self):
        self.refused("", self.CODE, self.BODY, **dict(self.KEYS, instruction_limit=21000))

    def test_refused_without_a_reason_or_without_a_number(self):
        for keys in ({"instruction_limit": 30000}, dict(self.KEYS, instruction_limit_reason=" "),
                     {"instruction_limit_reason": "A test."}, dict(self.KEYS, instruction_limit="30000"),
                     dict(self.KEYS, instruction_limit=20000), dict(self.KEYS, instruction_limit=True)):
            with self.subTest(keys):
                self.refused("instruction_limit", self.CODE, self.BODY, **keys)

    def test_refused_when_no_case_needs_it(self):
        self.refused("not called for", "cb", RETF, **self.KEYS)


class UnitHeader(unittest.TestCase):
    """program() takes the header from the expanded START.EXE only for a unit that find_units does not list."""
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

    def test_unlisted_unit_needs_the_key(self):
        self.assertEqual(self.program([], unit_header="resident")[1], [2])
        with self.assertRaisesRegex(AssertionError, "does not list the unit"):
            self.program([])

    def test_key_refused_for_a_listed_unit_or_another_value(self):
        for listed, value in (([self.UNIT], "resident"), ([], "packed")):
            with self.subTest(value), self.assertRaisesRegex(AssertionError, "not called for"):
                self.program(listed, unit_header=value)


if __name__ == "__main__":
    unittest.main()
