# U38 routine: readable handler at +0x0BCF

`pr_u38_handler_0bcf` is a hand-written translation of all 55 reachable bytes /
22 instructions at U38 `[0BCF,0C06)`, file `[0F82A,0F861)`. SHA-256:
`9f1ec667c9bd2c225500980e91f7ea7112afcd9858ac407b2433fbd8c23dec4a`.
No identity or credit is claimed.

The model pushes the caller frame args `[bp+6]` (byte, zero-extended), `[bp+8]`,
`[bp+0A]`, `[bp+0C]`, and `[bp+0E]` and calls `00B0:0025` twice: first with
`AL=0x2B`, then with `AL=0x2C`. Both calls use the same six-word argument
layout. The routine then returns with `RETF 0Ah`.

The far target (`0025`) remains a host boundary. The host supplies callee
effects and the complete far return; the model checks returned CS:IP and reports
abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers the
two-call route, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 0bcf` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **24/24 cases** across three stack layouts and eight seed variants per layout. Loaded far-call segment
words are relocated in both models. No callee body, native game capture, live
gameplay integration, or end-to-end native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
