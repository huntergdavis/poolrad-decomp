# Unit 0x38 +0x14EB slot 62 handler

`OVL_0038_14EB` is translated by `pr_u38_handler_14eb_cpu` in
[src/recovered/overlay_u38_handler_12fb_cpu.c](../../src/recovered/overlay_u38_handler_12fb_cpu.c).
U9E dispatcher slot 62 at DS:[6920] points to stub `0041:011F`,
U38 public entry 51. This body ends at its `RETF 0Ah` before the
inter-entry data beginning at `+152F`.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x14EB, 0x152F) | File offset 65862, 68 bytes, SHA-256 `b6404c1e62e4f5d7665d68e50005e0603f31c5aaafa1d7dd96ac1848ee56323d` |

The body occurs once in the image. It uses the same call and return
layout as the separately dispatched `+12FB` body, with gate key
`3Eh` and payload `003Ch` where `+12FB` passes `32h` and
`3840h`. Those two inputs give the shared `+001F` gate distinct
append effects. The new C entry uses the common control flow with
its own instruction offsets and operands.

A nonzero gate result calls U9E `+175D` through `00B0:0089`.
Another nonzero AL calls resident `00BA:234A` with the reread
record pointer. Both far callee effects are supplied by the host.
The flat RAM, loaded-code and frame contracts are shared with
`+12FB`. Live route reachability remains unverified.

The existing original-byte comparison exercised both entries in
four cases apiece with identical callee doubles. Each case matched
full CPU state, RAM, and ordered call entries, including a host
record-pointer change. The existing +001F test passed 3,082 checks.
