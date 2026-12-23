# Callable Progress Topline

`docs/re/progress.json` records the Desk topline count:
`merged_c_callables` is the number of rows in
`docs/re/strict_full_c_addresses.csv`, over the locked denominator `813`.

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
match.

## History

On 2026-12-23, the strict count (`400`) replaced the old bounded count
(`402`). The old count was updated by hand, went stale, and had no list of
routine names behind it.

## What the check does not prove

`docs/re/function_backlog_reconciliation.csv` has 808 rows with
`kind == "callable"`, not 813. The census (`FUNCTION_CEILING_CENSUS.md`) found
seven more routines that have no row in the table: 2 in an overlay unit and 5
in the timer driver at segment `08AE`. No credited ID is one of them;
crediting one requires adding a row first.

`808 + 7 = 815`, and the file that explains `815` against `813` was not found,
so that discrepancy remains open. The locked denominator remains `813`.
