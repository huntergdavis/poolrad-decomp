# U7D +09E7 spell scribing

Census row 451, `OVL_007D_09E7`, is modeled by
`pr_u7d_scribe_09e7_cpu` in `src/recovered/overlay_u7d_scribe_09e7_cpu.c`.
The two rest-party walkers reach this private entry through
`PUSH CS` / `CALL` at +0B5E/+0B5F and +0C14/+0C15. They resume at
+0B62 and +0C18. The 291 executable bytes have 103 instruction starts
and end with `RETF 8` at +0B07.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U7D [09E7h,0B0Ah), GAME.OVR [247B3h,248D6h) | `c9fae03c66cb87456848642c745755ff0ae3c19a24d7adc7f78357ba830d6c9a` |

The member's +C8/+CA link seeds the node walk and each live node
supplies the next link at +2A/+2C. The U86 +323D predicate gates
the three node slots at +3C..+3E. Pending bytes are strictly above
80h. With a zero far flag, the caller writes the member's scribed
spell byte, then consumes, redraws and announces before writing
one through the reread flag pointer. With a nonzero far flag, it
looks up the masked ID at DS:[31FBh + 16*id]. AL returns the
lookup separately from the flag.

The model uses flat A20-off RAM, immutable loaded code, and
non-wrapping stack frames. It composes raw U86 +323D via its
live loaded EA stub and raw +0B0B StrLoad. Cold or malformed
predicate binding stops at the pushed dispatch frame. Node and
slot budgets stop before the next visit. Consumption (+328A),
redraw (+05F0) and announcement (+331A) use synthetic host
frames. Native loader execution, linked inventory mutation,
rest activation, display effects and EGA remain unverified.

The Unicorn comparison matched CPU, flags, full RAM and 66 ordered
host frames in 38 cases across all 103 starts. The original side
executed the predicate 41 times and StrLoad 20 times. The cases
cover category and pending thresholds, duplicate IDs, live links
and frame rereads, aliased flags and locals, host stops and transfers,
pending dispatch and both budget limits.
