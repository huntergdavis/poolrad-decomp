# U86 strengthening caller at +2EE5

Census row 538, `OVL_0086_2EE5`, is one game-owned far callable.
Spell ID 59 selects DS:6C70/6C72. Installer +372C..+3738
sets public stub 0096:0133, with fixup-backed segment operand
at +3730. Sheep Recall 364430 records original installation and
loading, with zero observed handler entries in the retained captures.

The original occupies U0086 [2EE5,2F4D), GAME.OVR [29EFD,29F65),
104 bytes and 46 starts through RETF at +2F4C. SHA-256
`1371e470df3671d5f2e8e0b63ef1d14071959ef5bc4576643de05e73d553b331`.
The Pascal literal at +2ED9 is separate input.

`src/recovered/overlay_u86_strengthen_2ee5_cpu.c` passes the live
selected member, requested pair 15h/00h and SS:[BP-1] to the synthetic
U9E +115C pair boundary through stub +007A. Nonzero returned AL
triggers raw StrLoad into SS:[BP-0Dh] and the synthetic resident
+16EC display boundary. Both paths reread the target and active spell
ID before raw U86 +07D6 supplies the magnitude. The synthetic +0052
append boundary receives type 26h, magnitude, the current local output
byte and flag 1. The three host boundaries use RETF 0Ch.

Pinned original-byte replay matched CPU, modeled FLAGS, full ordinary
RAM and ordered host frames in 32 cases across all 46 caller starts,
21 original roll-value executions, 19 dice entries, 18 original Random
executions, one original class-value execution, 22 original StrLoad
executions and 70 synthetic frames. Coverage includes both AL paths,
all four ID 59 magnitudes (50, 60, 70, 80), live-ID table and constant
paths, target rereads, a target-push alias, the live output reread,
relocated bindings/frames, frame guards, stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and literal, and nonwrapping reached frames. Native C integration,
live activation, pair mutation, display, append/allocator effects and
EGA remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
