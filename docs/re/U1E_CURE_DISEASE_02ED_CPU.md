# U1E +02ED Cure Disease

Census row 67, `OVL_001E_02ED`, is modeled by
`pr_u1e_cure_disease_02ed_cpu` in
`src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c`.
The original U1E +09D7 menu reaches it through option 1 at
+0B96 PUSH CS and +0B97 CALL and returns to +0B9A. The spell
prompt, original disease-key table and member sidecar checks
and releases establish game ownership.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U1E [02EDh,03C6h), GAME.OVR offset 18532 | `8977b49c4e52d517a8e195dbd60d6a662fb75fbb1bb01d91ad3ba93a9657bad8` |

The 217-byte body has 75 starts and four relocations and ends
with argument-free RETF at +03C5. Three Pascal literals for +0401
follow. The loops read the live index at BP-0106h and its key
at DS:[0113h+index]. The pinned initial table at expanded
START.EXE [0C8D4h,0C8DAh) supplies keys 1Fh, 22h, 2Bh, 2Ch,
32h, and 39h in that order. Each loop initializes the index
to 1 and compares the live byte with 6 after each pass.

Resident :2199 looks up each key for the current member.
A miss on every pass reaches the +0013 notice. A hit or
uppercase Y from the notice reaches +00BF with fee word 1000.
The caller sets DS:[681Fh] to 1 after confirmation and uses
U9E +0026 to release each key with the current member and a nil
item. It clears the flag after all expected releases return.

Visit budgets stop before the first key at +030E/+0396 or
before a later increment at +030A/+0392. The raw lookup,
release list and FreeMem limits retain their own reached
states. Actual +0026 entry SP 0040h..FFF2h is checked after
host frame changes. Pending dispatch preserves its frame
before the indirect call at +001Eh.

The profile uses flat A20-off RAM, immutable loaded code,
and stack-contained return pairs. The replay runs the original
caller, lookup, StrLoad, release, dispatcher prefix, and FreeMem.
The two UI boundaries use synthetic effects with RETF 4 and
RETF 6 frames. Payment effects, dynamic dispatch execution,
and live gameplay reachability remain outside this slice.

The 46 original-byte comparisons reached all 75 caller
starts. CPU14, full RAM and ordered host frames matched apart
from 3 inherited AF-only differences at pending dispatch. The
cases include a host-reordered table, three stack locals
aliasing table bytes, initialized and later visit stops,
post-host stack bounds, and unrelated effects preserved. All
146 original-byte sibling comparisons and all three existing
dependency CTests passed.
