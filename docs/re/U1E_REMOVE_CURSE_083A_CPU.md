# U1E +083A Remove Curse

Census row 71, `OVL_001E_083A`, is modeled by
`pr_u1e_remove_curse_083a_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
Option 7 of the original U1E +09D7 menu enters through +0BE1
PUSH CS and +0BE2 CALL and returns to +0BE5. The inventory
curse check, spell prompt, and selected-character effect handoff
confirm game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [083Ah,090Ah), GAME.OVR offset 19889 | `f4f7c1f5b84c156e916b4562f8ae228bfc4a87255386daddfec368889997717e` |

The unique 208-byte body has 72 instruction starts and four
relocations. It ends with argument-free RETF at +0909, followed
by two Pascal literals used by +0928. It scans the live member's
inventory from +C8/+CA through item links +2A/+2C for a nonzero
marker at item +36h. On a miss it calls raw resident :2199 for
sidecar type 24h. The inventory visit cap stops before the next
eligible node at +0871. The sidecar cap inherits the raw lookup's
loopback stop at :21B9.

A double miss reaches the notice at +0013 through raw StrLoad.
A hit or uppercase Y from the notice reaches the +00BF
confirmation with fee word 3500. An uppercase Y there copies
the current member pointer from DS:5D92/5D94 to DS:6C95/6C97,
then invokes the relocated U86 :004D stub for +2540.

The flat A20-off profile uses immutable relocated code and
stack-contained return pairs. Hosts supply RETF 4 for the
notice, RETF 6 for confirmation, and plain RETF for the U86
effect. UI, payment, U86 effect behavior and live reachability
remain outside the verified slice.

Thirty-seven pinned original-byte comparisons executed the
caller, raw lookup, and raw StrLoad. All 72 caller starts were
reached with exact CPU14, flags, full RAM, and ordered host
frames. Cases include both budgets, pointer aliases, reached
binding and transfer stops, changes to the live member and
stack, and offset and A20 wrap. The +0928 sibling replay passed
all 27 cases. Both existing dependency CTests passed.
