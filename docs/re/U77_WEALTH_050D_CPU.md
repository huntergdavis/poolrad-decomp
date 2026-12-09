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

## Historical provisional callback evidence

Verification of `pr_u77_wealth_050d_cpu` uses flat A20-off RAM with EGA absent,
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
word formatter regressions passed. This older checker did not prove
real clear/print effects (sheep-recall:chunk:363415, :363425).

## Raw mode-1 composition candidate

`pr_u77_wealth_050d_bus_cpu` shares the instruction model but takes an
attached EGA bus, invokes real 03F1:0137 and both real 0709:0626 calls,
and uses raw 00BA:1073 → SYSTEM:1366/0B25 to format the full unsigned
word. It reads the relocated segment in each original CALL and checks the
return to its original continuation. 1073 is proved in the reached scope
rather than proposed for separate strict credit.

Only initialized mode 1 with valid active/draw pages 0..7 is in scope.
For each page the segment must be A000h plus 0200h times the page index.
The valid font, record, denomination table and code are ordinary data
or immutable code; they do not overlap the live stack or aperture.
The examined rectangle writes pages 0/1 and restores the draw page;
the glyph path writes the two live page destinations, not host pixels.
Arbitrary page pointers, stack/data aliases, other display modes,
uninitialized device state, or external state-mutating callbacks are
not admitted.

After the clear returns, BP−2 holds the live index (initially 6)
and BP−1 the live display row (initially 7). Each label has a cap of
40; even the capped copy's last byte is BP−3. The formatted unsigned
decimal string is at most five digits, ending at or below BP−126h.
The child frames are below the caller's locals. Display writes stay in
the aperture, so this profile provides a finite seven-visit proof
without assuming a generic callback preserves the frame. Index and row
are still reread, as are the active record and amount after the first
print. The budget is a refusal boundary before the next +0532, not an
original termination condition. Stops from child APIs retain state;
they are not counted as original returns.

| Site | Actual child | Entry SP relative to outer S |
| --- | --- | --- |
| +0520 | 03F1:0137, four argument words | S−013Ah |
| +0560 | SYSTEM:0B25, five argument words | S−013Ch |
| +057E, +05A9 | 0709:0626, five argument words | S−013Ch |
| +05A4 | 00BA:1073, value plus pending second-print operands | S−013Eh |

Clear and print minima are 003Eh and 0130h respectively. BA:1073's
0200h minimum with the pending print arguments requires outer S ≥ 033Eh;
outer S ≤ FFFBh keeps the plain RETF's final SP representable and meets all
nested upper limits. Static decode pins four clear, five StrStore, five
first-print and six amount-path pushes, plus the original RETF cleanup
8/10/10/2. The second print immediately follows +05A4; 1073's RETF 2
leaves its five operands in place. The execution audit additionally
asserts the reached deltas, saved continuations, cleanup SP, label/value
strings and low-byte display coordinates.

`tools/overlay/ovl_0077_050d_cpu_audit.py --compile-only` builds and binds
without original media. The registered `--unicorn` run is designed to
compare CPU14, unmasked raw FLAGS, full backing RAM, EGA planes/latches/
registers and ordered OUTs and VRAM writes after original execution.
It requires 75/75 caller starts and both outcomes of each caller
conditional jump. The row-visit and immediate SP refusal probes are
separate from admitted through-returns. No fresh registered result,
native 050D reachability, default media result, or strict credit is
claimed by the historical callback receipt.

At evidence pin `07721e32c318839f8cc8e53cb44ff4ff810d1737` on
`8a98538c`, registered FIFO ticket **474** returned **AGREE**:
four complete returns, two matched row-budget observations, and two
C-only atomic SP refusals (033Dh and FFFCh). The six original executions
covered **75/75** caller starts and **4/4** conditional outcomes;
**4,820 OUT events** and **20,096 ordered VRAM write operands** matched with
independent planar device state. The four through-returns include the
empty, dense, low- and high-SP cases; each visited exactly seven
indices. The dense case alone reached 29 direct child frames and
matched 2,186 OUTs and 5,952 VRAM writes. No native 050D reachability
is established by this corpus.

Comparison SHA-256:
`ca1ee47a7299496cce7f5461551401d71fc32f31abb5028ef2ff682f66cd6f9b`.
Registered receipt SHA-256:
`3b2f2c370a6f2e983bbc722ef1f5432d5897d89e43dc30f99717e195474cc760`.
