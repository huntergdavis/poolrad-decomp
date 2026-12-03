# U38 +0x23EC slot 87 handler

`pr_u38_handler_23ec_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 73. U9E dispatch slot 87 at DS:[6984] maps
through `0041:018D`. The registry identifies a distinct game callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x23EC,0x2490), file offset 69703 | `009714765585a5b4a4dfeafb8b98082e7a4f3d706c9e2aeb77529926e33e6328` |
| Pascal literal [0x23E0,0x23EC) | `bea1b3bfa4a0018e5bb49163640322cd790d7378d1ea686d8d6ecd2e277f8dfb` |

The unique 164-byte body has 66 instruction starts and six segment
fixups. It publishes the actor's target at DS:[6826/6828] and looks
up sidecar key 32h. A hit returns after the lookup. A miss appends
key 32h with word 3840h and bytes FFh and 1, then rolls 1d6 and
appends key 39h with word A8C0h, the roll times 16 plus 15, and 1.
It copies the literal through SYSTEM StrLoad and opens the resident
window using the live target. The epilogue restores SP and BP and
uses RETF 0Ah.

The wrapper composes raw resident +2199, U9E +0E52/GetMem,
U9E +0DE3/SYSTEM random, and StrLoad. Lookup, per-append heap/list
limits and dice/SYSTEM limits preserve reached state. The profile
uses flat 1 MiB A20-off RAM, immutable relocated code and literal,
distinct CPU/RAM/IO and stack-contained reached return IP/CS pairs,
including after a host changes the window frame. The only host
callee is the resident :16EC window. Full window effects and live
gameplay reachability remain unverified.

Twenty-four pinned original-byte Unicorn comparisons reached all
66 caller instruction starts and all six dice outcomes. CPU14,
full RAM, and host frames including the copied literal matched
with exact flags. Cases include lookup hit/miss and cyclic stop,
second-append walk stop, heap exhaustion, dice limit, malformed
bindings, A20 aliases, window refusal and transfer, and host-edited
SS:SP and BP. All 82 existing shared-module comparisons passed.
