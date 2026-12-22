# U86 Reading message caller at +30A2

Census row 545, `OVL_0086_30A2`, has an independently installed far entry.
Spell ID 67 selects DS:6C90/6C92, whose 0096:0156 stub resolves to +30A2.
The 45-byte body occupies U0086 [30A2,30CF), GAME.OVR [2A0BA,2A0E7).
Its SHA-256 is `5116331ff22f712c58b4fa802d6d60887dbaa3bffaab6ff3b1c5e872be97a4a9`.
The trailing bytes beginning at +30CF belong to the next caller's literal.

`src/recovered/overlay_u86_reading_message_30a2_cpu.c` reads the live
DS:681B spell ID and pushes option low bytes FFh, 1, 0 and 0 in that
order, preserving AH. It runs raw StrLoad at +30C2, copying the
preceding Pascal literal at CS:+3097 into SS:[BP-0Bh]. The synthetic
+08C3 worker receives the original far frame and returns to +30CB
before the outer RETF. Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 20 cases, all 25 caller starts, 17 synthetic worker
frames and 19 original StrLoad executions. Cases cover the full argument
words, live ID and AH, saved-BP aliases, caller and binding relocation,
host frame changes, stack and A20 boundaries, and stops and transfers.
The flat A20-off model requires nonwrapping reached stack frames.
Native loading, activation, worker effects, display and EGA remain
unverified. Credit is one bounded caller. Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
