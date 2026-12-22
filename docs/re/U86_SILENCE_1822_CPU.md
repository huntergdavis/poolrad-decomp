# U86 Silence, 15′ Radius caller at +1822

Census row 507, `OVL_0086_1822`, has an independently installed far entry.
Spell ID 25 selects DS:6BE8/6BEA, whose 0096:00B1 stub resolves to +1822.
The 45-byte body occupies U0086 [1822,184F), GAME.OVR [2883A,28867).
Its SHA-256 is `30ea689fc89682578511cff4d78f11179301b414b3f93573cfefa2f9dad5964b`.
The bytes beginning at +184F belong to the next handler's literal.

`src/recovered/overlay_u86_silence_1822_cpu.c` pushes the live DS:681B
spell ID and four zero low-byte options with AH preserved. It runs raw
StrLoad at +1842, copying the preceding Pascal literal from CS:+1816
into SS:[BP-0Ch], and presents the original far frame to the synthetic
+08C3 worker. The expected continuation at +184B reaches the outer RETF.
Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 20 cases, all 25 caller starts, 17 synthetic worker
frames and 19 original StrLoad executions. Cases cover live ID and AH,
saved-BP aliases, relocated bindings and host frames, stack and A20
endpoints, and stops/transfers. The flat A20-off model requires
nonwrapping reached stack frames. Native loading, activation, silence
effects, display and EGA remain unverified. Credit is one bounded caller.
Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES.md](U86_SPELL_IDENTITIES.md).
