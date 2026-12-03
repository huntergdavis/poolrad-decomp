# U1E +0510 Raise Dead

Census row 69, `OVL_001E_0510`, maps to
`pr_u1e_raise_dead_0510_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 menu uses option 6, PUSH CS at
+0BD6, CALL at +0BD7, and continuation at +0BDA. It
reaches one game-owned callable with an argument-free RETF
at +072D. The member status gate, service fee, sidecar keys,
and member stat updates establish gameplay ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [0510h,072Eh), GAME.OVR offset 19079 | `728f4e2488b64cf8f22508094f2772a6bbc5096598a74596f5cf514f79084e76` |

The 542-byte body has 170 starts and four relocations at
+0567, +0589, +05C4, and +05DA. It saves the selected far
member pointer from DS:[5D92h] and eligibility for status 6
or 1 in the live frame. An ineligible member reaches the
notice via +056A. Uppercase Y proceeds to +0590 with a fee
of 5500 even for an ineligible member. Revival requires a Y
from payment and nonzero saved eligibility. The active
frame continues to supply the member after either host call.

The caller sets DS:[681Fh], releases keys 20h then 37h
through U9E :002A → +0026 with the saved member and a nil
item, and clears the flag after both expected returns.
It writes 1, 0, and 1 to member offsets 011Bh, 010Ch, and
010Dh respectively, and decrements Constitution if nonzero.
With post-decrement Constitution at least 14, it divides
the positive HP excess above the baseline by the wrapped
byte class sum when the sum is nonzero. Slot two uses
Constitution minus 14 as its weight. The other positive
signed class levels are doubled above Constitution 15.
At Constitution 17 or higher, subtracting the resulting
loss from HP requires a positive signed slot-two level.

The memory profile uses flat A20-off RAM, immutable loaded
code, and stack-contained return pairs. The notice and
payment use synthetic RETF 4 and RETF 6 boundaries. Actual
+0026 entry SP is checked against 0040h..FFF2h at each call
after any host frame change. The list and FreeMem budgets
and pending indirect dispatch retain their reached state.
Authentic UI and payment effects, execution past pending
dispatch, and live gameplay reachability remain outside
this slice.

The 52 original-byte comparisons reached all 170 caller
starts. CPU state, full RAM and ordered UI frames matched
apart from two inherited AF-only differences at pending
dispatch. Coverage included payment before the saved
eligibility gate, member and frame relocation, both release
stops, actual stack bounds, Constitution thresholds, signed
class levels, byte wrap, and overlap between member fields
and division locals. All 240 comparisons in six existing
U1E sibling suites passed, with eight previously documented
AF-only observations. The existing StrLoad, +0026, and
FreeMem CTests passed.
