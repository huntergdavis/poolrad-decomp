# U38 slot 23: readable handler at +0x07E0

`pr_u38_handler_07e0` is a hand-written translation of all 312 reachable bytes /
103 instructions at U38 `[07E0,0918)`, file `[0F43B,0F573)`. SHA-256:
`e69db1e310b0ec6e71b5b97975e799e122561e24d933abd9ba02922b011f4fd4`.
The 31A2-installed handler is U9E slot 23. No identity or credit is claimed.

The model walks the record's `+C8` far-pointer chain until null or the node with
bytes `+2E=14h` and `+31=F3h`. A nonzero selector conditionally calls `1509`
with the remaining node. Selector zero with no matching node and record `+C7`
below `10h` allocates a `3Fh` record, initializes its fields, inserts and frees
it, loads a message, and calls `16EC`. Every path calls `0BB8` and returns with
`RETF 0Ah`.

The eight far targets (`023F`, `16A8`, `1509`, `15F7`, `0254`, `0B0B`, `16EC`,
`0BB8`) remain host boundaries. The host supplies effects and each complete far
return; the model checks returned CS:IP and reports abort or unexpected
transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers nine
routes (null, found, walked, selector, threshold, allocation), abort, transfer,
and argument checks. `tests/recovered/check_overlay_u38_batch1.py 07e0` executes
the original bytes in Unicorn and compares full 1 MiB RAM, all 14 CPU fields,
and ordered 12-word call frames in **216/216 cases** across nine routes, eight seed variants per (route, layout), DS/SS
alias, and stack wrap. Loaded far-call segment words are relocated in both
models. No callee body, native game capture, live gameplay integration, or
end-to-end native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
