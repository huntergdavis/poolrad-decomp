# U38 routine: readable handler at +0x1A19

`pr_u38_handler_1a19` is a hand-written translation of all 51 reachable bytes /
20 instructions at U38 `[1A19,1A4C)`, file `[10674,106A7)`. SHA-256:
`b6a4d6dd51c5ce55d7e7546b75a15cbbb3b82f8a2436c67fb522e451f908f3de`.
No identity or credit is claimed.

The model stores `09h` to the latch-flag byte `DS:6819`, loads the record far
pointer at `[bp+0xC]/[bp+0xE]`, follows the record's far pointer at `+0x108`
to a node, and pushes the node's far pointer at `+0x0A/+0x0C` (segment word
first). It then pushes count `2` and range `10` and far-calls `00B0:004D`
(unit 9Eh stub, entry 9 roll; segment fixup `+0x1A3A`, return `+0x1A3C`).
Entry 9 pops only its two words, so the node pointer stays on the stack and
becomes the first two argument words of the next call: the model pushes the
full returned AX and two zero words (AL forced to 0, AH as left by the roll)
and far-calls `00B0:007F` (entry 19, body `OVL_009E_1344`, `RETF 0Ah`;
segment fixup `+0x1A46`, return `+0x1A48`). It then pops BP at the SP the
callee left (there is no `MOV SP,BP`) and returns with `RETF 0Ah`.

Both far calls remain host boundaries. The host supplies callee effects and
complete returns; the model checks returned CS:IP and reports abort or
unexpected transfer without rollback.

`tests/recovered/check_overlay_u38_batch1.py 1a19` executes the original bytes in
Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word call
frames in **24/24 cases** (one route, three stack layouts, eight seed variants).
Return CS:IP, entry BP, all entry registers and the three non-pointer argument
words are seed-derived per case (issue #2289); `--bit-coverage 1a19` reports no
stuck bit apart from the record-pointer argument words and the reserved FLAGS
bits. The stub contract is 4 argument bytes for `004D` and 10 for `007F`.
No callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

Mutant sensitivity (1A19, run once; the 1A4C body differs only in constants):
two extra zero pushes before the roll, node offset `+0x0A` -> `+0x08`, flag
`09h` -> `08h`, record offset `+0x108` -> `+0x104`, count 2 -> 3, pushing 0
instead of the roll result, pushing only AL of the roll result and a wrong
007F return IP all fail parity. Inserting `MOV SP,BP` before `POP BP` passes:
it is equivalent whenever the callees honour their `RETF` contracts, which
the harness stubs always do.

## Conditional branches

None.

## Values read after a callback

- After `00B0:004D` returns: the full AX is pushed as the second 007F argument word group.
- After `00B0:007F` returns: only the stack word at SP (saved BP) is read.
