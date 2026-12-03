# U38 +0x1AAA slot 81 handler

`pr_u38_handler_1aaa_cpu` in `src/recovered/overlay_u38_handler_176f_cpu.c`
models U38 public entry 67. U9E dispatch slot 81 at DS:[696C] maps
through `0041:016F`. The registry identifies a distinct game-evidenced
callable associated with the party.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1AAA,0x1B91), file offset 67333 | `7f0edda17913fe16133ea87f05e1f8d5181faab5193f6f03f754cb1950e07ca6` |

The 231 executable bytes occur once and have six segment fixups.
The following 23 data bytes end at the next public entry, +0x1BA8.
The wrapper follows DS:[5D96/5D98] and the live record link at
+104h/+106h. It skips unmarked records and compares the resident
+23B7 result with the record byte +10Eh. A match invokes U9E :0043.
Kinds 0 through 3 use key 34h and the literal at +1A7F, while kinds
4 and 5 use key 2 and the literal at +1A96. Both copy the literal
and invoke U9E :0084 with its original arguments. The loop
restores SP/BP and returns with RETF 0Ah at the nil link.

The model composes raw resident +23B7 and SYSTEM StrLoad and uses
host frames for U9E :0043 and :0084. The caller's record budget
stops at +1AC8 before examining the next non-null record. The flat
A20-off profile uses immutable relocated code and both literals,
with reached return IP/CS pairs confined to the stack segment.
Full U9E effects and live gameplay reachability remain unverified.

Twenty-one Unicorn comparisons matched CPU, full RAM, ordered
host frames and copied literal bytes. They reached all 94 executable
instruction starts and covered both notifications, rejected records,
live retargeting and unlinking, A20 aliases, a cyclic-list stop,
host refusal, and changed returns. The oracle ran the original
zero test and StrLoad with synthetic U9E effects. The forty
existing +1A19, +1A4C, and +176F cases also matched.
