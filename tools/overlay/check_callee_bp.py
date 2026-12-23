#!/usr/bin/env python3
"""Do the outside routines of the readable C come back with the caller's BP?

    check_callee_bp.py [--list]

The C computes frame addresses once and uses them after outside calls; dos16_enter stops with PR_DOS16_TRANSFER
if BP changed. This script shows from GAME.OVR and START.EXE that the original's routines keep BP. It starts with every
outside routine named in tests/recovered/dos16_cases and every routine that an installer stores in a handler table,
and follows their own direct calls to the end, because a frame is restored only if the nested routines keep BP too.
Each must be one of these:
  frame     starts with PUSH BP / MOV BP,SP, writes BP nowhere else, and has POP BP right before every RET
  no write  no instruction writes BP
  named     read by hand and listed in NAMED with the reason
Anything else, any stub that leads to no known routine and any indirect call that is not in INDIRECT is a failure (exit status 1)."""
import collections
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
from review_facts import DOS, Game            # noqa: E402
from resident_loader_map import unpack        # noqa: E402

HALT = "; its error exit jumps to 0AF8:00E2, the run-time error, which does not come back"
RTL = "pushes BP after setting a register and pops it right before RETF"
# Read by hand, with the reason why BP comes back. All are resident library code of the compiler or its CRT unit.
NAMED = {
    ("RES", 0x0AF8, 0x023F): "GetMem: PUSH BP first, POP BP at +0248h before the JB, RETF 2" + HALT,
    ("RES", 0x0AF8, 0x0254): "FreeMem: PUSH BP first, POP BP at +0262h before the JB, RETF 6" + HALT,
    ("RES", 0x0AF8, 0x0567): RTL + " (+0574h, +05B9h)",
    ("RES", 0x0AF8, 0x056C): RTL + " (+0574h, +05B9h)",
    ("RES", 0x0AF8, 0x05C1): RTL + " (+05C3h, +05F9h)",
    ("RES", 0x0AF8, 0x0A04): RTL + " (+0A06h, +0A3Bh); its other pushes ES and DI are popped at +0A35h",
    ("RES", 0x0AF8, 0x0A76): "long division: PUSH BP first, then uses BP as a counter, POP BP at +0ADBh before RETF, every PUSHF has its POPF" + HALT,
    ("RES", 0x0AF8, 0x0F33): "real multiplication: PUSH BP, PUSH DX, uses BP as a mantissa word; the six pushes at +0F89h are dropped by ADD SP,0Ch; POP CX, POP BP at +1005h, RET",
    ("RES", 0x0AF8, 0x1038): "real division: PUSH BP, PUSH DX, uses BP as a mantissa word; two PUSH DX at +1084h, POP BX and DX at +1094h; POP CX, POP BP, RET",
    ("RES", 0x0AF8, 0x1410): RTL + " (+141Fh, +1471h); PUSH AX, DX and DS are popped again on each path",
    ("RES", 0x0AF8, 0x1419): RTL + " (+141Fh, +1471h); PUSH AX, DX and DS are popped again on each path",
    ("RES", 0x0AF8, 0x14FB): RTL + " (+1507h, +155Fh); PUSH DS and CX are popped again at +152Bh",
    ("RES", 0x0AF8, 0x1502): RTL + " (+1507h, +155Fh); PUSH DS and CX are popped again at +152Bh",
    ("RES", 0x0A32, 0x000B): "Intr: PUSH BP, PUSH DS first; loads BP for the interrupt, which comes back to +0045h; POP DS, POP BP at +0067h, RETF 6",
    ("RES", 0x0A40, 0x04F8): "jumps to +060Bh: PUSH SI, DI, BP, ES, INT 10h, POP ES, BP, DI, SI, RET",
    ("RES", 0x0A40, 0x04FF): "jumps to +060Bh: PUSH SI, DI, BP, ES, INT 10h, POP ES, BP, DI, SI, RET",
    ("RES", 0x0A40, 0x060B): "PUSH SI, DI, BP, ES, INT 10h, POP ES, BP, DI, SI, RET",
}
# Indirect calls, and where they go.
INDIRECT = {
    ("OVL", 0x86, 0x0C20): "spell handlers, table DS:6B84h: all stored routines are checked here",
    ("OVL", 0x86, 0x30D9): "spell handler 0, table DS:6B84h: all stored routines are checked here",
    ("OVL", 0x9E, 0x0000): "effect handlers, table DS:6828h: all stored routines are checked here",
    ("RES", 0x0AF8, 0x02B8): "heap search inside GetMem and FreeMem, which take BP from the stack",
    ("RES", 0x0AF8, 0x0308): "HeapError function inside GetMem, which takes BP from the stack",
    ("RES", 0x0AF8, 0x05FD): "driver function of a text file; its callers take BP from the stack",
    ("RES", 0x0AF8, 0x07DC): "driver function of a text file; its callers take BP from the stack",
    ("RES", 0x0AF8, 0x07EB): "driver function of a text file; its callers take BP from the stack",
    ("RES", 0x0AF8, 0x087B): "driver function of a text file; its callers take BP from the stack",
}


class Walk:
    def __init__(self):
        self.game = Game()
        self.resident = bytes(unpack((DOS / "START.EXE").read_bytes())[0])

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
            while at not in seen:
                i = next(self.game.md.disasm(code[at:at + 16], at), None) if 0 <= at < len(code) else None
                if i is None:
                    raise ValueError("cannot decode +%04Xh" % at)
                seen[at] = i
                m = i.mnemonic
                if m in ("jmp", "loop", "loope", "loopne") or m[0] == "j":
                    if i.operands and i.operands[0].type == 2:
                        todo.append(i.operands[0].imm & 0xFFFF)
                if m.startswith("ret") or m in ("jmp", "ljmp", "iret", "iretw"):
                    break
                at += i.size
        return seen

    def calls(self, k, ins):
        for at, i in ins.items():
            if i.mnemonic == "call" and i.operands[0].type == 2:
                yield (k[0], k[1], i.operands[0].imm & 0xFFFF), at
            elif i.mnemonic == "lcall" and len(i.operands) == 2:
                yield self.place(*(o.imm & 0xFFFF for o in i.operands)), at
            elif i.mnemonic in ("call", "lcall"):
                yield "indirect", at


def writes_bp(i):
    return any(i.reg_name(r) == "bp" for r in i.regs_access()[1])


def verdict(ins, start):
    w = {at for at, i in ins.items() if writes_bp(i)}
    if not w:
        return "no write"
    order = sorted(ins)
    follow = {at: at + ins[at].size for at in order}
    first = ins[start]
    second = ins.get(follow[start])
    rets = [at for at in order if ins[at].mnemonic.startswith("ret")]
    pops = {at for at in w if ins[at].mnemonic == "pop" and ins[at].op_str == "bp"}
    framed = first.mnemonic == "push" and first.op_str == "bp" and second is not None and (second.mnemonic, second.op_str) == ("mov", "bp, sp")
    if framed and w == pops | {follow[start]} and rets and all(any(follow[p] == r for p in pops) for r in rets):
        return "frame"
    return None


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
        kind[k] = "named" if k in NAMED else verdict(ins, k[2])
        if kind[k] is None:
            bad.append("%s %04X:%04X (%s): neither a frame nor free of writes to BP: %s" % (
                k + (why, "; ".join("+%04Xh %s %s" % (a, ins[a].mnemonic, ins[a].op_str) for a in sorted(ins) if writes_bp(ins[a]))[:300])))
        for target, at in walk.calls(k, ins):
            if target == "indirect":
                indirect[k] += 1
            else:
                todo.append((target, "%s %04X:%04X +%04Xh" % (k + (at,))))
    count = collections.Counter(v for v in kind.values())
    for k in indirect:
        if k not in INDIRECT:
            bad.append("%s %04X:%04X: an indirect call that is not listed" % k)
    for k in set(NAMED) - set(kind):
        bad.append("%s %04X:%04X is named but not reached" % k)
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
