# U1E +0249 Cure Blindness

Census row 66, `OVL_001E_0249`, is modeled by
`pr_u1e_cure_blindness_0249_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 menu reaches it through option 0 at
+0B8B PUSH CS and +0B8C CALL and returns to +0B8F.
The original service prompt, active-character lookup and
type-21h release establish game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0249h,02CFh), GAME.OVR offset 18368 | `890addb4c132979eee837e1865454067ae9e3ac6786fae83c51cb71deb1da8c4` |

The 134-byte body has 53 starts and four relocations and ends
with argument-free RETF at +02CE. Two Pascal literals used by
+02ED follow. Resident :2199 looks up type 21h through the live
member at DS:5D92. A miss reaches the +0013 notice via raw
StrLoad. A hit or uppercase Y from the notice reaches +00BF
with the price word 1000.

An uppercase Y from confirmation reaches one nil-item release
for type 21h through the loaded U9E :002A stub to raw +0026,
using the current member pointer. The caller keeps the
original DS:[681Fh] state in the replay. The raw +0026 contract
requires actual reached SP 0040h..FFF2h, including after host
frame relocation. The lookup, release, and FreeMem bounds
preserve their reached stop state. Pending dispatch stops at
+001Eh before the indirect handler call.

The flat A20-off profile uses immutable loaded code and
stack-contained return pairs. Notice and confirmation use
synthetic effects with RETF 4 and RETF 6 frames. The replay
executes the pinned caller, lookup, StrLoad, release,
dispatcher prefix, and FreeMem. Payment, dynamic dispatch
execution, and live gameplay reachability remain outside
the verified slice.

Forty original-byte comparisons reached all 53 caller starts.
CPU14, full RAM, and ordered host frames matched with two
inherited AF-only differences at pending dispatch. The cases
include a successful removal preserving unrelated kinds,
prompt and transfer stops, reached stack edges before and
after relocation, case-sensitive responses, list and heap
bounds, and A20 wrap. The three U1E siblings passed 106
comparisons, plus the existing lookup, release, and string
CTests.
