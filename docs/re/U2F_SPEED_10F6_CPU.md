# U2F +10F6 speed setting

Census row 137, `OVL_002F_10F6`, maps to
`pr_u2f_speed_10f6_cpu` in
`src/recovered/overlay_u2f_speed_10f6_cpu.c`.
The S path of U2F +0E45 performs PUSH CS at +0FE6 and calls
+10F6 at +0FE7. Its argument-free RETF at +122A returns to
+0FEA. The save/load code preserves DS:[49E2h], and the
[resident delay wrapper](RES_0709_DELAY_WRAPPER_0DBE.md) reads
the same byte as a game timing multiplier.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U2F [10F6h,122Bh), GAME.OVR offset 43261 | `c94e452e3322e29cb8414982c3706ed6e3686687515912abc9e5b6828041362f` |
| U2F [10AFh,10F6h), set and literals | `5ca55ba2f58f55f2a72c7d4ab0858b441e767c9af5cb9757f3e8d5844ff43557` |

The independent 309-byte body has 133 starts and 17 far
relocations. The caller composes SYSTEM set membership,
StrLoad, StrCat, and StrStore with resident +1037 byte
formatting. It displays the live speed byte, offers S below
9, F above 0, and always offers E. The 00h and E keys exit
through the original set test. An S or F returned by the
picker increments or decrements the live byte respectively,
with byte wrap even when a synthetic picker returns an
unoffered option. The budget stops at +1114 after the exit
set test reaches another menu visit.

The selector at +1207 enters the relocated U3B0 :002A
stub for +03BD. Its frame carries the title and options,
five control words and the far pointer DS:6E31h. The host
returns AL and applies RETF 16h, using the reached frame.
Missing or refusing hosts and changed returns preserve
reached state. The profile uses flat A20-off RAM, immutable
loaded code and literals, and stack-contained return pairs.
Actual selector rendering, input polling, and live
save/load and timing behavior remain outside this replay.

The 42 original-byte comparisons reached all 133 starts and
42 selector frames. CPU state including flags, full RAM and
ordered selector frames matched. The replay covered both
option bounds and injected byte wrap, a relocated caller
frame and selector segment, budget and binding stops, both
exit keys, and odd and wrapped stack profiles. Four existing
CTests for U2F +122B, SYSTEM runtime, StrLoad/StrCat, and
StrStore passed with the candidate build.
The standalone +122B audit also passed 945 original-byte
comparisons with its usual undefined-AF mask at logic exits.
