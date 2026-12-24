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
6. **Both numbers.** Every report says "N of 769, M of them without a game identity".
7. **An identity found later** moves the routine out of the list. The credit stays and M goes down by one.

A listed routine is not a game identity. It keeps the ownership `unknown` and does not count as a verified identity.

## What the tools enforce

`credited_without_identity.py` reads and checks the list. `function_queue.py` joins it to the queue; the later tools read it there.

| Check | Where |
|---|---|
| Strict credit needs a verified identity or a row in the list | `function_queue.py`, `function_alias_audit.py`, `function_backlog_reconciliation.py`, `function_candidate_queue.py`, `function_credit_delta_audit.py`, `strict_candidate_queue.py` |
| A listed row with an identity, without strict credit, of library code, or twice is refused | `function_queue.py` |
| Each row has a reason, a dated ruling, the reviewed commit and the hash of the original body | `credited_without_identity.py` |
| The body hash of every listed row is compared with the original, also after an edit by hand | `function_queue_audit.py`, `function_accounting_refresh.py` |
| Exactly the one approved row changes | `function_accounting_refresh.py` |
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
