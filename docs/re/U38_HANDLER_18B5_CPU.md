# U38 +0x18B5 slot 76 handler

`pr_u38_handler_18b5_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 62. U9E dispatch slot 76 at DS:[6958] maps
through stub `0041:0156`. The registry identifies a game-evidenced
callable. This handler uses the existing slot, append, and effect
functions as callees.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x18B5,0x1928), file offset 66832 | `1d451fd7d2299d1313dceff156a53f00040964f355870e67dc1c1c8fc42c7524` |

The 115-byte body occurs once in GAME.OVR and ends at RETF 0Ah.
The next public entry is +0x1935, after 13 intervening data bytes.
The wrapper follows the supplied record's +0x108 pointer, publishes
the target in DS:[6826/6828], and obtains its slot through U3C6 +0x0C5F.
It appends key 4Bh and the slot result to the caller record, then
key 3Ah to the target. Finally it passes selector 3Ah, the target,
a nil second record and mode zero to relocated U9E :0025.

The first three calls validate the loaded stubs and compose the raw
getter and both U9E +0x0E52 appends with their existing budgets.
The final dispatch receives its original frame through the host.
Flat 1 MiB A20-off RAM, immutable relocated code, and nonwrapping
return frames define the profile. Live game reachability and the
dispatched effect remain unverified.

Thirteen original-byte Unicorn comparisons reached all 45 caller
instruction starts and matched CPU, full RAM, and the host frame.
The original getter, append and GetMem ran in the oracle. Cases
covered list aliases, the A20 seam, slot and link limits, exhaustion
during the second append, a binding guard, and final host stops and
transfer. The final effect used a synthetic callback.
