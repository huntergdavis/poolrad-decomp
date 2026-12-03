# U38 +0x2901 slot 104 handler

`pr_u38_handler_2901_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 88, the next missing callable after +28BF in
corrected #1019 order. Original U38 installer instructions starting
at +36D3 set U9E dispatch slot 104 at DS:[69C8h] to stub
`0041:01D8`, which maps to this one body.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2901,0x2915), file offset 71004 | `71ecea0a56fbfad1e4f07ba8e758b127ab286e27d596ed337a51a20de491c8e8` |
| U38 helper [0x0FAC,0x101D) | `7fdce32e9c2572752ae62a3d0dab47f6aec34c857b3e0dfe380465a981b1bce9` |

The unique 20-byte body has 10 instruction starts and no segment fixups.
It pushes the actor, sets AL to 3Ch while retaining AH, and calls +0FAC
with PUSH CS and a near CALL at +290E. +0FAC compares a game die result
against the supplied 3Ch threshold. Original +0FAC branch controls
show the effect path taken at 3Ch and skipped at 3Dh. This and the
installer supply gameplay evidence for the caller, whose historical
classifier still lists ownership as unresolved.

The host receives the original +0FAC frame and applies its effects and
RETF 6. The epilogue pops BP from the reached SS:SP and uses RETF 0Ah.
The profile uses flat 1 MiB A20-off RAM, immutable relocated code,
separate CPU/RAM, and stack-contained reached return IP/CS pairs.
Full +0FAC effects and live gameplay reachability remain unverified.

Fourteen original-byte comparisons covered all 10 caller starts and
matched CPU14, exact flags, full RAM and reached helper frames. Cases
cover host absence and refusal, malformed binding, a changed inner or
outer return, A20 aliases and a relocated stack with clobbered BP.
The existing +2BC8 and +28BF sibling suites passed 53 comparisons.
