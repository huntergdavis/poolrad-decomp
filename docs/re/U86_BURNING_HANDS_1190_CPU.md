# U86 Burning Hands caller at +1190

Census row 496, `OVL_0086_1190`, has one independently installed far entry.
Spell ID 9 selects DS:6BA8/6BAA, whose 0096:007A stub resolves to +1190.
The 52-byte body occupies U0086 [1190,11C4), GAME.OVR [281A8,281DC).
Its SHA-256 is `9eef27a6f14903a786734310f2e43e2cd4148d8d3c45501463ec7e059114efdd`.
The following two literals belong to a later caller.

`src/recovered/overlay_u86_burning_hands_1190_cpu.c` saves the live spell
ID word, pushes two zero low-byte options, then rereads DS:681B for the
raw +26C2 class-value call at +11A4. It pushes the returned AX and a
flag word with low byte 9. Raw StrLoad at +11B7 copies the empty Pascal
literal from CS:+118F to SS:[BP-1]. The synthetic +08C3 worker receives
the original far frame and supplies RETF 0Eh to +11C0. Stops and
transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered worker frames in 25 cases across all 27 caller starts, 24
original class-value executions, 23 original StrLoad executions and 21
synthetic worker frames. Coverage includes class selectors 0, 1, 2 and
the retained-local path, the override and zero-magnitude paths, a live
second-ID stack alias, relocated bindings and host frames, stack and
A20 endpoints, and stops and transfers. The flat A20-off profile requires
nonwrapping reached frames. Native loading, activation, burning effects,
display and EGA remain unverified. Credit is one bounded caller.
Strict full-C credit is zero.
