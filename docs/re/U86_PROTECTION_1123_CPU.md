# U86 protection caller at +1123

Census row 494, `OVL_0086_1123`, has one independently installed far entry.
Spell IDs 6, 7, 16, 17, 52, 53 and 54 select seven installer-backed cells
with the same 0096:0070 stub, which resolves to +1123.
The 45-byte body occupies U0086 [1123,1150), GAME.OVR [2813B,28168).
Its SHA-256 is `d649e598c6d989eafa115393a2957814dab35bd8ad5f1314e6e846bb73870a9f`.
The next literal at +1150 belongs to the Resist Cold caller.

`src/recovered/overlay_u86_protection_1123_cpu.c` pushes the live DS:681B
spell ID and four zero low-byte options with AH preserved. It runs raw
StrLoad at +1143, copying the preceding Pascal literal from CS:+1116
into SS:[BP-0Dh], and presents the original far frame to the synthetic
+08C3 worker. The continuation at +114C reaches the outer RETF.
Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 26 cases, all 25 caller starts, 23 synthetic worker
frames and 25 original StrLoad executions. Cases include all seven IDs,
live AH, saved-BP aliases, relocated bindings and host frames, stack and
A20 endpoints, and stops and transfers. The flat A20-off model requires
nonwrapping reached stack frames. Retained captures establish installation
with zero observed arrivals. Native loading, activation, protection
effects, display and EGA remain unverified. Credit is one bounded caller
across all seven aliases. Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES.md](U86_SPELL_IDENTITIES.md).
