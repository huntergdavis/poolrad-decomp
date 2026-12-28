# Row-driven pack bridge (experiment only)

One runner, projection and comparison for typed packs (#2495). A pack adds typed
C and one table in `packs/`; it adds no Python. The first table is Pack C.
Nothing here changes a historical comparator, input, credit or approval.

| File | Purpose |
|---|---|
| `run.py` | The only entry: compiles exactly the bridge source committed at HEAD, without caches |
| `snapshot.py` | Git blob IDs (SHA-1 of header plus content), modes, checkout binding (#2505) |
| `rows.py` | Strict row-table loader: frames, field grants, service sites |
| `wire.py` | Typed ABI, DOS projection, field-by-field comparison and its mutation controls |
| `replay.py` | Original, then retained, then both typed builds; receipt and verdict |
| `wrong.py` | Deliberately wrong C and table versions on the same cases |

## What is bound

The runner, its dependencies, fixtures, retained C and typed C are written out
from the pack's pinned commit and measured before and after the run. The pin holds
only the bound inputs, so an undeclared dependency is missing and stops the run.
Every module the runner can import must be listed; `present` lists files whose
existence alone matters, so their text may change later. The working
checkout is never imported or compiled. Separately, each inherited path must be
a regular file whose bytes and executable class equal HEAD and its only
stage-zero index entry. All paths must be in the historical state or all coupled
paths in one listed successor state. A later move adds one `successors` entry to
the table; the pin itself does not change.

## Row tables

A site lists the request members it takes (`in`), pushes in order (`push`), one
call and the reply (`out`). Numbers in sites are hexadecimal, except popped bytes.

- `object`, `other`: push the pair from its own cell; `!` pushes the loaded value
- `key`, `amount:w`: byte or word argument; `=F`, `w=28`, `raw=0`: constants
- `ax`: the last reply; `ah=0`: AH is cleared first; `ds[262A]`: a word in memory
- `cs:`, `ds:`, `bp-`: far pointers; `*bp+`, `*ds:`: a far pointer held there
- `call`: `segment:offset/popped>return`; `indirect`: `[slot]@site/popped>return`

## Adding a pack

1. Merge the typed C with the bridge's header layout (`spells.h` of Pack C) and a case lock.
2. Add `packs/NAME.json`: `commit` and `tree` of that merge, `abi`, `lock`, `inherited`, `expected`.
3. Declare each row: `id`, `frame`, `pops`, `result`, `fields`, `services`.
4. Declare at least one wrong C edit per row in `wrong`; leave `unseen` empty.
5. Run `run.py replay NAME ... --bind-only`, then `run.py replay`, then `run.py wrong`.
6. An altered entry that no case can see fails `wrong.py`. Settle each one by other
   evidence before listing it in `unseen`; Pack C uses its pinned comparator (`test_pack_c.py`).

## Checks without game media or a compiler

    python3 -B tests/experimental/spells_bridge/test_snapshot.py
    python3 -B tests/experimental/spells_bridge/test_run.py
    python3 -B tests/experimental/spells_bridge/test_replay.py
    python3 -B tests/experimental/spells_bridge/test_pack_c.py
    python3 -B tests/experimental/spells_bridge/run.py replay spells_c resources/NEW --bind-only

`test_replay.py` includes `test_wire.py`. `test_pack_c.py` compares the table with
the pinned Pack C code on synthetic state: every site, every grant attribute, and
references without a live lease. These are not DOS evidence.

## Private replay

Runs on macOS/arm64 with Apple clang or on Linux. Needs Python 3.9 or later
(`test_pack_c.py` needs 3.10, because the pinned Pack B code does),
`POOLRAD_DOS_DIR`, Capstone, Unicorn and a C compiler:

    python3 -B tests/experimental/spells_bridge/run.py replay spells_c resources/NEW

    python3 -B tests/experimental/spells_bridge/run.py wrong spells_c resources/OTHER

The replay passes only with exact totals in each build, no refusals, full coverage, and
every altered field rejected. It does not compare incidental registers or FLAGS
of typed code, and scripted replies do not prove the real callees.
