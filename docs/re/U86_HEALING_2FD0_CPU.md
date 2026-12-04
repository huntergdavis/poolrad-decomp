# U86 2d4+2 healing caller at +2FD0

Census row 541, `OVL_0086_2FD0`, is one game-owned far callable.
Spell ID 62 selects DS:6C7C/6C7E, installed by +3753..+375F
through public stub 0096:0142. The segment operand at +3757 is
fixup-backed. Sheep Recall 364448 records installation and loading,
with zero observed handler entries in the retained captures.

The body occupies U0086 [2FD0,301D), GAME.OVR [29FE8,2A035), 77 bytes
with 34 instruction starts and a final RETF. SHA-256
`27a004326a280c47f7b45c0d34d9bf56b8cc384a9c9db36df06f735c50414e1d`.
The preceding Pascal literal at +2FC6 is input to this caller.
The following literal belongs to the next handler.

`src/recovered/overlay_u86_healing_2fd0_cpu.c` reads the live target,
composes raw U9E +0DE3 and SYSTEM Random for two four-sided dice, and
adds two to the returned low byte. The +0089 effect interface passes
mode zero to U9E +175D. Nonzero returned AL makes the caller reread
the target, copy the original Pascal string through raw StrLoad to
SS:[BP-0Ah], and call resident +1FEB with selector 1. Synthetic hosts
supply the effect and display, with RETF 8 and RETF 0Ah respectively.

Pinned original-byte replay matched CPU, modeled FLAGS, full ordinary
RAM and ordered host frames in 34 cases across all 34 caller starts,
31 loaded dice entries, 59 original Random calls, 20 original StrLoad
calls and 45 synthetic frames. Cases cover every dice total from 2
through 8, seed updates, both AL paths, target and far-binding relocations,
an ordered target-push alias, relocated or insufficient reached frames,
and a StrLoad return-frame alias that transfers before display.

The flat A20-off model requires immutable loaded code and literal
and nonwrapping reached frames. Native loading, activation, healing,
display and EGA remain unverified. Credit is one bounded callable on
merge, with strict full-C credit zero.
