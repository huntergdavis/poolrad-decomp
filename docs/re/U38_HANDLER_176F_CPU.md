# U38 +0x176F slot 75 handler

`pr_u38_handler_176f_cpu` in `src/recovered/overlay_u38_handler_176f_cpu.c`
models U38 public entry 61. U9E dispatch slot 75 at DS:[6954]
maps through stub `0041:0151`. The game-evidenced registry row
identifies a distinct callable, and the preceding +0x1730 model
ends at +0x175E.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x176F,0x18B5), file offset 66506 | `b9b32f3b481005292fc0aab2a23f5b2034f078eea8fae5127b5c5479b43f2720` |

The 326-byte body occurs once in GAME.OVR. It records a target
from the item-indexed table at DS:[65B9]. The ordinary path enters
U9E item removal and can mark the caller record's sidecar. The
marked-record path loads the Pascal literal at CS:[175E], displays
it, rolls, runs the effect and resets the target. It then subtracts
the rolled charge or enters item removal. The wrapper returns with
RETF 0Ah. Eight far calls read their relocated segment words from RAM.

The model composes raw SYSTEM StrLoad and resident +0x2637 target reset.
The host receives the live frames for U9E stubs :002A, :004D and :007F,
and resident +0x16EC. Refusal or changed continuation preserves reached
state. The profile uses flat 1 MiB A20-off RAM, contiguous LES reads,
immutable loaded code and literal, nonwrapping return frames, and the
resident leaf's stack bounds. Device effects and live gameplay
reachability remain unverified.

Fourteen Unicorn comparisons against the original caller and both
composed original callees matched CPU, full RAM, and ordered host frames.
The fixtures reached 114/114 caller instruction starts and exercised live
retargeting, the A20 seam, a missing hook, a late refusal, and a changed
return. External targets used synthetic effects.
