# Unit 0x38 public entry 35: two-stage target handler at +0x1086

## Scope and provenance

This is a hand-written C translation of the reachable wrapper, not a new
identity or credit claim. The pinned-main premise check found only the
uncredited generated VM body `src/recovered/batch16b/vm_ovl_0038_1086_cpu.c`,
`strict_full_c=0`, and the U9E dispatcher's slot-41 named gap. No credited
identity, hand-written C translation, or focused 1086 test was present.

Sheep Recall query `OVL_0038_1086 routine translation` found no earlier 1086
implementation. It reused the translation-first scope
(`sheep-recall:chunk:317122`, `sheep-recall:chunk:317059`,
`sheep-recall:chunk:317061`) and the lift-as-oracle boundary
(`sheep-recall:chunk:415965`). The repository's +0x2BC8 wrapper supplied the
callback pattern; the 1086 bytes and both selector calls were independently
checked.

| Ignored local input or original span | Evidence |
| --- | --- |
| `GAME.OVR` | 206,105 bytes; SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| `START.EXE` | 65,231 bytes; SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1086,0x10C1) | File [0xFCE1,0xFD1C); 59 bytes / 24 instructions; SHA-256 `57814ae9517b0228e944dfed658634327392f6cc64275741c78facd62b103c5e` |

The overlay entry table has the sole public alias 35 at +0x1086. The U9E
dispatcher indexes stub `0041:00CF` at slot 41. There are no loader fixups in
this wrapper.

## Exact behavior and dependency boundary

`pr_u38_handler_1086` translates every reachable wrapper instruction over the
existing 1 MiB A20-off RAM and 14-field CPU profile. It calls the translated
+0x101D selector with the active character pointer from `DS:5D92/5D94`. If the
first result is null, the wrapper returns. Otherwise it **rereads** the active
pointer and calls +0x101D again.

The second result is not null-gated. The wrapper reads its byte at `+0x32` and
returns when that byte is nonzero. Consequently, a null second result reads
linear address `0x0032`. If the tested byte is zero, the wrapper pushes entry
argument words `[BP+0x0E]` and `[BP+0x0C]`, sets `AL=0x64` while retaining AH,
pushes CS, and near-calls the distinct +0x0FAC helper. A null second result
therefore supplies threshold word `0x0064` when linear `0x0032` is zero.
+0x0FAC returns with `RETF 6`; every normal wrapper path exits with `RETF 10`.

The two +0x101D calls compose the existing hand-written selector and expose its
resident +0x2E8B callback. +0x0FAC remains a separate 113-byte lifted helper
without a hand-written full-C translation, so `pr_u38_1086_dispatch` supplies
its call-entry effects. A successful dispatch applies `RETF 6`; a refused
selector or dispatch callback returns `PR_U38_1086_CALL_ABORT` with the pending
frame and without rollback.

## Verification

`tests/recovered/test_overlay_u38_handler_1086.c` passes with C11
`-Wall -Wextra -Wpedantic -Werror` and ASan/UBSan. It covers first-result null,
second-result null with both values at linear `0x0032`, nonzero and zero second
target bytes, the active-pointer reread, exact +0x0FAC arguments and threshold
words, both callback aborts, and invalid arguments.

`tests/recovered/check_overlay_u38_handler_1086.py` executes the original 59
wrapper bytes and the original 105-byte +0x101D selector in Unicorn. It
intercepts only the loaded resident +0x2E8B entry and +0x0FAC. Forty-five cases
compare the complete 1 MiB RAM, all 14 CPU fields, and ordered six-word resident
and five-word +0x0FAC entry frames. The matrix covers all five return routes,
DS/SS alias, 16-bit stack wrap, and three loaded resident segments.

No native game capture was needed or run. Full +0x0FAC effects, reached game
caller state, live gameplay integration, and end-to-end native parity remain
unverified. This change adds **zero** credited routines and **zero** verified
identities pending independent review.
