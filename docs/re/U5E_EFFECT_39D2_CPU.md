# U5E +39D2 combat effect 73

Census row 342, `OVL_005E_39D2`, is modeled by
`pr_u5e_effect_39d2_cpu` in
`src/recovered/overlay_u5e_effect_39d2_cpu.c`.
U38 +31A2 installs stub 0068:008E in DS:694Ch/694Eh.
The original U9E dispatcher at +001E selects that
entry for effect index 73. The stub resolves to U5E
public slot 22 and adds no separate callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U5E [39D2h,3A86h), GAME.OVR [161CDh,16281h) | `eef9095f9aaf08d09f21d843c71b598aff0449547c7ca7f73c8db37ba9c7ec4e` |

The 180-byte body contains 61 instruction starts and
three far segment fixups at +3A3D, +3A48, and +3A7B.
It returns via RETF 0Ah at +3A83, immediately before
the separate +3A86 entry. The message at CS:39C9h
belongs to the preceding literal span.

The routine acts only if DS:6823h equals 2 and the
saved target's +010Dh byte is nonzero. It sets the
actor child's +04h to 2 and the actor's +0114h,
+0116h, +0118h and +0113h to 2, 2, 4 and 0 in that
order. These combat-state writes establish game
ownership independently of the dispatch entry.

The caller composes raw SYSTEM StrLoad +0B0B into
its stack buffer. The display and attack boundaries
receive the reached +16EC and +1884 frames and
ordinary RETF 0Ch and RETF 12h continuations.
The attack frame takes the live actor and saved
target, zero mode, a null pointer, and a byte output
pointer. Raw +2637 reloads and resets the live child.
The caller copies AL to its result local after the
reset returns. Binding checks and altered returns
preserve the reached state.

The tested raw profile uses flat A20-off RAM,
immutable code and literals, stack-contained return
pairs, and physically contiguous far operands.
Each reached +2637 SP inherits 0004h..FFF8h,
including after a changed host frame. Display and
attack effects are synthetic. Original dynamic
activation of effect 73 and live combat are outside
the verified slice.

The original-byte differential passed 29 cases across
all 61 caller instruction starts, 39 matching synthetic
display and attack frames, and 15 reached reset entries.
CPU, RAM and flags matched in every case. The replay
covered both early returns, live actor/target replacement,
an A20 operand seam, host refusal and transfer, and
reset SP 0004h, FFF8h and FFF9h after frame relocation.
A child alias changed the reset return, which the
caller preserved without running its continuation.
