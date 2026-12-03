# U38 +0x19D9 slot 78 handler

`pr_u38_handler_19d9_cpu` in `src/recovered/overlay_u38_handler_1399_cpu.c`
models U38 public entry 64. U9E dispatch slot 78 at DS:[6960]
maps through stub `0041:0160`. The registry identifies a distinct,
game-evidenced callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x19D9,0x1A19), file offset 67124 | `e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938` |

The 64-byte body occurs once in GAME.OVR. The single segment fixup
at +0x19F1 binds the U9E :008E stub for +0x1869. The call passes
the caller record and its byte +11Bh. A nonzero AL returns directly.
On zero, the wrapper forwards the live record and the other
argument's byte +3 to U38 +0x001F with key 4Eh and word one. It
stores the gated append result locally and returns with RETF 0Ah.

The probe receives the original far frame through a host callback.
The existing raw +0x001F composes the append and GetMem with its
existing limits. The profile uses flat 1 MiB A20-off RAM, contiguous
LES reads, immutable relocated code, and the append's frame bounds.
The full probe effects and live gameplay reachability remain unverified.

Fourteen original-byte Unicorn comparisons matched CPU, full RAM,
and the probe frame, reaching all 26 caller instruction starts.
The oracle ran the original gated append, append, and GetMem with
a synthetic probe. Cases covered both outcomes, actor and item
retargeting, effective-offset and A20 seams, heap and link stops,
probe absence or refusal, and changed return. The +1399 parity
and transfer regressions and +001F semantic checks passed.
