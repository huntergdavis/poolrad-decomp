# U86 Cure Light Wounds caller at +106B

Census row 491, `OVL_0086_106B`, is one game-owned far callable.
Dispatch ID 3 selects DS:6B90/6B92. Installer +3454..+3460 writes the
0096:0061 stub, with the segment fixup at +3458. Public entry 13
and U9E slot 218 alias the same body. Sheep Recall 363632 records
installation and loading in retained captures, with zero observed entries.

The body occupies U0086 [106B,10A6), GAME.OVR [28083,280BE), 59 bytes
with 23 instruction starts and a final RETF. SHA-256
`ea1922404ccd4ff2113495fbf5b025dec5141359d06266c5a06d664d7104e390`.
The byte at +10A6 belongs to the next handler's string.

`src/recovered/overlay_u86_cure_light_wounds_106b_cpu.c` checks DS:6C94,
pushes the live target segment then offset, and composes the existing raw
U9E +0DE3 and SYSTEM Random chain for one eight-sided die. It passes the
roll and mode zero to the +0089 effect boundary. Nonzero returned AL
selects a second read of the live target for resident +234A feedback.
The synthetic effect and feedback returns use RETF 8 and RETF 4.

Pinned original-byte replay matched final CPU, modeled FLAGS, full RAM
and ordered host frames in 32 cases. It reached all 23 caller starts,
28 loaded dice entries, 27 original Random calls and 44 synthetic frames.
Cases cover all die faces and seed updates, the gate and AL paths, an
SS/DS alias in which pushing the segment overwrites the next target
offset read, target rebinding, relocated frames, A20 and stack bounds,
and stop and transfer controls. The model uses flat A20-off RAM and
nonwrapping reached frames. Native activation, healing and feedback
effects and EGA remain unverified. One bounded callable is eligible
on merge, with strict full-C credit zero.
