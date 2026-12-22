# U38 +0x30A5 record selector handler

`pr_u38_handler_30a5_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 113, next after +2F57 in corrected #1019 order
(audit 7138557725, correction 7138832812). The original U38 +31A2
installer writes `0041:0255` to U9E dispatch slot 132 at `DS:6A38`.
The installer and the handler's character record update establish a
game callable despite the historical unresolved ownership label.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [30A5h,311Bh), file offset 72960 | `87555bc0a67742ce0d25cfb777c911ac4639c5000967bdbd2683f2ec20a5020d` |

The unique 118-byte body has two fixups and ends with RETF 0Ah.
A 24-character Pascal string (25 bytes with its length byte) follows the
return. A nonzero low mode byte
or a match between the low nibble of item +3Dh and actor +A0h
skips the update. Otherwise the caller clears item +34h, reloads
the item pointer and reads the high nibble of its live +3Dh byte.
It sets DS:[6819h] to 8 and calls resident :2B88 when DS:[49F3h] is 5.
After an expected return it pushes the live actor pointer, saved nibble,
and two low-byte zero arguments for U9E +1344. DS:[6821h] becomes 1
after the expected U9E return.

The host sees the resident :2B88 entry and the relocated U9E :007F
stub for +1344, with their reached RETF and RETF 0Ah frames. The
model uses flat A20-off RAM and stack-contained return pairs.
Reached binding, refusal, and transfer stops preserve state. The
comparison uses synthetic callee effects and verifies the caller
across host frame and DS changes. Live reachability and callee
behavior remain unverified by this slice.

Twenty-three pinned original-byte comparisons reached all 41
caller instruction starts with exact CPU14, flags, full RAM, and
ordered call frames. Cases include nibble and mode branches,
a record write aliasing the saved pointer, binding failures,
host relocation and transfer, odd SP, and offset and A20 wrap.
The +2F57 and +2EDA sibling suites passed 57 comparisons with
their inherited AF exceptions. The existing +1168 CTest passed.

Identity argument: see [U38_SHARED_HANDLER_IDENTITIES.md](U38_SHARED_HANDLER_IDENTITIES.md).
