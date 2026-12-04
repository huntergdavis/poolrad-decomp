# U86 Friends caller at +13D8

Census row 500, `OVL_0086_13D8`, is one game-owned far callable.
Spell ID 14 selects DS:6BBC/6BBE through the dispatcher at +0EBD.
Installer +34E3..+34EC writes stub 0096:008E, with the segment
operand at +34E7 backed by GAME.OVR fixup +2AA19. Sheep Recall 363790
records original installation and loading with zero observed arrivals
in the retained captures.

The original occupies U0086 [13D8,1438), GAME.OVR [283F0,28450),
96 bytes and 40 starts through plain RETF at +1437. SHA-256
`c963f38308859a71bb7a652ea2faf46979800380191b9cd2ab0f570b4c7e1466`.
The next byte belongs to the Magic Missile caller's Pascal literal.

`src/recovered/overlay_u86_friends_13d8_cpu.c` saves the target's
Charisma byte, composes raw U9E entry 8 and SYSTEM Random for 2d4,
and adds the result with byte wraparound. The unsigned comparison caps
the reread byte at 25. The add, compare and conditional write each
resolve the live far pointer. The caller reads the live spell ID and
saved Charisma, copies the Pascal message via raw SYSTEM StrLoad, and
enters the synthetic +08C3 worker with its original far frame.

Original-byte replay matched CPU, FLAGS, full RAM and ordered worker
frames in 30 cases covering 40 caller starts, 27 dice entries, 51
Random calls, 24 StrLoad executions and 22 synthetic worker frames.
Coverage includes all 2d4 totals, cap ties and crossings, byte wrap,
target-pointer and saved-byte aliases, relocation, stops and transfers.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded stack frames. The worker supplies RETF 0Eh or a
stop or transfer. Native C loading and activation, downstream worker
effects, display and EGA remain unverified. One bounded callable is
eligible on merge, with zero strict full-C credit.
