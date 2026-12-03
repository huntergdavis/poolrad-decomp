# U5E +0000 party member setup

Census row 307, `OVL_005E_0000`, is modeled by
`pr_u5e_member_setup_0000_cpu` in
`src/recovered/overlay_u5e_member_setup_0000_cpu.c`.
The original U2F member loop calls 0068:0025 at +00D3
with the current member pointer. Its segment fixup is
at +00D6 and the continuation at +00D8. The stub resolves
to this one body. Its own initialization, die roll, and
range checks establish game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U5E [0000h,0123h), GAME.OVR offset 75771 | `44ea1f12e71a47e54bf50ecb266000cebefb6c53d922ed0499353356141339f3` |

The 291-byte body has 94 instruction starts and three
far relocations at +0061, +0095, and +00A2. RETF 4 at
+0120 ends this body immediately before +0123.

The caller saves the child pointer from member +0108h,
initializes child bytes 0, 1, 2, 8 and 4, and passes the
member to the synthetic +0D23 boundary (RETF 4). It then
loads member +00A2h into DS:681Ah, clears DS:681Dh, and
dispatches sidecar group 12h through U9E :002F → +02FA.
Raw +0E52 computes the byte written to member +0114h.
Member +006Bh supplies child byte 5.

If member +010Dh is zero, child byte 3 is cleared. On
the rolling path, raw resident :1168 supplies the signed
modifier and raw U9E :0048 → +0DE3 rolls 1d6. The sum
is stored as a byte and clamped to at least one using a
signed comparison. Bit overlap with the word at +0596h
of the DS:49D6h object can subtract six. A final signed
test clears results outside 0..20. Raw +0123 runs its own
group 12h call and returns the byte written to child +6,
using the member's live child pointer after it returns.

The profile uses flat A20-off RAM, immutable loaded
code and literals, and stack-contained return pairs.
Both actual +02FA entries require SP 0196h..FFF6h and
the inherited loaded overlay bindings. The caller
preserves modifier and dice budgets, callee stops,
transfer state, and the pending indirect dispatch
before its handler call. The synthetic +0D23 effects,
handlers past pending dispatch, and live party setup
remain outside the verified slice.

The focused original-byte comparison covered 42 cases,
all 94 caller instruction starts, and 40 synthetic host
frames. Reached CPU and RAM matched with four inherited
AF-only differences: two pending group dispatches and
two stops immediately after the +0123 shift (its bad
group stub and the second group's reached SP guard).
Cases exercised post-host frame relocation, RNG state
aliasing the saved modifier, and reevaluation of the
live child pointer. Five existing dependency CTests
passed for +0123, +0E52, +02FA, dice, and the resident
modifier.
