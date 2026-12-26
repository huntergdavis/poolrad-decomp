# Strict credit without a game identity

Rulings: VP, 2026-12-23 (reversible), and 2026-12-24 for the two reviews in point 4. The identity standard in
[REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md) is unchanged.

## Rule

A routine whose C is proven may get strict credit without a game identity, by name, when an identity is out of reach.

1. **By name.** Each such routine is one row of [credited_without_identity.csv](credited_without_identity.csv), with its
   full address. There is no pattern, range or default. Each packet brings its names to the VP.
2. **Identity first.** The reason in the row says what was looked for and why nothing documented is used.
   A routine that uses documented game state gets an identity instead.
3. **Factor 1 stays required.** The routine must be shown to be reached from game code.
4. **The same C bar.** Readable C, every feasible branch reached, the sweep of single changes explained, and two
   independent PASS verdicts on the final head, at least one of them from a strong reviewer.
5. **Never library code.** A row that the queue classes as library code cannot be listed.
6. **Both numbers.** Every report says "N of 771, M of them without a game identity".
7. **An identity found later** moves the routine out of the list. The credit stays and M goes down by one.

A listed routine is not a game identity. It keeps the ownership `unknown` and does not count as a verified identity.

## Driver and runtime-helper code (Owner, 2026-12-25)

Question: "Should the 18 driver and helper functions count toward the 771?" Owner: "Yes."

Exactly 18 routines that were never a credit before may now get strict credit by name. They are **not game logic**: the
mark says what each one is.

| Mark | Routines |
|---|---|
| `driver` | `RES_08AE_0000`, `006C`, `00DC`, `017B`, `01A5`, `137C`, `13B1`, `13EA`, `1477`, `14EC`, `157A`, `160B`, `1742`, `17AE`, `181A` |
| `runtime helper` | `RES_0802_0000`, `0020`, `0175` |

The list the tools read is [owner_countable_driver_helpers.csv](owner_countable_driver_helpers.csv). It is closed: the
tools pin its ids, and so does `test_owner_countable.py`. Another id is another decision of the owner.

- **By canonical name, never with an identity.** Both the strict credit and the row in `credited_without_identity.csv`
  use the exact ID in the closed list, not an alias. The reason begins with the mark and a colon
  (`driver: ` or `runtime helper: `). Points 2 and 7 above do not apply: none of the 18 gets a game identity
  under any spelling of its address, whatever state it reads.
- **The same bar as every other row** (VP, 2026-12-25): points 1 and 3 to 6 above, with readable C, all tests, two
  readings with planted errors and two PR reviews. For port, timer and interrupt routines the PR says what the checker
  compares (port writes and their order, vector, IRET flags) and what it cannot.
- **The interrupt handler counts as reached** (VP, 2026-12-26), a closed exception for exactly five routines:
  `RES_08AE_13EA`, `1477`, `14EC`, `157A` and `160B`. No code calls `13EA`; `RES_08AE_137C` stores its address in the
  vector of interrupt 08h, and game code reaches `137C`. The vector write, the caller chain, the restore of the old
  vector and the calls from `13EA` to the others are in
  [U_MIXED_PACKET_9_IDENTITIES.md](U_MIXED_PACKET_9_IDENTITIES.md#interrupt-reachability-closed-five-row-ruling).
  This is not a rule for interrupt handlers in general.
- **Everything else stays never a credit**: any other member of `driver_internal` or `resident_runtime`, any other
  routine in the [08AE driver address range](RES_08AE_IDENTITY_POLICY.md), SYSTEM, CRT and the declared boundaries.
  A different spelling of a forbidden address does not make it creditable.
- **The classes are unchanged.** A member stays a ready dependency of its callers, with or without credit.
- **The total stays 771.** The rule itself credits nothing.

Five of the 18 (`13EA`, `1477`, `14EC`, `157A`, `160B`) are census-only: the queue has no row for them. The accounting
run that credits one adds exactly that row.

## The start-up exception and the heap-error hook (VP, 2026-12-25)

**Closed exception for exactly `OVL_0016_00AC` and the main entry `RES_0000_00F6`.** It is not a rule for "no caller
found". The main entry is game code itself and the start of every caller chain, so it meets factor 1 (point 3) by
name; nothing calls it, and the start-up sequence at image `0000:0006` of the unpacked `START.EXE` falls into it at
`0000:00F6`. `OVL_0016_00AC` meets factor 1 through the documented start-up call: the call at image `00F1h` goes to
`0016:0020`, the initialization of unit 16h ([STARTUP_UNITS.md](STARTUP_UNITS.md)). `00AC` may be credited by name.
The main entry has a verified identity already and may be credited with it; only its factor 1 rests on this
exception.

**`OVL_0016_0042`, the stored heap-error hook.** Factor 1 in full: `OVL_0016_00AC` stores the stub pointer
`0016:0025`, which resolves to `+0042h`, at `DS:4414h`; SYSTEM calls through that pointer on a heap error (unpacked
image `0B337h` and `0B343h`). No decoded game call of the routine exists
([census](FUNCTION_CEILING_CENSUS.md), "Missed overlay unit").

The header of unit 16h is in the expanded `START.EXE`, so the queue has no row for either routine. The accounting run
that credits one adds exactly that row, by name only; the list of these two ids is closed
(`tools/overlay/start_unit_rows.py`).

## What the tools enforce

`credited_without_identity.py` reads and checks the list. `function_queue.py` joins it to the queue; the later tools read it there.

| Check | Where |
|---|---|
| Strict credit needs a verified identity or a row in the list | `function_queue.py`, `function_alias_audit.py`, `function_backlog_reconciliation.py`, `function_candidate_queue.py`, `function_credit_delta_audit.py`, `strict_candidate_queue.py` |
| A listed row with an identity, without strict credit, of library code, or twice is refused | `function_queue.py` |
| Each row has a reason, a dated ruling, the reviewed commit and the hash of the original body | `credited_without_identity.py` |
| The body hash of every listed row is compared with the original, also after an edit by hand | `function_queue_audit.py`, `function_accounting_refresh.py` |
| Exactly the one approved row changes | `function_accounting_refresh.py` |
| Driver and helper code: only the 18, by canonical name, marked, without identity; SYSTEM, CRT and boundaries never | `owner_countable.py`, from `function_queue.py`, `function_accounting_refresh.py`, `strict_candidate_queue.py`, `tools/update_c_callable_progress.py` |
| A name of the list is accepted for a near-only start, and adds the row of a census-only one | `resident_callable_coverage.py` |
| A census-only routine of the list, credited by name, counts in the progress numbers | `tools/update_c_callable_progress.py`, `function_backlog_reconciliation.py` |
| Unit 16h: only `OVL_0016_0042` and `OVL_0016_00AC`, by name, never with an identity; the main entry's own name, and no other segment | `start_unit_rows.py`, from `function_queue.py`, `function_accounting_refresh.py`, `strict_candidate_queue.py`, `tools/update_c_callable_progress.py`; the other readers skip the two where they need a ledger or classifier line |
| As a caller, a listed row is no game evidence for the routine it calls | `strict_candidate_queue.py` (ready helpers), `review_facts.py` (status of a caller), `identity_sweep_class_a.py` |
| Both numbers in `PROGRESS.md`, `BATTLE_CARD.md` and the checkpoint agree with the tables, in CI and without media | `tools/update_c_callable_progress.py --check` |
| Both numbers are shown | `PROGRESS.md`, `BATTLE_CARD.md`, `function_accounting_checkpoint.json`, `tools/dashboard/dashboard.py` |

People check points 2, 3 and 4. The tools check only that a reason and a ruling are written down.
The comparison with the original needs the owner's files, so it runs on the project host and not in CI.

## START.EXE rows

Until now the accounting tool took only GAME.OVR routines, and START.EXE identities were typed into
`resident_inventory.py`. That set is now closed. Later identities are rows of
[reviewed_resident_identities.csv](reviewed_resident_identities.csv), with the same fields and the same review as the
overlay identities. The body is taken from the unpacked image at `segment * 16 + offset`.

A START.EXE routine that no overlay calls has no `RES_` name in the ledger. A row in either table gives it one, if its body
hash matches and at least one call to it was decoded. The name is not an identity.
