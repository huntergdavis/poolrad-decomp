# U38 +0x2F57 sidecar dispatch handler

`pr_u38_handler_2f57_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 112, next after +2EDA in corrected #1019 order
(audit 7138557725, correction 7138832812). The original U38 +31A2
installer writes stub `0041:0250` to U9E dispatch slot 131 at
`DS:[6A34h]`, mapping it to U38 public entry 112 (+2F57). This is
one game callable. The resident `RES_00BA_2F57` is a separate routine.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [2F57h,30A5h), file offset 72626 | `170b709bfd126aacdf8975b67a6046e9eea320ccde923bce0e117582c90eb615` |
| U38 [2F4Bh,2F57h), Pascal literal | `26e004e80d1b0979de8b61640adf7b98240d73db6c5e47a28caa9bb4d92d05f2` |

The 334-byte body has eight fixups and returns with RETF 0Ah.
Nonzero mode scans the actor's live sidecar list, decodes type 26h
entries through U9E +110D, tests the actor and decoded pair against
18/100, and calls raw +0026 at the first match. The scan budget stops
before inspecting the next eligible node at +2FA8. Removal inherits
reached entry SP 0040h..FFF2h and its pending-dispatch stop.

Zero mode uses raw U9E +115C and its bounded resident +0BB8 chain.
A changed pair loads the original literal and calls resident :16EC.
If DS:[49F3h] was 5, the caller sets it to 2 and restores 5 after the
expected window return. Either pair result reaches the raw +0E52 append
with the encoded result, after setting DS:[6821h] to 1. The model uses
the flat A20-off profile and stack-contained return pairs. The :16EC
replay is synthetic and exercises the reached frame and its return,
relocation and stop behavior. Live gameplay reachability remains
unverified.

Twenty-nine comparisons against the pinned originals reached all
124 caller instruction starts. CPU14 and full RAM matched with one
inherited AF-only difference at pending removal. The oracle includes
the original decoder, pair replacement and recalculation, StrLoad,
append and removal. Cases include list aliasing and budgets, reached
stub bindings, allocation failure, odd and A20-wrapped stacks, and
window transfer. The +2C1C and +2EDA sibling suites (56 comparisons) and existing U9E
dispatcher and character-pair CTests also passed.
