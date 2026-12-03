# U77 +050D character wealth display

Census row 421, `OVL_0077_050D`, is modeled by
`pr_u77_wealth_050d_cpu` in
`src/recovered/overlay_u77_wealth_050d_cpu.c`.
U6C's character creator calls 0085:0034 at +1DFF.
That stub resolves to U77 slot 4 and this same body.
Local U77 PUSH CS / CALL sites at +02E0, +0CE6,
+21A1 and +24AF independently reach the same entry.

| Pinned input or span | SHA-256 |
| --- | --- |
| GAME.OVR | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| START.EXE | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U77 [050Dh,05BEh), GAME.OVR [21547h,215F8h) | `0db79ab56afb9e28224d1e5550fecb67d8be60cfbdcd625e6f74cdf8142c5081` |

The 177 executable bytes contain 75 instruction starts
and a plain RETF at +05BD. The next 74 bytes contain
literals for the separate +0608 routine. This caller
takes no stack arguments and allocates 012Ch bytes.

The handler asks +0137 to clear rectangle 12, 7, 26, 14.
It visits wealth indices 6 down to 0 from the active
character at DS:5D92h. The unsigned word at character
+0088h + 2*i selects whether to emit a row. Raw +0B25
copies that denomination's Pascal label from DS:0FFAh
+ 11*i to the local buffer. The first +0626 print
uses column 20 minus the copied label length. The
character and amount are reread after this return.
Raw +1073 formats the unsigned word, then the second
+0626 prints at column 21. The row starts at 7 and
advances after each displayed amount. These original
game-record and denomination choices establish ownership.

Verification uses flat A20-off RAM with EGA absent,
immutable loaded code, physically contiguous far
operands and stack-contained return pairs. Clear and
print effects come from synthetic host callbacks.
The raw formatter inherits its reached SP 0200h..FFF0h
and ordinary-segment guard. Each row visit consumes a
budget unit, with a stop before the next +0532.
Native screen rendering and live character-sheet
activation remain outside the verified slice.

The original-byte comparison passed 30 cases across
all 75 caller instruction starts, 123 synthetic clear
and print frames, and 48 reached raw formatter entries.
CPU, RAM and flags matched in every case. The replay
covered empty and sparse wealth, all denominations,
unsigned 65535, a capped label, live actor and amount
changes, and zero and repeated-row budgets. It also
checked reached SP 01FFh/0200h and FFF0h/FFF1h before
and after host relocation. Existing StrStore and
word formatter regressions passed.
