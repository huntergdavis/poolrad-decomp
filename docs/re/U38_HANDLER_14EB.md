# U38 routine: readable handler at +0x14EB

`pr_u38_handler_14eb` is a hand-written translation of all 68 reachable bytes /
29 instructions at U38 `[14EB,152F)`, file `[10146,1018A)`. SHA-256:
`b6404c1e62e4f5d7665d68e50005e0603f31c5aaafa1d7dd96ac1848ee56323d`.
No identity or credit is claimed.

The model pushes the record pointer `[bp+0C/bp+0E]`, constant `3Eh`, the byte at
`es:[di+3]` from the far pointer at `[bp+8/bp+0A]`, and constant `3Ch`, then
enters the same-segment far-return routine `001F` via the original `push cs;
call` frame. If `001F` returns `AL==0`, the routine exits. Otherwise it calls
`00B0:0089` with `[bp+0C/bp+0E]` and two `01h` bytes; if that returns `AL==0` it
exits, else it calls `00BA:234A` with `[bp+0C/bp+0E]`. Every normal path returns
with `RETF 0Ah`.

The three call targets (`001F`, `0089`, `234A`) remain host boundaries. The host
supplies callee effects and complete far returns; the model checks returned
CS:IP and reports abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers three
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 14eb` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **72/72 cases** across three routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
