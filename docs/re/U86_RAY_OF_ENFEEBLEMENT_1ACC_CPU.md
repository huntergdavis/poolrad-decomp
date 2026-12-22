# U86 +1ACC Ray of Enfeeblement

Census row 514, `OVL_0086_1ACC`, is modeled by
`pr_u86_ray_of_enfeeblement_1acc_cpu` in
`src/recovered/overlay_u86_ray_of_enfeeblement_1acc_cpu.c`.
The +35DA installer binds 0096:00D4 at DS:6C08/6C0A, with
the +35DE segment relocation at GAME.OVR +2AA3F.
The +0EBD dispatch selects the cell for spell ID 33.
U9E ledger index 248 names the same cell outside the
modeled dispatcher's admitted range. Registry row 612 is
unique and both retained native captures recorded zero
arrivals. Ownership was audited in Sheep Recall passage 364098.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [1ACCh,1AF9h), GAME.OVR [28AE4h,28B11h) | `9f49f3532b86ef4bfbc3389306216ee6e59e74b6633e2c5e1bc6beb724614ffd` |

The 45-byte body covers 25 instruction starts through RETF
at +1AF8. The following 24-byte literal belongs to the next
caller. The live spell ID at DS:681B is read after the prologue.
The five argument words preserve AH, and four have zero low
bytes. Raw StrLoad at +1AEC copies the preceding 12-byte Pascal
literal from +1AC0 into SS:[BP-0Ch]. The synthetic +08C3 host
receives the reached frame and supplies RETF 0Eh to +1AF5.
The final RETF uses the live outer frame.

The profile uses 1 MiB of flat A20-off RAM, initial SP
0024h..FFFCh, immutable loaded code and literal, and
non-wrapping reached SS frames including after host relocation.
The differential matched CPU, FLAGS, full RAM and 17 ordered
synthetic frames in 20 cases across all 25 instruction starts,
with 19 original StrLoad executions. Cases covered live spell
ID and AH, both saved-BP byte aliases, relocated bindings and
frames, A20 seams, and host stops and transfers. Malformed call
sites were compared at the pre-instruction guard boundary.
Native activation, loader execution, weakening effects, display
and EGA remain unverified.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
