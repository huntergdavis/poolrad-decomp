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

## Identity argument

identity argued, not accepted; no credit is claimed

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` and `OVL_009E_0000` from the read-only
`resources/DOS/POOLRAD/GAME.OVR` (SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`). Units were located with
`tools/overlay/overlay_inventory.py` against `START.EXE` (SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`). Unit 0x38 has
memory segment `0041h`. The installer span `[0x31A2,0x38A9)` hashes to the credited value
`4a60eda9584cb62276f52b14e2ae7af2077857c521f3d5a835a344f2f50b2519`.

- L1, the installer store. In `OVL_0038_31A2`:
  - `+0x35CF` `mov ax,0179h`
  - `+0x35D2` `mov dx,0041h`
  - `+0x35D5` `mov [6974h],ax`
  - `+0x35D8` `mov [6976h],dx`

  The segment word at `+0x35D3` is in unit 0x38's fixup table. The four-instruction
  span `[0x35CF,0x35DC)` hashes to SHA-256 `db63566577e4abb98ded85828a91fb053b70acbdb1c883559647f46c42897a24`. No other of
  the installer's 138 far-pointer stores uses stub `0041:0179`.
- L2, the slot: `(6974h − 6828h) / 4 = 53h = 83` decimal.
- L3, the dispatch. `OVL_009E_0000` (stub `00B0:0025`; span `[0x0000,0x0026)`, SHA-256
  `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217`) loads the index byte at
  `+0013` (`mov al,[bp+10h]; xor ah,ah; mov di,ax; shl di,1; shl di,1`) and dispatches at
  `+001E` with `lcall [di+6828h]`. With index `53h`, that reads `DS:6974h`.
- L4, the stub. `0041:0179` is stub entry `(0179h − 20h) / 5 = 69`
  of unit 0x38, an `INT 3Fh` stub whose offset word is `0x1CAD`. Its 5-byte stub hashes to
  SHA-256 `8eec9af35a73194b263541c8031270416f08423cdbd29c25579333b2caf3e2b4`. Entry 69 is the only entry of unit 0x38 at `+0x1CAD`.

This row is stored into slot 83 only.

### Dispatch call sites (who passes index 53h)

- **Direct callers of the dispatcher.** There are 16 sites: 11 far `lcall 00B0:0025` sites,
  each with its segment word in the caller's fixup table, and 5 near `push cs; call 0000`
  sites in unit 0x9E.
  - Eleven pass a constant: `0Bh, 0Bh, 17h, 1Eh, 1Fh, 2Bh, 2Ch, 3Ah, 3Ah, 4Eh, 4Eh`. **None
    is 53h.**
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
    its own record pointer `[bp+6]/[bp+8]` and key 53h at one site: `mov al,53h` at `+0x0948`, then `push cs; call 0160` at `+0x094C`.
    Each of these instructions lies on the linear decode of `+0x02FA` from its prologue to its
    `RETF 6`.
  - `+0x02FA` is far-called from 21 sites in units 0x2F, 0x31, 0x33, 0x38, 0x5E and 0x86. Each
    has its segment word in the caller's fixup table.
    - 18 lie in functions that `overlay_classification.csv` marks `game_evidenced`, with the
      function attributed by the nearest preceding inventory function start.
    - The other 3 are `OVL_005E_1085` (`+0x10BE`, `+0x10FF`) and `OVL_0086_2764` (`+0x2875`),
      both `game_or_other_library_unresolved`.

### Sweep for other writers

The sweep covered every occurrence of the little-endian words `6974h` and `6976h` in
the code of all 34 overlay units and in the resident image. The resident image was expanded from
the EXEPACK-packed `START.EXE` with `tools/overlay/resident_loader_map.py`.
- Occurrences: 59 of `6974h`, 19 of `6976h`.
- Method: each occurrence was decoded from every start one to six bytes earlier.
- Result: the only instructions with either address as a memory operand, in any addressing
  form, are the installer stores at `+0x35D5`/`+0x35D8`. A one-byte-misaligned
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
  (`+0x019C..+0x02BD`). Which path, if either, fires for key 53h in play was not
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
  `OVL_0038_31A2` being the only writer of `DS:6974`/`DS:6976`. That is shown only
  within the sweep's method limit.

### Factor 2: documented game state the body itself uses

The dispatcher hands this body the record pointer **A** at `[bp+0Ch]/[bp+0Eh]`. The body
itself:

- **dereferences A** at `+0x108` (`+0x1CB3`/`+0x1CB6`) and reads the object's far pointer at
  `+0x0A/+0x0C` (`+0x1CBB`/`+0x1CBF`). It **writes** that pointer to `DS:6826/6828`
  (`+0x1CC3`/`+0x1CC6`): the unit 0x38 scratch far pointer Q, written by fifteen unit 0x38
  routines ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md), lines 88 and
  166; credited entry 4, `OVL_0038_013B`);
- **reads** the list head at `Q+0xC8/+0xCA` (`+0x1D4F..+0x1D58`). Per node it reads the flag
  byte `+0x34` (`+0x1D7A`), then compares bytes `+0x2F`, `+0x30` and `+0x31` with `76h`
  (`+0x1D87`, `+0x1D91`, `+0x1D9B`). It follows the link `+0x2A/+0x2C` (`+0x1E17`/`+0x1E1B`).
  These are exactly the list, flag byte, probe bytes, probe value `76h` and link that credited
  entry 110 (`OVL_0038_2E37`) walks, with Q read at the documented character-record slot
  `0xC8..0xCB`
  ([OVERLAY_UNIT38_WALK_ENTRIES.md](OVERLAY_UNIT38_WALK_ENTRIES.md), lines 79-112;
  [DOS_CHARACTER.md](../formats/DOS_CHARACTER.md), line 26);
- on a match, **writes** A into `DS:6826/6828` (`+0x1E0D`/`+0x1E10`), the same documented
  scratch pointer.

It also asks the credited `RES_00BA_2199` for sidecar key `7Fh` on A (call at `+0x1D3F`;
[RESIDENT_SIDECAR_LOOKUP.md](RESIDENT_SIDECAR_LOOKUP.md)). The game meanings of node bytes
`+0x2F..+0x31`, `+0x34` and of key `7Fh` are not established.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1CAD,0x1E63)`; file `GAME.OVR [0x10908,0x10ABE)`; 438 bytes;
  SHA-256 `8c984ace9a0f459580655707da09108e1906b2464c7f420fabb88e92362a08c7`.
- Author PR for this body: #2301, merged head `60b18ea0115af71de24a8772d1f29eaa855fd3b0`.
- `reviewed_commit` form: FORM 2 (`docs/re/REVIEW_LANE_HANDOFF.md:326-331`). The identity
  argument lands separately in this packet commit. If the row is later credited,
  `reviewed_commit` must be the commit that contains this argument, with the author PR named in
  `review_pr`.
