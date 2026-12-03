# Unit 0x38 +0x1168 slot 44 handler

`OVL_0038_1168` is translated by `pr_u38_handler_1168_cpu` in
[src/recovered/overlay_u38_handler_1168_cpu.c](../../src/recovered/overlay_u38_handler_1168_cpu.c).
The U9E dispatcher indexes stub `0041:00DE` at slot 44. This body
begins at the end of the separate `+10DE` model.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x1168, 0x11F9) | File offset 64963, 145 bytes, SHA-256 `54bd66c5f8d3d495d5b87793566113472a5471908b4783b6cce79fbcfd7bdd0b` |

The caller passes the record, key `2Ch`, the other record's byte
`+3`, and payload `000Ah` to the existing raw U38 `+001F` gated
append. A zero result returns. With a nonzero result and record byte
`+11Bh > 1`, it clears DS:[6819], calls U9E `+1344` through stub
`00B0:007F`, and invokes resident `0767` unless the current
DS:[49F3] is 5. Otherwise it uses raw resident `2199` to look up
key `1Fh` and appends a missing key through the raw U9E `+0E52`
model. The epilogue restores BP and returns with `RETF 0Ah`.

The host supplies effects and return states for `1344` and
`0767`. The raw callees share flat A20-off RAM. The checked loaded
`0052` stub, callee stops, and changed returns retain the state at
the boundary. End-to-end live game reachability is unverified.

The [focused oracle](../../tests/recovered/test_overlay_u38_handler_1168_cpu.c)
passed five return routes and two stops with the three existing raw
callees. Five local original-byte comparisons with identical callee
doubles matched the full CPU, RAM, and ordered call entries, including
a host update to DS before the mode and party-pointer reads.
