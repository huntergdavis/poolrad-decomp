# U86 effect caller at +3058

Census row 543, `OVL_0086_3058`, has an independently installed far entry.
Spell ID 65 selects DS:6C88/6C8A, whose 0096:014C stub resolves to +3058.
The 58-byte body occupies U0086 [3058,3092), GAME.OVR [2A070,2A0AA).
Its SHA-256 is `4b07f3a5e15e2bcbd94515969297b7fd1b786eb970f5677556c2c4025264a99d`.
Retained captures show installation and zero arrivals.

`src/recovered/overlay_u86_effect_3058_cpu.c` reads the live DS:681B ID,
pushes two zero low-byte options, and requests 2d4 via the loaded
:004D stub at +306E. It composes raw U009E +0E2E and its dice and
SYSTEM dependencies. After zero-extending the returned AL it adds two
with the last INC's flags, pushes that magnitude and field value 8,
and calls raw StrLoad on the empty Pascal literal at CS:+3057.
The synthetic +08C3 worker receives the resulting far frame and returns
to +308E before the outer RETF. Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM,
seed changes and ordered worker frames across 26 cases, all 32 caller
starts, 23 original latch/dice entries, 43 original Random calls,
20 original StrLoad executions and 18 synthetic worker frames. It covers
every 2d4 total, live ID and count-latch aliases, relocated bindings and
host frames, stack and A20 endpoints, pending stub and random-budget stops.
The bounded profile uses flat A20-off memory, nonwrapping reached frames
and the pinned SYSTEM seed implementation. Native loading, activation,
worker effects, display and EGA remain unverified. Credit is one bounded
caller. Strict full-C credit is zero.
