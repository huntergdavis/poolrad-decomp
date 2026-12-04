# U86 item spell-slot clear at +328A

Census row 548, `OVL_0086_328A`, is one game-owned far callable.
Original calls from U0077:+1C3D and U007D:+0AB0 target stub
0096:0043, which resolves to +328A. Sheep Recall 364529 records
the decoded callers, fixups, and installed stub. The retained
captures recorded zero arrivals.

The original occupies U0086 [328A,3305), GAME.OVR [2A2A2,2A31D),
123 bytes and 43 starts through RETF 0Ah at +3302. SHA-256
`6ebd7a2fc590b788f8132e25f0c1b1c4b0add879b50ae6949087fb6f194b01e2`.
The following string data belongs to the next routine.

`src/recovered/overlay_u86_item_spell_clear_328a_cpu.c` masks the input
and three item slots to seven bits and clears the last matching slot.
It decrements the live item count with byte wraparound. It rereads the
item pointer after each write and reaches relocated :1509 only when
the reread count is below D2h. The release callback receives the
live item and member far-pointer arguments at the call site, with RETF 8 cleanup.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 21
ordered release frames across 28 cases and all 43 caller starts.
Coverage includes all eight match masks, threshold and underflow
edges, slot and count aliases of the item pointer, relocation,
offset wrap, A20, stops, and transfers. A strict consumer using
the public header compiled, linked, and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded reached stack frames. The release effects are
synthetic. Native loading, activation and downstream removal
remain unverified. One bounded callable is eligible on merge.
The separately credited release callee adds zero credit.
Strict full-C credit is zero.
