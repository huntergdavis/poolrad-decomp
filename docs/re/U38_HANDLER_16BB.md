# U38 routine: readable handler at +0x16BB

`pr_u38_handler_16bb` is a hand-written translation of all 43 reachable bytes /
17 instructions at U38 `[16BB,16E6)`, file `[10316,10341)`. SHA-256:
`f836a42074f5f95a66aa729cf7af148d7c3d3301bd1bafec98d8ede8680fc54d`.
No identity or credit is claimed.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h` then
`+0Ah`, and compares byte `+2Eh` to `2`. If the byte is not `2`, it calls the
same-segment far-return routine `15EB` via the original `push cs; call` frame
with `[bp+0C/bp+0E]`, constant `003Fh`, and byte `0`. Every normal path returns
with `RETF 0Ah`.

The `15EB` call target remains a host boundary. The host supplies callee effects
and the complete far return; the model checks returned CS:IP and reports abort
or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 16bb` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
