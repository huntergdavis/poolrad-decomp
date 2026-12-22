# U86 detection caller at +10E9

Census row 493, `OVL_0086_10E9`, has one independently installed far entry.
Spell IDs 5, 11, 18, 22 and 29 select five installer-backed cells with the
same 0096:006B stub, which resolves to +10E9. The 45-byte body occupies
U0086 [10E9,1116), GAME.OVR [28101,2812E). Its SHA-256 is
`472198e319531a4e79d811afba7bbe309e854615bc34f932c01ab69a7cab1e96`.
The following literal at +1116 belongs to the protection caller.

`src/recovered/overlay_u86_detection_10e9_cpu.c` pushes the live DS:681B
spell ID and four zero low-byte options with AH preserved. Raw StrLoad
at +1109 copies the preceding Pascal literal from CS:+10DD into
SS:[BP-0Ch]. The synthetic +08C3 worker receives the original far frame
and supplies RETF 0Eh to +1112. The caller then uses the live outer
frame. Stops and transfers preserve reached state.

Original-byte replay matched CPU, modeled FLAGS, full ordinary RAM and
ordered frames across 24 cases, all 25 caller starts, 21 synthetic worker
frames and 23 original StrLoad executions. Coverage includes all five
IDs, live AH, saved-BP aliases, relocated bindings and host frames,
stack and A20 endpoints, and stops and transfers. The flat A20-off model
requires nonwrapping reached stack frames. The retained original Detect Magic cast for
spell ID 5 reached this caller via the relocated slot, with a saved return IP of
`+0EC1` after the dispatch at `+0EBD` (Sheep Recall 365320). Native integration of the C model,
activation of the other four IDs,
detection effects, display and EGA remain unverified. The five aliases
count as one bounded callable. Strict full-C credit is zero.

Identity argument: see [U86_SPELL_IDENTITIES.md](U86_SPELL_IDENTITIES.md).
