# U86 Cause Light Wounds caller at +10A7

Census row 492, `OVL_0086_10A7`, has an independently installed far entry.
Spell ID 4 selects DS:6B94/6B96, whose 0096:0066 stub resolves to +10A7.
The 54-byte body occupies U0086 [10A7,10DD), GAME.OVR [280BF,280F5).
Its SHA-256 is `1e2311b523380fd81782f5fea6714e4c6f82f773370b06662c65cb740f7511f7`.
The following literal at +10DD belongs to another handler.

`src/recovered/overlay_u86_cause_light_wounds_10a7_cpu.c` reads the live
DS:681B spell ID and pushes two zero low-byte options. The loaded :004D
stub reached at +10BD enters the existing raw U009E +0E2E dice chain
with count 1 and range 8. The caller pushes the returned AX, then
changes AL to 08h and pushes the flag word. Raw StrLoad at +10D0 copies
the empty Pascal literal at CS:+10A6. The synthetic +08C3 worker
receives the original far frame and resumes at +10D9 after RETF 0Eh.
Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM,
seed changes and ordered worker frames across 27 cases, all 29 caller
starts, 24 original latch entries, 24 original dice entries, 23 original
Random calls, 22 original StrLoad executions and 20 synthetic worker
frames. Cases include all 1d8 faces, live ID and count-latch aliases,
relocated bindings and host frames, stack and A20 endpoints, and loaded
stub, budget and worker stops. Scope is flat A20-off RAM, nonwrapping
reached frames and the pinned SYSTEM implementation. Native loading,
activation, damage effects, display and EGA remain unverified.
Credit is one bounded caller. Strict full-C credit is zero.
