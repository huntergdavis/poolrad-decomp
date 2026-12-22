# U86 Resist Cold caller at +1162

Census row 495, `OVL_0086_1162`, is independently installed at 0096:0075.
Spell ID 8 selects DS:6BA4/6BA6. The resident stub resolves to U0086:+1162.
The 45-byte original body occupies U0086 [1162,118F), GAME.OVR [2817A,281A7),
with SHA-256 `11b3aa52b42e2de5e8da01bc8633046df58d47d70f258f52047612d9bef61126`.

Lane A Claude C1 replacement authored
`src/recovered/overlay_u86_status_1162_full.c` in
`6f8eaf98fafb7702c55a8287169bcc7ed51e3420`, registered it in
`912fd29a6b7b39263ac0b9cdcc2662e9f1eab17a`, and updated its note in
`441c85e1fa253ff3f333ccca3aa8001ed09001f3` (Sheep Recall 34985).
At registration, the C, public header, and
`tests/recovered/test_overlay_u86_status_1162_full.c` carry forward
byte-for-byte. This recovery updates registration, evidence and aperture
metadata for current main.

The caller pushes the live spell ID and four zero low-byte options with AH
preserved. The +1182 hook receives the StrLoad frame (nominally 0AF8:0B0B) for
CS:+1150 into SS:[BP-12h]. The +08C3 hook receives the worker frame and
supplies worker effects. The caller performs its RETF 0Eh from the live
stack and resumes only at the expected continuation.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered worker frames across 16 cases, all 25 caller starts, 16 synthetic
worker frames and 16 original StrLoad executions. The replay composes
the existing C StrLoad model through the host hook. Cases cover live ID and
AH, saved-BP aliases, caller and host frame relocation, stack and A20
endpoints, and worker stop/transfer. The historical smoke test additionally
checks StrLoad-hook abort and input rejection.

The historical replay used the raw fixed StrLoad binding. The model now reads
the far operands from CS:+1183/+1185 before pushing the return frame. It reads
the near displacement at CS:+1189 after +1187 PUSH CS, preserving the odd-SP
stack/code alias recorded in Sheep Recall 35304. Callback IDs and return
ownership retain the public ABI. Relocation coverage uses a synthetic host
with stack-only returns.

Scope is flat A20-off RAM and nonwrapping reached frames. Native loading, activation,
resistance effects, display and EGA remain unverified. One bounded callable
is eligible on merge. Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
