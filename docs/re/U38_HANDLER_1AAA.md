# U38 routine: readable handler at +0x1AAA

`pr_u38_handler_1aaa` is a hand-written translation of all 231 reachable bytes /
94 instructions at U38 `[1AAA,1B91)`, file `[10705,107EC)`. SHA-256:
`7f0edda17913fe16133ea87f05e1f8d5181faab5193f6f03f754cb1950e07ca6`.
No identity or credit is claimed. The register-level model
`pr_u38_handler_1aaa_cpu` ([U38_HANDLER_1AAA_CPU.md](U38_HANDLER_1AAA_CPU.md))
is unchanged; this is a separate readable translation.

The model copies the list head `DS:5D96h/5D98h` into `[bp-4]/[bp-2]` and walks
the records through the live `+104h/+106h` link until the pointer is nil. A
record with a zero mark byte `+10Dh` is skipped. Otherwise it far-calls
resident `00BA:23B7` with the caller's record (`[bp+0Ch]/[bp+0Eh]`) and compares
AL with the record's `+10Eh` byte; on a match it calls U9E `:0043` with the
record pointer, 4 and 0 and stores AL in `[bp-5]`. The signed kind byte `+73h`
then selects an arm: kinds 0..3 push key `34h` and load the literal at
`CS:1A7F` into `[bp-1Ch]`; kinds 4 and 5 push key `2` and load `CS:1A96` into
`[bp-19h]`. Both arms push the record pointer, the key, the words 0, `0Ch`, 0, 1
and the `[bp-5]` byte, then call SYSTEM StrLoad and U9E `:0084`. Other kinds
(negative, 6 and above) do nothing more. The epilogue is `MOV SP,BP; POP BP;
RETF 0Ah`.

All far targets remain host boundaries. The host supplies callee effects and
complete far returns; the model checks returned CS:IP and reports abort or
unexpected transfer without rollback.

## Far-call argument sizes (evidence)

| Target | Arg bytes | Evidence |
|---|---|---|
| `00BA:23B7` resident zero test | 4 | its only return is `RETF 4` at `23D8` ([RES_00BA_23B7_CPU.md](RES_00BA_23B7_CPU.md)); the row pushes two words |
| `00B0:0043` U9E entry 7, body `0D63` | 8 | `RETF 8` at `0DE0` of the unit 9Eh body; the row pushes the record pointer, 4 and 0 |
| `0AF8:0B0B` SYSTEM StrLoad | 4 | relocated START.EXE body ends `RETF 4` at `0B22`; it pops the literal pointer and leaves the temporary's pointer on the stack |
| `00B0:0084` U9E entry 20, body `1656` | 20 | `RETF 14h` at `173A`; record pointer + six words + temporary pointer = 10 words |

The global `ARG_BYTES` values for `0B0B` (18) and `0084` (0) that rows 1ba8 and
23ec use disagree with this callee `RETF` evidence; they sum to the same total
for those rows, so their parity is unaffected. This row registers its own sizes
in `ROW_ARG_BYTES` and leaves the globals unchanged.

## Conditional branches

| Offset | Condition | Taken | Not taken | Modes (taken) | Modes (not taken) |
|---|---|---|---|---|---|
| 0x1AC3 | `jne` record pointer non-nil | examine record | return | 1-5 | 0; 1-5 at list end |
| 0x1AD1 | `jne` `+10Dh` non-zero | call 23B7 | next record | 1-5 | 1 (first), 5 (second) |
| 0x1AE9 | `je` AL = `+10Eh` | roll and notify | next record | 2-5 | 1 |
| 0x1B0B | `jl` kind < 0 | test 4/5 | test <= 3 | 4 (`FFh`, `80h`) | 2, 3, 4, 5 |
| 0x1B0F | `jg` kind > 3 | test 4/5 | arm 1 (key 34h) | 3, 4 (`06h`), 5 (`7Fh`) | 2 (0, 3), 5 (1, 2) |
| 0x1B42 | `je` kind = 4 | arm 2 (key 2) | test 5 | 3 | 3, 4, 5 |
| 0x1B46 | `jne` kind != 5 | next record | arm 2 | 4, 5 | 3 |

The checker forces the 23B7 match by writing, per record, the AL the harness
stub returns at that call index (`_stub_word(23B7, index)`), or that value
`XOR 5Ah` for the mismatching record; no effect() branch is needed for this row.

## Values read after a callback

- After `00BA:23B7`: AL is compared with `+10Eh` of the record re-read through
  `[bp-4]/[bp-2]`.
- After `00B0:0043`: AL is stored to `[bp-5]`; AH stays live and is pushed with
  the next key byte.
- After `0AF8:0B0B`: nothing; control falls into the `:0084` call.
- After `00B0:0084` or a skipped arm: the record is re-read through
  `[bp-4]/[bp-2]` and its live `+104h/+106h` link replaces the pointer.

## Harness parity

`tests/recovered/check_overlay_u38_batch1.py 1aaa` executes the original bytes in
Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **144/144 cases** (six list shapes, three stack layouts, eight
seed variants). Mode 0 is an empty list; mode 1 an unmarked then a mismatching
record; modes 2 and 3 two notifying records (kinds 0, 3 and 4, 5); mode 4 three
rolled records with kinds `FFh`, 6 and `80h`; mode 5 four records mixing both
arms, an unmarked record and kind `7Fh`. `--bit-coverage 1aaa` reports no stuck
bit apart from the record-pointer argument words and the reserved FLAGS bits.
The harness does not mutate links or records inside callbacks, so live
retargeting by a callee is exercised only through the model reading the link
after every call, not by a changing link. No callee body, native game capture,
live gameplay integration, or end-to-end native parity is claimed.

Mutant sensitivity (run once on the C): kind bound `<= 3` -> `<= 2`, unsigned
instead of signed kind test, `kind != 4` -> `!= 6`, `kind != 5` -> `!= 6`, key
`34h` -> `35h`, temporary `[bp-1Ch]` -> `[bp-1Bh]`, arm-2 literal `1A96` ->
`1A7F`, kind byte `+73h` -> `+72h`, deleting the mark test, deleting the match
test, `XOR AX,AX` without its flags, dropping the `[bp-5]` store, dropping
`MOV SP,BP`, passing `[bp+0Ah]` to 23B7, pushing the key with AH cleared, roll
arguments `4,0` -> `4,1` and link `+104h` -> `+108h`: all 17 fail parity.
