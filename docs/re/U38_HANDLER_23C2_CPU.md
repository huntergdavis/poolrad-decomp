# U38 +0x23C2 slot 86 handler

`pr_u38_handler_23c2_cpu` in `src/recovered/overlay_u38_handler_165d_cpu.c`
models U38 public entry 72. U9E dispatch slot 86 at DS:[6980] maps
through `0041:0188`.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x23C2,0x23E0), file offset 69661 | `6449872ce0317073774b9d9a78fbfa478ac43711f766c821a3881e6befb89085` |

The unique 30-byte executable body has 12 instruction starts and
no segment fixups. The 12 trailing data bytes end at +23EC. It loads
the actor from SS:[BP+0Ch], follows +108h and pushes the live far
character pointer at +0Ah/+0Ch. MOV AL,2 preserves AH and flags.
PUSH CS and near CALL enter +2122 with return IP 23DCh. After the
callee's RETF 6, the wrapper pops BP from the live stack and
executes RETF 0Ah.

The +23A4 and +23C2 bodies differ in the selector immediate and the
relative CALL displacement. Each has its own public dispatch slot.
Original-prefix execution reached the first external call at +2139
(resident :1037) for selector 2, and at +2166 (SYSTEM :0B25) for
selector 1. The game-evidenced +2122 character and selection path
supports gameplay ownership. The historical +23C2 registry label
remains `game_or_other_library_unresolved`.

The profile uses flat 1 MiB A20-off RAM, 16-bit effective offsets,
physically contiguous LES reads and stack-contained reached return
IP/CS pairs, including after host frame changes. The wrapper oracle
uses a synthetic +2122 callback. Full +2122 effects and live gameplay
reachability remain unverified.

Fourteen pinned original-byte cases matched CPU14, full RAM, and the
reached call frame with exact flags and all 12 caller starts.
They cover both FFFEh LES seams, A20 and live stack aliases, absent
or refusing host, changed return CS/IP and moved or edited outer
frames. Twenty-six existing sibling comparisons and their stop
controls passed on the same rebuilt module.
