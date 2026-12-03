# U5E +1085 two-character effect predicate

Census row 318, `OVL_005E_1085`, is modeled by
`pr_u5e_effect_predicate_1085_cpu` in
`src/recovered/overlay_u5e_effect_predicate_1085_cpu.c`.
The U31 callers at +0CC3 and +0E22 and U38 caller at
+1EC2 use fixup-backed stub 0068:0048, the same body.
U5E has five PUSH CS / near-call sites at +0A81,
+3083, +3641, +3844 and +3933. These callers test AL.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U5E [1085h,1130h), GAME.OVR [13880h,1392Bh) | `d5d1e1e689d6ffd63e932dacf1753d0147ccf582b08bc5497073811fdbc242cb` |

The 171-byte executable span has 56 instruction starts,
segment fixups at +10C1 and +1102, and RETF 8 at +112D.
The following four strings belong to +116A's input.
The character-pointer comparison and sidecar effect gate
establish game ownership despite the older unknown label.

The null target returns AL 0. Equal far pointers return
AL 1. Otherwise the caller clears DS:681Eh and calls
U9E group 1 on the target, via loaded :002F → +02FA.
If the flag remains zero, it saves the pointer at the
actor child's +000Ah, copies in the target pointer,
calls group 0 on the actor, and reloads the live child
before restoring the saved pointer. AL then reflects
whether the flag is zero. Pointer identity is the
two-word value, even when different pairs address
the same physical byte.

The profile uses flat A20-off RAM, immutable loaded code
and stack-contained return pairs. Each reached +02FA
entry inherits SP 0196h..FFF6h and its loaded bindings
and visit limits. Pending dispatch stops before the
indirect call and preserves any temporary link. The
indirect handler effects and live gameplay are outside
the verified slice.

The focused original-byte differential covered 22 cases,
all 56 caller instruction starts and 30 group entries.
Two pending-dispatch stops differed only in the inherited
AF setting. All other CPU state and RAM matched. Cases
covered both far-pointer identity branches, the aliased
flag, a live child-link change, the A20 seam, relocated
stack, loaded binding stops, the lower group SP guard
and a reached resident lookup budget. Existing +0160
and +02FA C regressions passed 2,588 and 83 semantic
checks respectively.
