# U86 healing caller at +2E4D

Census row 537, `OVL_0086_2E4D`, is one game-owned far callable.
Spell ID 58 selects DS:6C6C/6C6E. Installer +371F..+372B writes
stub 0096:012E, with fixup-backed segment operand at +3723.
Sheep Recall 364374 records original installation and loading, with
zero observed handler entries in the retained captures.

The original occupies U0086 [2E4D,2ED9), GAME.OVR [29E65,29EF1),
140 bytes and 56 starts through RETF at +2ED8. SHA-256
`b3275233af3456189f049a245a3b667deed71df8baff848582735616a071a41c`.
The Pascal literal at +2E43 is separate input. The following literal
at +2ED9 belongs to the next handler.

`src/recovered/overlay_u86_healing_2e4d_cpu.c` calls the lookup with
key 37h and the live target. On a hit, it sets DS:681F, requests
effect 16h removal with a null node, clears the flag at the reached
DS on normal removal return, and exits. On a miss, local +228A can
handle the case and exit. Otherwise, raw dice supplies 1d4, the caller
adds eight and calls the healing helper with mode zero. A nonzero
healing result rereads the target, copies the preceding Pascal text via
raw StrLoad, and calls +1FEB with selector 1.

Pinned original-byte replay matched CPU, modeled FLAGS, full ordinary
RAM and ordered host frames in 46 cases across all 56 caller starts,
23 dice entries, 22 original Random calls, 16 original StrLoad calls
and 118 synthetic frames. Coverage includes all healing amounts 9–12,
the distinct hit/miss and healing gates, the removal flag on normal and
interrupted paths, live target and DS rereads, a target-push alias,
relocated stack and bindings, guard stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable code
and literal, and nonwrapping reached frames. Lookup, removal, disease,
healing and display are synthetic boundaries with original cleanup
conventions. Native C integration, live activation, real helper effects,
display and EGA remain unverified. One bounded callable is eligible on
merge. Strict full-C credit is zero.
