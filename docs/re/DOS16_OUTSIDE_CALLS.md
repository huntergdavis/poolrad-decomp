# Outside calls of the readable C on dos16.h

An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER`. This holds for every routine written on `src/recovered/dos16.h`, the credited ones included.

- **Why it matters:** the original uses BP live, while the C computes frame addresses such as BP-5 once and uses them after outside calls. If a called routine came back with another BP, the two would differ.
- **What supports it:** `tools/overlay/check_callee_bp.py` checks the original's routines. It starts with the 183 outside routines in the committed case files and 172 more in the handler tables, and follows their direct calls to the end: 822 routines. For 820 of them it runs every path with a symbolic SP, BP and stack, and every path that returns gives back the caller's BP, with SP at the return address. By reading: two, that is `Intr`, which enters the interrupt with a `RETF` and the real-number division, which pushes DX in a counted loop.
- **What it refuses:** instructions it does not model (32-bit operands, floating point, writes to SS, `PUSHA`, `POPA`, `ENTER`, `LEAVE`, a change of SP after which SP is not known), a routine that takes its own return address off the stack, and stores at a fixed BP offset that go into the return address or the caller's frame or that are made while BP is not the routine's own frame. No routine it reached has any of these.
- **What it takes for granted:** the decoder (Capstone) names every operand and register that an instruction writes. No store through a computed address, string instructions included, hits a slot that holds a caller's BP or a return address. The 9 routines with indirect calls reach only the kinds of routine that the script lists for them; those keep BP and remove exactly the bytes listed there. Interrupts keep BP and SS:SP. `INT 23h` (Ctrl-Break) and the library's end of the program do not come back. It is an analysis of the code, not of a run of the game.
- **What enforces it:** `dos16_enter` compares BP after each outside call, as it compares CS:IP. The C test covers it at each outside call that a routine makes when RAM is 0 and every callee returns AL = 1; not every call site is reached that way.

The VP accepted this on 2026-12-23, after a review showed that the C relied on it without saying so. Later reviews found routines that earlier versions of the script would have let pass; those counterexamples are in `tests/recovered/test_check_callee_bp.py`.

## Stubs that hold a shifted start

Five overlay stubs hold the routine's start plus 800h ([OVERLAY_FUNCTION_LEDGER.md](OVERLAY_FUNCTION_LEDGER.md)). One of them, `0035:0025`, is called by `OVL_001C_179B` at +1827h and leads to `OVL_002F_007A`, which ends in a plain `RETF`. The case file of `OVL_001C_179B` had 4 argument bytes for it; it now has 0. The C did not change.
