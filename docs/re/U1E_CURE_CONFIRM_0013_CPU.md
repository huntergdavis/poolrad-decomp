# U1E +0013 cure confirmation

Census row 64, `OVL_001E_0013`, maps to
`pr_u1e_cure_confirm_0013_cpu` in
`src/recovered/overlay_u1e_cure_confirm_0013_cpu.c`.
Six U1E callers use PUSH CS followed by CALL at +0284,
+0355, +056A, +079D, +08C2, and +0956. Each supplies a far
Pascal message pointer and checks the resulting AL for Y.
The confirmation uses the active character as the title
and supplies its own cure question. The six sites share
one game-owned callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0013h,0076h), GAME.OVR offset 17802 | `e8bcdf2d84bbe3bb2972cb9170ba20320fb645e51f99812dc3cf30303ee4c48d` |
| U1E [0000h,0013h), question literal | `478c365193c92ca88c3f35a901c87313c568bcf694a599e4fe184deffb296e33` |

The 99-byte executable extent has 42 instruction starts
and five relocations at +002C, +0045, +0055, +0063, and
+006B. RETF 4 ends the body at +0076. The 73 bytes at
[0076h,00BFh) are five Pascal literals used by +00BF.

Raw SYSTEM StrStore copies the message to BP-0101h, then
+0042 passes that copy and the active member at DS:5D92h
to the relocated :16EC display boundary (RETF 0Ch).
Raw StrLoad copies the fixed question to BP-0114h. The
relocated U3B0 :0039 stub for +10D1 receives the question
and three control words at +0060 (RETF 0Ah). The caller
saves its AL response at BP-1, calls :17E3 at +0068 to
clear the window, and reloads the byte from the reached
frame after the clear. Missing and refusing hosts, call
binding stops, and changed returns preserve reached state.

The memory profile is flat A20-off RAM with immutable
loaded code and literals and stack-contained return pairs.
The three display, input and clear effects are synthetic.
Actual rendering, input polling, and live cure activation
remain outside this replay.

The 31 original-byte comparisons covered all 42 caller
starts and 68 host frames with exact CPU state, flags,
full RAM, and ordered host frames. Cases include an aliased
message copy, an overwritten StrLoad return, frame and
callee-segment relocation, the saved response across the
clear, and odd or wrapped stacks. The two existing SYSTEM
string dependency CTests passed.
