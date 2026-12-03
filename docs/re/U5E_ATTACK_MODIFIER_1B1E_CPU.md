# U5E +1B1E combat attack modifier

Census row 324, `OVL_005E_1B1E`, is modeled by
`pr_u5e_attack_modifier_1b1e_cpu` in
`src/recovered/overlay_u5e_attack_modifier_1b1e_cpu.c`.
The caller at U5E +1406 passes two characters and an
attack byte by reference. Its PUSH CS at +1631 and CALL
at +1632 reach this private entry. The continuation is
+1635, and +16CF reloads the byte for the hit test. This
is the sole direct ingress from the catalogued unit
starts and there is no public overlay slot.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U5E [1B1Eh,1BD8h), GAME.OVR [14319h,143D3h) | `8aebbdb46a3c60600fd29974992b18b9f9060646f70610d0a52f2207e2d94895` |

The 186-byte executable span has 77 instruction starts,
segment fixups at +1B33 and +1B41, and RETF 0Ch at +1BD5.
The following 32-byte Pascal set belongs to the +1BF8
routine's membership test. The caller's hit test and
this body's character-table selection and byte updates
establish game ownership despite the older unknown label.

The reached resident +255B frame takes the two characters
and supplies the roll in AL. The caller composes raw
resident +2E03 to check the attacker's link. A valid
link selects the threshold from the linked record's
table entry using floor((table byte − 1) / 3). Otherwise
the threshold equals the roll. Each signed threshold
check rereads both bytes. Success subtracts the threshold
from the local roll and adds two, then three, respectively,
to the caller's byte. The attack byte and the locals can
alias. Each write uses the live far pointer.

The verified profile uses flat A20-off RAM, immutable
code, stack-contained return pairs, and pinned DOSBox-X
LES offset behavior. The reached resident +2E03 SP range
is 0004h..FFF8h, including after the host relocates a
frame. The synthetic host covers +255B's ABI only.
The native +255B effects and live combat remain outside
the verified slice.

The original-byte differential passed 30 cases across
all 77 caller instruction starts, 28 matching synthetic
host frames and 25 reached +2E03 entries. RAM, registers,
and flags matched in every case. The matrix covered
the table threshold, byte wrap, live attack-byte and
table aliases, the A20 seam, a mirrored LES segment-word
seam, and reached SP 0004h, FFF8h and FFF9h after
relocating the host frame. The existing +2E03 C regression
passed its link, table, wrap and guard cases.
