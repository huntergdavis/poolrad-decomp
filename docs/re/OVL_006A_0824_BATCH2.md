# OVL_006A_0824 · batch-2 row card (merged hand-written model, no new emitter)

This row follows the VP ruling of 2026-12-13.

**What the batch carries.**

* The merged raw model is unchanged and its blobs are byte-identical to main `fb442ec3`:
  `src/recovered/overlay_u6a_0824_raw_cpu.c` and `include/poolrad/recovered/overlay_u6a_0824_raw_cpu.h`.
* The merged translation `overlay_u6a_sort_0824` is also unchanged.
* The registered checker is `tools/overlay/ovl_006a_0824_cpu_audit.py`: `CHECKER_ROWS` at line 16, profile `--unicorn`
  at `tools/overlay/checker_execution_profiles.json:245`.

**Checker stdout key (VP ruling 2026-12-13).** The checker itself is unchanged in this row. Main's checker prints
`differential()`'s wall time (line 195) in stdout, so two receipts from the same code had different stdout hashes
(ac1e0fbd… and aebec4c8…). Removing it is a zero-credit hygiene fix in its own PR, #2235 for issue #2233, and not part of this credit
row. This row's sha256(stdout) key is the post-#2235 value `83c6687469deb2cf86e4328bac4515d2fc3654f971f9f772c8ef6c9c7104aec1`
(two identical #2235 replays), so the row waits for #2235 to merge before its batch replay can be byte-compared.

**Which model the receipt covers.** `docs/re/OVL_006A_0824_CPU.md:8-11` (PM i21435) names the translation as the credit
candidate and the raw model as corroboration. The registered receipt, however, drives the raw model, and the
translation's cross-check skips the 119 LIMIT cases. This card therefore cites the raw model, because the receipt
covers that one. The reviewers and the VP decide which model the credit cites, at batch-3 time (Coordinator 2026-12-13).

## Body

GAME.OVR unit 6Ah `+[0824,08BF)` is 155 bytes and 57 instructions, ending in a plain `RETF` at +08BE. SHA-256
`c77f6aa2…7d7`. The checker asserts the following (`ovl_006a_0824_cpu_audit.py`):

* the media digests, at line 45;
* the body, with 155 bytes and 57 instructions, at line 49;
* no call, interrupt, port, multiply, divide or shift, at line 50;
* the seven jumps, at line 51;
* the single RETF, at line 53;
* no relocation in the span, at line 54.

## Identity argument (two-factor, #1195; not yet accepted)

**Factor 1: a game caller.** The row and its only caller are both `game_evidenced` census rows:

* the row itself at `docs/re/function_backlog_reconciliation.csv:369`;
* the caller, `OVL_006A_090A`, at line 370. It calls this body with an aligned `PUSH CS; CALL` at +0A4E
  (`docs/re/OVL_006A_0824_CPU.md:3`, `:32`).

**Factor 2: game-global state.** The body itself reads the game global `DS:[5D92]`/`[5D94]`, the far pointer to the
active character record (`docs/re/ECL_LOAD_HOOK_6BA0_SIGNED.md:23`). It re-reads that pointer before every access, and
sorts the record's 21 bytes at +17h..+2Bh by their low seven bits (`OVL_006A_0824_CPU.md:32`, `:57`). This is
state-borne, not argument-borne.

**Form.** This would be FORM 2: this card is the identity argument, and the batch PR is the author PR. The existing doc
explicitly does not claim identity (`OVL_006A_0824_CPU.md:30`). The reviewers decide whether to accept it.

**The recorded blocker remains.** No leaf entry was reached natively from a running caller
(`docs/re/U6A_0824_NATIVE_REACH_BOUNDARY.md`). This batch adds no reached-caller capture.

## LIMIT boundary

The original has two nested counted loops, i over 0..13h and j over i..14h, with the counters in its own frame. On
ordinary placements it terminates.

The model charges one unit of `*budget` per instruction, at `overlay_u6a_0824_raw_cpu.c:59-60`. LIMIT leaves the next
unexecuted instruction in IP (`overlay_u6a_0824_raw_cpu.h:10`, `:19`).

The checker runs the original under the same per-instruction budget and compares the stop and the remaining budget
(`ovl_006a_0824_cpu_audit.py:92-93`). The budgets are 100000 for ordinary cases and 30000 for alias cases (lines 24-25).

On the receipt, 119 cases end in LIMIT on both sides. They are the budget sweep, plus alias placements that rewrite the
loop counters. A LIMIT is a host bound, not a claim that the original hangs (`OVL_006A_0824_CPU.md:45`).

TRANSFER means RETF popped a return address that the sort's own stores replaced (`overlay_u6a_0824_raw_cpu.c:119`). There
are 11 such cases. Leaving the span is impossible, but it is still named (`:121`).

## Closure

It is empty. The body is a leaf, with no call, interrupt, port or relocation (checker lines 50 and 54). So no callee
status contract applies.

The array accesses `ES:[DI+17h]` go through the `pr_bus` (`overlay_u6a_0824_raw_cpu.c:49-50`). The frame and the G words
are flat.

## Not established

* These are supplied-state experiments.
* The differential runs without an EGA attached.
* The native reach blocker above is unchanged.
* Identity acceptance and any grant are left to batch integration and the two reviews.
