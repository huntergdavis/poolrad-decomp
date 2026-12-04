# U86 Slow caller at +2C09

Census row 534, `OVL_0086_2C09`, has one independently installed far entry.
Spell ID 55 selects DS:6C60/6C62, whose 0096:011F stub resolves to +2C09.
The 46-byte body occupies U0086 [2C09,2C37), GAME.OVR [29C21,29C4F).
Its SHA-256 is `763c3a1a078dc7e2262f1929a33afa98205a9133ba64104dd4d368327cc5f1f7`.
The following literal at +2C37 belongs to another handler.

`src/recovered/overlay_u86_slow_2c09_cpu.c` pushes effect key 27h with
AH preserved, reads the live active-member pointer from DS:5D92/5D94,
and calls the existing raw +23B7 model at +2C1A. The returned AX is
pushed as the selector. Raw StrLoad at +2C2A copies the preceding
Pascal literal from CS:+2BFF into SS:[BP-0Ah]. The synthetic +2764
worker receives the resulting far frame and supplies RETF 8 to +2C33.
The caller then uses the live outer frame. Stops and transfers preserve
reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered worker frames across 22 cases, all 21 caller starts, 18 synthetic
worker frames, 21 original +23B7 executions and 20 original StrLoad
executions. Cases include both selector outcomes, live pointer aliasing,
wrapped field offset, binding and host frame relocation, stack and A20
endpoints, and stops and transfers. The flat A20-off model requires
nonwrapping reached frames. Native loading, activation, slowing effects,
display and EGA remain unverified. Credit is one bounded caller.
Strict full-C credit is zero.
