# Unit 0x38 public entry 35: two-stage target handler at +0x1086

## Scope and provenance

This is a hand-written C translation of the reachable wrapper (identity and
credit: see below). The pinned-main premise check found only the
uncredited generated VM body `src/recovered/batch16b/vm_ovl_0038_1086_cpu.c`,
`strict_full_c=0`, and the U9E dispatcher's slot-41 named gap. No credited
identity, hand-written C translation, or focused 1086 test was present.

Sheep Recall query `OVL_0038_1086 routine translation` found no earlier 1086
implementation. It reused the translation-first scope
(`sheep-recall:chunk:317122`, `sheep-recall:chunk:317059`,
`sheep-recall:chunk:317061`) and the lift-as-oracle boundary
(`sheep-recall:chunk:415965`). The repository's +0x2BC8 wrapper supplied the
callback pattern; the 1086 bytes and both selector calls were independently
checked.

| Ignored local input or original span | Evidence |
| --- | --- |
| `GAME.OVR` | 206,105 bytes; SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| `START.EXE` | 65,231 bytes; SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| U38 [0x1086,0x10C1) | File [0xFCE1,0xFD1C); 59 bytes / 24 instructions; SHA-256 `57814ae9517b0228e944dfed658634327392f6cc64275741c78facd62b103c5e` |

The overlay entry table has the sole public alias 35 at +0x1086. The U9E
dispatcher indexes stub `0041:00CF` at slot 41. There are no loader fixups in
this wrapper.

## Exact behavior and dependency boundary

`pr_u38_handler_1086` translates every reachable wrapper instruction over the
existing 1 MiB A20-off RAM and 14-field CPU profile. It calls the translated
+0x101D selector with the active character pointer from `DS:5D92/5D94`. If the
first result is null, the wrapper returns. Otherwise it **rereads** the active
pointer and calls +0x101D again.

The second result is not null-gated. The wrapper reads its byte at `+0x32` and
returns when that byte is nonzero. Consequently, a null second result reads
linear address `0x0032`. If the tested byte is zero, the wrapper pushes entry
argument words `[BP+0x0E]` and `[BP+0x0C]`, sets `AL=0x64` while retaining AH,
pushes CS, and near-calls the distinct +0x0FAC helper. A null second result
therefore supplies threshold word `0x0064` when linear `0x0032` is zero.
+0x0FAC returns with `RETF 6`; every normal wrapper path exits with `RETF 10`.

The two +0x101D calls compose the existing hand-written selector and expose its
resident +0x2E8B callback. +0x0FAC remains a separate 113-byte lifted helper
without a hand-written full-C translation, so `pr_u38_1086_dispatch` supplies
its call-entry effects. A successful dispatch applies `RETF 6`; a refused
selector or dispatch callback returns `PR_U38_1086_CALL_ABORT` with the pending
frame and without rollback.

## Verification

`tests/recovered/test_overlay_u38_handler_1086.c` passes with C11
`-Wall -Wextra -Wpedantic -Werror` and ASan/UBSan. It covers first-result null,
second-result null with both values at linear `0x0032`, nonzero and zero second
target bytes, the active-pointer reread, exact +0x0FAC arguments and threshold
words, both callback aborts, and invalid arguments.

`tests/recovered/check_overlay_u38_handler_1086.py` executes the original 59
wrapper bytes and the original 105-byte +0x101D selector in Unicorn. It
intercepts only the loaded resident +0x2E8B entry and +0x0FAC. 360 cases compare
the complete 1 MiB RAM, all 14 CPU fields, and ordered six-word resident and
five-word +0x0FAC entry frames: all five return routes x three stack layouts (incl.
DS/SS alias and 16-bit stack wrap) x three loaded resident segments x eight seed variants.

No native game capture was needed or run. Full +0x0FAC effects, reached game
caller state, live gameplay integration, and end-to-end native parity remain
unverified. Status: identity ACCEPTED by VP 2026-12-18 per owner decision; credit
approved in this PR.

## Identity argument

### Factor 1: how the game reaches this body

Derived by disassembling `OVL_0038_31A2` from `resources/DOS/POOLRAD/GAME.OVR`
(SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`),
not copied from `OVL_0038_0CC3_CPU.md`.

- L1, the installer store: in `OVL_0038_31A2` at `+33AD` `B8 CF 00` (`mov ax,00CFh`),
  `+33B0` `BA 41 00` (`mov dx,0041h`), `+33B3` `A3 CC 68` (`mov [68CCh],ax`),
  `+33B6` `89 16 CE 68` (`mov [68CEh],dx`). The segment word `0041h` at `+33B1`
  is fixup-relocated.
- L2, the slot: `(68CCh − 6828h) / 4 = 29h = 41` decimal, so the entry is
  `6828h + 4·29h`, table base `DS:6828h`, slot 41 decimal (`29h`).
- L3, the dispatch: `OVL_009E_0000` at `+0013` `mov al,[bp+10h]; xor ah,ah; mov di,ax; shl di,1; shl di,1`
  then `+001E` `lcall [di+6828h]`.
- L4, the stub: `0041:00CF` is `CD 3F 86 10 00`: `INT 3Fh` to offset `0x1086` of unit `0x38`,
  whose code offset in `GAME.OVR` is `0xEC5B`.

### Reachability limits

- `OVL_009E_0000` (the dispatcher) is NOT strict-credited.
- None of the dispatcher's constant-index callers passes `29h` (`41` decimal).
- The argument therefore rests on the credited installer `OVL_0038_31A2` being
  the only writer of `DS:68CC`/`DS:68CE`.

### Factor 2: documented game state the body itself uses

The 24 instructions read only two documented game-state items; they write no game
state directly (all writes happen through the `+0x101D` selector and `+0x0FAC` helper):

- active-character pointer at `DS:5D92/5D94`, defined in
  `docs/re/U38_TARGET_MASK81_25BC.md` and `docs/re/U38_TARGET_SELECTOR_CPU.md`
  (which state that the body passes the active character pointer from
  `DS:5D92/5D94`), not only in `docs/re/U38_TARGET_RESET_2B7D.md`.
- the selected target's record byte at `+0x32`, defined in
  `docs/re/U38_TARGET_RESET_2B7D.md` ("A nonnull selected target whose byte
  `+0x32` is nonzero ...") and `docs/re/U38_TARGET_RESET_2B7D_CPU.md`.
  The credited siblings `OVL_0038_2AE6` and `OVL_0038_2B7D` read record byte
  `+32h` with the same pattern. The MEANING of byte `+32h` is not documented.

The entry-frame words `[BP+0x0C]` and `[BP+0x0E]` are forwarded caller arguments,
not documented game variables; `DS:6818` is written only by the `+0x0FAC` helper,
not by this body. No other documented variable or record field is read or written
by these 24 instructions.

### Body span, byte count, and reviewed_commit form

- Body span: `OVL_0038 [0x1086,0x10C1)`; file `GAME.OVR [0xFCE1,0xFD1C)`; 59 bytes;
  SHA-256 `57814ae9517b0228e944dfed658634327392f6cc64275741c78facd62b103c5e`.
- Author PR for this body: #2285, merged head
  `4c5cdec3c2e96f2331e71da3adb2108d87c3e4b2`.
- `reviewed_commit` form: FORM 2. The evidence and C translation landed in an
  earlier commit; this identity argument lands separately in this packet commit,
  so if the row is later credited, `reviewed_commit` must be the commit that
  contains this argument, with the author PR named in `review_pr`.

## Credit evidence

The strict credit for `OVL_0038_1086` rests on the readable-C parity harness
`tests/recovered/check_overlay_u38_handler_1086.py` (360 original-byte full-state cases) and its
`--bit-coverage` assertion. The generated `checker` label in
`docs/re/credit_evidence_kind.csv` reads `check_overlay_u38_handler_1086.py;batch16b_vm_insn_audit.py`
because that is what the checker registry discovers for this id. The VM
per-instruction audit `batch16b_vm_insn_audit.py` checks the generated VM body,
not this hand-written C, and is a cross-check only, not the backing for this credit.
