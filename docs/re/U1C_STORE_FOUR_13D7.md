# Unit 0x1C +0x13D7 four-store helper

`OVL_001C_13D7` is translated by `pr_u1c_store_four_13d7` in
[src/recovered/overlay_u1c_store_four_13d7.c](../../src/recovered/overlay_u1c_store_four_13d7.c).
Unit 0x1C `+1435` calls it at `+1532`, `+15A8`, and `+1622`.
Each caller passes its frame offset in SS and pushes CS before calling.

| Original input or span | Evidence |
| --- | --- |
| GAME.OVR | SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| Unit 0x1C [0x13D7, 0x1435) | File offset 8477, 94 bytes, SHA-256 `4557b520d71ca57dcc67d14a3f92549dd275dfc0ac4307e95b202c7f7f06c7dc` |

The routine reloads the parent-frame offset before reading each store
address and value. It pushes addresses from parent offsets `-13h`,
`-15h`, `-17h`, and `-19h`. The corresponding bytes come from
`-11h`, `-10h`, `-0Fh`, and `-0Ah`. `XOR AH,AH` zero-extends
the first three bytes. `CBW` sign-extends the fourth and preserves
flags. All four calls go through `002B:0052`, the U25 `+0C77` ECL
word store. The outer return is `RETF 2`.

The C caller composes the existing raw word-store model with the
original stack frames and flat A20-off RAM. The host supplies the
resolved U25 segment and immutable relocated code. The callee's
dependency and transfer stops propagate with CPU and RAM preserved at
the stop. Overlay loading and end-to-end saved-game reachability are
outside this check.

Strict C11 compile and link and the existing word-store tests passed.
Five original-byte comparisons under 16-bit Unicorn matched CPU and
full RAM through both original bodies, including a store that retargets
the parent-frame pointer. A separate case propagated the existing
`+0C26` dependency stop.
