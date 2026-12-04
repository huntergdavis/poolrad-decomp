# Merged C callable progress

The Desk reads `docs/re/progress.json` from `main`. Both fields are JSON
integers. `merged_c_callables` counts independently reviewed bounded C
callables merged into `main`. `locked_denominator` is 813, comprising 722
game routines and 91 source-unresolved routines. For the status label,
format `100 * merged_c_callables / locked_denominator` to one decimal place.

The initial count of 382 includes the Friends merge at `46fe663f`.
For each PR that adds bounded callable credit, update the manifest in that
same PR, before publishing the commit for final review. For example, when
the PR's base has 382 merged callables and the PR adds one:

```sh
python3 tools/update_c_callable_progress.py --expected 382 --credit 1
```

Review the credit alongside the callable. The Coordinator serializes credited
merges and verifies immediately before accepting each PR that its proposed
count equals the live main count plus the reviewed credit. If the live count
has advanced, regenerate against the new base and review the new head before
merging. Merge publishes the new count with the code. A PR with zero credit
leaves the manifest unchanged. This total includes bounded models and
does not represent strict full-C or native gameplay coverage.
