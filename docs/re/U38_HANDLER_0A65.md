# U38 slot 30: readable handler at +0x0A65

`pr_u38_handler_0a65` translates all 172 reachable bytes / 54 instructions at
U38 `[0A65,0B11)`, file `[0F6C0,0F76C)`. SHA-256:
`6e01f0bd068676f7cce373b86d65d381ae966a4049d86637537bfc9827f48886`.
The 31A2-installed handler is U9E slot 30. No identity or credit is claimed.

The model reads the record's `+108` far pointer P. Nonzero P byte `+2` triggers
`0B0B` and `16EC`. It then clears P bytes `+2/+1`, calls `0BB8`, when record byte `+112` is above
`0x34` decrements it by two, otherwise sets it to `0x32`, copies the
result to `+111`, and calls `09E3` only when the record pointer equals
`DS:5D92/5D94`. Every normal path returns with `RETF 0Ah`.

`0B0B`, `16EC`, `0BB8`, and `09E3` remain host boundaries. The host supplies
callee effects and complete returns; abort and unexpected transfer preserve
state at the boundary without rollback.

The focused C11 strict-warning ASan/UBSan test covers seven routes, abort,
transfer, and argument checks. `check_overlay_u38_batch1.py 0a65` compares full
RAM, all CPU fields, and ordered call frames against original bytes in **168/168
cases**, including both P byte `+2` paths, field thresholds, active-pointer outcomes,
eight seed variants per (route, layout), DS/SS alias, and stack wrap. No callee body, native game capture, gameplay
integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

## Identity argument

identity argued, not accepted

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x331E` `B8 A2 00`
  (`mov ax,00A2h`), `+0x3321` `BA 41 00` (`mov dx,0041h`), `+0x3324` `A3 A0 68`
  (`mov [68A0h],ax`), `+0x3327` `89 16 A2 68` (`mov [68A2h],dx`). The segment word
  `0041h` at `+0x3322` is fixup-relocated.
- L2, the slot: `(68A0h − 6828h) / 4 = 1Eh = 30` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:00A2` is `CD 3F 65 0A 00`: `INT 3Fh` to offset `0x0A65` of unit
  `0x38`. Entry index `(00A2h − 20h) / 5 = 1Ah = 26` decimal; resolves to unit offset
  `0x0A65`.

This row is stored into slot 30 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `68A0h`/`68A2h` found only the installer stores
at `+0x3324`/`+0x3327`; the other byte occurrences (e.g. `0x2DD72`, `0x82B8`) decode
as unrelated instructions, not stores to those addresses. Method limit: computed
addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `1Eh` (30 decimal). The three
  data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:68A0`/`DS:68A2`.

### Factor 2: documented game state the body itself uses

The body reads and writes the following documented fields:

- record far pointer at `+0x108`/`+0x10A` of the character record A at
  `[bp+0xC]`/`[bp+0xE]` (read at `+0x0A6E`); P is the object at `A+0x108`,
  defined in `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md` (entry 32: "P = far pointer
  `A[0x108..0x10B]`"; entry 4 also defines P as "`A[0x108..]`") and
  `docs/formats/DOS_CHARACTER.md`
  (`0x104..0x10b` in-memory far-pointer slots).
- P byte `+2` (tested at `+0x0A73`; written `0` at `+0x0AA2`) and P byte `+1`
  (cleared at `+0x0AAF`). These are NOT documented: `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md`
  lists only P bytes 3 and 6 and the far pointer at 0xA for P.
- record A bytes `+0x112` (handled at `+0x0AC2`..`+0x0AE1`: compared to `0x34`
  unsigned; if at most `0x34` set to `0x32`, otherwise decremented by 2) and
  `+0x111` (written at `+0x0AE9`). These are bytes of the character record A
  read through `les di,[bp+0xC]`, used as `A[0x111]` in entry 16 and as both
  `A[0x111]` and `A[0x112]` in entry 28. The phrase "record offsets ... `+0x111`,
  `+0x112`" is from the "Who calls the dispatcher" paragraph of
  `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md` ("record offsets these routines use
  (`+0x15`, `+0x108..0x10B`, `+0x111`, `+0x112`)"). They are bytes of the character record A; they are not bytes of P (the object at A[0x108]) and not bytes of Q (P[0xA..0xD]).
- active-character pointer at `DS:5D92`/`DS:5D94` (compared at `+0x0AF4` against `DS:5D94` (segment half) and `+0x0AFA` against `DS:5D92` (offset half)),
  defined in `docs/re/U38_TARGET_SELECTOR_CPU.md` and
  `docs/re/U38_TARGET_MASK81_25BC.md`.

The game meaning of `+0x111`/`+0x112` is not established beyond their use as
counters in the effect entries. No other `DS` game variable is read or written
directly by this body.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x0A65,0x0B11)`; file `GAME.OVR [0xF6C0,0xF76C)`; 172 bytes;
  SHA-256 `6e01f0bd068676f7cce373b86d65d381ae966a4049d86637537bfc9827f48886`.
- Author PR for this body: #2286, merged head
  `612add5937643c2e0404f0590be30c2d352a8a36`.
- `reviewed_commit` form: FORM 2 (identity argument lands separately in this packet commit).

