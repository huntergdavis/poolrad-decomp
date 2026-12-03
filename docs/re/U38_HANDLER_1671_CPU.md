# Unit 0x38 +0x1671 slot 65 handler

`OVL_0038_1671` is translated by `pr_u38_handler_1671_cpu` in
[src/recovered/overlay_u38_handler_165d_cpu.c](../../src/recovered/overlay_u38_handler_165d_cpu.c).
U9E dispatcher slot 65 at DS:[692C] points to stub `0041:0129`,
U38 public entry 53.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x1671, 0x1685) | File offset 66252, 20 bytes, SHA-256 `3cbd0eb154892edd02b4cf639823e7aea805983fd2d8010e1d6d5ff1aedfb500` |

The body occurs once in the image. It forwards the record pointer
from SS:[BP+0Ch/+0Eh], sets AL to four without changing AH or FLAGS,
and calls `+1545` with return IP `1681`. The callee uses `RETF 6`
and the wrapper restores BP and executes `RETF 0Ah`.

The shared wrapper layout is described in
[the selector-zero entry evidence](U38_HANDLER_165D_CPU.md). The
historical registry leaves game ownership unresolved. Separate
game dispatch and the selector's effect establish the identity:
U9E `+0D63` uses the signed selector in the ordinary roll
adjustment. The independently dispatched entries `+165D` and
`+1685` pass zero and two, respectively.

The C entry uses the existing flat RAM module, which already has
an aperture classification. It applies the shared frame handling
and leaves `+1545` to the host. Full callee effects and live game
reachability remain unverified.

Three original-byte comparisons per entry matched CPU state, full
RAM, and ordered call frames with identical callee doubles. Both
entries also passed missing-callee and changed-return checks.
