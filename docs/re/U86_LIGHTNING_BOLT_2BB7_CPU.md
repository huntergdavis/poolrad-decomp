# U86 Lightning Bolt caller at +2BB7

Census row 533, `OVL_0086_2BB7`, is one game-owned far callable.
Spell ID 51 selects DS:6C50/6C52. Installer +36C4..+36D0 writes
stub 0096:011A with the fixup-backed segment operand at +36C8.
Sheep Recall 364336 records original installation and loading with
zero observed handler entries in the retained captures.

The original occupies U0086 [2BB7,2BFF), GAME.OVR [29BCF,29C17),
72 bytes and 37 starts through RETF at +2BFE. SHA-256
`7381963ace78b63ed11b29176f8ded02fd0bcb8a7a34bf3fff86a2b9d1b9c8dd`.
The following literal belongs to the next handler.

`src/recovered/overlay_u86_lightning_bolt_2bb7_cpu.c` reads the live
spell ID, composes raw class-value +26C2, and rolls the returned number
of six-sided dice via raw U9E +0DE3 and SYSTEM Random. It saves
the byte result to SS:[BP-1]. The +28BC worker receives ordered
coordinates, damage, selector 4 and a pointer to the adjacent output
byte. After its RETF 0Ch, the caller rereads the live damage byte and
passes 8, damage, 4 and 1 in push order to +295B, which uses RETF 8.
Sheep Recall 364303 and 364312 cover the separate workers' boundaries.

Pinned original-byte replay matched CPU, modeled FLAGS, full RAM and
ordered host frames in 38 cases across all 37 caller starts, 37
original class-value calls, 34 loaded dice entries, 194 original Random
calls and 56 synthetic frames. Coverage includes all single-die faces,
zero and multi-die counts, a 100-die sum wrapping from 338 to 82,
stack/DS aliases, changed and relocated damage locals, relocated calls,
stack/A20 limits, stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable code
and nonwrapping reached frames. Both map workers use synthetic effects
with original frame cleanup. Native C integration, live activation,
actual damage/bolt effects, display and EGA remain unverified. One
bounded callable is eligible on merge. Strict full-C credit is zero.
