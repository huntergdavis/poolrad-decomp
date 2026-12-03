# Unit 0x38 +0x1399 slot 57 handler

`OVL_0038_1399` is translated by `pr_u38_handler_1399_cpu` in
[src/recovered/overlay_u38_handler_1399_cpu.c](../../src/recovered/overlay_u38_handler_1399_cpu.c).
U9E dispatcher slot 57 points to stub `0041:010B`.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x1399, 0x1452) | File offset 65524, 185 bytes, SHA-256 `5da4af9ab0211795d009df4e81fac0eaa104db6cf4d1d6028998aea3927900c6` |

The gate at DS:[681F] can return immediately. The open path uses
StrLoad on the Pascal literal at CS:[1382] and calls resident
`16EC` with the copied string. It subtracts two from record byte
`+15h` with a floor of three, then checks the other record's byte
`+3` high nibble. Values above one decrement that byte by `10h`
and call U38 `+001F`. Otherwise the routine copies CS:[138A] with
StrLoad and calls U38 `+0058`. All returning paths use `RETF 0Ah`.

The C model composes the existing raw StrLoad and gated append.
It passes the original call frames for resident `16EC` and U38
`+0058` to the host. Flat A20-off RAM, immutable relocated code
and the loaded literals are required. Callee stops and changed
returns preserve the reached state.

Seven original-byte comparisons with real StrLoad and identical
callee doubles matched full CPU state, RAM, and ordered call
entries. They include a host change of the record pointer before
the field read. The existing gate regression passed 3,082 checks.
Live route reachability remains unverified.
