# U86 +1A4F Knock

Census row 512, `OVL_0086_1A4F`, is modeled by
`pr_u86_knock_1a4f_cpu` in `src/recovered/overlay_u86_knock_1a4f_cpu.c`.
The +35C0 installer binds 0096:00CA at DS:6C00/6C02, with the +35C4
segment relocation at GAME.OVR +2AA3B. The +0EBD dispatch selects
that cell for spell ID 31. U9E ledger index 246 names the same cell
outside that C dispatcher's admitted range. Registry row 610 records
a unique entry. Both retained native captures recorded zero arrivals.
Ownership was audited in Sheep Recall passage 364028.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [1A4Fh,1A7Ch), GAME.OVR [28A67h,28A94h) | `906643b520ce52fcd0fd79cac6dec09ae2f81bd4030353213431b14615a748c2` |

The 45 executable bytes cover 25 instruction starts through the RETF
at +1A7B. The following 14-byte literal belongs to the next caller.
The live spell ID at DS:681B is read after the prologue. The five
argument words preserve AH, and four have zero low bytes. Raw
StrLoad at +1A6F copies the preceding 12-byte Pascal literal from
+1A43 into SS:[BP-0Ch]. The +08C3 host receives the reached far
frame and supplies its RETF 0Eh to +1A78. The final RETF uses the
live frame after the host returns.

The profile uses exactly 1 MiB of flat A20-off RAM, initial SP
0024h..FFFCh, immutable loaded code and literal, and non-wrapping
reached SS frames, including when relocated by the host. The
Unicorn replay matched CPU, flags, full RAM and 17 ordered synthetic
+08C3 frames in 20 cases covering all 25 starts, with 19 original
StrLoad executions. Cases covered live IDs and AH, both saved-BP byte
aliases, relocated bindings and outer frames, the physical A20 seam,
and reached host stops and transfers. Malformed call-site cases
compared state at the model's pre-instruction code guard. The raw
StrLoad suite passed 24 checks and the +1A16 Invisibility replay
passed all 20 comparisons.

Native activation, downstream lock and door effects, display, and
EGA behavior remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
