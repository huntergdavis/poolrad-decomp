# U38 routine: readable handler at +0x14EB

`pr_u38_handler_14eb` is a hand-written translation of all 68 reachable bytes /
29 instructions at U38 `[14EB,152F)`, file `[10146,1018A)`. SHA-256:
`b6404c1e62e4f5d7665d68e50005e0603f31c5aaafa1d7dd96ac1848ee56323d`.
Identity and credit: see the Identity argument section.

The model pushes the record pointer `[bp+0C/bp+0E]`, constant `3Eh`, the byte at
`es:[di+3]` from the far pointer at `[bp+8/bp+0A]`, and constant `3Ch`, then
enters the same-segment far-return routine `001F` via the original `push cs;
call` frame. If `001F` returns `AL==0`, the routine exits. Otherwise it calls
`00B0:0089` with `[bp+0C/bp+0E]` and two `01h` bytes; if that returns `AL==0` it
exits, else it calls `00BA:234A` with `[bp+0C/bp+0E]`. Every normal path returns
with `RETF 0Ah`.

The three call targets (`001F`, `0089`, `234A`) remain host boundaries. The host
supplies callee effects and complete far returns; the model checks returned
CS:IP and reports abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers three
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 14eb` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **72/72 cases** across three routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

## Identity argument

identity ACCEPTED by VP 2026-12-18 per owner decision; credit approved in this PR

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x34BE` `B8 1F 01`
  (`mov ax,011Fh`), `+0x34C1` `BA 41 00` (`mov dx,0041h`), `+0x34C4` `A3 20 69`
  (`mov [6920h],ax`), `+0x34C7` `89 16 22 69` (`mov [6922h],dx`). The segment word
  `0041h` at `+0x34C2` is fixup-relocated.
- L2, the slot: `(6920h − 6828h) / 4 = 3Eh = 62` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:011F` is `CD 3F EB 14 00`: `INT 3Fh` to offset `0x14EB` of unit
  `0x38`. Entry index `(011Fh − 20h) / 5 = 33h = 51` decimal; resolves to unit offset
  `0x14EB`.

This row is stored into slot 62 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `6920h`/`6922h` found only the installer stores
at `+0x34C4`/`+0x34C7` among mov-to-memory operands; the other occurrences of
`6920h` decode as immediate operands or data, not stores to that address. Method
limit: computed addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `3Eh` (62 decimal). The three
  data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:6920`/`DS:6922`.

### Factor 2: documented game state the body itself uses

The body reads one byte at offset `+3` of the far-pointer object supplied at
`[bp+8]`/`[bp+0A]` (the `les` at `+0x14F7`, read at `+0x14FA`) and pushes it
to near `+0x001F`. That byte is `B[3]`: B is the dispatcher's third parameter
at `[bp+8]`, not entry 32's P[3]. `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md`
defines B in its "Who calls the dispatcher, and what A and B are" section as "a
9-byte sidecar node in two callers ([RESIDENT_SIDECAR_LOOKUP.md]: key at +0,
link at +5/+7, so byte 3 is payload), a different structure in unit 0x77, and
null in three sites", and records that "B's type varies by caller". The same
`B[3]` access is used by the strict-credited siblings `OVL_0038_05D6`
(entry 13: "`A[0x15] = B[3]`") and `OVL_0038_2490` (entry 74: "`B[3] &= 0x0F`"
/ "`B[3] |= 0x10`"). The body does not treat the byte as signed; it only pushes
it. No `DS` game variable is read or written directly by this body; the remaining
fields are caller-supplied frame arguments. B's type varies by caller and the
game meaning of `B[3]` is unknown.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x14EB,0x152F)`; file `GAME.OVR [0x10146,0x1018A)`; 68 bytes;
  SHA-256 `b6404c1e62e4f5d7665d68e50005e0603f31c5aaafa1d7dd96ac1848ee56323d`.
- Author PR for this body: #2287, merged head
  `ca0e2d0030323e3aeb7bdd1efae713322404e204`.
- `reviewed_commit` form: FORM 2 (identity argument lands separately in this packet commit).

## Credit evidence

The strict credit for `OVL_0038_14EB` rests on the readable-C parity harness
`tests/recovered/check_overlay_u38_batch1.py 14eb` (72 original-byte full-state cases) and its
`--bit-coverage 14eb` assertion. The generated `checker` label in
`docs/re/credit_evidence_kind.csv` reads `batch16b_vm_insn_audit.py`
because that is what the checker registry discovers for this id. The VM
per-instruction audit `batch16b_vm_insn_audit.py` checks the generated VM body,
not this hand-written C, and is a cross-check only, not the backing for this credit.
