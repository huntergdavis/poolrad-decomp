# Batch 15b (`pr_vm` Factory): seven orphan-sweep failures traced, four rows fixed

Evidence-only lift and live Unicorn 2.1.4 + EGA differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch15b_vm_cpu_audit.py`.
No credit or accounting change. There are no strict, `credit_evidence_kind` or identity rows.

**Two of the seven rows were already credited.** `OVL_006C_0000` and `OVL_0025_12FB` are strict on main through their own
hand audits (`u6c_record_release_0000_audit.py`, `u25_string_cores_audit.py`). The sweep's manifest should have filtered
them out. Here they are an independent VM cross-check only. They are not in `CHECKER_ROWS`, so the checker registry and
`credit_evidence_kind.csv` do not change. The registered rows are the two uncredited fixed rows, `OVL_0077_0608` and
`OVL_03BD_0174`.

## Where the seven rows came from

The Batch 15b orphan sweep (`verify_unicorn_vm.py --target-id ROW --trials 16 --auto-cover 250`, 900 s per row,
on a Factory manifest of 84 lifted rows) left four rows FAIL and three TIMEOUT. The repository lifter at this base
reproduces that manifest's rows and every C body byte for byte; the only difference is the Factory's absolute header
include. So the failures below are failures of these exact bodies.

| Row | Sweep result | Cause | Disposition |
| --- | --- | --- | --- |
| `OVL_0077_0608` | FAIL: RAM mismatch at `0x00061`, C=`01`, Unicorn=`00`, case `autocover_5` | `DS:5D92` is a far pointer, but the lifter did not declare it | **fixed** (declared pointer + one directed case) |
| `OVL_006C_0000` | FAIL: undeclared INT 21h at `1AF8:0166` | FreeMem on a record that is not on a heap | **fixed** (heap fixtures + two directed cases) |
| `OVL_03BD_0174` | FAIL: `pr_vm` status 5 | FillChar count `0xFFF6` from a toy `DS:4A20` object | **fixed** (natively measured object) |
| `OVL_0025_12FB` | TIMEOUT | a zero-terminated table walk on a table with no terminator | **fixed** (directed cases; auto-cover off) |
| `OVL_006C_34DF` | FAIL: `pr_vm` status 5 | the FillChar stack smash, and no measured object for its call | **blocked** (see Blocked rows) |
| `OVL_006C_35BE` | TIMEOUT | GetMem's free-list walk on an unseeded heap | **blocked** |
| `OVL_03B4_0000` | TIMEOUT | GetMem's free-list walk on an unseeded heap | **blocked** |

Status 5 is `PR_VM_ERR_CODE_GUARD` (`include/poolrad/vm.h:52`). The checker's message
"unmapped callee 0x0000:0x0000" is only its fixed template text.

## Causes, measured

- **`OVL_0077_0608`.** At `+060F` it loads `DS:5D92`/`DS:5D94` with `mov ax`/`mov dx`, copies the pair to a local
  and forwards it to `RES_00BA_0BB8` and the other record routines. The lifter only declares `LES`/`LDS` global loads,
  so `global_far_ptr_ds_offsets` was empty. `OVL_0025_12FB`'s row already declares `0x5D92`.
  - Undeclared, the pointer's segment word is a scalar to the auto-cover pass. `autocover_5` set it to `FFFF`, so the
    record writes landed at linear `0x100061`.
  - `pr_vm` masks linear addresses to 1 MiB (`vm.h:206`), so C wrote `0x00061`. Unicorn maps the 64 KiB above 1 MiB
    as a seeded copy of low memory, but does not alias writes back (`verify_unicorn_vm.py:712-713`), so its write
    went to `0x100061`, which is never compared.
  - With the pointer declared, `make_trial_world` points it at `ES:0100`, and the mutator leaves it alone. The A20
    difference between the two sides is a separate verifier finding (Limits).
- **`OVL_006C_0000`** is a destructor. It frees the record's `+108h` block (16h bytes), the `+C8h` list (3Fh-byte
  nodes, next at `+2Ah`) and the `+7Fh` list (9-byte nodes, next at `+5`), then the record itself (11Dh bytes).
  - FreeMem (`0AF8:0254` → `03D3`) accepts only offset 0 or 8 inside `[HeapOrg, HeapPtr)` (`DS:4400..4407`).
  - The trial record is at `DS:0100`, and the heap globals are palette noise. So FreeMem took RunError 204
    (`0AF8:0268` → `00E2`), whose Halt reaches INT 21h.
- **`OVL_03BD_0174`** draws four items through `RES_0464_2632` into the `DS:4A20` object. `2632` clips against the
  object's height (`+0`) and width (`+2`) with no early-out.
  - The trial object is 1..4 units wide, so the clipped width went negative, and FillChar got
    `(3800:10E9, 0xFFF6, 02)`.
  - In the trial layout `ES:FE00` is the same linear address as `SS:7E00` (`0x47E00`), so the fill overwrote the
    stack. `RETF 8` then jumped to `0202:0202`, or to `0000:0000` in the 03BD trial.
  - Unicorn ran `00 00` (`add [bx+si],al`) up memory until `CS*16+IP` equalled the sentinel's linear address
    `0F0F0` (at `0202:D0D0` and `0000:F0F0`). The verifier accepted that as a return, because it compares the
    linear address (`verify_unicorn_vm.py:845`).
  - C refused the corrupted return (CODE_GUARD).
- **`OVL_0025_12FB`.** `OVL_0025_06FB` classifies the word `[BP+6]`: `4900..4CFF` → 0, `6B00..6EFF` → 1,
  `9700..98FF` → 2, `9900..B6FF` → 3, else 4. Each class walks its own table from entry `[BP+6]`, with a byte index,
  until it finds a zero, then appends each entry to the `DS:6FC8 + 256·[BP+8]` string. The tables are:
  - class 0: words at `[49D2] + 6E00h + 2k`;
  - class 1: words at `[49D6] + 2A00h + 2k`;
  - class 2: words at `[49DA] − 2E00h + 2k`;
  - class 3: bytes at `[49DE] + 6700h + k`.

  In each class, the first index of the range wraps to offset 0 of the table pointer. All 16 trials pass. The
  mutation `[BP+6] = CA98h` found a window with no zero word, so the walk never ends, in the original and in C alike
  (the lifted bodies call `pr_vm_tick` per instruction, but the verifier passed a step budget of 0, which means unlimited). The single case then ran until the 900 s kill.

## The fixes (manifest data only; no C or tool change)

- **`OVL_0077_0608`:**
  - `global_far_ptr_ds_offsets` gains `0x5D92`.
  - Directed case `rec119_list_2a_27`: record byte `+A7h` = 5, which `RES_00BA_0BB8` copies to `+119h` at
    `00BA:0E11`. Two `+7Fh` list nodes carry keys `2Ah` and `27h`, so `RES_00BA_2199` finds both.
  - That covers the three branch outcomes the trials never take: `073A`, `0879` and `089A` falling through.
- **`OVL_006C_0000`:** fixtures give a Turbo Pascal 6 heap at `2800:0000`. That is above the resident image, which
  ends at `20BF0h`, and below the overlay arenas at `50000h`. The layout follows `system_getmem_023f_audit.py:79-85`:
  - HeapOrg `2800:0000`, HeapPtr `2900:0000`, HeapEnd `3000:0000`;
  - FreeList = HeapPtr (empty);
  - HeapError = SYSTEM default `0AF8:00A9`;
  - the record argument is `2800:0000`, with all three pointers nil.
  - Directed cases: `all_nil`, and `all_lists` (one `+108h` block, two `+C8h` nodes, one `+7Fh` node, each a
    separate heap block at offset 0).
- **`OVL_03BD_0174`:** fixtures give the `DS:4A20` object header height 168, width 21 and `DS:4A1E = 1`. These
  are the values measured natively at this row's own `+0198` call (`docs/re/RESIDENT_464_2632_FIRST_CALL.md:33-37`).
- **`OVL_0025_12FB`:** five directed cases:
  - three covering seeds exported by a capped auto-cover run (1,014 cases, 0 mismatches);
  - `cat0_table_2_entries` (`[BP+6] = 4900h`, two words and a zero at `ES:0100`);
  - `cat2_table_1_entry` (`[BP+6] = 9700h`, one word and a zero at `ES:0300`).

  The checker's `--auto-cover` defaults to 0, because unbounded mutation of `[BP+6]` can pick an unterminated table.

## Verified functions (2 registered + 2 cross-checks)

`CHECKER_ROWS` = `OVL_0077_0608`, `OVL_03BD_0174` (uncredited). `CROSSCHECK_ROWS` = `OVL_006C_0000`, `OVL_0025_12FB`
(already strict on main). The checker verifies all four in one run.

| Original ID | Segment:Offset | Code bytes | Instructions | Starts | Branch outcomes | C source |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `OVL_0077_0608` | `0x0077:0x0608` | 752 | 310 | 310/310 | 8/8 | `src/recovered/batch15b/vm_ovl_0077_0608_cpu.c` |
| `OVL_006C_0000` | `0x006C:0x0000` | 226 | 73 | 73/73 | 6/6 | `src/recovered/batch15b/vm_ovl_006c_0000_cpu.c` |
| `OVL_03BD_0174` | `0x03BD:0x0174` | 157 | 68 | 68/68 | 0/0 | `src/recovered/batch15b/vm_ovl_03bd_0174_cpu.c` |
| `OVL_0025_12FB` | `0x0025:0x12FB` | 594 | 229 | 229/229 | 18/18 | `src/recovered/batch15b/vm_ovl_0025_12fb_cpu.c` |

Runtime dependencies are lifted in the same batch, with zero credit and no coverage claim:
- `RES_00BA_0000`, `RES_00BA_01FB`, `RES_00BA_0282`, `RES_00BA_03A0`, `RES_00BA_08EF`, `RES_00BA_0973`;
- `RES_00BA_0BB8`, `RES_00BA_1037`, `RES_00BA_1073`, `RES_00BA_10E6`, `RES_00BA_1168`, `RES_00BA_11EA`;
- `RES_00BA_1282`, `RES_00BA_1325`, `RES_00BA_13AB`, `RES_00BA_2199`;
- `RES_0709_01DF`, `RES_0709_0626`, `RES_0464_2632`, `RPRO_046BB`, `OVL_0025_06FB`.

## Blocked rows (exact blockers)

- **`OVL_006C_35BE` and `OVL_03B4_0000`.** The original spins in GetMem's free-list walk (`0AF8:0319..0334`), which
  only stops at a node whose segment equals HeapPtr's.
  - Paths: `35BE` → `0464:1E5C` → `0464:248E` → GetMem; `03B4` → stub `03E9:0039` → `OVL_03CE_04FC` → `0464:248E`
    → GetMem.
  - A heap fixture alone does not unblock them. GetMem's success path calls HeapError through `[DS:4414]` at
    `0AF8:03B7`, and the default `0AF8:00A9` (`xor ax,ax; retf 2`) is in no VM manifest.
  - `lift_unit_vm.py` cannot lift it: `KeyError: Function RES_0AF8_00A9 not found in overlay/resident ledgers`.
  - Unblocking needs a ledger/catalog row for `0AF8:00A9` and its RTL lift, then a heap world like `006C_0000`'s.
    `03B4` also needs a realistic bitmap table at `DS:5E5A`; a nil entry makes `04FC` return at once and tests nothing.
- **`OVL_006C_34DF`.** It calls `RES_0464_2632` with `x = 24·[BP+8]`, `y = 3·[BP+0Ah]`, a 24×12 item. The only
  measured `DS:4A20` object (21 wide) is narrower than one item, so every argument gives the same negative clip and
  stack smash.
  - Unblocking needs the object geometry measured natively at a `34DF` call, plus the GetMem/HeapError work above
    for its `04FC` calls.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch15b_manifest.json`
  → `EMIT_CHECK OK (27 files)`.
- **Live differential:** `python3 -B tools/overlay/batch15b_vm_cpu_audit.py --unicorn` → four `ROW_EXECUTED ... PASS`
  lines and `UNICORN_VM_FIXTURES_AGREE: 4 functions, 72 cases`, with full reachable-start coverage enforced and zero
  mismatches. All four rows reach 100% of their starts and branch outcomes (table above).
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch15b_manifest.json` are loaded together.

## Limits

- The fixtures are stated environment, not observed game state. The exception is the `03BD_0174` object, which was
  measured natively. The `006C_0000` heap follows the SYSTEM heap contract, and its blocks are placed, not allocated
  by the game.
- The `12FB` directed cases fix the table contents. They show the walk's behaviour on terminated tables, not the
  game's table data.
- Verifier findings, not fixed here (each would change every VM checker and needs its own review):
  1. **A20.** Unicorn does not alias writes above 1 MiB back to low memory, but `pr_vm` does.
  2. **Sentinel.** A return is accepted on the linear address, not on `CS:IP`.
  3. **No cap.** There is no instruction cap on the original, and the verifier passes the C model a step budget of 0 (unlimited); the lifted bodies themselves call `pr_vm_tick`. An earlier version of this note said the lifted C ignores `step_budget`, which was wrong. Addressed by `docs/re/VERIFY_UNICORN_VM_CAPS.md`.
- The lifter misses global far pointers that are loaded with `mov`/`mov` and forwarded through a local.
- No parity, identity or credit claim.
