# Merged C callable progress

The Desk reads `docs/re/progress.json` from `main`. Both fields are JSON
integers. `merged_c_callables` counts independently reviewed bounded C
callables merged into `main`. `locked_denominator` is 813, comprising 722
game routines and 91 source-unresolved routines. For the status label,
format `100 * merged_c_callables / locked_denominator` to one decimal place.

The initial count of 381 includes the Magic Missile merge at `03c43f05`.
For each PR that adds bounded callable credit, update the manifest in that
same PR, before publishing the commit for final review. For example, when
the PR's base has 381 merged callables and the PR adds one:

```sh
python3 tools/update_c_callable_progress.py --expected 381 --credit 1
```

Review the credit alongside the callable. Merge publishes the new count
with the code. A PR with zero credit leaves the manifest unchanged. If
another credited PR lands first, take the new base's manifest and rerun
the updater against its count. This total includes bounded models and
does not represent strict full-C or native gameplay coverage.
