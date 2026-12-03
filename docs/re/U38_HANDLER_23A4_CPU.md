# U38 +0x23A4 slot 85 handler

`pr_u38_handler_23a4_cpu` in `src/recovered/overlay_u38_handler_165d_cpu.c`
models U38 public entry 71. U9E dispatch slot 85 at DS:[697C] maps
through `0041:0183`.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x23A4,0x23C2), file offset 69631 | `23bdf12714731e6096b6388aa0d14f0ed327e72a6da1297aac9e7b1d50dd82c9` |

The unique 30-byte body has 12 instruction starts and no segment
fixups. It loads the caller's actor, follows +108h, and pushes the
live far character pointer at +0Ah/+0Ch. It preserves AH and flags
while setting AL to 1. PUSH CS and near CALL enter +2122 with return
IP 23BEh and RETF 6 cleanup. The wrapper then pops BP from the reached
stack and returns with RETF 0Ah.

The selector and character pointer route to the game-evidenced
+2122 body, where selector 1 takes the lower-selector path at +212D.
The neighboring +23C2 entry selects 2 and takes the other path.
+2122's character-field effects and +2002 selection calls support
the gameplay classification. The historical +23A4 registry label
remains `game_or_other_library_unresolved`.

The profile uses flat 1 MiB A20-off RAM, 16-bit effective offsets,
physically contiguous LES reads, and stack-contained reached return
IP/CS pairs, including after host frame changes. +2122 uses a
synthetic host callback in this oracle. Full callee effects and
live gameplay reachability remain unverified.

Fourteen pinned original-byte cases matched all CPU words, full
RAM and the reached call frame, with exact flags and all 12 caller
instruction starts covered. Cases include both FFFEh LES seams,
A20 and live stack aliases, absent/refusing callee, changed CS/IP,
and host-edited or relocated return frames. Twelve existing sibling
comparisons and their stop controls also passed.
