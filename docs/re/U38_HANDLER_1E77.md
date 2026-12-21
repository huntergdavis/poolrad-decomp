# U38 routine: readable handler at +0x1E77

`pr_u38_handler_1e77` is a hand-written translation of all 395 reachable bytes /
144 instructions at U38 `[1E77,2002)`, file `[10AD2,10C5D)`. SHA-256:
`eadd61aa6a5ca66f960f4bc52a0bb73c7b04bfcad0bc7186890b240c3fb10d30`.
No identity or credit is claimed. The register-level model
`pr_u38_handler_1e77_cpu` ([U38_HANDLER_1E77_CPU.md](U38_HANDLER_1E77_CPU.md))
is unchanged; this is a separate readable translation.

The model follows the caller record (`[bp+0Ch]/[bp+0Eh]`) through `+108h` to a
node and publishes that node's far pointer at `+0Ah/+0Ch` as the target in
`DS:6826h/6828h`. It stores AL of U3C6 `:005C` and `:0061` on the target in
`[bp-7]` and `[bp-8]`. Gate 1 is U5E `:0048` with the record and the target
(push order); gate 2 is U3C2 `:0039` with the record's `:005C` and `:0061`
values, the cell pointers `[bp-7]`, `[bp-8]`, `[bp-2]` and the map pointer
`DS:6716h/6718h`. A zero AL from either gate returns. Otherwise the literal at
`CS:1E63` is loaded into `[bp-11h]` for resident `16EC` with the record, `0Ah`
and 0; resident `19DE` gets `12h`; a comparison block pushes the caller's and
then the target's getter values and calls resident `1A29` with 4 and `2Dh`.
It then writes `0Ah` to `DS:681Bh` and builds the U9E `:0084` frame: target,
`0Bh`, 0, the amount `(signed byte +10Eh of the record) * 128 + 12` (`CBW`,
`SHL AX,CL` with CL = 7, `ADD AX,0Ch`), 1 and 1. U9E `:0043` is called on the
node's target pointer (re-read through `+108h`) with 4 and `FEh`; its full AX,
then the temporary holding the literal at `CS:1E6C` (`[bp-13h]`) complete the
`:0084` frame. Resident `2199` is asked for key `0Bh` on the target with result
cell `[bp-6]`; a non-zero AL calls U9E `:0025` with `0Bh`, the target, the
far value at `[bp-4]:[bp-6]` and 0. The epilogue is `MOV SP,BP; POP BP;
RETF 0Ah`. The target pointer is re-read from `DS:6826h` for every push.

All far targets remain host boundaries. The host supplies callee effects and
complete far returns; the model checks returned CS:IP and reports abort or
unexpected transfer without rollback.

## Far-call argument sizes (evidence)

| Target | Arg bytes | Evidence |
|---|---|---|
| `03E0:005C` U3C6 entry 12, body `0BE7` | 4 | `RETF 4` at `0C0C`; actor pointer |
| `03E0:0061` U3C6 entry 13, body `0C0F` | 4 | `RETF 4` at `0C34`; actor pointer |
| `0068:0048` U5E entry 8, body `1085` | 8 | `RETF 8` at `112D`; record and target pointers |
| `03DB:0039` U3C2 entry 5, body `0422` | 20 | `RETF 14h` at `0578`; two words, three cell pointers, map pointer |
| `0AF8:0B0B` SYSTEM StrLoad | 4 | relocated START.EXE body ends `RETF 4` at `0B22`; leaves the temporary's pointer |
| `00BA:16EC` resident | 12 | `RETF 0Ch` at `17E0` ([RES_00BA_16EC_CPU.md](RES_00BA_16EC_CPU.md)); record pointer + temporary pointer + two words |
| `00BA:19DE` resident | 2 | first return `RETF 2` at `1A26` |
| `00BA:1A29` resident | 12 | first return `RETF 0Ch` at `1FE8`; four getter words, 4, `2Dh` |
| `00B0:0043` U9E entry 7, body `0D63` | 8 | `RETF 8` at `0DE0`; target pointer, 4, `FEh` |
| `00B0:0084` U9E entry 20, body `1656` | 20 | `RETF 14h` at `173A`; target pointer + five words + roll + temporary pointer = 10 words |
| `00BA:2199` resident lookup | 10 | `RETF 0Ah` at `2205` ([RESIDENT_SIDECAR_LOOKUP_2199_CPU.md](RESIDENT_SIDECAR_LOOKUP_2199_CPU.md)) |
| `00B0:0025` U9E entry 1, body `0000` | 12 | `RETF 0Ch` at `0023` ([OVL_009E_0000_HANDLERS.md](OVL_009E_0000_HANDLERS.md)); six words |

The U9E/U3C6/U3C2/U5E bodies were located through the overlay stub tables
(`tools/overlay/overlay_inventory.py`: entry `j` at stub offset `20h + 5j`) and
the returns read from a linear disassembly from each entry. The global
`ARG_BYTES` values for `0B0B` (18), `0084` (0) and `16EC` (4) that rows 1ba8 and
23ec use disagree with this callee `RETF` evidence; this row registers its own
sizes in `ROW_ARG_BYTES` and leaves the globals unchanged.

## Conditional branches

| Offset | Condition | Taken | Not taken | Modes (taken) | Modes (not taken) |
|---|---|---|---|---|---|
| 0x1EC9 | `jne` 0048 AL != 0 | gate 2 | return | 1-5 | 0 |
| 0x1F04 | `jne` 0039 AL != 0 | display and notify | return | 2-5 | 1 |
| 0x1FE1 | `je` 2199 AL = 0 | return | U9E `:0025` | 2, 5 | 3, 4 |

The three AL gates are driven by row-gated harness stubs: 0048 returns AL 0 in
mode 0, 0039 in mode 1 and 2199 in modes 2 and 5; otherwise each returns its
seed-derived AL (`5Ah` if that is 0). AH, DX and FLAGS stay seed-derived. The
record byte `+10Eh` is seed-derived in modes 0-3, `80h` in mode 4 and `7Fh` in
mode 5.

## Values read after a callback

- After the first `005C` / `0061`: AL is stored to `[bp-7]` / `[bp-8]`.
- After `0048`, `0039`, `2199`: AL (`OR AL,AL`).
- After the later `005C` / `0061`: the full AX is pushed.
- After the first `16EC` and the `1A29` call: AH is pushed with the next
  `MOV AL,imm` value (`12h`; `0Bh` after `1A29`).
- After `0043`: the full AX is pushed.
- After `0084`: AH is pushed with `0Bh`.
- After StrLoad and `19DE`: nothing.
- After `2199`: also AH (pushed with `0Bh`) and `[bp-6]`/`[bp-4]`, the
  callee's result cell.
- After `0025`: only the saved BP at `[bp]` (after `MOV SP,BP`).

## Harness parity

`tests/recovered/check_overlay_u38_batch1.py 1e77` executes the original bytes in
Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **144/144 cases** (six modes, three stack layouts, eight seed
variants). The checker seeds the locals `[bp-14h..bp-1]` with seed-derived
words so that the `[bp-4]:[bp-6]` value passed to `:0025` is not a constant
(the harness stubs never write through the cell pointers they receive).
`--bit-coverage 1e77` reports no stuck bit apart from the record-pointer
argument words and the reserved FLAGS bits. The 12-word frame recorded at the
`:0084` call holds its ten argument words; the `:0039` frame holds its ten.
No callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

Mutant sensitivity (run once on the C, scratch copies): deleting the 0048 gate,
the 0039 gate, or the 2199 gate either way; an unsigned amount byte (no `CBW`);
shift 7 -> 6; `+0Ch` -> `+0Bh`; CL not set; no `DS:681Bh` write; the `[bp-7]`
and `[bp-8]` cell pointers swapped; map pointer `6716h` -> `6714h`; passing
`[bp-2]:[bp-4]` to `:0025`; pushing the published target for `:0043` instead of
re-reading it through `+108h` (ES:DI differ at the call); roll argument `FEh`
-> `FFh`; a target-first comparison; the first getter's AL stored to `[bp-8]`;
swapped gate-1 arguments; and literal `1E6C` -> `1E63`: 18 of 19 fail parity.
The survivor, `XOR AX,AX` without its flags, is equivalent: AX is 0 either way
and `ADD AX,0Ch` overwrites all six arithmetic flags before the next
observation point (the `:0043` call).

## Identity argument

identity argued, not accepted; no credit is claimed

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` and `OVL_009E_0000` from the read-only
`resources/DOS/POOLRAD/GAME.OVR` (SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`). Units were located with
`tools/overlay/overlay_inventory.py` against `START.EXE` (SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`). Unit 0x38 has
memory segment `0041h`. The installer span `[0x31A2,0x38A9)` hashes to the credited value
`4a60eda9584cb62276f52b14e2ae7af2077857c521f3d5a835a344f2f50b2519`.

- L1, the installer store. In `OVL_0038_31A2`:
  - `+0x35DC` `mov ax,017Eh`
  - `+0x35DF` `mov dx,0041h`
  - `+0x35E2` `mov [6978h],ax`
  - `+0x35E5` `mov [697Ah],dx`

  The segment word at `+0x35E0` is in unit 0x38's fixup table. The four-instruction
  span `[0x35DC,0x35E9)` hashes to SHA-256 `8c718d69f127b3e30d8231a975f3dc3b7a9d70d9a4e6de31533849e55bc51dcf`. No other of
  the installer's 138 far-pointer stores uses stub `0041:017E`.
- L2, the slot: `(6978h − 6828h) / 4 = 54h = 84` decimal.
- L3, the dispatch. `OVL_009E_0000` (stub `00B0:0025`; span `[0x0000,0x0026)`, SHA-256
  `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217`) loads the index byte at
  `+0013` (`mov al,[bp+10h]; xor ah,ah; mov di,ax; shl di,1; shl di,1`) and dispatches at
  `+001E` with `lcall [di+6828h]`. With index `54h`, that reads `DS:6978h`.
- L4, the stub. `0041:017E` is stub entry `(017Eh − 20h) / 5 = 70`
  of unit 0x38, an `INT 3Fh` stub whose offset word is `0x1E77`. Its 5-byte stub hashes to
  SHA-256 `0aa14e6a3c1f11ffec52944dae663e1bc4bc2f4f58fb55ed59a86121ec113629`. Entry 70 is the only entry of unit 0x38 at `+0x1E77`.

This row is stored into slot 84 only.

### Dispatch call sites (who passes index 54h)

- **Direct callers of the dispatcher.** There are 16 sites: 11 far `lcall 00B0:0025` sites,
  each with its segment word in the caller's fixup table, and 5 near `push cs; call 0000`
  sites in unit 0x9E.
  - Eleven pass a constant: `0Bh, 0Bh, 17h, 1Eh, 1Fh, 2Bh, 2Ch, 3Ah, 3Ah, 4Eh, 4Eh`. **None
    is 54h.**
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
    its own record pointer `[bp+6]/[bp+8]` and key 54h at one site: `mov al,54h` at `+0x0955`, then `push cs; call 0160` at `+0x0959`.
    Each of these instructions lies on the linear decode of `+0x02FA` from its prologue to its
    `RETF 6`.
  - `+0x02FA` is far-called from 21 sites in units 0x2F, 0x31, 0x33, 0x38, 0x5E and 0x86. Each
    has its segment word in the caller's fixup table.
    - 18 lie in functions that `overlay_classification.csv` marks `game_evidenced`, with the
      function attributed by the nearest preceding inventory function start.
    - The other 3 are `OVL_005E_1085` (`+0x10BE`, `+0x10FF`) and `OVL_0086_2764` (`+0x2875`),
      both `game_or_other_library_unresolved`.

### Sweep for other writers

The sweep covered every occurrence of the little-endian words `6978h` and `697Ah` in
the code of all 34 overlay units and in the resident image. The resident image was expanded from
the EXEPACK-packed `START.EXE` with `tools/overlay/resident_loader_map.py`.
- Occurrences: 38 of `6978h`, 2 of `697Ah`.
- Method: each occurrence was decoded from every start one to six bytes earlier.
- Result: the only instructions with either address as a memory operand, in any addressing
  form, are the installer stores at `+0x35E2`/`+0x35E5`. A one-byte-misaligned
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
  (`+0x019C..+0x02BD`). Which path, if either, fires for key 54h in play was not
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
  `OVL_0038_31A2` being the only writer of `DS:6978`/`DS:697A`. That is shown only
  within the sweep's method limit.

### Factor 2: documented game state the body itself uses

The dispatcher hands this body the record pointer **A** at `[bp+0Ch]/[bp+0Eh]`. The body
itself:

- **dereferences A** at `+0x108` and reads the object's far pointer at `+0x0A/+0x0C`
  (`+0x1E7D..+0x1E89`). It **writes** that pointer to the scratch pointer `DS:6826/6828`
  (`+0x1E8D`/`+0x1E90`); see
  [OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md), lines 88 and 166
  (credited entry 4, `OVL_0038_013B`). It reads the chain a second time at `+0x1F9A..+0x1FA6`;
- **reads** the signed record byte `+0x10E` (`+0x1F86`, `CBW`, then `SHL` by 7 and `ADD 0Ch`).
  This is the byte that the credited `RES_00BA_23DB` uses as a signed counter index
  ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), lines 26-28; also
  [OVL_0038_0400_CPU.md](OVL_0038_0400_CPU.md), line 53). Its meaning is not established (party
  count, line 63);
- **writes** `0Ah` to `DS:681B` (`+0x1F70`). The credited entry 16 compares this byte with `0Fh`
  (effect entries, line 161). Its meaning is not established (effect entries, lines 223-224).

The body also asks the credited `RES_00BA_2199` for sidecar key `0Bh` on Q (`+0x1FCA..+0x1FDA`).
On a hit it calls the dispatcher with index `0Bh` at `+0x1FF7`, a call site that effect entries
line 112 already records. The map pointer `DS:6716/6718`
([U31_CANDIDATE_CHECK_0255_CPU.md](U31_CANDIDATE_CHECK_0255_CPU.md), line 58) is only pushed to
U3C2 `:0039` (`+0x1EF5`/`+0x1EF9`). Under the standard it does not count towards this factor.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1E77,0x2002)`; file `GAME.OVR [0x10AD2,0x10C5D)`; 395 bytes;
  SHA-256 `eadd61aa6a5ca66f960f4bc52a0bb73c7b04bfcad0bc7186890b240c3fb10d30`.
- Author PR for this body: #2301, merged head `60b18ea0115af71de24a8772d1f29eaa855fd3b0`.
- `reviewed_commit` form: FORM 2 (`docs/re/REVIEW_LANE_HANDOFF.md:326-331`). The identity
  argument lands separately in this packet commit. If the row is later credited,
  `reviewed_commit` must be the commit that contains this argument, with the author PR named in
  `review_pr`.
