# U38 +0x2C1C slot 121 handler

`pr_u38_handler_2c1c_cpu` in `src/recovered/overlay_u38_handler_18b5_cpu.c`
models U38 public entry 105. U9E dispatch slot 121 at DS:[6A0Ch]
maps through `0041:022D` to one game callable. It follows +2901
in the corrected #1019 missing list.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x2C1C,0x2D38), file offset 71799 | `adc47dd5fae3af9d74c00331c3176e7f2fc24d8752a31b2038ff2d8e2e7025e8` |
| Pascal literal [0x2C11,0x2C1C) | `84fe9ec3307cb912bd26e9dafdd2b0c423fe57ae895878ffbb486064048fd167` |

The unique 284-byte body has 105 instruction starts and 16 segment
fixups. It saves the actor's linked target, rolls one 100-sided die,
and continues for results at most 25 and a resident distance below 4.
The continuing path resets actor fields, copies the literal, presents
the window and coordinates, then stacks the target through the roll
latch and U9E :0043/:007F calls. It invokes removal with the live item
and type 79h, then with a nil item and type 50h. The outer epilogue
uses RETF 0Ah.

The oracle executes original dice, reset, StrLoad, getters, latch and
both removals, including reached SYSTEM effects. Synthetic callbacks
supply resident :255B/:16EC/:19DE/:1A29 and U9E :0043/:007F with
their original frames. Raw callees retain their guards and budgets,
including actual reached reset SP 0004h..FFF8h, getters 0020h..FFF8h,
latch 0020h..FFFCh and removals 0040h..FFF2h after host changes.
Removal's pending dynamic dispatch remains a reached stop. The
profile uses immutable relocated code/literal, separate CPU/RAM/IO,
A20-off RAM and stack-contained reached return pairs. Host effects
and live gameplay reachability remain unverified.

Twenty-eight original-byte comparisons reached all 105 caller starts.
Full RAM, CPU14 and host frames matched with 18 inherited AF-only
observations at the getter-comparison frame or pending removal stop.
Cases cover both gate edges, relocated and retargeted frames, dice
and list budgets, both pending-removal paths, and exact reached raw
entry bounds. Shared +2730 and +23EC suites passed 51 comparisons.
