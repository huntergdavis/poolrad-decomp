# U86 +1A16 Invisibility

Census row 511, `OVL_0086_1A16`, is modeled by
`pr_u86_invisibility_1a16_cpu` in
`src/recovered/overlay_u86_invisibility_1a16_cpu.c`.
The +35B3 and +36B7 installer groups bind 0096:00C5 at DS:6BFC/6BFE
and DS:6C4C/6C4E. The +0EBD dispatcher selects those cells for spell
IDs 30 and 50. Both enter the same 45-byte body with 25 instruction
starts and a `RETF` at +1A42. The following literal belongs to +1A4F.

The U9E dispatch ledger also lists index 245 for DS:6BFC. This
aliases the existing spell-ID-30 cell and lies outside the admitted
range of the C U9E dispatcher.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [1A16h,1A43h), GAME.OVR [28A2Eh,28A5Bh) | `9c7eb924589cc515c6b3d82181ec005bd59faa7f778092cedc415dd2ce00dd8a` |

The caller reads the live spell ID from DS:681B and pushes it
with four zero low bytes, carrying AH in each word. Raw StrLoad
copies the +1A09 Pascal literal into SS:[BP−0Dh]. The +08C3 host
receives the reached far frame and supplies its RETF 0Eh cleanup.
The model uses flat A20-off RAM, immutable code and literal, and
non-wrapping reached stack frames. Native activation, target effects,
display and EGA behavior remain unverified.

The Unicorn replay matched CPU, flags, full RAM and 17 ordered
synthetic frames in 20 cases across all 25 starts. The original
side executed StrLoad 19 times. Both spell IDs, relocated calls
and return frames, AH preservation, a stack alias of DS:681B,
the physical A20 seam, and reached code and hook stops and
transfers were compared. The existing StrLoad and +1499 status
regressions passed.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
