# Callable Progress Topline

**Topline: 515 of 769, 0 of them without a game identity.**

`docs/re/progress.json` records the Desk topline count:
`merged_c_callables` is the number of rows in
`docs/re/strict_full_c_addresses.csv`, over the locked denominator `769`.

## Command

To update `docs/re/progress.json` from the CSV:

```sh
python3 tools/update_c_callable_progress.py
```

To verify without writing anything:

```sh
python3 tools/update_c_callable_progress.py --check
```

Every accounting PR changes `docs/re/strict_full_c_addresses.csv` and
`docs/re/progress.json` together, and CI runs `--check` to enforce that they
match. The same command writes the topline above and checks the list
[credited_without_identity.csv](credited_without_identity.csv)
([CREDIT_WITHOUT_IDENTITY.md](CREDIT_WITHOUT_IDENTITY.md)).

## History

On 2026-12-23, the strict count (`400`) replaced the old bounded count
(`402`). The old count was updated by hand, went stale, and had no list of
routine names behind it.

On 2026-12-23 the owner took the 44 empty unit initializations out of the total:
"for poolrad, yes remove empty functions unless they serve some purpose later,
or we could just make them empty stubs". The locked denominator went from `813`
to `813 - 44 = 769`; the strict count did not change. The 44 are listed by name
in `empty_unit_init.csv` with the class `empty_unit_init`, the evidence is in
`STARTUP_UNITS.md`, and they stay in the C as empty stubs. The check refuses a
credit for any of them. `OVL_0086_3092` has the same bytes but is a handler, so
it stays in the total, and so do the initializations with real code.

## What the check does not prove

`docs/re/function_backlog_reconciliation.csv` has 808 rows with
`kind == "callable"`, the 44 empty initializations included, against the former
total of 813. The census (`FUNCTION_CEILING_CENSUS.md`) found
seven more routines that have no row in the table: 2 in an overlay unit and 5
in the timer driver at segment `08AE`. No credited ID is one of them;
crediting one requires adding a row first.

`808 + 7 = 815`, and the file that explains `815` against `813` was not found,
so that discrepancy remains open. It carries over into `769`.
