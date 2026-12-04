# U86 Curse caller at +1040

Census row 490, `OVL_0086_1040`, has an independently installed far entry.
Spell ID 2 selects DS:6B8C/6B8E, whose 0096:005C stub resolves to +1040.
The 43-byte body occupies U0086 [1040,106B), GAME.OVR [28058,28083).
Its SHA-256 is `4291c6c49f3f9ec72464c21c31939a3e6031b91d5fb539ac2c8d89e9722c447d`.

`src/recovered/overlay_u86_curse_1040_cpu.c` reads the live active-member
pointer from DS:5D92/5D94 and composes the existing raw +23B7 model at
+104E. It pushes the returned selector word with AH preserved. Raw
StrLoad at +105E copies the preceding Pascal literal from CS:+1036
into SS:[BP-0Ah]. The synthetic +0F4F worker receives the resulting
far frame and supplies RETF 6 to +1067. The caller then uses the live
outer frame. Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered worker frames across 22 cases, all 19 caller starts, 21 original
+23B7 executions, 20 original StrLoad executions and 18 synthetic worker
frames. Cases include both selector outcomes, live pointer aliasing,
wrapped field offset, relocated bindings and host frames, stack and
A20 endpoints, and stops and transfers. The flat A20-off model requires
nonwrapping reached frames. Native loading, activation, curse effects,
display and EGA remain unverified. Credit is one bounded caller.
Strict full-C credit is zero.
