# U86 Speedy caller at +2E02

`OVL_0086_2E02` (census row 536) has one independently installed far entry.
Spell ID 57 dispatches through DS:6C68/6C6A to 0096:0129. The resident stub
resolves to U0086:+2E02. The source extent is U0086 [2E02,2E43), GAME.OVR
[29E1A,29E5B), with SHA-256
`08b6aae92f51e7e201744bea20cb4eb409587f139b542ef32def577995c97877`.
Retained captures establish installation and record zero arrivals.

`src/recovered/overlay_u86_speedy_2e02_cpu.c` pushes the live target pointer
and key 2Ah, preserving AH, before the synthetic lookup boundary at +2E13.
A nonzero returned AL skips both remaining calls. On zero, the caller rereads
the spell ID at DS:681B, executes the raw StrLoad model at +2E36, and presents
the resulting string pointer and argument words to the synthetic +08C3 worker
with its original far frame. Stops and transfers preserve reached state.

A focused differential against the original entry matched CPU, modeled FLAGS,
full ordinary RAM and ordered boundary frames across 17 cases, 32 distinct
caller instruction starts, 24 synthetic frames and 10 original StrLoad
executions. Coverage includes both lookup outcomes, live ID, relocated frames,
a saved-BP alias, stack boundaries, A20 masking, and stops and transfers.
The bounded profile uses flat A20-off memory and reached nonwrapping frames.
Native loading and activation, lookup/removal and worker effects, display and
EGA remain unverified. Credit is one bounded caller; strict full-C credit is zero.
