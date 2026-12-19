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

## Identity argument

identity argued, not accepted; no credit is claimed

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` and `OVL_009E_0000` from the read-only
`resources/DOS/POOLRAD/GAME.OVR` (SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`). Units were located with
`tools/overlay/overlay_inventory.py` against `START.EXE` (SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`). Unit 0x38 has
memory segment `0041h`. The installer span `[0x31A2,0x38A9)` hashes to the credited value
`4a60eda9584cb62276f52b14e2ae7af2077857c521f3d5a835a344f2f50b2519`.

- L1, the installer store. In `OVL_0038_31A2`:
  - `+0x359B` `mov ax,0165h`
  - `+0x359E` `mov dx,0041h`
  - `+0x35A1` `mov [6964h],ax`
  - `+0x35A4` `mov [6966h],dx`

  The segment word at `+0x359F` is in unit 0x38's fixup table. The four-instruction
  span `[0x359B,0x35A8)` hashes to SHA-256 `cbc9f017f66e4c0b6254f795d7a86b2e1407b4e8c5c788cf7d40a428c9210bb6`. No other of
  the installer's 138 far-pointer stores uses stub `0041:0165`.
- L2, the slot: `(6964h − 6828h) / 4 = 4Fh = 79` decimal.
- L3, the dispatch. `OVL_009E_0000` (stub `00B0:0025`; span `[0x0000,0x0026)`, SHA-256
  `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217`) loads the index byte at
  `+0013` (`mov al,[bp+10h]; xor ah,ah; mov di,ax; shl di,1; shl di,1`) and dispatches at
  `+001E` with `lcall [di+6828h]`. With index `4Fh`, that reads `DS:6964h`.
- L4, the stub. `0041:0165` is stub entry `(0165h − 20h) / 5 = 65`
  of unit 0x38, an `INT 3Fh` stub whose offset word is `0x1A19`. Its 5-byte stub hashes to
  SHA-256 `2d1b22ebc8a0c9951d119cbf54270f5883252a82d7d0a70fb21ace02ce328e69`. Entry 65 is the only entry of unit 0x38 at `+0x1A19`.

This row is stored into slot 79 only.

### Dispatch call sites (who passes index 4Fh)

- **Direct callers of the dispatcher.** There are 16 sites: 11 far `lcall 00B0:0025` sites,
  each with its segment word in the caller's fixup table, and 5 near `push cs; call 0000`
  sites in unit 0x9E.
  - Eleven pass a constant: `0Bh, 0Bh, 17h, 1Eh, 1Fh, 2Bh, 2Ch, 3Ah, 3Ah, 4Eh, 4Eh`. **None
    is 4Fh.**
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
    its own record pointer `[bp+6]/[bp+8]` and key 4Fh at two sites: `mov al,4Fh` at `+0x0390`, then `push cs; call 0160` at `+0x0394`; `mov al,4Fh` at `+0x0436`, then `push cs; call 0160` at `+0x043A`.
    Each of these instructions lies on the linear decode of `+0x02FA` from its prologue to its
    `RETF 6`.
  - `+0x02FA` is far-called from 21 sites in units 0x2F, 0x31, 0x33, 0x38, 0x5E and 0x86. Each
    has its segment word in the caller's fixup table.
    - 18 lie in functions that `overlay_classification.csv` marks `game_evidenced`, with the
      function attributed by the nearest preceding inventory function start.
    - The other 3 are `OVL_005E_1085` (`+0x10BE`, `+0x10FF`) and `OVL_0086_2764` (`+0x2875`),
      both `game_or_other_library_unresolved`.

### Sweep for other writers

The sweep covered every occurrence of the little-endian words `6964h` and `6966h` in
the code of all 34 overlay units and in the resident image. The resident image was expanded from
the EXEPACK-packed `START.EXE` with `tools/overlay/resident_loader_map.py`.
- Occurrences: 48 of `6964h`, 8 of `6966h`.
- Method: each occurrence was decoded from every start one to six bytes earlier.
- Result: the only instructions with either address as a memory operand, in any addressing
  form, are the installer stores at `+0x35A1`/`+0x35A4`. A one-byte-misaligned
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
  (`+0x019C..+0x02BD`). Which path, if either, fires for key 4Fh in play was not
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
  `OVL_0038_31A2` being the only writer of `DS:6964`/`DS:6966`. That is shown only
  within the sweep's method limit.

### Factor 2: documented game state the body itself uses

The dispatcher hands this body its second parameter as the record pointer **A** at
`[bp+0Ch]/[bp+0Eh]`. In the `+0x0160` route, A is the record pointer passed to `+0x02FA`, and B
is the sidecar node returned by `RES_00BA_2199`. The body itself:

- **writes** the DS flag byte `DS:6819` with `09h` (`+0x1A1C`). The credited entries 18, 77 and
  98 read bits 0, 0 and 2 of the same byte
  ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md), lines 144, 148 and 149).
  `09h` sets bits 0 and 3. That document (lines 221-229) and
  [FUNCTION_LEDGER.md](FUNCTION_LEDGER.md) (line 430) state that the byte's meaning is not
  established;
- **dereferences A** at `+0x108` (`les` at `+0x1A21`/`+0x1A24`). That is the in-memory far-pointer
  slot `0x104..0x10B` of the 285-byte character record
  ([DOS_CHARACTER.md](../formats/DOS_CHARACTER.md), line 26). It then reads the object's far
  pointer at `+0x0A/+0x0C` (`+0x1A29`/`+0x1A2D`). The chain A → `A[0x108]` → `P[0xA..0xD]` is
  the one the credited entry 4 (`OVL_0038_013B`; effect entries, line 166) and entry 110
  (`OVL_0038_2E37`; [OVERLAY_UNIT38_WALK_ENTRIES.md](OVERLAY_UNIT38_WALK_ENTRIES.md), lines
  102-106) follow. Entry 110 reads the end of the chain, Q, at a documented
  character-record slot.

The body does not dereference the end of the chain. It pushes that far pointer as the two words
that U9E entry 9 (`00B0:004D`) leaves on the stack for entry 19 (`00B0:007F`, body
`OVL_009E_1344`). The meaning of the object behind `+0x108` is not established (effect entries,
lines 226-227). No other DS variable or record field is read or written.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1A19,0x1A4C)`; file `GAME.OVR [0x10674,0x106A7)`; 51 bytes;
  SHA-256 `b6a4d6dd51c5ce55d7e7546b75a15cbbb3b82f8a2436c67fb522e451f908f3de`.
- Author PR for this body: #2298, merged head `614f1ab5ec573e853bd13bbfca9dbe130d65bb6c`.
- `reviewed_commit` form: FORM 2 (`docs/re/REVIEW_LANE_HANDOFF.md:326-331`). The identity
  argument lands separately in this packet commit. If the row is later credited,
  `reviewed_commit` must be the commit that contains this argument, with the author PR named in
  `review_pr`.
