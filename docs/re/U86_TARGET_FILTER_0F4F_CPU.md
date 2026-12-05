# U86 Bless and Curse target filter at +0F4F

Census row 488, `OVL_0086_0F4F`, is one game-owned far callable.
Sheep Recall 363470 establishes two original PUSH CS / near CALL
sites at +102E/+102F and +1063/+1064. They enter the same helper
from Bless and Curse. The helper has no public dispatch slot.
Retained captures recorded zero entries.

The original occupies U0086 [0F4F,1004), GAME.OVR [27F67,2801C),
181 bytes and 75 starts through RETF 6 at +1001. SHA-256
`ee81c597545beebfc583e4aa88c67782dde51837b89b6d597eb2a2ecb1fc14be`.
The following Pascal data belongs to the Bless caller.

`src/recovered/overlay_u86_target_filter_0f4f_cpu.c` composes raw
SYSTEM StrStore to copy at most 40 characters to the stack local,
sets DS:6820, and snapshots the target count. A selector mismatch
clears the target slot. A matching slot reaches the resident
predicate only for spell 1 in mode 5, and nonzero returned AL
also clears the live slot. The worker receives the copied string
even when the target count is zero. The bounded walk stops at
+0F82 before a slot beyond the configured limit.

Pinned original-byte replay matched CPU, FLAGS, full RAM and
63 ordered synthetic frames in 34 cases across all 75 starts,
with 454 slot visits and 33 original StrStore executions.
Coverage includes 255 slots, an INC overflow at the traversal
limit, all gate outcomes, truncated and overlapping strings,
live DS and index changes, relocation, A20, reached-frame guards, stops and transfers.
A strict public-header consumer compiled, linked and ran.

Replay starts at the loaded entry with immutable code and flat
A20-off RAM. Predicate :2433 and worker +08C3 outcomes are
synthetic with RETF 6 and RETF 0Eh respectively. Native loading,
activation, downstream spell effects, display and EGA remain
unverified. One bounded callable is eligible on merge. Strict
full-C credit is zero.
