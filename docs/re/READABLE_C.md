# Readable C: the rule and the count

[readable_c.csv](readable_c.csv) says for every credited routine whether its credited C is readable.
[readable_progress.json](readable_progress.json) holds the count over the locked total. Both are made by
`tools/readable/readable_count.py --write`; CI runs `--check`. The columns `credited_file` and `credited_symbol`
are kept by hand; `kind` and `basis` are not. For rows registered in
[`check_dos16_handlers.py`](../../tests/recovered/check_dos16_handlers.py), use the
source and symbol in the corresponding case file. Other mappings were established
from the evidence document, the checker or test it names, or a matching name and address.

[unknown_names.csv](unknown_names.csv) collects explicit `UNKNOWN: label - observation`
comments in the ledger's readable sources. A tentative interpretation can follow in
that same comment as `GUESS: interpretation; because evidence`. Leave those fields
empty when the evidence does not support a guess. Regenerate with
`python3 tools/readable/unknown_names.py --write`; CI runs `--check`.

## The rule

| Kind | Meaning | Counted as readable |
|---|---|---|
| `readable` | structured control flow with conditions on values, in the shared `dos16.h` form; or C without CPU registers | yes |
| `borderline` | the `dos16.h` form, but it reads FLAGS without giving the reason | no |
| `machine` | one case per instruction, a table indexed by IP, or a register machine of its own that keeps registers, return addresses and flags by hand; also a function that only hands over to one | no |

Register-level helpers of `dos16.h` (`cpu->di`, `push16`, `cmp8`) are allowed.
The copies replaced by the shared-helper change on 2026-12-26 use the shared header without changing register, flag, or memory-access behavior.

**Reads of FLAGS** (in a condition, an assignment, a `?:`, a macro or one of the repository's own headers) are allowed only where the original really uses a flag that no plain comparison of values
expresses: the carry of a multi-word addition, an overflow, a flag that a call returns. Put the reason in a comment
before the read, either in the statement or on its own line immediately before the statement:

```c
if (/* FLAGS: carry of the 32-bit sum */ flag_c(c))
```

Whether the reason is true is a question for the review, not for the tool. There is no percentage below which other
flag tests are tolerated.

## What the count does not say

- It judges form, not correctness. Which credits are compared with the original bytes is a separate question
  ([CREDIT_EVIDENCE_KIND.md](CREDIT_EVIDENCE_KIND.md)).
- It is no proof against disguise. CI sees that the table is fresh and applies the patterns above; it does not recognise,
  for example, instruction dispatch through a table of functions, decimal or enum labels or `goto`, a FLAGS helper in
  another C file, a register machine written inside a `dos16.h` file or with fewer than five uses of registers, or one
  reason that stands for several reads in a statement. It follows quoted includes only. New C therefore still needs a reader. The two
  reviews of the first version searched for such rows on 2026-12-26 and found none beyond those that are fixed.
- It covers the credited version only. An older machine-level twin of the same routine may still be in the tree.
- `borderline` is a pattern as well: the reader below called 15 of those rows machine level.
- It does not judge names or comments, and it reads C by patterns, not with a compiler. On 2026-12-26 an independent
  reader judged 170 rows (all 87 that the first version of the script called borderline, all 64 without registers and
  19 of the machine-level ones): of these, no row that this script calls readable was rejected; one that it
  calls borderline was accepted (`OVL_005E_3558`, which hands on a flag that a call returned, without a reason). The
  two reviews of the first version found seven rows that it had wrongly called readable, because they read FLAGS
  outside a condition (`OVL_001C_2F2D`, `OVL_005E_0712`, `OVL_005E_3558`, `OVL_006A_1780`, `OVL_006A_1C59`,
  `OVL_006C_42ED`, `OVL_0086_008A`), and three that were wrongly thrown out (`OVL_001C_0C74` and `OVL_0086_30D9` by a
  second version, `RES_00BA_2E8B` by both).

## Where the first number came from

An earlier figure, 469 of 771, took the 302 machine-level rows of a list of 2026-12-17 and counted everything credited
since as readable. That list covered 359 rows. 30 of the 412 newer rows are machine level: 29 were credited from
2026-12-19 to 2026-12-22, after the owner had asked for readable C (2026-12-18) but before the reviews had a written
line for it (2026-12-23) and before the shared `dos16.h` form was in use for them; reviews compared their results with
the original and asked about readability only in general words. No tool checked the form, and the count of
2026-12-26 was a subtraction, not a look at the code. The other one, `RES_08AE_160B`, has the shared form, but
the script finds one case per address in it. Since then CI refuses a pull request whose table or count is stale.
