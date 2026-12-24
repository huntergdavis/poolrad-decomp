# Callable Progress Topline

**Topline: 545 of 771, 18 of them without a game identity.**

## Under re-reading: 7 credited rows

A credit needs two independent readings of the whole C against every original instruction. For these seven the second full reading is outstanding. One reader read the whole C of each; the report of the other names only parts of it. The checker passes for all seven and no wrong C was found. The VP ruled on 2026-12-24 that they stay in the count and are named here, and that a row without a full second reading by 2026-12-26 20:00 UTC leaves the count until it has one.

- `OVL_006F_0482`
- `OVL_006F_1262`
- `OVL_0077_0D70`
- `OVL_009E_0F06`
- `OVL_03C6_0996`
- `OVL_0038_0233`
- `OVL_0086_1F41`

Until then every report gives both numbers: the topline, "7 of them under re-reading".

## The count

`docs/re/progress.json` records the Desk topline count:
`merged_c_callables` is the number of rows in
`docs/re/strict_full_c_addresses.csv`, over the locked denominator `771`.

The denominator is a number of names, `808 + 7 - 44 = 771`:

| Routines | Where they are named |
|---|---|
| 808 | rows with `kind == "callable"` in [function_backlog_reconciliation.csv](function_backlog_reconciliation.csv) |
| 7 more | [function_backlog_census_only.csv](function_backlog_census_only.csv): 2 in overlay unit 16h, 5 in the timer driver at segment `08AE` |
| 44 fewer | the empty unit initializations in [empty_unit_init.csv](empty_unit_init.csv) |

The tool below counts these names by address, each routine once, and refuses a total that differs from them.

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

On 2026-12-24 the owner set the total to `771`. The former `813` had come from
a figure whose origin was never found; the names give `815` with the 44 and
`771` without them.

## What the check does not prove

That every callable routine of the game is among the names. The seven census-only
routines have no row in the backlog table. Crediting one requires moving it there
first: a new row in the backlog and its line out of the census-only file, in one change. The way the starts were found, and its limits, are in
[FUNCTION_CEILING_CENSUS.md](FUNCTION_CEILING_CENSUS.md) and
[FUNCTION_BACKLOG_RECONCILIATION.md](FUNCTION_BACKLOG_RECONCILIATION.md).
