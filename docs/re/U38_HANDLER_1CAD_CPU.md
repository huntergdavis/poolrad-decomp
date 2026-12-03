# U38 +0x1CAD slot 83 handler

`pr_u38_handler_1cad_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 69. U9E dispatch slot 83 at DS:[6974] maps
through `0041:0179`. The registry identifies a distinct game callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1CAD,0x1E63), file offset 67848 | `8c984ace9a0f459580655707da09108e1906b2464c7f420fabb88e92362a08c7` |
| Pascal literal [0x1C8D,0x1C96) | `6e11baf7c05bffea0d933322ae50f035b7d3a4737e73a8d33c817ae4d7ed32cb` |
| Pascal literal [0x1C96,0x1CA3) | `3816d24f0f4040a3646c3312918cd46b1d9f8c871da3d14c226986185d05be05` |
| Pascal literal [0x1CA3,0x1CAD) | `5d9bb5b8e52a3767ca8d1bc8b32193a13cb4b8e576f38f4ddef5b489c433f7ed` |

The unique 438-byte executable body has 155 instruction starts and
18 call-segment fixups. The 20 trailing data bytes end at +0x1E77.
The body publishes the target at DS:[6826/6828], opens a window,
and passes two live getter values per actor to the comparison
call. Resident lookup key 7Fh gates a walk of the target's
+C8h/+CAh list via links +2Ah/+2Ch. A marked node (+34h nonzero)
with 76h at +2Fh, +30h or +31h triggers the reverse comparison and
publishes the caller's actor as the target. The loop reads the
live link after the match. The final U9E :0043 query may trigger
a notice via PUSH CS and the near call to +0058. The wrapper
restores SP/BP and returns with RETF 0Ah.

The wrapper composes the existing +0BE7/+0C0F getters, resident
+2199 and SYSTEM StrLoad. Host calls receive original frames for
resident :16EC/:19DE/:1A29, U9E :0043 and U38 +0058. The model
uses flat 1 MiB A20-off RAM, immutable loaded code and literals,
separate state and stack-contained reached return IP/CS pairs.
The getter's actual entry SP must be in [0020h,FFF8h], including
after host frame changes. Balanced calls reach the first through
fourth getters at outer SP minus 20h, 22h, 24h and 26h modulo 64
KiB. Getter and lookup limits apply per call. The scan budget
stops at +1D77 before examining the next eligible node. Full host
effects and live gameplay reachability remain unverified.

Twenty-five original-byte Unicorn comparisons reached all 155
caller starts and matched CPU14, full RAM, and ordered host frames,
including copied literals. Cases cover both lookup results, each
match position, callback retargeting and stack changes, getter SP
edges, limits, binding stops, refusal, changed returns, and A20
aliases. The inherited undefined SHL AF difference is isolated to
the two comparison frames and the checked low-SP getter rejection.
The other CPU flags are compared unmasked. Thirty-three existing
+18B5 and +1935 cases passed on the rebuilt module.
