# U1C +0A09: ECL PRINT / PRINTCLEAR with every callee real

`pr_u1c_print_0a09_bus_cpu`
([source](../../src/recovered/overlay_u1c_print_0a09_cpu.c),
[contract](../../include/poolrad/recovered/overlay_u1c_print_0a09_cpu.h))
composes the complete GAME.OVR handler U1C `[0A09,0A9F)` with real raw-CPU
models of all its far callees. The bounded hook model in
[U1C_PRINT_0A09.md](U1C_PRINT_0A09.md) and its API are unchanged; this is a
separate composition; that note's merged decode (PR #186, `70a96f59`) is its
source provenance.

## Original span

| Item | Value |
| --- | --- |
| Span | U1C `[0A09,0A9F)`, GAME.OVR file `[174F,17E5)` |
| Size | 150 bytes, 65 instructions, all branches forward, plain `RETF` |
| SHA-256 | `e14b2134252480a0c064c7e6bdf7f9623935e41c0f3a3a23f95aad6fd16ea838` |
| Frame | `PUSH BP; MOV BP,SP; SUB SP,100h`: a 256-byte local, no arguments |
| Media | GAME.OVR `872964a3…7928614`, START.EXE `d825df2b…a07bd` (owner-held, ignored) |

The audit pins the body hash, decode extent, the six far-call operands and
their exactly six overlay fixups, the original push counts before each call
and every callee's `RETF` cleanup, read from the bytes.

| Site | Callee (stub → real) | Entry SP | Cleanup |
| --- | --- | --- | --- |
| +0A13 | `002B:002A` → U25 +0000 operand loader, one operand | S−108h | RETF 2 |
| +0A32 | `002B:0025` → U25 +0136 slot value(1) | S−10Ch | RETF 2 |
| +0A38 | 00BA:1073 word → string into `SS:BP−100h` | S−10Ch | RETF 2 |
| +0A46 | SYSTEM 0B25 StrStore → `DS:70C8`, capacity FFh | S−110h | RETF 0Ah |
| +0A69 / +0A91 | 0709:0768 printer, window (1,11h)–(26h,16h), colour 0Ah | S−116h | RETF 10h |

S is the entry SP. Tag `[7006] ≥ 80h` skips +0A29..+0A46; latch
`[6F7F] = 11h` prints at the live cursor (PRINT), otherwise the cursor is
set to (1,11h) and the printer clears the window (PRINTCLEAR).
`[84E4] := 0` and `[4A00] := 1` precede the tag test; `[4A00] := 0` follows
the print.

## Composition

Each far call's opcode, offset and segment are read live. The two U25 calls
go through the loaded overlay stubs; their `EA` target and segment are read
live and must name entries +0000 and +0136. The loader receives the SYSTEM
segment from the live +0A46 operand. Callees run as merged models:

- U25 +0000 (`pr_u25_load_operands_0000`, strict) with +06AF and the
  +1153/+12FB string cores;
- U25 +0136 (`pr_u25_slot_value_0136`, strict) with +06AF and the complete
  +0E0C load-word, classifier, load-hook and party-index chain;
- 00BA:1073 (`pr_res_00ba_1073_cpu`), re-proved here under
  [REVIEW_LANE_HANDOFF §6](REVIEW_LANE_HANDOFF.md), as in U77 +050D; no
  separate 1073 credit;
- SYSTEM StrStore 0B25 (runtime model);
- 0709:0768 (strict) with its real 0DD3, 06A7, 0714 and leaves. Its
  window-full `STOP_BF5` is completed by the strict 0709:0BF5 prompt
  (05EB, 0626, ReadKey 0899:0059) and the printer resumes at 0999h, as in
  0768's registered continuous mode.

Every callee must return to the instruction after its call; otherwise the
composition reports TRANSFER (prompt return frame included).

## Domain and inherited preconditions

The admitted domain is the callees' own, plus the entry window:

- CS, DS and SS ordinary in 00BA:1073's sense (segment below 9000h or at
  least B000h), checked at entry; otherwise ARGUMENT, nothing changed;
- exactly 1 MiB A20-off RAM on a bus with EGA attached; immutable relocated
  code; frame, data and code
  disjoint; valid loaded stubs, script, operand tables, font and pages;
- entry SP `0416h..FFFCh`. The lower bound is 0768's entry floor (0300h at
  S−116h; the loader's 022Ah at S−108h is weaker). The upper bound keeps the
  outer four-byte return frame contiguous. Outside it the API returns
  ARGUMENT with CPU, RAM and EGA unchanged;
- **finite party lists only (inherited).** The numeric path calls U25 +0136,
  whose load-word chain may walk the party list at `DS:5D96` through record
  +104h/+106h. Its strict credit
  ([U25_SLOT_VALUE_0136.md](U25_SLOT_VALUE_0136.md)) admits finite lists
  and states that cyclic lists do not terminate. 0A09 adds no loop of its
  own and inherits that precondition unchanged. No claim is made for cyclic
  lists. Tags 04h..7Fh return the live, uninitialized slot-value local, as
  the original does;
- the 0768 window is constant here (x1 ≤ x2, y1 ≤ y2), so 0768's documented
  x1 > x2 non-terminating case cannot arise from this caller.

Limits are refusal boundaries, not returns: the loader's operand and string
budgets, the printer's own budgets (fresh at each entry and resume) and
`max_prompts`. The audit's LIMIT case stops at the 0BF5 entry before the
first prompt; the original is stopped at the same state.

## Evidence

[`ovl_001c_0a09_cpu_audit.py`](../../tools/overlay/ovl_001c_0a09_cpu_audit.py)
(`--unicorn`) runs the relocated START.EXE image, the U1C body, the U25 unit
with its fixups applied and loaded stubs, under one scripted environment
(EGA aperture as an independent device; INT 16h/21h and driver ports
scripted; any other IN, OUT or INT refuses). It compares C against the
original bytes on CPU14 with unmasked FLAGS, the full backing RAM, the EGA
state, ordered EGA OUTs and VRAM writes, the device log, each reached callee
entry SP and return frame, and each continuation SP. Coverage must reach
all 65 starts and both outcomes of both conditional branches.

Cases: numeric tags 00h, 01h (window word; party member, party absent, nil
list), 02h (pair 0 and FFFFh), 03h (pseudo byte) and 40h (uninitialized
local); string tags 80h (packed, empty, long enough to fill the window) and
81h (address); PRINT and PRINTCLEAR; cursor outside the window; CRT delay
on; SP endpoints; three FLAGS patterns; one prompt LIMIT; and three atomic
refusals: SP 0415h, SP FFFDh and SS 9000h.

At evidence pin `1fa835bbebe79ac0574216c85158ac149e0f5122` on
`d0367e71`, registered FIFO ticket **529** returned **AGREE**:

- 25 cases: **21 full original returns**, one prompt **LIMIT** matched at
  the 0BF5 entry, and three atomic C refusals (SP 0415h, SP FFFDh, SS 9000h)
  with CPU, RAM, EGA and device log unchanged;
- **65/65** starts and **4/4** conditional outcomes;
- **19,134** ordered EGA OUTs and **57,408** ordered VRAM writes matched,
  with the EGA planes, latches and registers;
- one real window-full **0BF5 prompt with ReadKey** completed and the
  printer resumed (the long packed string); the device logs matched;
- the party-list operand class ran with nil, active-member and
  absent-active finite lists; every reached callee entry SP, return frame
  and continuation SP matched the pinned frame table.

The U25 +0136 audit's declared FLAGS split for its shift rules cannot reach
this caller's return: BA:1073 overwrites FLAGS after the slot value, and
the printer's flags are final. CPU14 and FLAGS were compared unmasked.
No native 0A09 reachability is established by this corpus.

Comparison SHA-256
`b7f18707d6187337a611aea5fcc3a3973fa03e505b0ec83c375ae7c3eb879fc5`;
registered receipt SHA-256
`1d358da692724aa5bf2afbbcc0a9444f9409793b6a62f5edab6fdb3e8ab71527`.

## Accounting

No accounting is changed by the evidence commits. A separate conditional
grant follows only after the exact registered replay.
