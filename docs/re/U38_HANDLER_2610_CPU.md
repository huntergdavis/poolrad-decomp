# U38 +0x2610 slot 95 handler

`pr_u38_handler_2610_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 79. U9E slot 95 at DS:[69A4] maps through
`0041:01AB`. The registry counts the stub and body as one game
callable. It follows +2556 in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2610,0x264B), file offset 70251 | `37f415d90bba2b117ab2e54e4e516fb872666fa160e6537cb12ed91110714b34` |
| Pascal literal [0x2605,0x2610) | `095a90f713555df4530f7b65abc167913bbd989a9ac89489bc059ee02adf516d` |

The unique 59-byte body has 24 instruction starts and one segment
fixup at +263F. It clears byte +4 through the first far pointer,
then loads the actor pointer and compares its byte +010D to zero.
A nonzero value pushes the actor and AX with AL set to 6, copies
the literal to SS:BP-0Bh through SYSTEM StrLoad at +263C, and calls
U38 +0058 at +2642 using PUSH CS and a near call. The epilogue
restores SP/BP and performs RETF 0Ah.

The model runs raw StrLoad and supplies the exact reached +0058 frame
to a host callback. A missing or refusing callback preserves reached
state, and a changed return target reports a transfer. The profile
uses flat 1 MiB A20-off RAM, separate CPU/RAM, immutable relocated
code and literal, and stack-contained reached return IP/CS pairs,
including after host frame changes. The oracle synthesizes the +0058
effects and RETF 0Ah. Its nested display chain and live gameplay
reachability remain unverified.

Nineteen comparisons against the pinned caller and original StrLoad
covered all 24 caller instruction starts with exact CPU14, flags,
full RAM and notice frames. Cases include both paths, a clear that
aliases the gate or actor pointer, the LES linear seam, A20 aliases,
malformed bindings, host stops, a transfer and a relocated host frame.
