# U86 Snake Charm caller at +190F

Census row 509, `OVL_0086_190F`, is one game-owned far callable.
Spell ID 27 selects DS:6BF0/6BF2 at dispatcher +0EBD. Installer
+358C..+3595 writes stub 0096:00BB, with its segment operand at
+3590 backed by GAME.OVR fixup +2AA33. Sheep Recall 364006 records
the original installation and zero arrivals in retained captures.

The original occupies U0086 [190F,19C2), GAME.OVR [28927,289DA),
179 bytes and 67 starts through plain RETF at +19C1. SHA-256
`7f597043c4b7f2f7b29b146103ba17ae3d043286eb07f372143db0c63ed48b2d`.
The following zero-length Pascal literal belongs to the next routine.

`src/recovered/overlay_u86_snake_charm_190f_cpu.c` walks the live far
list and admits type 0Eh nodes whose unsigned cost fits the remaining
caster budget. It debits that cost, increments the byte target count
and appends the far pointer. It rereads the live node and link after
the writes. The caller copies the original message with raw SYSTEM
StrLoad and reaches +08C3 with the live spell ID. The bounded model
stops at +193B before processing a non-null node beyond the node limit.

Pinned original-byte replay matched CPU, FLAGS, full RAM and ordered
worker frames in 25 cases across all 67 starts, with 333 node visits,
19 original StrLoad executions and 17 synthetic worker frames.
Coverage includes empty and mixed lists, zero-cost nodes, unsigned
budget equality, count wrap, a target-slot write aliasing the live
link, cycle limits, relocation, A20, stops and transfers. A strict
public-header consumer compiled, linked and ran.

Replay starts at the loaded entry under flat A20-off RAM with immutable
code and bounded reached stack frames. The +08C3 worker is synthetic.
Native C loading and activation, downstream charm effects, display and
EGA remain unverified. One bounded callable is eligible on merge.
Strict full-C credit is zero.
