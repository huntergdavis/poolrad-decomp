# U86 Magic Missile caller at +1439

Census row 501, `OVL_0086_1439`, is one game-owned far callable.
Spell ID 15 selects DS:6BC0/6BC2. Installer +34F0..+34FC writes stub
0096:0093, with the segment operand at +34F4 backed by GAME.OVR
fixup +2AA1B. Sheep Recall 363798 records original installation and
loading with zero observed arrivals in the retained captures.

The original occupies U0086 [1439,148D), GAME.OVR [28451,284A5),
84 bytes and 41 starts through plain RETF at +148C. SHA-256
`fcf2cb554c56912f02effd1f55a3ccead0c91af6a242c9aeea75d9cb038e2fa3`.

`src/recovered/overlay_u86_magic_missile_1439_cpu.c` uses raw class-value
+26C2 and saves its low byte at SS:[BP-1]. It rereads DS:681B for
the worker argument, rolls half the saved value in four-sided dice via
raw U9E entry 9 and SYSTEM Random, then adds the dice result to half
the live saved value. Raw SYSTEM StrLoad copies the empty Pascal
string to SS:[BP-2]. The synthetic +08C3 worker receives the original
far frame and returns with RETF 0Eh.

Pinned original-byte comparisons matched CPU, FLAGS, full RAM and
ordered worker frames in 32 cases covering 41 caller starts, 31 class
entries, 28 dice entries, 194 Random calls, 25 StrLoad executions and
23 synthetic worker frames. Cases include all four die faces, zero
and wrapped rolls, live spell-ID and class-byte aliases, relocation,
stack limits, stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded reached stack frames. The caller exposes worker
stops and transfers. Native C integration, live activation, missile
effects, display and EGA remain unverified. One bounded callable is
eligible on merge, with zero strict full-C credit.
