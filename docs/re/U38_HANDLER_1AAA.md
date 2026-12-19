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

## Identity argument

identity argued, not accepted; no credit is claimed

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` and `OVL_009E_0000` from the read-only
`resources/DOS/POOLRAD/GAME.OVR` (SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`). Units were located with
`tools/overlay/overlay_inventory.py` against `START.EXE` (SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`). Unit 0x38 has
memory segment `0041h`. The installer span `[0x31A2,0x38A9)` hashes to the credited value
`4a60eda9584cb62276f52b14e2ae7af2077857c521f3d5a835a344f2f50b2519`.

- L1, the installer store. In `OVL_0038_31A2`:
  - `+0x35B5` `mov ax,016Fh`
  - `+0x35B8` `mov dx,0041h`
  - `+0x35BB` `mov [696Ch],ax`
  - `+0x35BE` `mov [696Eh],dx`

  The segment word at `+0x35B9` is in unit 0x38's fixup table. The four-instruction
  span `[0x35B5,0x35C2)` hashes to SHA-256 `f2d118924f65b18b266e6776f224bcc15ba676277e6bd6833018cb59583c5c61`. No other of
  the installer's 138 far-pointer stores uses stub `0041:016F`.
- L2, the slot: `(696Ch − 6828h) / 4 = 51h = 81` decimal.
- L3, the dispatch. `OVL_009E_0000` (stub `00B0:0025`; span `[0x0000,0x0026)`, SHA-256
  `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217`) loads the index byte at
  `+0013` (`mov al,[bp+10h]; xor ah,ah; mov di,ax; shl di,1; shl di,1`) and dispatches at
  `+001E` with `lcall [di+6828h]`. With index `51h`, that reads `DS:696Ch`.
- L4, the stub. `0041:016F` is stub entry `(016Fh − 20h) / 5 = 67`
  of unit 0x38, an `INT 3Fh` stub whose offset word is `0x1AAA`. Its 5-byte stub hashes to
  SHA-256 `e2a75efe7eb95c1d3ab0703d3f5a3a657a02ffd9053ef11d5563dcc413e79def`. Entry 67 is the only entry of unit 0x38 at `+0x1AAA`.

This row is stored into slot 81 only.

### Dispatch call sites (who passes index 51h)

- **Direct callers of the dispatcher.** There are 16 sites: 11 far `lcall 00B0:0025` sites,
  each with its segment word in the caller's fixup table, and 5 near `push cs; call 0000`
  sites in unit 0x9E.
  - Eleven pass a constant: `0Bh, 0Bh, 17h, 1Eh, 1Fh, 2Bh, 2Ch, 3Ah, 3Ah, 4Eh, 4Eh`. **None
    is 51h.**
  - Five pass a data-dependent byte:
    - unit 0x38 `+0x2F40`: record byte `+3Dh`
    - unit 0x77 `+0x1543` and `+0x1663`: record byte `+3Eh`
    - U9E `+0x00A1`: the key argument `[bp+0Ah]` of U9E `+0x0026`
    - U9E `+0x02F1`: the key argument `[bp+6]` of U9E `+0x0160`
- **Constant route through U9E `+0x0160`.** `+0x0160` (span `[0x0160,0x02F8)`, SHA-256
  `843501b89b2833e5edd6e5bcb6b3b6ac5a1510c80b8d1ca32f7d466d6050da4b`) passes its key byte
  `[bp+6]` to the dispatcher as the index at `+0x02DB..+0x02F1`. The other dispatcher arguments
  are its record pointer `[bp+8]/[bp+0Ah]` as A, the `RES_00BA_2199` result cell as B, and mode
  byte 0.
  - U9E `+0x02FA` (entry 3, stub `00B0:002F`; linear span `[0x02FA,0x0ABB)`, SHA-256
    `9ce9d83e68edd4ddf42dbf1215f0e6f0450219a64b948c0604f39d6cc60a4bc5`) calls `+0x0160` with
    its own record pointer `[bp+6]/[bp+8]` and key 51h at one site: `mov al,51h` at `+0x0681`, then `push cs; call 0160` at `+0x0685`.
    Each of these instructions lies on the linear decode of `+0x02FA` from its prologue to its
    `RETF 6`.
  - `+0x02FA` is far-called from 21 sites in units 0x2F, 0x31, 0x33, 0x38, 0x5E and 0x86. Each
    has its segment word in the caller's fixup table.
    - 18 lie in functions that `overlay_classification.csv` marks `game_evidenced`, with the
      function attributed by the nearest preceding inventory function start.
    - The other 3 are `OVL_005E_1085` (`+0x10BE`, `+0x10FF`) and `OVL_0086_2764` (`+0x2875`),
      both `game_or_other_library_unresolved`.

### Sweep for other writers

The sweep covered every occurrence of the little-endian words `696Ch` and `696Eh` in
the code of all 34 overlay units and in the resident image. The resident image was expanded from
the EXEPACK-packed `START.EXE` with `tools/overlay/resident_loader_map.py`.
- Occurrences: 37 of `696Ch`, 13 of `696Eh`.
- Method: each occurrence was decoded from every start one to six bytes earlier.
- Result: the only instructions with either address as a memory operand, in any addressing
  form, are the installer stores at `+0x35BB`/`+0x35BE`. A one-byte-misaligned
  decode inside the same installer instruction is not a real instruction.
- No direct reader exists. The only indexed reference to the table base `6828h` in either image
  is the dispatcher's `lcall [di+6828h]` at U9E `+001E`.
- Method limit: a write through a computed pointer (for example a block move into the table) or
  from a non-code area would not be seen.

### Reachability limits

- **Uncredited links.** No link of the dispatch route is strict-credited:
  - `OVL_009E_0000`: not credited, `game_or_other_library_unresolved`.
  - `OVL_009E_02FA`: not credited, `game_or_other_library_unresolved`.
  - `OVL_009E_0160`: not credited, `game_evidenced`.
- **The `+0x0160` dispatch is conditional.** It runs when `RES_00BA_2199` finds the key in the
  record's sidecar list (`+0x018B..+0x0199`), or through a second path that walks the party list
  (`+0x019C..+0x02BD`). Which path, if either, fires for key 51h in play was not
  resolved.
- **Data-dependent indices.** The data-dependent dispatcher indices (record bytes `+3Dh` and
  `+3Eh`, and the forwarded keys of `+0x0026` and `+0x0160`) were not resolved for this slot.
  - A static sweep of byte stores to `[reg+3Dh]`/`[reg+3Eh]` in all overlay units and in the
    resident image found only immediates `17h` and `89h` (unit 0x38 `+0x08BA`/`+0x08C2`) and
    `1` (unit 0x6C `+0x1CEF`).
  - Values copied or loaded from disk are not visible to that sweep.
- **Not reached in gameplay.** No native capture or gameplay run shows this slot being
  dispatched.
- **Single writer rests on the sweep.** The argument rests on the credited installer
  `OVL_0038_31A2` being the only writer of `DS:696C`/`DS:696E`. That is shown only
  within the sweep's method limit.

### Factor 2: documented game state the body itself uses

The body works on the party list directly; its own record argument is only forwarded.

- It **reads** the party head `DS:5D96/5D98` (`+0x1AB0`/`+0x1AB3`). This is the head that the
  credited resident party counter `RES_00BA_23DB` walks
  ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), lines 20-25;
  [RESIDENT_CHARACTER_FIELD_ZERO.md](RESIDENT_CHARACTER_FIELD_ZERO.md), lines 18-20;
  [DRIVER_INTERNAL_CLASS.md](DRIVER_INTERNAL_CLASS.md), line 161).
- It **follows** each record's far link `+0x104/+0x106` (`+0x1B78`/`+0x1B7D`), the link the
  same counter follows (party count, lines 22 and 25).
- It **reads** record byte `+0x10D` (`+0x1ACB`, zero skips the record) and record byte `+0x10E`
  (`+0x1AE4`, compared with the AL that the credited `RES_00BA_23B7` returns). The credited
  counter reads the same two bytes (party count, lines 26-28; zero test, lines 20-23). Their
  meanings are not established (party count, line 63).
- It **reads** the signed record byte `+0x73` (`+0x1B05`, with signed `jl`/`jg` at
  `+0x1B0B`/`+0x1B0F`). This is the signed field documented in
  [ECL_LOAD_HOOK_6BA0_SIGNED.md](ECL_LOAD_HOOK_6BA0_SIGNED.md) (line 24) and in the merged
  `U38_TARGET_RESET_2B7D.md` (line 34).

The caller's record pointer A (`[bp+0Ch]/[bp+0Eh]`) is only pushed to `RES_00BA_23B7` at
`+0x1AD6`/`+0x1AD9`, so under the standard it does not count towards this factor. No DS
variable is written.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1AAA,0x1B91)`; file `GAME.OVR [0x10705,0x107EC)`; 231 bytes;
  SHA-256 `7f0edda17913fe16133ea87f05e1f8d5181faab5193f6f03f754cb1950e07ca6`.
- Author PR for this body: #2301, merged head `60b18ea0115af71de24a8772d1f29eaa855fd3b0`.
- `reviewed_commit` form: FORM 2 (`docs/re/REVIEW_LANE_HANDOFF.md:326-331`). The identity
  argument lands separately in this packet commit. If the row is later credited,
  `reviewed_commit` must be the commit that contains this argument, with the author PR named in
  `review_pr`.
