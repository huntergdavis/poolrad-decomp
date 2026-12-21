# U38 routine: readable handler at +0x19D9

`pr_u38_handler_19d9` is a hand-written translation of all 64 reachable bytes /
26 instructions at U38 `[19D9,1A19)`, file `[10634,10674)` (hex). SHA-256:
`e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938`.
Identity is argued below and is pending review; no credit is claimed.

The model loads the record far pointer at `[bp+0xC]/[bp+0xE]` and the other
argument far pointer at `[bp+0x8]/[bp+0xA]`. It reads byte `+0x11B` of the
record, pushes it, and calls the far probe at `00B0:008E` (segment fixup at
`+0x19F1`). The probe returns AL in `{0,1}`; a nonzero AL returns directly.
On zero, the wrapper pushes the record pointer again, pushes key `0x4E`,
pushes byte `+0x03` of the other argument, pushes word `1`, and near-calls
U38 `+0x001F` (gated append). It stores the returned AL at `[bp-1]` and returns
with `RETF 0Ah`.

The far probe `00B0:008E` and the near gated append `+001F` remain host
boundaries. The host supplies callee effects and complete returns; the model
checks returned CS:IP and reports abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes (probe nonzero / probe zero), abort, transfer, and argument checks,
including explicit verification of pushed argument bytes for both calls.
`tests/recovered/check_overlay_u38_batch1.py 19d9` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

Mutant sensitivity (all mutants fail parity; M2, M7, M9, M10 also fail C test):
- M2: record byte offset `0x11B` -> `0x11A` — FAIL (parity, C test)
- M7: other byte offset `0x03` -> `0x02` — FAIL (parity, C test)
- M9: record read replaced by constant `0` — FAIL (parity, C test)
- M10: other read replaced by constant `0` — FAIL (parity, C test)

## Conditional branches

| Offset | Condition | Taken outcome | Not-taken outcome | Harness mode |
|---|---|---|---|---|
| `+0x19F5` | `OR AL,AL` / `JNE 0x1A13` | AL != 0: skip gated append, jump to epilogue | AL == 0: fall through to gated append setup | mode 0 (zero), mode 1 (nonzero) |

## Values read after a callback

- After `00B0:008E` returns (at `+0x19F3`): `AL` is read by `OR AL,AL`. The stub returns AL in `{0,1}` per mode.
- After `+001F` returns (at `+0x1A10`): `AL` is read and stored to `[bp-1]`. Stub returns unpredictable AL (hardened harness path); no memory mutation needed.

## Identity argument

Status: identity PENDING review; NOT accepted; no credit.

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`).

- L1, the installer store: in `OVL_0038_31A2` at code offset `+0x358E`
  (`mov ax,0160h`), `+0x3591` (`mov dx,0041h`), `+0x3594` (`mov [6960h],ax`),
  `+0x3597` (`mov [6962h],dx`). The segment word at `+0x3592` is fixup-relocated
  (same relocated-segment store pattern as `docs/re/U38_HANDLER_1935.md:38-41`).
- L2, the slot: `(6960h − 6828h) / 4 = 4Eh = 78` decimal.
- L3, the dispatch: `OVL_009E_0000` at `+0013` ... `+001E` `lcall [di+6828h]`
  (same dispatch as `docs/re/U38_HANDLER_1935.md:43`).
- L4, the stub: `0041:0160` is an `INT 3Fh` overlay stub to offset `0x19D9` of
  unit `0x38` (stub address/entry recorded at `docs/re/U38_HANDLER_19D9_CPU.md:4-6`;
  START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`).
  Entry index `(0160h − 20h) / 5 = 40h = 64` decimal; resolves to unit offset
  `0x19D9`.

This row is stored into slot 78 only.

### Sweep for other writers

A byte-level sweep of `GAME.OVR` for `6960h`/`6962h` store operands found only the
installer stores at `+0x3594`/`+0x3597` (the `mov [6960h],ax` and `mov [6962h],dx`
store forms occur once each, at those file offsets). Other occurrences of the `6962h`
address bytes in `GAME.OVR` are inside ASCII text, not memory stores. Method
limit: computed addresses would not be seen.

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- None of the dispatcher's constant-index callers was shown to pass `4Eh` (78 decimal).
  The three data-dependent callers were not checked for this slot.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:6960`/`DS:6962`.
- Callee bodies `00B0:008E` and U38 `+001F` are host boundaries; no native capture.
- Both reviews of the translation were by free models and a strong-model review is deferred.

### Factor 2: documented game state the body itself uses

The body reads the following documented fields (offsets into the record A behind the
far pointer at `[bp+0xC]`/`[bp+0xE]` and the sidecar/node B behind `[bp+0x8]`/`[bp+0xA]`):

- record byte `+0x11B` of A, read at `+0x19E9` and pushed to the far probe `00B0:008E`
  (`docs/re/U38_HANDLER_19D9.md:8-13`; `docs/re/U38_HANDLER_19D9_CPU.md:15-17`). Record
  byte `+0x11B` is documented game state: `docs/re/RESIDENT_FIELD_0973.md:1` documents the
  resident display callee for field `+0x11B`, and `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES_NEXT.md:101`
  / `:108` document record byte `0x11B` as written/read by credited U38 effect entries.
- byte `+0x03` of B, read at `+0x1A07` and passed to U38 `+001F` (`docs/re/U38_HANDLER_19D9.md:12-15`;
  `docs/re/U38_HANDLER_19D9_CPU.md:18-19`). That byte is `B[3]`: B is the dispatcher's
  third parameter, not entry 32's P[3]. `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md:105-127`
  defines B as a sidecar/caller-supplied object whose type varies by caller, and
  `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md:160` / `:165` record the same `B[3]` access in
  strict-credited siblings (entry 13 / `OVL_0038_05D6` and entry 74 / `OVL_0038_2490`).
  The body does not treat `B[3]` as signed; it only forwards it. B's type varies by caller
  and the game meaning of `B[3]` is unknown.

No `DS` game variable is read or written directly by this body. The remaining values are
caller-supplied frame arguments and constants (`0x4E` key, word `1`).

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x19D9,0x1A19)`; file `GAME.OVR [0x10634,0x10674)` (hex); 64 bytes;
  SHA-256 `e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938`. File range
  derived from `ovr[0xEC5B+start : 0xEC5B+end]` (`tests/recovered/check_overlay_u38_batch1.py:203`).
- Author PR for this body: #2295, merged head `f0e883ef8480465525e29f6d4959ac239bb3d7a7`
  (author PR head `c7bf109eddbd225f5b8ca39ce2fbb3c6dd519ca8`).
- `reviewed_commit` form: FORM 2 (translation merged earlier in #2295, merge `f0e883ef`,
  author PR head `c7bf109e`; the identity argument lands in this packet commit). The
  identity argument is argued here and is pending review; it is not accepted and no credit
  is approved.

