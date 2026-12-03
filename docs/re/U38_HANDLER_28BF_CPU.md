# U38 +0x28BF slot 103 handler

`pr_u38_handler_28bf_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 87. U9E dispatch slot 103 at DS:[69C4h] maps
through `0041:01D3`. The registry counts the stub and body as one game
callable. It follows +2866 in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x28BF,0x2901), file offset 70938 | `b07f5ed32c9976fa08b3c3b1bb8d6b084a9cc3124ee5f6b326851223d9afc304` |
| Pascal literal [0x28A5,0x28BF) | `0662203d90915ebffa3b3a358b6bda1805314852320d2e72b7f299937858a5c3` |

The unique 66-byte body has 27 instruction starts and fixups at
+28DC, +28F4 and +28F9. It clears byte +4 through the first far
pointer, then calls U3C6 :007F/+1298 with the live actor and low
argument bytes 3 and 0 in push order. It reloads the actor, pushes
selector 3, copies the literal through SYSTEM StrLoad, and hands
the resulting frame to U9E :0057/+0F06. The outer epilogue uses
RETF 0Ah.

The oracle runs original +1298 and its folded entries, and original
StrLoad. Synthetic hosts implement +0996 and :0057 with their original
frames and RETF 8 and RETF 0Ah respectively. Raw +1298 inherits its
code guards and DOSBox-X LES/flag profile with contiguous RETF.
The outer profile uses flat 1 MiB A20-off RAM, immutable relocated
code/literal, separate state, and stack-contained reached return IP/CS
pairs, including after host changes. Full host effects and live
gameplay reachability remain unverified.

Twenty-three original-byte comparisons reached all 27 caller starts
and matched CPU14, full RAM and both reached host frames. The 21
AF-only observations at +0996 follow the inherited DOSBox-X normal/386
SHL profile versus Unicorn. Cases cover slot lookup, both host stops,
relocated frames, the outer LES seam, pointer and raw return-pair
aliases, A20 and binding failures. The +2866 and +2730 caller suites
passed 52 comparisons, and the existing +1298 suite passed 2,455 checks.
