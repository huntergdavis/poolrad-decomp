# U38 +0x1A4C slot 80 handler

`pr_u38_handler_1a4c_cpu` in `src/recovered/overlay_u38_handler_176f_cpu.c`
models U38 public entry 66, U9E slot 80 at DS:[6968] through stub
`0041:016A`. The registry records a distinct game-evidenced callable.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1A4C,0x1A7F), file offset 67239 | `b1f1720911f57985b850a703d5fcf735f80cce37ace7655c4e3e0865d50faedc` |

The 51-byte executable body occurs once. The next public entry,
+0x1AAA, follows 43 data bytes beyond the RETF 0Ah. The executable
and +0x1A19 differ in exactly three immediate bytes. The wrapper
writes 10h to DS:[6819], follows the caller record's +108h pointer,
and pushes the target at +0Ah/+0Ch. U9E :004D rolls 1d4. The wrapper
then forwards the returned AX, target and two zero low bytes to
U9E :007F. The segment fixups are +1A6D and +1A79.

The entry shares the original sequence with +0x1A19, including the
validated roll binding and raw +0E2E latch, dice and SYSTEM chain.
The effect remains a host boundary. The flat A20-off profile uses
immutable relocated code and reached IP/CS return pairs that fit
within SS:0000..FFFF. Full effect behavior and live reachability
remain unverified. The existing module census classification applies.

Thirteen Unicorn comparisons matched CPU, full RAM and the final
host frame, reaching all 20 caller instruction starts and all four
d4 outcomes. The oracle ran the original roll chain and a synthetic
effect. Cases included relocated binding, write/pointer aliasing,
A20 wrap, zero and one SYSTEM call budgets, binding rejection,
host stops and transfer. The thirteen +0x1A19 and fourteen +0x176F
regression cases matched on the same build.
