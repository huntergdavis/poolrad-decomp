# U86 Slow Poison caller at +185B

Census row 508, `OVL_0086_185B`, is one game-owned far callable.
Sheep Recall 363992 establishes spell ID 26 through installed
stub 0096:00B6. Installer +357F..+3588 writes DS:6BEC/6BEE.
The segment operand at +3583 has GAME.OVR fixup +2AA31.
Retained captures recorded installation and zero handler arrivals.

The original occupies U0086 [185B,1904), GAME.OVR [28873,2891C),
169 bytes and 73 starts ending in plain RETF at +1903. SHA-256
`b003845742d81545739b3eab305c226c9f8962ec95c40f46bab2f17954860dba`.
The following Pascal literal belongs to the Snake Charm caller.

`src/recovered/overlay_u86_slow_poison_185b_cpu.c` saves the target
pointer. If the target's +10Ch byte is 1, it clears the global
pointer and returns. Otherwise it requests a sidecar lookup with
key 37h. A hit changes a zero +11Bh target byte to 1, sends the
live spell ID and raw StrLoad message to +08C3, dispatches effect
4Eh, and requests append of a 0Fh node. The dispatch and append
frames reread the saved pointer after their preceding callbacks.

Pinned original-byte replay matched CPU, FLAGS, full RAM and
86 ordered synthetic frames across 32 cases and all 73 starts,
including 24 original StrLoad executions. Coverage includes
early clear, lookup miss and hit, zero and nonzero +11Bh bytes,
changed target, DS and SS bindings, A20, stops, transfers and
reached-frame bounds. A strict consumer using the public header
compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and bounded frames. Lookup, worker, dispatch and append effects
are synthetic. Native C loading, activation, downstream poison
handling, node allocation, display and EGA remain unverified.
One bounded callable is eligible on merge. Strict full-C credit is zero.
