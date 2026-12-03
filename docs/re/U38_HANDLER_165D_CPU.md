# Unit 0x38 +0x165D slot 64 handler

`OVL_0038_165D` is translated by `pr_u38_handler_165d_cpu` in
[src/recovered/overlay_u38_handler_165d_cpu.c](../../src/recovered/overlay_u38_handler_165d_cpu.c).
U9E dispatcher slot 64 at DS:[6928] points to stub `0041:0124`,
U38 public entry 52.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x38 [0x165D, 0x1671) | File offset 66232, 20 bytes, SHA-256 `f29cc85f13099243c3b83f9d6b94e5c0108781948563447c7f47fad593f79d26` |

The body occurs once in the image. It forwards the record at
SS:[BP+0Ch/+0Eh], sets AL to zero while preserving AH and FLAGS,
and calls `+1545` with a CS-pushed near call. The callee consumes
three words with `RETF 6`. The wrapper restores BP and returns
with `RETF 0Ah`.

The independently dispatched siblings `+1671` and `+1685` pass
selectors 4 and 2. The `+1545` callee forwards the selector to U9E
`+0D63` via `00B0:0043`, where the ordinary roll path adds it as
a signed byte before the character-record threshold comparison.
That makes the zero-selector entry a distinct game case.

The model supplies the original call frame on flat A20-off RAM.
The host supplies `+1545` effects and the callee return. A missing
callee or changed return preserves the reached CPU and RAM. Three
original-byte comparisons with the same callee double matched CPU,
the call frame and full RAM. Missing-callee and changed-return
checks passed. Live effects and route reachability remain unverified.
