# U38 routine: readable handler at +0x1CAD

`pr_u38_handler_1cad` is a hand-written translation of all 438 reachable bytes /
155 instructions at U38 `[1CAD,1E63)`, file `[10908,10ABE)`. SHA-256:
`8c984ace9a0f459580655707da09108e1906b2464c7f420fabb88e92362a08c7`.
No identity or credit is claimed. The register-level model
`pr_u38_handler_1cad_cpu` ([U38_HANDLER_1CAD_CPU.md](U38_HANDLER_1CAD_CPU.md))
is unchanged; this is a separate readable translation.

The model follows the caller record (`[bp+0Ch]/[bp+0Eh]`) through `+108h` to a
node and publishes that node's far pointer at `+0Ah/+0Ch` as the target in
`DS:6826h/6828h`. It loads the literal at `CS:1C8D` into `[bp-12h]` and calls
resident `16EC` with the record, the temporary, `0Ah` and 0, then resident
`19DE` with `12h`. A comparison block pushes the AX of U3C6 `:005C` and `:0061`
for the caller and then for the target and calls resident `1A29` with 4 and
`2Dh`. Resident `2199` is asked for key `7Fh` on the caller (result cell
`[bp-9]`); a non-zero AL scans the target's `+C8h` list through the live
`+2Ah/+2Ch` links. The first node whose `+34h` byte is non-zero and whose
`+2Fh`, `+30h` or `+31h` byte is `76h` loads the literal at `CS:1C96` into
`[bp-16h]`, calls `16EC` for the target with `0Ch` and 0, runs the comparison
block with the target first, sets `[bp-5]` and publishes the caller as the
target; the loop then stops at the next pointer test. Finally U9E `:0043` is
called with the published target, 1 and 0; a zero AL loads the literal at
`CS:1CA3` into `[bp-13h]` and calls the notice at U38 `+0058` with the target,
7 and the temporary, through `PUSH CS; CALL 0058`. The epilogue is `MOV SP,BP;
POP BP; RETF 0Ah`. The target pointer is re-read from `DS:6826h` for every push.

All far targets and the near `+0058` call remain host boundaries. The host
supplies callee effects and complete returns; the model checks returned CS:IP
and reports abort or unexpected transfer without rollback.

## Far-call argument sizes (evidence)

| Target | Arg bytes | Evidence |
|---|---|---|
| `0AF8:0B0B` SYSTEM StrLoad | 4 | relocated START.EXE body ends `RETF 4` at `0B22`; leaves the temporary's pointer |
| `00BA:16EC` resident | 12 | `RETF 0Ch` at `17E0` ([RES_00BA_16EC_CPU.md](RES_00BA_16EC_CPU.md)); actor pointer + temporary pointer + two words |
| `00BA:19DE` resident | 2 | first return `RETF 2` at `1A26`; one word pushed |
| `03E0:005C` U3C6 entry 12, body `0BE7` | 4 | `RETF 4` at `0C0C`; actor pointer |
| `03E0:0061` U3C6 entry 13, body `0C0F` | 4 | `RETF 4` at `0C34`; actor pointer |
| `00BA:1A29` resident | 12 | first return `RETF 0Ch` at `1FE8`; four getter words, 4, `2Dh` |
| `00BA:2199` resident lookup | 10 | `RETF 0Ah` at `2205` ([RESIDENT_SIDECAR_LOOKUP_2199_CPU.md](RESIDENT_SIDECAR_LOOKUP_2199_CPU.md)); actor pointer, key, cell pointer |
| `00B0:0043` U9E entry 7, body `0D63` | 8 | `RETF 8` at `0DE0`; target pointer, 1, 0 |
| U38 `+0058` (near, after `PUSH CS`) | 10 | `RETF 0Ah` at `010A` of the U38 body; target pointer, 7, temporary pointer |

The global `ARG_BYTES` value for `16EC` (4) that row 23ec uses, and the global
`0B0B` size (18), disagree with this callee `RETF` evidence; this row registers
its own sizes in `ROW_ARG_BYTES` and leaves the globals unchanged.

## Conditional branches

| Offset | Condition | Taken | Not taken | Modes (taken) | Modes (not taken) |
|---|---|---|---|---|---|
| 0x1D46 | `jne` 2199 AL != 0 | scan the list | final roll | 1-4 | 0, 5 |
| 0x1D69 | `jne` node pointer non-nil | test matched | final roll | 2-4 | 1; 3, 4 after the match |
| 0x1D72 | `je` `[bp-5]` = 0 | examine node | final roll | 2-4 | 2 (after the match) |
| 0x1D7F | `jne` `+34h` != 0 | test tags | next node | 2-4 | 2 (first node) |
| 0x1D8C | `je` `+2Fh` = 76h | match | test `+30h` | 2 | 2, 3, 4 |
| 0x1D96 | `je` `+30h` = 76h | match | test `+31h` | 3 | 2, 4 |
| 0x1DA0 | `jne` `+31h` != 76h | next node | match | 2, 4 | 4 |
| 0x1E3D | `jne` 0043 AL != 0 | return | notice | 1, 2, 5 | 0, 3, 4 |

The two AL gates are driven by row-gated harness stubs: 2199 returns AL 0 in
modes 0 and 5, and the final 0043 returns AL 0 in modes 0, 3 and 4; otherwise
each returns its seed-derived AL (`5Ah` if that is 0). AH, DX and FLAGS stay
seed-derived.

## Values read after a callback

- After StrLoad: nothing; the next push or call follows.
- After `005C` / `0061`: the full AX is pushed as a comparison argument.
- After the first `16EC` and the first `1A29`: AH is pushed with the next
  `MOV AL,imm` value (`12h`, `7Fh`). After `19DE`, the second `16EC` and the
  second `1A29`: nothing.
- After `2199`: AL (`OR AL,AL`).
- After `0043`: AL (`OR AL,AL`).
- After `+0058`: only the saved BP at `[bp]` (after `MOV SP,BP`).

## Harness parity

`tests/recovered/check_overlay_u38_batch1.py 1cad` executes the original bytes in
Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **144/144 cases** (six modes, three stack layouts, eight seed
variants). Mode 0: no scan, notice. Mode 1: scan of an empty list, no notice.
Mode 2: an unmarked node carrying all three tags, a marked near-miss node
(`75h`/`77h` tags, `76h` at `+2Eh` and `+32h`), a `+2Fh` match, then a non-nil
link that stops on `[bp-5]`. Mode 3: a `+30h` match with a nil link, notice.
Mode 4: a marked near miss then a `+31h` match, notice. Mode 5: no scan, no
notice. `--bit-coverage 1cad` reports no stuck bit apart from the
record-pointer argument words and the reserved FLAGS bits. Callbacks do not
change the list, the target pointer or the records, so cached reads of those
are not distinguished by a changing value. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed.

Mutant sensitivity (run once on the C, scratch copies): deleting the 2199
gate either way, deleting the 0043 gate either way, deleting the nil test
(the model then never terminates), deleting the `[bp-5]` stop, deleting the
mark test, tag `+2Fh` -> `+2Eh`, dropping the `+30h` test, tag `+31h` ->
`+32h`, mark `+34h` -> `+33h`, list `+C8h` -> `+C6h`, an unreversed second
comparison, not publishing the caller, not setting `[bp-5]`, `16EC` argument
`0Ch` -> `0Ah`, lookup key `7Fh` -> `7Eh`, notice literal `1CA3` -> `1C96`,
near return `1E5D` -> `1E5C`, `OR AL,AL` without flags and link `+2Ah` ->
`+28h`: all 21 fail parity.
