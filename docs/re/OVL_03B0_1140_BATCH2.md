# OVL_03B0_1140 · batch-2 row card (merged hand-written model, no new emitter)

This row follows the VP ruling of 2026-12-13.

**What the batch carries.** The merged raw model is unchanged, and its blobs are byte-identical to main `fb442ec3`:

* `pr_u3b0_entry6_1140_cpu`, in `src/recovered/overlay_u3b0_entry6_1140.c`;
* `include/poolrad/recovered/overlay_u3b0_entry6_1140.h`.

**Registering the existing checker.** On main, `tools/overlay/u3b0_alloc_1140_cpu_audit.py` is not registered for any
row. This batch registers it with insertions only:

* `CHECKER_ROWS` at line 30;
* a `--compile-only` mode at lines 444 and 449-453, which builds the same library and prints `CHECKER_BUILD_OK`;
* profile `--unicorn` in `tools/overlay/checker_execution_profiles.json`.

Nothing else in the checker changes. `check_checker_builds.py OVL_03B0_1140` builds 1 checker for 1 row.

## Body

GAME.OVR unit 3B0h `+[1140,11F3)` is 179 bytes and 58 instructions, ending in `RETF 6` at +11F0. SHA-256
`fdced3a4…c5c`. The checker's `source()` asserts:

* the extent and digest;
* the two `LCALL 0AF8:023F` sites at +114A and +11A8, each carrying its own unit fixup;
* that the next routine's prologue begins at +11F3.

## Identity argument (two-factor, #1195; not yet accepted)

**Factor 1: a game caller.** The U1C VERTICAL MENU at `0x1C:+0F73` calls stub `3C5:003E`. The overlay inventory maps
that stub to unit 3B0, and the function ledger maps it to public entry 6, which is +1140
(`docs/re/U3B0_ENTRY6_FULLSTATE_1140.md:3-14`).

* The census row is `docs/re/function_backlog_reconciliation.csv:598`, with alias `STUB_03C5_003E`.
* The caller routine is `OVL_001C_0F08`, which is `game_verified` (`function_backlog_reconciliation.csv:31`).

**Factor 2: open.** The body builds the menu's node list: a 2Eh-byte head, then one node per count step. It clears byte
0, byte 29h and the far link at 2Ah/2Ch, and stores the head through the caller's output pointer
(`U3B0_ENTRY6_FULLSTATE_1140.md:28-38`).

The candidate argument is that these nodes are the vertical menu's own records: their link layout and their
argument-borne output were written by the game's menu caller. The census rates the row a `helper_candidate`. Earlier
helper rows were credited on aligned game callers: `OVL_03B0_08D7` and `OVL_03B4_00C7`
(`docs/re/reviewed_function_identities.csv:156`, `:164`).

**Form.** This would be FORM 2, with this card as the argument. The merged doc says "It is not a new identity"
(`docs/re/U3B0_ALLOC_1140_CPU.md:6`). The reviewers decide; nothing here grants it.

## LIMIT boundary

The original allocates once for the head and once for each count step from 2 to a positive signed count. The count is
bounded by 7FFFh, and each allocation can end in RunError instead.

The model's `max_allocations` caps the GetMem calls actually executed:

* the guard is checked first: opcode 9Ah and target 023Fh (`overlay_u3b0_entry6_1140.c:224`);
* then the budget (`:229`).

At exhaustion LIMIT stops at the next LCALL, with the size already pushed and the far frame not pushed
(`overlay_u3b0_entry6_1140.h:51-52`).

GetMem's own free-list walk cap is `max_heap_steps`, passed at `:240`. When it is reached, GetMem returns
`PR_SYSTEM_GETMEM_LIMIT` (`system_getmem_023f_cpu.h:22`), and this model reports that as CALLEE (`:244`).

The checker drives both caps (`u3b0_alloc_1140_cpu_audit.py:104`, defaults `cap=64` and `allocations=128`) and the
original stops at the same points:

* `allocation-limit-0..3` and `cycle`;
* `per-call-budget`;
* `guard-before-budget`.

On the receipt these are 7 LIMIT, 7 CODE and 50 CALLEE stops out of 280, all compared with the original.

## Closure

| Sites | Callee | State on main | Composed at |
|---|---|---|---|
| +114A, +11A8 | SYSTEM GetMem 0AF8:023F (its core 0308..03D2, rounding 0491..04A1 and default HeapError 00A9) | runtime covered (`tools/overlay/strict_candidate_queue.py:144`); its RunError stop maps to `RES_0AF8_00E2` (`:170`) | `pr_system_getmem_023f`, `overlay_u3b0_entry6_1140.c:240` |

How GetMem's results are handled:

* A GetMem status other than RETURNED is CALLEE with GetMem's own status kept (`:244`). That includes RunError 203,
  a non-default HeapError and the walk cap.
* A return to an unexpected CS:IP is TRANSFER (`:248`).

The checker runs GetMem from the original expanded image. It compares all 1 MiB of RAM and CPU14, unmasked, and reports
the closure's coverage: 159 of 165 starts, with GetMem 0383..0386 and 03CB..03D0 unreached.

## Status contract: stated deviation

The merged model maps GetMem's RunError and GetMem's own TRANSFER to CALLEE (`overlay_u3b0_entry6_1140.c:244`). The
generated batch rows would propagate them as RUNERROR and TRANSFER. GetMem has no exit-class stop.

Under the ruling the model is unchanged, so this deviation is stated for the reviewers. The receipt includes RunError
cases, which are CALLEE with GetMem status 2.

## Not established

* These are supplied-state experiments.
* The native DOSBox-X mode of the checker (`--native`) is not part of the registered profile.
* No fixture reaches TRANSFER.
* Identity acceptance and any grant are left to batch integration and the two reviews.
