# U86 Enlarge caller at +12A5

Census row 498, `OVL_0086_12A5`, is one game-owned far callable.
Sheep Recall 363771 establishes spell ID 12 through installed
stub 0096:0084. Installer +34C9..+34D2 writes DS:6BB4/6BB6.
The segment operand at +34CD has GAME.OVR fixup +2AA15.
Retained captures recorded installation and zero handler arrivals.

The original occupies U0086 [12A5,135D), GAME.OVR [282BD,28375),
184 bytes and 73 starts through plain RETF at +135C. SHA-256
`a3e3f481e850497829ac4813a2c6c2e16545518a06dee59f56f4db49b9de7f59`.
The following Pascal literal belongs to the Reduce caller.

`src/recovered/overlay_u86_enlarge_12a5_cpu.c` sets DS:4844 to 18,
then composes raw class-value +26C2. Class values 1 through 6
map to decimal 0, 1, 51, 76, 91 and 100 in DS:4845. Other values
preserve the live byte. It passes both bytes and the live target
to the pair boundary. On nonzero AL it copies the message through
raw StrLoad and calls display. Both paths reread the target and
active ID for raw +07D6 and pass its magnitude, the live local
output and key 12 to append.

Pinned original-byte replay matched CPU, FLAGS, full RAM and 97
ordered synthetic frames across 42 cases and all 73 starts.
It reached 42 class-value calls, 31 original StrLoad executions,
30 roll-value entries, 28 dice entries and 27 Random calls.
Coverage includes all six mappings and unchanged defaults, both
display outcomes, live ID, target and output changes, relocated
bindings and frames, A20, stops and transfers. A strict public-header
consumer compiled, linked and ran.

Replay starts at loaded code with flat A20-off RAM, immutable code
and bounded frames. Pair, display and append effects are synthetic.
Native C activation, downstream Enlarge effects, display and EGA
remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
