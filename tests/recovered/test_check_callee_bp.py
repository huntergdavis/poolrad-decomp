#!/usr/bin/env python3
"""Small routines that lose BP must not get past tools/overlay/check_callee_bp.py; harmless ones must. Needs no game files."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
import check_callee_bp as C          # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_16      # noqa: E402

ENTER, LEAVE = "55 89e5", "89ec 5d cb"        # PUSH BP; MOV BP,SP ... MOV SP,BP; POP BP; RETF
CASES = (                                     # code, bytes that a near CALL removes, whether BP comes back
    ("frame", ENTER + "83ec10" + LEAVE, 0, True),
    ("frame without MOV SP,BP", ENTER + "8b4606 5d cb", 0, True),
    ("no write to BP", "31c0 cb", 0, True),
    ("BP as a work register", "55 89d5 01ed 5d cb", 0, True),
    ("arguments removed by the callee", "55 50 e80000 5d cb", 2, True),
    ("another register popped into BP", ENTER + "50 5d cb", 0, False),
    ("a jump past POP BP", ENTER + "7401 5d cb", 0, False),
    ("saved BP overwritten at [BP]", ENTER + "895e00 5d cb", 0, False),
    ("its high byte overwritten", ENTER + "c6460100" + LEAVE, 0, False),
    ("BP changed after the frame", ENTER + "89ec 5d 45 cb", 0, False),
    ("arguments left on the stack", "55 50 e80000 5d cb", 0, False),
    ("SP not back", "50 cb", 0, False),
    ("POPA", "61 cb", 0, False),
    ("32-bit push, 16-bit pop", "55 6650 58 5d cb", 0, False),
    ("another stack segment", "55 89d0 8ed0 5d cb", 0, False),
    ("POP SS", "55 17 5d cb", 0, False),
    ("EBP exchanged", "6695 cb", 0, False),
    ("store into the caller's frame", ENTER + "894604 5d c3", 0, False),
    ("store into the return address", ENTER + "894602 5d cb", 0, False),
    ("store at [BP] without a frame of its own", "894600 c3", 0, False),
    ("store at [BP+2] without a frame of its own", "894602 c3", 0, False),
    ("exchange of BP with the return address", ENTER + "876e02 5d cb", 0, False),
    ("exchange of BP with the caller's frame", ENTER + "876e06 5d cb", 0, False),
    ("POP into the saved BP", ENTER + "50 8f4600 5d cb", 0, False),
    ("return address replaced", "58 53 c3", 0, False),
    ("return address taken off through a copy of SP", "89e1 55 89e5 89cc 5a 52 89ec 5d cb", 0, False),
    ("floating-point store into the return address", ENTER + "d95e02 5d cb", 0, False),
    ("store into its own argument", ENTER + "894606 5d ca0200", 0, True),
    ("indirect jump", ENTER + "ffe3", 0, False),
    ("indirect call of unknown size, no frame", "55 ffd3 5d cb", 0, False),
)


def main():
    bad = 0
    for what, code, size, want in CASES:
        md = Cs(CS_ARCH_X86, CS_MODE_16)
        md.detail = True
        ins = {i.address: i for i in md.disasm(bytes.fromhex(code), 0)}
        wrong = C.paths(ins, 0, lambda i: "indirect" if i.operands[0].type != 2 else ("OVL", 0, 0), lambda k: (2, size))
        bad += (wrong is None) != want
        print("%-4s %-42s %s" % ("ok" if (wrong is None) == want else "MISS", what, wrong or "BP comes back"))
    print("%d wrong" % bad)
    return int(bad != 0)


if __name__ == "__main__":
    sys.exit(main())
