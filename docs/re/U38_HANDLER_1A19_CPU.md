# U38 +0x1A19 slot 79 handler

`pr_u38_handler_1a19_cpu` in `src/recovered/overlay_u38_handler_176f_cpu.c`
models U38 public entry 65, U9E slot 79 at DS:[6964] through stub
`0041:0165`. The registry identifies a distinct game-evidenced callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1A19,0x1A4C), file offset 67188 | `b6a4d6dd51c5ce55d7e7546b75a15cbbb3b82f8a2436c67fb522e451f908f3de` |

The full 51-byte body occurs once. It writes 9 to DS:[6819], follows the
caller record's +108h pointer, and pushes the target at +0Ah/+0Ch.
U9E :004D rolls 2d10 and leaves the target words on the stack.
The wrapper forwards the roll and two zero low bytes to U9E :007F
with the live AH in the pushed words, then restores BP and returns
with RETF 0Ah. The segment fixups are +1A3A and +1A46.

The C entry validates the roll binding and composes the existing raw
+0E2E latch, dice and SYSTEM generator with the caller's call budget.
U9E :007F is a host boundary. The flat A20-off profile uses immutable
relocated code and requires reached return IP/CS pairs to fit within
SS:0000..FFFF. Full effect behavior and live reachability remain
unverified. The shared module retains its existing census classification.

Thirteen original-byte Unicorn comparisons matched CPU, full RAM, and
the host frame, reaching all 20 caller instruction starts and observing
nine distinct roll results. Cases included relocated binding, live
write/pointer aliasing, A20 wrapping, roll limits, a binding guard, host
absence or refusal, and changed return. The oracle ran the original
latch, dice and SYSTEM code with a synthetic final effect. All fourteen
existing +176F original-byte cases matched on the same build.
