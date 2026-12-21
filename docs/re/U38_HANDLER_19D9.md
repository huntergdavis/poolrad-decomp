# U38 routine: readable handler at +0x19D9

`pr_u38_handler_19d9` is a hand-written translation of all 64 reachable bytes /
26 instructions at U38 `[19D9,1A19)`, file `[10634,10674)` (hex). SHA-256:
`e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938`.
Identity was argued below and REFUSED on factor 2 (VP ruling 2026-12-21); this routine is evidence-only and no credit is claimed.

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

Status: identity REFUSED (VP ruling 2026-12-21); evidence-only; no credit. Re-open only with new evidence about 9E:1869's reads and writes of the record pointer and byte +11Bh.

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

Byte-level sweeps (run 2026-12-21) of `GAME.OVR` and `START.EXE` (read-only, under
`/home/hunter/workspace/poolrad-decomp/resources/DOS/POOLRAD`; offsets/digests only,
no bytes copied into this doc) for the `6960h`/`6962h` address bytes:

- `GAME.OVR` (size 206105): `mov [6960h],ax` store form count=1 (file `0x121ef`);
  `mov [6962h],dx` store form count=1 (file `0x121f2`); raw `6960h` address bytes
  count=1 (the same store). Raw `6962h` address bytes count=5 total: the installer
  store (`0x121f4`) and four occurrences inside ASCII text strings (not memory stores).
- `START.EXE` (size 65231): no `6960h` address bytes (count=0) and no `6962h` store
  form (count=0). Raw `6962h` address bytes count=7, all inside ASCII text strings
  (not memory stores).

Method limits: only literal address-byte/store-form occurrences were swept; computed
(non-literal) store addresses are not covered. Slot 0 of the dispatch table
(`6826h:6828h`) is a far-pointer variable written by other routines, not a table entry
(`docs/re/OVL_009E_0000_HANDLERS.md:29`); this does not bear on slot 78 (`6960h/6962h`),
which is in the `31A2`-installed table-entry range (slots 1..139, except slot 88;
`docs/re/OVL_009E_0000_HANDLERS.md:22`, `:26-29`).

### Reachability limits

- `OVL_009E_0000` is NOT strict-credited.
- Two dispatcher constant-index callers pass `4Eh` (78 decimal): far `0086+18E3` and near `009E+1838`, both `MOV AL,4Eh` (in range) (`docs/re/OVL_009E_0000_INDEX_REACHABILITY.md:18`, `:21`; table `:11-27`). The `0086+18E3` site is inside `0x86:0x185b` (`docs/re/overlay_classification.csv:508`, `game_evidenced`, provisional, not in `docs/re/reviewed_function_identities.csv` or `docs/re/strict_full_c_addresses.csv`). The `009E+1838` site is inside `0x9e:0x175d` (`docs/re/overlay_classification.csv:578`, `game_or_other_library_unresolved`, unresolved, not in `docs/re/reviewed_function_identities.csv` or `docs/re/strict_full_c_addresses.csv`). The three data-dependent callers (`0038+2F40` item byte `+3Dh`, `0077+1543/+1663` item byte `+3Eh` guarded `> 7Fh`, and the forwarded-parameter paths through `009E+0026`/`009E+0160`) were not checked for this slot (`docs/re/OVL_009E_0000_INDEX_REACHABILITY.md:22-25`, `:29-66`). The reachability document's top verdict is "not provable from the code alone, and not claimed" for the refused domain (`:3`); this row's `4Eh` is in range, but reach of these two containing routines to the dispatcher is not established here.
- The argument rests on the credited installer `OVL_0038_31A2` being the only writer
  of `DS:6960`/`DS:6962`.
- Callee bodies `00B0:008E` and U38 `+001F` are host boundaries; no native capture.
- Both reviews of the translation were by free models and a strong-model review is deferred.

### Factor 2: documented game state the body itself uses

The body reads the following documented fields (offsets into the record A behind the
far pointer at `[bp+0xC]`/`[bp+0xE]` and the sidecar/node B behind `[bp+0x8]`/`[bp+0xA]`):

- record byte `+0x11B` of A, read at `+0x19E8` and pushed to the far probe `00B0:008E`
  (`docs/re/U38_HANDLER_19D9.md:8-13`; `docs/re/U38_HANDLER_19D9_CPU.md:15-17`). Record
  byte `+0x11B` is documented game state: `docs/re/RESIDENT_FIELD_0973.md:1` documents the
  resident display callee for field `+0x11B`, and `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES_NEXT.md:101`
  / `:108` document record byte `0x11B` as written/read by credited U38 effect entries.
- byte `+0x03` of B, read at `+0x1A03` and passed to U38 `+001F` (`docs/re/U38_HANDLER_19D9.md:12-15`;
  `docs/re/U38_HANDLER_19D9_CPU.md:18-19`). That byte is `B[3]`: B is the dispatcher's
  third parameter, not entry 32's P[3]. `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md:105-127`
  defines B as a sidecar/caller-supplied object whose type varies by caller, and
  `docs/re/OVERLAY_UNIT38_EFFECT_ENTRIES.md:160` / `:165` record the same `B[3]` access in
  strict-credited siblings (entry 13 / `OVL_0038_05D6` and entry 74 / `OVL_0038_2490`).
  The body does not treat `B[3]` as signed; it only forwards it. B's type varies by caller
  and the game meaning of `B[3]` is unknown.

No `DS` game variable is read or written directly by this body. The remaining values are
caller-supplied frame arguments and constants (`0x4E` key, word `1`).

### Factor 2: not settled

Objection considered: this body writes no game state of its own (only its local `[bp-1]`);
the meaning of `B[3]` is unknown; and the body's role is carried by its two callees.

Per callee (only what repository docs state):

- `00B0:008E` stub -> `OVL_009E_1869` (`0x9e:0x1869`, `docs/re/overlay_classification.csv:579`,
  `game_evidenced`, provisional; not in `docs/re/reviewed_function_identities.csv` or
  `docs/re/strict_full_c_addresses.csv`). `docs/re/U38_HANDLER_19D9_CPU.md:15-16` states the
  call passes the caller record and its byte `+11Bh`; `docs/re/U38_HANDLER_2866_CPU.md:16-19`
  states the probe receives the caller's actor and its byte `+32h` and a nonzero `AL` goes to
  the epilogue (on zero the caller continues). `docs/re/U38_HANDLER_2730_CPU.md:18-24,30-31`
  likewise treats it as a probe with original probe effects and live gameplay reachability
  unverified. No repository document states what game state `1869` itself reads or writes for
  the arguments this body passes (record pointer, record byte `+11Bh`); only caller-observed
  return gating is documented.
- U38 `+001F` gated sidecar append (`OVL_0038_001F`, credited: `docs/re/strict_full_c_addresses.csv:83`,
  `docs/re/reviewed_function_identities.csv:44`, `docs/re/overlay_classification.csv:181`
  `game_verified`). `docs/re/U38_GATED_APPEND_001F_CPU.md:3-7,32-39,41-44` states it checks
  `DS:[681F]` (game state): nonzero gate stores zero result and skips allocation; zero gate
  stores one and appends the supplied payload through raw `U9E +0E52` and `SYSTEM GetMem`
  (allocates/links node, clears next, writes payload bytes in original order), returning `AL`
  from the live local. This documents game-state read/mutation by the callee for the
  record/payload arguments it receives.

What is missing / not settled: (1) no document states `1869`'s own game-state reads/writes for
(record pointer, `+11Bh`) — its effect is unverified (`1869` not credited). (2) The meaning of
`B[3]` is unknown and the body only forwards it (as in the 14EB precedent, but 14EB's factor 2
rested on the documented `B[3]` field use plus credited caller/installer context; here the
gate/append callee `001F` is credited but the probe `1869` is not). (3) The body itself
dereferences/reads documented fields (`A+11Bh`, `B[3]`) but writes no DS game variable (only
local `[bp-1]`), so its own game-state mutation is indirect through callees.

Comparison with `06FB` refusal (`docs/re/REVIEW_LANE_HANDOFF.md:181-182`): `06FB` failed
factor 2 because its 13 instructions had no memory operand at all (display service / 2A0D
precedent). `19D9` is different in that it does dereference memory and reads documented record
fields (`A+11Bh`, `B[3]`), but it shares the weakness that its game-state effect is carried by
callees; because `1869`'s own state effect is undocumented/unceredited and `B[3]` meaning is
unknown, factor 2 is not settled by repository evidence available now.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x19D9,0x1A19)`; file `GAME.OVR [0x10634,0x10674)` (hex); 64 bytes;
  SHA-256 `e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938`. File range
  derived from `ovr[0xEC5B+start : 0xEC5B+end]` (`tests/recovered/check_overlay_u38_batch1.py:203`).
- Author PR for this body: #2295. Merge commit of PR #2295: `f0e883ef8480465525e29f6d4959ac239bb3d7a7`.
  Author PR head before merge: `c7bf109eddbd225f5b8ca39ce2fbb3c6dd519ca8`.
- `reviewed_commit` form: FORM 2 (translation merged earlier in #2295; merge commit
  `f0e883ef8480465525e29f6d4959ac239bb3d7a7`, author PR head before merge
  `c7bf109eddbd225f5b8ca39ce2fbb3c6dd519ca8`; the identity argument lands in this packet
  commit). The identity argument was reviewed and REFUSED on factor 2 (VP ruling 2026-12-21); it is not accepted and no credit is approved.

