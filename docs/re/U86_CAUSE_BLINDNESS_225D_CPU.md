# U86 +225D Cause Blindness

Census row 519, `OVL_0086_225D`, is modeled by
`pr_u86_cause_blindness_225d_cpu` in
`src/recovered/overlay_u86_cause_blindness_225d_cpu.c`.
The +361B installer binds 0096:00ED at DS:6C1C/6C1E.
The +361F segment operand has its GAME.OVR fixup at +2AA49.
The +0EBD dispatcher selects that cell for spell ID 38.
U9E ledger index 253 names the same cell outside the modeled
dispatcher range. Both retained captures show a unique entry
with zero arrivals. See Sheep Recall ownership passage 364134.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [225Dh,228Ah), GAME.OVR [29275h,292A2h) | `d1217db334b16da6abe9e7c3fd6d8b4fb6d485bd1ddfd7dc303ec920fe49273e` |

The 45-byte body covers 25 instruction starts through RETF at +2289.
The prologue reserves ten bytes, then reads the live ID from DS:681B.
All five argument words preserve AH and four have zero low bytes.
Raw StrLoad at +227D copies the preceding nine-byte Pascal literal
from +2254 into SS:[BP-9]. The synthetic +08C3 host receives the
reached frame and supplies RETF 0Eh to +2286. The final RETF reads
the live outer frame.

The profile uses 1 MiB flat A20-off RAM, initial SP 0022h..FFFCh,
immutable loaded code and literal, and non-wrapping reached SS frames,
including after host relocation. The differential matched CPU, FLAGS,
full RAM and 17 ordered synthetic frames in 20 cases across all 25
starts, with 19 original StrLoad executions. It covered live ID and AH,
both saved-BP byte aliases, relocated bindings and frames, stack and
physical A20 seams, and host stops and transfers. Malformed bindings
were compared at their pre-instruction guards. Native loading,
activation, actual blindness effects, display and EGA remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
