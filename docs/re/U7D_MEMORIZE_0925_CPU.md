# U7D +0925 spell memorization

Census row 450, `OVL_007D_0925`, is modeled by
`pr_u7d_memorize_0925_cpu` in
`src/recovered/overlay_u7d_memorize_0925_cpu.c`. The two rest-party
walkers call this private entry through `PUSH CS` / `CALL` at
+0B76/+0B77 and +0C2C/+0C2D, returning to +0B7A and +0C30.
The 182-byte body has 68 instruction starts and ends with `RETF 8`
at +09D8. The 12 bytes from +09DB are data for the next routine.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U7D [0925h,09DBh), GAME.OVR [246F1h,247A7h) | `44f62c0693464251f040c5b74169421776d3e7f12acbec712ec99492ecee48c4` |

The caller scans member slots +17h..+2Bh for the pending bit.
With a zero live far flag it clears that bit, redraws rest time,
announces the spell using the reread spell byte, and writes one
through the reread flag pointer. With a nonzero flag it looks up
the masked spell ID at DS:[31FBh + 16*id]. Zero metadata continues
the scan. A nonzero result exits at the next loop test if the
index is still in range. AL returns the local result separately
from the in/out flag.

The flat A20-off profile composes raw +0B0B StrLoad. Rest redraw
(+05F0) and the announcement via 0096:0048 use synthetic host
frames. Code and literals are immutable and reached stack frames
do not wrap. A slot budget stops at +0945 after the exit tests.
Native rest-menu activation, display effects and EGA remain unverified.

The Unicorn replay matched CPU, flags, full RAM and 40 synthetic
host frames in 28 cases across all 68 caller starts. The original
side executed StrLoad 19 times. Cases cover all 21 slots, pending
and lookup edges, live flag and index aliases, member/frame changes,
host stops and transfers, and slot budget stops. The existing
raw string regression passed 24 checks.
