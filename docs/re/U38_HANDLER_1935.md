# U38 routine: readable handler at +0x1935

`pr_u38_handler_1935` is a hand-written translation of all 164 reachable bytes /
64 instructions at U38 `[1935,19D9)`, file `[10590,10634)`. SHA-256:
`01c6fde8e8da168ee961fd17f877bb89be4e113ba404061d475825361fa90de0`.
No identity or credit is claimed.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h`, copies the
far pointer at `+0Ah/+0Ch` into `DS:6826h/6828h`, and compares byte
`+10h` of that target to `13h`. If the byte is `>= 13h`, it returns
immediately. Otherwise it calls `03E0:006Bh` and then `00B0:0052h` twice, pushes
`00B0:0025h`, then loads a string via `0AF8:0B0Bh` and displays it via
`00BA:16ECh` before returning. The routine uses a 0Eh-byte local frame and every
normal path returns with `RETF 0Ah`.

The far targets (`006B`, `0052`, `0025`, `0B0B`, `16EC`) remain host
boundaries. The host supplies callee effects and complete far returns; the
model checks returned CS:IP and reports abort or unexpected transfer without
rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 1935` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
