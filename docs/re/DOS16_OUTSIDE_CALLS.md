# Outside calls of the readable C on dos16.h

An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER`. This holds for every routine written on `src/recovered/dos16.h`, the credited ones included.

- **Why it matters:** the original uses BP live, while the C computes frame addresses such as BP-5 once and uses them after outside calls. If a called routine came back with another BP, the two would differ.
- **Why it holds:** `tools/overlay/check_callee_bp.py` checks the original's routines. It starts with every outside routine in the committed case files and every routine in the handler tables, and follows their direct calls to the end: 831 routines. 745 have the compiler's frame (`PUSH BP`, `MOV BP,SP`, and `POP BP` right before every return), 69 never write BP, and 17 library routines are named in the script, each with the reason found by reading it. Any other routine, a stub that leads nowhere or an unlisted indirect call is a failure. It shows this for the code, not for a run of the game; interrupts are taken to keep BP.
- **What enforces it:** `dos16_enter` compares BP after each outside call, as it compares CS:IP. The C test covers it for every outside call of every routine.

The VP accepted this on 2026-12-23, after a review showed that the C relied on it without saying so.

## Stubs that hold a shifted start

Five overlay stubs hold the routine's start plus 800h ([OVERLAY_FUNCTION_LEDGER.md](OVERLAY_FUNCTION_LEDGER.md)). One of them, `0035:0025`, is called by `OVL_001C_179B` at +1827h and leads to `OVL_002F_007A`, which ends in a plain `RETF`. The case file of `OVL_001C_179B` had 4 argument bytes for it; it now has 0. The C did not change.
