# Unit 0x38 +0x1685 slot 66 handler

`OVL_0038_1685` is translated by `pr_u38_handler_1685_cpu` in
[src/recovered/overlay_u38_handler_165d_cpu.c](../../src/recovered/overlay_u38_handler_165d_cpu.c).
U9E dispatcher slot 66 at DS:[6930] points to stub `0041:012E`,
U38 public entry 54.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x1685, 0x1699) | File offset 66272, 20 bytes, SHA-256 `66dbd47a40a5cdc77021f2de5eecd24aaaaba684cd3317bbe07be448ef1df9a9` |

This body occurs once in the image. It forwards the record pointer
from SS:[BP+0Ch/+0Eh], sets AL to two while preserving AH and FLAGS,
and calls `+1545` with return IP `1695`. After the callee's
`RETF 6`, the wrapper restores BP and executes `RETF 0Ah`.

The historical registry leaves ownership unresolved. This separate
game dispatch entry passes a distinct selector. The selector
reaches U9E `+0D63` via `+1545` and contributes to the ordinary
roll adjustment as described in
[the selector-zero evidence](U38_HANDLER_165D_CPU.md).
The independently dispatched `+165D` and `+1671` entries pass
zero and four.

The existing module covers flat A20-off RAM and retains its census
classification. The host supplies `+1545` effects and return. Live
reachability and full callee effects remain unverified.

The same original-byte comparison passed three cases for each
of the three entries, matching CPU, full RAM and the original
call frame. Missing-callee and changed-return checks also passed
for all three entries.
