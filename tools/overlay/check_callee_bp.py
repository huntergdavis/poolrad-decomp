#!/usr/bin/env python3
"""Do the outside routines of the readable C come back with the caller's BP?

    check_callee_bp.py [--list]

The C computes frame addresses once and uses them after outside calls; dos16_enter stops with PR_DOS16_TRANSFER
if BP changed. This script checks the original's routines in GAME.OVR and START.EXE. It starts with every outside
routine named in tests/recovered/dos16_cases and every routine that an installer stores in a handler table, and follows
their direct calls to the end.
For each it runs every path with a symbolic SP, BP and stack: what is pushed where, whether a slot still holds the
caller's BP, and how many bytes each called routine removes. On every path to a return, BP must be the caller's BP and
SP must point at the return address. A routine that fails, or that the analysis cannot follow, must be in NAMED: read
by hand, with the reason. Indirect calls must be in INDIRECT, with where they go. Anything else is a failure (exit 1).
Instructions that the analysis does not model are refused, not skipped: 32-bit operands or addresses, writes to SS,
floating point, PUSHA, POPA, ENTER, LEAVE, and any change of SP after which SP is not known. A store at a fixed BP offset may not touch the return address
or anything above the routine's own arguments, that is, the frame of its caller, and is refused altogether while BP is
not the routine's own frame.
What it takes for granted:
  - Capstone names every operand and register that an instruction writes;
  - a called routine keeps BP and removes what its own returns say (it is checked itself, unless it is NAMED);
  - an indirect call keeps BP and removes the bytes that INDIRECT says; the handler tables hold only the routines that
    the installers store;
  - no store through a computed address hits the slot that holds the caller's BP; stores at a fixed BP offset are followed;
  - interrupts keep BP and SS:SP; INT 23h (Ctrl-Break) and the library's end of the program do not come back."""
import collections
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
from review_facts import DOS, Game            # noqa: E402
from resident_loader_map import unpack        # noqa: E402

# Who comes here never goes back to the caller: the library's end of the program, with or without a run-time error.
HALT = {("RES", 0x0AF8): {0x00DF, 0x00E2, 0x00E6, 0x00E9}}
BREAK = ("int", "0x23")        # Ctrl-Break: DOS ends the program
# Read by hand, with the reason why BP comes back.
# What a routine removes when its RET instructions do not say it.
SIZES = {("RES", 0x0A32, 0x000B): (4, 6)}
NAMED = {
    ("RES", 0x0AF8, 0x1038): "real division: PUSH BP, PUSH DX, then BP is a mantissa word; the loop pushes DX exactly twice, counted by AL = 2 "
                             "(+1080h DEC AL, +1082h JS); POP BX, DX, CX, BP at +1094h, RET",
    ("RES", 0x0A32, 0x000B): "Intr: PUSH BP, PUSH DS; builds the stack for the interrupt and enters it with RETF at +0044h; it comes back to "
                             "+0045h, stores the registers, POP DS at +0067h, POP BP at +0068h, RETF 6",
}
# Routines with indirect calls: bytes that the called routine removes, and where the call goes.
INDIRECT = {
    ("OVL", 0x86, 0x0C20): ({0x0D70: 8, 0x0EBD: 0}, "table DS:6B84h: spell handler 0 with 8 argument bytes, the others with none"),
    ("OVL", 0x86, 0x30D9): ({0x313F: 8}, "spell handler 0, table DS:6B84h, with 8 argument bytes"),
    ("OVL", 0x9E, 0x0000): (10, "effect handlers, table DS:6828h"),
    ("RES", 0x0AF8, 0x02B8): (0, "near call of a comparison inside the heap code, address in BX"),
    ("RES", 0x0AF8, 0x0308): (2, "HeapError function, DS:4414h"),
    ("RES", 0x0AF8, 0x05FD): (4, "driver function of a text file"),
    ("RES", 0x0AF8, 0x07DC): (4, "driver function of a text file"),
    ("RES", 0x0AF8, 0x07EB): (4, "driver function of a text file"),
    ("RES", 0x0AF8, 0x087B): (4, "driver function of a text file"),
}


class Walk:
    def __init__(self):
        self.game = Game()
        self.resident = bytes(unpack((DOS / "START.EXE").read_bytes())[0])
        self.sizes = {}

    def place(self, seg, off, unit=None):
        """seg:off as in the file -> ("OVL", unit, start) or ("RES", segment, start); seg 0 is a near call in the unit."""
        if not seg:
            return "OVL", unit, off
        if seg in self.game.segments:
            found = self.game.target(seg, off)
            if not found:
                return None
            return ("OVL",) + found
        return ("RES", seg, off) if seg * 16 + off < len(self.resident) else None

    def body(self, k):
        """Instructions reached from the start without entering calls."""
        kind, where, start = k
        code = self.game.code[where] if kind == "OVL" else self.resident[where * 16:where * 16 + 0x10000]
        seen, todo = {}, [start]
        while todo:
            at = todo.pop()
            while at not in seen and at not in HALT.get(k[:2], ()):
                i = next(self.game.md.disasm(code[at:at + 16], at), None) if 0 <= at < len(code) else None
                if i is None:
                    raise ValueError("cannot decode +%04Xh" % at)
                seen[at] = i
                m = i.mnemonic
                if m in ("jmp", "loop", "loope", "loopne") or m[0] == "j":
                    if i.operands and i.operands[0].type == 2:
                        todo.append(i.operands[0].imm & 0xFFFF)
                if m.startswith("ret") or m in ("jmp", "ljmp", "iret", "iretw") or (m, i.op_str) == BREAK:
                    break
                at += i.size
        return seen

    def target_of(self, k, i):
        if i.mnemonic == "call" and i.operands[0].type == 2:
            return k[0], k[1], i.operands[0].imm & 0xFFFF
        if i.mnemonic == "lcall" and len(i.operands) == 2:
            return self.place(*(o.imm & 0xFFFF for o in i.operands))
        return "indirect"

    def removes(self, k):
        if k not in self.sizes:
            self.sizes[k] = SIZES.get(k) or (removed(self.body(k)) if k else None)
        return self.sizes[k]

    def calls(self, k, ins):
        for at, i in ins.items():
            if i.mnemonic == "call" and i.operands[0].type == 2:
                yield (k[0], k[1], i.operands[0].imm & 0xFFFF), at
            elif i.mnemonic == "lcall" and len(i.operands) == 2:
                yield self.place(*(o.imm & 0xFFFF for o in i.operands)), at
            elif i.mnemonic in ("call", "lcall"):
                yield "indirect", at


CALLER = "caller's BP"
REFUSED = {"pusha", "pushaw", "pushal", "popa", "popaw", "popal", "enter", "leave", "iret", "iretd", "lss", "pushfd", "popfd"}
FREE = {"cmp", "test", "nop", "cld", "std", "cli", "sti", "cwde", "cdq", "cbw", "cwd", "clc", "stc", "cmc", "int", "out", "in", "sahf", "lahf"}


def removed(ins):
    """(size of the return address, argument bytes) that the returns of a routine take, or None if they differ."""
    found = {(4 if i.mnemonic == "retf" else 2, i.operands[0].imm if i.operands else 0) for i in ins.values() if i.mnemonic in ("ret", "retf")}
    return found.pop() if len(found) == 1 else None


def paths(ins, start, target_of, removes, halt=frozenset(), indirect=None, own=None, limit=4000):
    """None if every path to a return gives back the caller's BP, else what goes wrong.
    A state is (SP, BP, slots). SP counts from 0 at the entry; BP is CALLER, a number (a known address) or None;
    slots maps a known address to CALLER or None for every pushed word that is still on the stack.
    own is (size of the return address, argument bytes) of the routine itself."""
    own = own or removed(ins)
    todo, seen, returns, ends = [(start, 0, CALLER, ())], set(), 0, 0
    while todo:
        state = todo.pop()
        if state in seen:
            continue
        seen.add(state)
        if len(seen) > limit:
            return "too many states"
        at, sp, bp, slots = state
        if at in halt:
            ends += 1
            continue
        i = ins.get(at)
        if i is None:
            return "+%04Xh leaves the routine" % at
        m, ops, slots = i.mnemonic, i.operands, dict(slots)
        where = "+%04Xh %s %s" % (at, m, i.op_str)
        name = [i.reg_name(o.reg) if o.type == 1 else None for o in ops]
        if 0x66 in i.prefix or 0x67 in i.prefix or m in REFUSED or m[0] == "f" or "ss" in {i.reg_name(x) for x in i.regs_access()[1]}:
            return where + ": not modelled"
        if (m, i.op_str) == BREAK:
            ends += 1
            continue
        after = [at + i.size]
        for o in ops:                    # stores at BP plus a constant, with the BP that the instruction starts with
            if o.type != 3 or not o.access & 2 or not o.mem.base or i.reg_name(o.mem.base) != "bp" or o.mem.index:
                continue
            if o.mem.segment and i.reg_name(o.mem.segment) != "ss":
                continue
            if not isinstance(bp, int):
                return where + ": a store through a BP that is not the routine's own frame"
            low = bp + (o.mem.disp if o.mem.disp < 0x8000 else o.mem.disp - 0x10000)
            if own is None or low + o.size > 0 and low < own[0] or low + o.size > sum(own):
                return where + ": a store into the return address or the caller's frame"
            for a in list(slots):
                if low - 2 < a < low + o.size:
                    slots[a] = None
        if m in ("ret", "retf"):
            if bp != CALLER:
                return where + ": BP is not the caller's"
            if sp != 0:
                return where + ": SP is not at the return address"
            returns += 1
            continue
        if m == "jmp" or m[0] == "j" or m.startswith("loop"):
            if not ops or ops[0].type != 2:
                return where + ": an indirect jump"
            after = [ops[0].imm & 0xFFFF] + ([] if m == "jmp" else after)
        elif m in ("call", "lcall"):
            pushed, size = (2, None) if m == "call" else (4, None)
            if target_of(i) == "indirect":
                size = (pushed, indirect[at] if isinstance(indirect, dict) else indirect) if indirect is not None else None
            else:
                if target_of(i) and target_of(i)[2] in HALT.get(target_of(i)[:2], ()):
                    ends += 1
                    continue
                size = removes(target_of(i))
                if size is None:
                    return where + ": the called routine's returns differ"
            if size is None or sp is None:
                sp = None
            else:
                sp += size[0] + size[1] - pushed
                slots = {a: v for a, v in slots.items() if a >= sp}
        elif m in ("push", "pushf"):
            if sp is not None:
                sp -= 2
                slots[sp] = bp if m == "push" and name[0] == "bp" and bp == CALLER else None
        elif m in ("pop", "popf"):
            value = slots.pop(sp, None) if sp is not None else None
            if sp is not None:
                sp += 2
            if m == "pop" and name[0] == "bp":
                bp = value
            elif m == "pop" and name[0] == "sp":
                sp = None
        elif m == "mov" and name[0] == "bp":
            bp = sp if name[1] == "sp" else None
        elif m == "mov" and name[0] == "sp":
            sp = bp if name[1] == "bp" and isinstance(bp, int) else None
            slots = {a: v for a, v in slots.items() if sp is None or a >= sp}
        elif m in ("add", "sub") and name[0] == "sp":
            sp = None if sp is None or ops[1].type != 2 else sp + (ops[1].imm if m == "add" else -ops[1].imm)
            slots = {a: v for a, v in slots.items() if sp is None or a >= sp}
        else:
            written = {i.reg_name(r) for r in i.regs_access()[1]}
            if "bp" in written:
                bp = None
            if "sp" in written:
                return where + ": SP changes in a way that is not followed"
        if sp is None:
            return where + ": SP is not known after it"
        if sp > 0:
            return where + ": takes its own return address off the stack"
        todo += [(a, sp, bp, tuple(sorted(slots.items()))) for a in after]
    return None if returns or ends else "no return found"


def main(arguments):
    walk, todo, indirect = Walk(), [], collections.Counter()
    bad, kind = [], {}
    for path in sorted((ROOT / "tests/recovered/dos16_cases").glob("OVL_*.json")):
        case = json.loads(path.read_text())
        for c in case["calls"]:
            todo.append((walk.place(c["seg"] if c["far"] else 0, c["off"], case["unit"]), "%s calls %04X:%04X" % (path.stem, c["seg"], c["off"])))
    direct = len({k for k, _ in todo})
    for k, stores in walk.game.stores.items():
        name = min(stores)
        todo.append((k and ("OVL",) + k, "%s stores %s" % (name[0], name[3])))
    tables = len({k for k, _ in todo}) - direct
    while todo:
        k, why = todo.pop()
        if k in kind:
            continue
        if k is None:
            bad.append("%s: leads to no known routine" % why)
            continue
        try:
            ins = walk.body(k)
        except ValueError as e:
            kind[k] = "failed"
            bad.append("%s %04X:%04X (%s): %s" % (k + (why, e)))
            continue
        wrong = paths(ins, k[2], lambda i: walk.target_of(k, i), walk.removes, HALT.get(k[:2], frozenset()), INDIRECT.get(k, (None,))[0], walk.removes(k))
        kind[k] = "followed" if wrong is None else "named" if k in NAMED else "failed"
        if wrong and k not in NAMED:
            bad.append("%s %04X:%04X (%s): %s" % (k + (why, wrong)))
        if not wrong and k in NAMED:
            bad.append("%s %04X:%04X is named, but the analysis can follow it" % k)
        for target, at in walk.calls(k, ins):
            if target == "indirect":
                indirect[k] += 1
            else:
                todo.append((target, "%s %04X:%04X +%04Xh" % (k + (at,))))
    count = collections.Counter(v for v in kind.values())
    for k in indirect:
        if k not in INDIRECT:
            bad.append("%s %04X:%04X: an indirect call that is not listed" % k)
    if "--list" in arguments:
        for k in sorted(kind):
            print("%s %04X:%04X %s" % (k + (kind[k],)), NAMED.get(k, ""))
        for k in sorted(indirect):
            print("indirect call in %s %04X:%04X:" % k, INDIRECT.get(k, "NOT LISTED"))
    for line in bad:
        print("FAIL", line)
    print("%d outside routines in the cases, %d more in handler tables, %d with everything they call: %s; %d with indirect calls; %d failed" % (
        direct, tables, len(kind), ", ".join("%s %d" % x for x in sorted(count.items(), key=str)), len(indirect), len(bad)))
    return int(bool(bad))


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
