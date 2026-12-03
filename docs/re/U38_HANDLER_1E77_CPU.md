# U38 +0x1E77 slot 84 handler

`pr_u38_handler_1e77_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 70. U9E dispatch slot 84 at DS:[6978] maps
through `0041:017E`. The registry identifies a distinct game callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1E77,0x2002), file offset 68306 | `eadd61aa6a5ca66f960f4bc52a0bb73c7b04bfcad0bc7186890b240c3fb10d30` |
| Pascal literal [0x1E63,0x1E6C) | `ecf2d9f1efdae0ae599a5760013f45c911ac4bd6b435fe6d4405ac0cfb35f5d8` |
| Pascal literal [0x1E6C,0x1E77) | `b127bbf97810d0335589c0e504966db2639e7af40d04faa1ae2f4c04343d3b86` |

The unique 395-byte body has 144 instruction starts and 19 segment
fixups. It publishes the target, loads its two getter bytes, and
tests the U5E :0048 gate. U3C2 :0039/+0422 then tests the line using
the source coordinates, live stack output cells and range word,
and map pointer DS:[6716/6718]. Either zero result returns. On
success, the body displays the comparison, writes DS:[681B] = 0Ah,
and passes the signed actor byte +10Eh times 128 plus 12 in the
notification frame. A live sidecar key 0Bh hit dispatches that
effect index. The epilogue restores SP/BP and uses RETF 0Ah.

The raw U3C6 getters, U3C2 line chain, SYSTEM StrLoad and resident
+2199 retain their existing limits. Actual reached getter SP must
be in [0020h,FFF8h] and line entry SP in [0054h,FFE8h], including
after host frame changes. With balanced returns the line entry
SP is outer SP minus 2Eh modulo 64 KiB. The line model retains its
stack/code-alias guard. The profile requires flat 1 MiB A20-off RAM,
immutable relocated code and literals, and stack-contained return
IP/CS pairs. U5E :0048, resident :16EC/:19DE/:1A29, and U9E
:0043/:0084/:0025 use original host frames with synthetic effects.
Full host effects and live gameplay reachability remain unverified.

Twenty-four pinned original-byte Unicorn comparisons reached all
144 caller starts and matched CPU14, full RAM, ordered host frames
and copied literals. Cases cover rejection at either gate, the
sidecar dispatch, signed amounts, stack endpoints and a moved
host frame, binding and budget stops, changed returns, and A20
aliases. The 39 isolated AF-only differences follow the inherited
nonzero-shift conventions at reached getter-related boundaries
and one line-budget stop. Other compared flags were exact.
Fifty-eight existing +18B5, +1935 and +1CAD cases passed.
