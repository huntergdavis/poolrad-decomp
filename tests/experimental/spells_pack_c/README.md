# Step 5 spells — Pack C (experiment only)

Pack C is the 30-row fixed sample from the existing spell move cohorts at
`f6d1f6bd48a6bed6c94432af906f9d0f56bac4b0`. The sample gate excludes both
pilots, ranks each registered cohort by SHA-256 of `poolrad-spells-next60-v1:`
plus the stable ID, and locks ranks 31–45 from each. C does not overlap the
first 60 assignments or change either pilot, the fixtures, the ledger, or
any production entry point. The exact remaining sample is 1,040 cases:
892 returns and 148 scripted stops.

The native experiment uses role-tagged references and explicit presence for
scalar exchanges. A zero value can be present; absent, noncanonical, or
out-of-width scalars are rejected. Token zero is typed nil and cannot be
dereferenced, including when it has the wrong role. A few retained source
positions instead use `0000:0000` as an address without a nil test. The test
bridge grants these specific source positions a nonnil, role-bound view of
that address; they do not authorize typed nil dereference or establish an
invariant about real game callers. The adapter owns legacy frame slots,
ordered argument transport, resource identifiers, and helper bindings.
The structured C bodies own the branches and state updates. A stop is sticky:
no later call, write, or declared return is permitted.

## Plain CI (no owned media)

```sh
bash tests/experimental/spells_pack_c/plain.sh O2
bash tests/experimental/spells_pack_c/plain.sh O2-NDEBUG
```

These checks require the pinned base in Git history, a C11 compiler and
Python 3. They reconstruct and bind the exact roster and run positive and
negative contract controls without `assert`. Future experimental packs can
opt in by adding `tests/experimental/spells_pack_<id>/plain.sh` with the same
mode arguments. This checks the contract, not DOS parity.

## Private fixed-sample replay

Use the repository's existing DOS16 runner configuration, authorized local
media, Capstone and Unicorn. Run once in a fresh admitted scratch location;
for example, the caller can select an unused `resources/pack-c-run`:

```sh
python3 -B tests/experimental/spells_pack_c/verify.py resources/pack-c-run
```

For each case the runner starts original, retained, and each typed build
from fresh state. It compares original and retained across all captured
registers, flags, and RAM, and compares both typed builds against both
references at the helper, stop, and return boundaries. The typed projection
checks helper target/order/arity, pending stack extent and words, full RAM,
caller return binding, and declared return values. It does not claim that
typed code reproduces incidental registers or FLAGS. Coverage and exact
return/stop totals are recomputed rather than inferred from the typed result.
The existing indirect-target checker distinguishes fixture-synthetic targets
from known targets; scripted replies do not prove the real callees.

The receipt includes exact source/lock digests, per-row counts, timing, and
failure classes, not media, game text, or RAM dumps. This is a bounded
experiment, not production integration, recovery credit, multiplayer testing,
or review approval.
