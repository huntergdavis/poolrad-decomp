# U38 slot 30: readable handler at +0x0A65

`pr_u38_handler_0a65` translates all 172 reachable bytes / 54 instructions at
U38 `[0A65,0B11)`, file `[0F6C0,0F76C)`. SHA-256:
`6e01f0bd068676f7cce373b86d65d381ae966a4049d86637537bfc9827f48886`.
The 31A2-installed handler is U9E slot 30. No identity or credit is claimed.

The model reads the record's `+108` far pointer Q. Nonzero Q byte `+2` triggers
`0B0B` and `16EC`. It then clears Q bytes `+2/+1`, calls `0BB8`, decrements
record byte `+112` by two when above `34h` or clamps it to `32h`, copies the
result to `+111`, and calls `09E3` only when the record pointer equals
`DS:5D92/5D94`. Every normal path returns with `RETF 0Ah`.

`0B0B`, `16EC`, `0BB8`, and `09E3` remain host boundaries. The host supplies
callee effects and complete returns; abort and unexpected transfer preserve
state at the boundary without rollback.

The focused C11 strict-warning ASan/UBSan test covers seven routes, abort,
transfer, and argument checks. `check_overlay_u38_batch1.py 0a65` compares full
RAM, all CPU fields, and ordered call frames against original bytes in **168/168
cases**, including both Q paths, field thresholds, active-pointer outcomes,
eight seed variants per (route, layout), DS/SS alias, and stack wrap. No callee body, native game capture, gameplay
integration, or end-to-end native parity is claimed. The harness asserts per-row bit coverage of all entry values, pointer halves and stub-returned AX, DX and FLAGS (`--bit-coverage`), with the exceptions listed in the harness.
