# U38 +0x2866 slot 102 handler

`pr_u38_handler_2866_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 86. U9E dispatch slot 102 at DS:[69C0h] maps
through `0041:01CE`. The registry counts the stub and body as one game
callable. It follows +2730 in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2866,0x28A5), file offset 70849 | `1a1e48462a2f074b55cadd681c95ee727bd3257aa4d9babb6c4fc3f511fa03d9` |
| Inter-entry tail [0x28A5,0x28BF) | `0662203d90915ebffa3b3a358b6bda1805314852320d2e72b7f299937858a5c3` |

The unique 63-byte routine has 26 instruction starts, ending with
RETF 0Ah at +28A2. The fixup at +287D binds the U9E :008E probe
for +1869. The probe receives the caller's actor and its byte +32h.
A nonzero AL goes to the epilogue. On zero, the caller reloads the
actor, passes type 66h, the first pointer's byte +3, and word one
to raw U38 +001F, then stores its return AL in the live local.

The oracle synthesizes the probe with its original far frame and
RETF 6, and executes original +001F, U9E append and SYSTEM GetMem.
The profile uses flat 1 MiB A20-off RAM, contiguous LES, separate
state, immutable relocated code and reached stack-contained return
IP/CS pairs. The inherited +001F SP range is 0040h..FFF2h at the
actual reached entry, including after host changes. Budgets and
stops preserve the reached state. Original probe effects and live
gameplay reachability remain unverified.

Twenty-five original-byte comparisons reached all 26 caller starts
and matched CPU14, exact flags, full RAM and reached probe frames.
Cases cover both probe outcomes and append gates, live pointer and
frame changes, the LES seam, A20, transfer from a return-pair alias,
and bounds at 003Fh, 0040h, FFF2h and FFF3h. The +2730 and +23EC
sibling suites passed 51 comparisons with their existing flag profiles.
