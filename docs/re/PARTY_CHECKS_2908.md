# `src/game/party/checks.c` — `OVL_005E_2908` per-node `00BA:23B7` call repair

Bounded single-function behavioral repair on base
`d6332d60ce18b9a18ce27b9a39bbac8dd959d66b` (reference readable C commit
`dab5bba905ccd3109101f89109940c80b8040d99`). This change does not claim
whole-file parity for `src/game/party/checks.c`, integration parity, warning
clearance, or any new routine credit.

| File | Base SHA-256 | Repaired SHA-256 |
| --- | --- | --- |
| `src/game/party/checks.c` | `3d71424a0931d1e9ca1ffc1eac9945abda8a0911564398879b8a36a6081c68bb` | `81982d41b0a8bc8894f92f84537eda81c8e6dccb1f2f74d8da16795b1b2e8cc7` |

## Change and reference evidence

In `find_max_halved_movement_on_side`, `base` hoisted
`is_character_on_side_zero(reference)` ahead of the `party->members` loop,
evaluating it once even on empty or multi-node lists. The repaired file moves
that call inside the loop so each visited non-null node evaluates
`00BA:23B7(reference)` before comparing `member->combat_side` and
`member->active_in_combat`.

Three public sources agree on per-node invocation:

- `src/game/party/find_max_halved_value_of_eligible_party_members.c` (at
  `dab5bba905ccd3109101f89109940c80b8040d99`), which calls `00BA:23B7` with
  the reference far pointer inside the traversal loop after the null-node
  check.
- `src/recovered/overlay_u5e_party_value_2879.c` (`pr_u5e_party_value_2908`,
  lines 213–243, from `GAME.OVR` offset 86275, 130 bytes, SHA-256
  `4ab8fee2738dbc71a8566a89ae3edf4c3c171da1ee83cb8e708db9a6977ae2ed`), which
  calls `pr_res_00ba_zero_test_23b7_cpu` on every visited node.
- [U5E_PARTY_VALUE_2908.md](U5E_PARTY_VALUE_2908.md).

In `src/recovered/resident_00ba_zero_test_23b7_cpu.c`, `00BA:23B7` reads the
far pointer argument and byte `ES:[DI+0x10E]`, writes only its own stack
frame byte `[BP-1]`, sets `AL` (retaining `AH`), updates `ES:DI` and flags
from `CMP BYTE ES:[DI+0x10E], 0`, and returns via `RETF 4`, with no DS or heap
mutations.

## Verification scope (synthetic, media-free)

Independent read seal `069b879e` supports this bounded change only.

- **Representative multi-node trace (`seed_00`, 2 nodes, `reference` side
  0)**: readable C invokes `00BA:23B7(reference)` before node 1 and again
  before node 2, then invokes `double_adjusted_movement_rate` on node 2
  (3 calls). Base `d6332d60` omitted the second `00BA:23B7` call (2 calls).
  The repaired candidate emits all 3 calls in order.
- **Instrumented `-O0` and `-O2` synthetic suites** (1-line intra-TU
  call-site hook on `is_character_on_side_zero` inside
  `find_max_halved_movement_on_side`, 96 baseline + 9 directed cases per
  mode): `OVL_005E_2908` moved from `105/105` value / `3/105` strict trace
  (`0/96` baseline, `3/9` directed single-node only) to **`105/105` value /
  `105/105` strict trace** (`96/96` baseline, `9/9` directed) in both `-O0`
  and `-O2`. Values were `105/105` both before and after.
- **Uninstrumented disassembly corroboration** (not complete uninstrumented
  call traces): in `-O0`, `call is_character_on_side_zero` moved from before
  the loop to inside the loop; in `-O2`, the inlined `reference->combat_side`
  load moved from hoisted before the loop to inside the loop (not hoisted
  past the external `double_adjusted_movement_rate` call).

## Retained differences and limits

Five directed synthetic differences across the other three held functions in
`src/game/party/checks.c` remain open and unchanged:

- `OVL_0025_1FB1`: nil-head case reads `0000:011C` twice in readable C while
  main returns early with `0, 0` (1 directed difference).
- `OVL_002F_0131`: NULL `combat` pointer skips the node with zero rolls in
  main while readable C invokes `00B0:0048(1, 100)` and reads `0000:0003`
  (2 directed differences: sentinel `0` trace mismatch, sentinel `5` value
  and trace mismatch).
- `RES_00BA_23DB`: out-of-range `combat_side` values `-1` and `2` increment
  adjacent DS bytes `0x6813` and `0x6816` in readable C while main skips
  sides outside `{0, 1}` (2 directed differences).

Other synthetic boundaries not exercised here include `OVL_005E_2879` 16-bit
multiply overflow (requires at least 13 nodes), `OVL_0068_0236` out-of-range
`class_index` (guarded by `assert` in main), real `00B0:002F` / RNG state
evolution, and `OVL_007F_05E0` / `RES_00BA_23DB` 256-node byte wraps. The
semantic meaning of `OVL_007F_05E0` marker `179` (`0xB3`) remains marked
unsure.
