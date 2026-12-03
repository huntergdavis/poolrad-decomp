# U1E +0928 Stone to Flesh

Census row 72, `OVL_001E_0928`, is modeled by
`pr_u1e_stone_to_flesh_0928_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 service menu selects it with option 8
and enters through +0BEC PUSH CS and +0BED CALL, returning to
+0BF0. The menu route, the spell prompt and the petrification
state transition establish game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0928h,09B5h), GAME.OVR offset 20127 | `fa09d46c72a29b082f29449372726758d9f1b4cd715c4c69bd8cd19c9c410ba3` |

The unique 141-byte body has 46 instruction starts, fixups at
+0953 and +0972, and an argument-free RETF. Three Pascal literals
follow the return. The caller passes earlier strings +090A and +0919
through the existing raw SYSTEM StrLoad model. It checks the active
member at DS:5D92 and shows a notice through local +0013 if status
+10Ch differs from 7. The +00BF confirmation receives fee word 2000. It is reached
directly for status 7 or after an uppercase Y from the notice.
On confirmation with uppercase Y, the caller checks the current
member again. If its status is 7 at that check, the caller writes
0 to +10Ch and 1 to +10Dh and +11Bh.
The individual stores follow the original live pointer reloads.

The flat A20-off profile uses immutable loaded code and literals
and stack-contained return pairs. The two host boundaries receive
the original RETF 4 and RETF 6 frames. Their synthetic effects
exercise ordinary, relocating, refusing and transferring returns.
The UI, fee effects and live gameplay reachability remain outside
this comparison.

Twenty-seven pinned original-byte comparisons reached all 46
caller starts and execute the real StrLoad bytes. CPU14, flags,
full RAM and the ordered near-call frames matched exactly,
including the live member switches, pointer alias, binding stops,
odd SP, offset wrap and A20 wrap. The existing SYSTEM string-leaf
CTest and 414 original-byte leaf regressions passed, including
205 StrLoad comparisons.
