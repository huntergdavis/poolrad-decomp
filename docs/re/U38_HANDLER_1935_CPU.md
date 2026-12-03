# U38 +0x1935 slot 77 handler

`pr_u38_handler_1935_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 63. U9E dispatch slot 77 at DS:[695C] maps
through stub `0041:015B`. The registry identifies a distinct
game-evidenced callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1935,0x19D9), file offset 66960 | `01c6fde8e8da168ee961fd17f877bb89be4e113ba404061d475825361fa90de0` |
| Pascal literal [0x1928,0x1935), file offset 66947 | `19afd4885d641fec41f94e16c49d79cfe1289f4a88e136b38bf4f232e81a1004` |

The 164-byte body occurs once in GAME.OVR and has six call-segment
fixups. It publishes the target at DS:[6826/6828] before comparing
target byte +10h against 13h. An unsigned value at or above 13h
returns directly. Below that value, it appends key 4Ah with word
zero and the slot index, appends key 3Ah to the target, and dispatches
effect 3Ah. It then rereads the target, loads the CS:[1928] literal
into the local buffer, and calls the resident window. Both paths
restore SP and BP and use RETF 0Ah.

The byte-identical target-push through effect-call sequence shares
the +18B5 implementation. The model composes the raw slot getter,
both appends, and StrLoad, using host frames for U9E :0025 and
resident :16EC. Flat 1 MiB A20-off RAM, immutable relocated code and
literal, and nonwrapping return frames define the profile. Live
reachability and full host effects remain unverified.

Twenty original-byte Unicorn comparisons matched CPU, full RAM,
and host frames, reaching all 64 caller instruction starts.
The oracle ran the original getter, append, GetMem, and StrLoad
with synthetic effect and window callbacks. It covered both gate
outcomes, alias and A20 edges, live retargeting, heap and walk stops,
binding guards, host refusal, and changed returns. All thirteen
existing +18B5 original-byte cases still matched.
