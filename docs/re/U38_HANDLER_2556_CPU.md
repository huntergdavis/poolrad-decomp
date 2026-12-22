# U38 +0x2556 slot 91 handler

`pr_u38_handler_2556_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 76. U9E dispatch slot 91 at DS:[6994] maps
through `0041:019C`. The registry identifies a distinct game callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2556,0x25A2), file offset 70065 | `c22d21cf383de60217d841a6e8d46f6e3c0fa18c5289dac8469149a471066bba` |
| Pascal literal [0x2548,0x2556) | `19e0b5fee221a99ccdcd95e59ebe0f6a11fb79ccf227440b2f59c8dbd726fde0` |

The unique 76-byte body has 35 instruction starts and two segment
fixups. When DS:[681Bh] is 0Fh, it calls the raw +0000 helper with
selector zero, copies the literal through SYSTEM StrLoad, and
opens the resident window on the caller's actor. On other states
it calls +0000 only when bit 2 of DS:[6819h] is set. The helper
clears DS:[6817h/6818h]. The epilogue restores SP/BP and uses
RETF 0Ah.

Both helper calls use PUSH CS followed by near CALL and expect
RETF 2. A changed helper return stops with the reached CPU and RAM.
A malformed reached near binding stops with the argument and CS
already stacked. The profile uses flat 1 MiB A20-off RAM,
immutable relocated code and literal, separate CPU/RAM and
stack-contained return IP/CS pairs, including after host frame
changes. The resident :16EC window uses a synthetic host callback.
Full window effects and live gameplay reachability remain unverified.

Seventeen pinned original-byte comparisons reached all 35 caller
starts and matched CPU14, full RAM and reached window frame/literal
with exact flags. The oracle executes original +0000 and StrLoad.
Cases cover all three paths, binding and host stops, A20 aliases,
the outer return at FFFCh, a moved window frame, and a stack alias
where the helper's clear changes its return IP.

Identity argument: see [U38_SHARED_HANDLER_IDENTITIES.md](U38_SHARED_HANDLER_IDENTITIES.md).
