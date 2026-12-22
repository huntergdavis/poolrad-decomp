# U86 Invisibility message caller at +302A

Census row 542, `OVL_0086_302A`, has an independently installed far entry.
Spell ID 63 selects DS:6C80/6C82, whose 0096:0147 stub resolves to +302A.
The 45-byte body occupies U0086 [302A,3057), GAME.OVR [2A042,2A06F).
Its SHA-256 is `6e1bd23b9ab031ea5c5dfd76448a823cc51087192eaa1b1487093658c42b001e`.
The neighboring +1A16 and +2F99 callers have separate installed entries.

`src/recovered/overlay_u86_invisibility_message_302a_cpu.c` pushes the live
DS:681B spell ID and four zero low-byte options with AH preserved. It runs
raw StrLoad at +304A, copying the preceding Pascal literal from CS:+301D
into SS:[BP-0Dh], and presents the original far frame to the synthetic
+08C3 worker. The expected worker continuation at +3053 reaches the outer
RETF. Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 20 cases, all 25 caller starts, 17 synthetic worker
frames and 19 original StrLoad executions. Cases include live ID and AH,
stack aliases, relocation, A20 seams, stack endpoints and stops/transfers.
The flat A20-off model requires nonwrapping reached stack frames.
Native loading, activation, worker effects, display and EGA remain unverified.
Credit is one bounded caller. Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
