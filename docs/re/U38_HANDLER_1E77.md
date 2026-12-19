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
