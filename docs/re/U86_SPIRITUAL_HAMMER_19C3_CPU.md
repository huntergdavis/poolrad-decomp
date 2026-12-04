# U86 +19C3 Spiritual Hammer

Census row 510, `OVL_0086_19C3`, is modeled by
`pr_u86_spiritual_hammer_19c3_cpu` in
`src/recovered/overlay_u86_spiritual_hammer_19c3_cpu.c`.
The +3599 installer binds 0096:00C0 at DS:6BF4/6BF6 with the
segment fixup at +359D. The +0EBD dispatcher selects that cell for
spell ID 28. The 70 executable bytes have 36 instruction starts and
end with `RETF` at +1A08. The following literal belongs to +1A16.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U86 [19C3h,1A09h), GAME.OVR [289DBh,28A21h) | `273751dc554a3001005f292e7bd2ed0654c1a771a5e107e5eec4cbcb7f6959ee` |

The caller supplies the live spell ID, four scalar bytes and a
StrLoad copy of the empty +19C2 literal to +08C3. After return
it pushes effect 17h, rereads the target segment and offset from
live DS:6C97/6C95 in that order, and sends the target with a nil
secondary pointer and mode 0 to the effect dispatcher at 00B0:0025.
Preserving the read and push order matters when the active stack
aliases the target fields.

The flat A20-off model composes raw +0B0B StrLoad. Both +08C3
and the reached effect dispatcher use synthetic host frames.
The actual +0000 dispatcher has a named gap for effect 23.
Code and literal are immutable and reached stack frames do not
wrap their segments. Native overlay loading, effect execution,
display state and live spell reachability remain unverified.

The Unicorn replay matched full CPU, flags and RAM in 24 cases
covering all 36 starts, 39 ordered host frames and 23 original StrLoad
executions. Cases cover live target and DS replacement, target-word
aliases during pushes, relocated stacks and return frames, relocated
bindings, and reached stops and transfers. Existing StrLoad and
adjacent +1499 status regressions passed.
