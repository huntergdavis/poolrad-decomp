# U31 character action decision at +0F4F

Census row 149, OVL_0031_0F4F, is an independent combat-state
decision. Sheep Recall 358933 verifies five original PUSH CS / CALL
sites at +01F5, +0A82, +0B30, +0C26 and +0D88. The body selects
reset or Guard using helplessness, the link predicate and the live
action byte at +3 of the member's +108h-linked combat record.
The linked state test and differing actions establish game ownership.

Pinned GAME.OVR [0BB0F,0BB6E) maps to U0031:[0F4F,0FAE),
95 bytes and 31 starts through RETF 4 at +0FAB. Body SHA-256
`7b0ef9368366772a1226a45b22e166649d7313ad7918fca76400b4ab3d35c846`.
The following 19 bytes belong to the next routine's literal inputs.

`src/recovered/overlay_u31_decision_0f4f_cpu.c` models the full
caller through its live return. It composes real +0B73/+2199,
+2E03 and +2637 models. Screen clear +17E3 and Guard +2686 are
explicit host interfaces. Original call operands select the reached
segment. Unsupported bindings and callee stops preserve reached state.

The strict public consumer compiled, linked and ran. Replay matched
99 cases across all 31 caller starts, with 594 original real
dependency entries and 120 synthetic host frames. CPU, FLAGS and
full RAM matched, including live pointer rebinding, short-circuit
branches, bad call operands and host stop or transfer.

The comparison starts at the loaded entry with flat A20-off RAM
and immutable code. Reached stack and far data frames must fit their
segment. Native activation, display and Guard effects are outside the
test. This patch makes no census or accounting change.

The commit carries the maintainer author placeholder. Re-attribute
the Writer before release.
