# U38 +0x2EDA shared dispatch handler

`pr_u38_handler_2eda_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 111. Stub `0041:024B` maps U9E slots 128,
129, 130, 133, 134, 136, 138 and 139 to one game callable. It follows
+2C1C in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2EDA,0x2F4B), file offset 72501 | `e75c9f7ebfcd4235a1a5a11b6d77ae544c0bd64a3c3f8ade8c5fac454757ecd3` |

The unique 113-byte body has 47 instruction starts and three fixups.
Nonzero mode passes a nil item and the live record byte +3Dh to
U9E +0026. Zero mode appends type +3Dh via +0E52, reloads the
original local pointer and its current type byte, then passes that
type, the actor and a nil item to U9E +0000. The epilogue uses
RETF 0Ah.

All three dependencies use existing raw models. The dispatcher
executes its supported slots and retains its slot 1..139, entry
SP 0200h..FFEEh, live-binding and alias contracts. An out-of-domain
type stops at the reached dispatcher entry. Recursive or unresolved
slots stop before its indirect LCALL. Removal retains its reached
entry SP 0040h..FFF2h and pending-dispatch stop. The model preserves
reached state at binding, budget and transfer stops. This covers the
caller within the raw dependencies' profiles. Full dynamic closure
and live gameplay reachability remain open.

Twenty-eight pinned original-byte comparisons reached all 47 caller
starts. The oracle runs original append, removal, dispatcher and
admitted test handlers, with boundary checks before unresolved
effects. CPU14 and full RAM match with 10 inherited AF-only differences
from dispatcher SHL. Cases cover supported returns, recursive gaps,
live table and type changes, triggered bounds, heap alias transfer,
and removal through unlink/free or pending dispatch. The existing
dispatcher CTest passed, and sibling +2C1C/+2730 passed 55 comparisons.
