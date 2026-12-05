# U86 Remove Curse caller at +2540

Census row 525, `OVL_0086_2540`, is one game-owned far callable.
Sheep Recall 364226 establishes two original ingress routes through
stub 0096:004D. The temple caller U001E:+083A reaches it at +0901,
and the U0086 dispatcher selects it for spell ID 43 through
DS:6C30/6C32, installed at +365C..+3665. The retained captures
recorded installation and zero arrivals.

The original occupies U0086 [2540,25F3), GAME.OVR [29558,2960B),
179 bytes and 63 starts through plain RETF at +25F2. SHA-256
`f982243ed572f52d0de4f711fceb8194712a6bdd55b85ba0dce848b265b6dd69`.
The following Pascal string belongs to the Bestow Curse caller.

`src/recovered/overlay_u86_remove_curse_2540_cpu.c` requests lookup
of member effect 24h. A hit selects the member message. A miss walks
the live target's inventory, clears the first nonzero item curse byte
at +36h and selects the item message only if the live change latch
remains set. It rereads the current item and link after the write.
Either display branch copies the original Pascal string through raw
SYSTEM StrLoad. The bounded walk stops at +25A1 before an item beyond
the configured limit.

Pinned original-byte replay matched CPU, FLAGS, full RAM and ordered
frames for 29 cases across all 63 starts, with 43 visited items,
17 original StrLoad executions and 42 synthetic lookup/display frames.
Coverage includes member hits, empty and cyclic inventories, first
match, exact and exhausted traversal limits, changed target and stack
bindings, the curse-byte alias of the display target, A20, stops and
transfers. A strict public-header consumer compiled, linked and ran.

Replay starts at the loaded entry with flat A20-off RAM, immutable
code and literals, and bounded reached frames. Member lookup and
display outcomes are synthetic. Native C loading, activation,
member effect removal, display and EGA remain unverified.
One bounded callable is eligible on merge. Strict full-C credit is zero.
