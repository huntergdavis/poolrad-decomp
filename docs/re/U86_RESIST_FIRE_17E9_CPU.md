# U86 Resist Fire caller at +17E9

Census row 506, `OVL_0086_17E9`, has an independently installed far entry.
Spell ID 24 selects DS:6BE4/6BE6, whose 0096:00AC stub resolves to +17E9.
The 45-byte body occupies U0086 [17E9,1816), GAME.OVR [28801,2882E).
Its SHA-256 is `b9322001bc0186edf5085704247c23f9f7cb49e45bf3e141de0d41636f0bfea6`.
The following [1816,1822) literal belongs to the separate Silence caller.

`src/recovered/overlay_u86_resist_fire_17e9_cpu.c` pushes the live DS:681B
spell ID and four zero low-byte options with AH preserved. Raw StrLoad at
+1809 copies the preceding Pascal literal from CS:+17D7 into SS:[BP-12h].
The synthetic +08C3 worker receives the original far frame. The expected
continuation at +1812 reaches the outer RETF. Stops and transfers preserve
reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 20 cases, all 25 caller starts, 17 synthetic worker
frames and 19 original StrLoad executions. Cases cover live ID and AH,
saved-BP aliases, relocated bindings and host frames, stack and A20
endpoints, and stops and transfers. The flat A20-off model requires
nonwrapping reached stack frames. Native loading, activation, resistance
effects, display and EGA remain unverified. Credit is one bounded caller.
Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).
