# Frozen r14 Combat source import

This direct-main draft starts from `b9c167801ef833ff12a72cd6b37990802747706f`,
after the runtime headers and the Party/Encounters sources landed.
It imports 17 C files under `src/game/combat/`, without modifying retained
implementations, headers, build registration, dispatch, or credit. Attribution:
this imports the existing r14 integration snapshot; it does not assign new
implementation or behavioral-verification credit to the importer.

## Provenance

The r14 freeze manifest SHA-256 is
`732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`.
All 439 entries passed verification relative to the freeze root. The imported
C files match the frozen source bytes. The inventory maps 123 original IDs to
117 distinct functions. All mapped definitions were located in the specified
translation units; inventory membership is not a behavioral comparison.

| C file | IDs | Functions | SHA-256 |
| --- | ---: | ---: | --- |
| `actions.c` | 12 | 11 | `059bca156582b70807175999fb8aa2d5194caa6e85bbe2ebb066d2b5e91fa806` |
| `aftermath.c` | 5 | 5 | `77de508a69ad5fbf183c3ad359f6aa2ae77fb73d7b7f6d93bce92a0fabc6c811` |
| `aim.c` | 8 | 8 | `cdf1f369f71f8ea378f551f4982d60d79c402b7df53177c8272798fb6c24a4a9` |
| `attack.c` | 7 | 7 | `473a4303c62eded9e81e2ee6664255baa1c1497c96e61333a1ba5371c4459a2d` |
| `battle.c` | 9 | 9 | `465a616fc7e2f0140bb18413656a3dc9a2e4288cdb01b9d953b93fab304eaa16` |
| `damage.c` | 7 | 7 | `c0d0eaaf9379a6e4dd24175a93d99c3f4463297bba4ab7eb83b256b78f6ef0f2` |
| `facing.c` | 5 | 5 | `33d17310779a52529681ae3bacadda175dd15b5657d86fd13da9346e65b21912` |
| `menu.c` | 6 | 6 | `f91c36e6ba186b6822e8d92377381f5854c787d9e9a7fd143ded009e65897e7b` |
| `movement.c` | 6 | 6 | `1a88837a18b0d52df1edfc49f186cb019ac5bbd80dc105085d4e911af2faa773` |
| `placement.c` | 5 | 5 | `9a917d40bd52e2fa9859baabdbec3eaafc45efec0cbaa32cbc391efd4a8e3747` |
| `sight.c` | 6 | 6 | `c8f1a2cd4d3a6e22768c173984badeac16e1ce1a861ee499a4853b9334fe8042` |
| `slots.c` | 9 | 7 | `2917bb1f4e6176b13300654fa8ff5bcfe840c66343b2197cae9df0e13bbd8a3b` |
| `stats.c` | 5 | 3 | `e8210119d20ec761c1d927debdf2fb9d6cabbec55531c47564396710f56e7704` |
| `tactics.c` | 7 | 7 | `96dc5a40391cac02abbc0a29be7c416d5d2d67ed3502777a5cb2ed0ddcbd89bb` |
| `targets.c` | 11 | 11 | `7b8178cada808625c310296bff487118aa0b877e9b5c525984540c2344c7f603` |
| `terrain.c` | 7 | 7 | `309f94b5cf75f24b133344cfa4c4609830c0789cb2b4163e44339e758f0871f2` |
| `walls.c` | 8 | 7 | `b76b9a8081373dd976f944a779d43126d15d4ffcf357818b19817e11313f8643` |

## Retained build and link proof

The frozen integration proof used its existing Makefile (`make OPT=0`,
C11, `-Werror`, `-fno-common`) and CMake `poolrad_r1` target in a
disposable export. No build or execution was repeated for this draft.
The archive SHA-256 is
`a55a63bebc5c6e37aa5250dd47edf8b07442db08aa002868a866c792f33f9af7`.
Each of the 17 Combat objects occurs once in its 122 members, with
the sealed source, object and inventory hashes verified. The frozen
SDL2 and headless binaries have Combat symbol presence for all 123
mapped rows; the membership receipt is not an SDL2 link map.

| Frozen executable | SHA-256 |
| --- | --- |
| SDL2 (launcher selection and build artifact agree) | `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b` |
| Headless | `5d2090f5ac7d1d0eef4f2de846e4827283100dadfb53c21122a0d5ebdfa3e982` |

The retained headless proof independently matches the frozen archive and
binary. Its map selects 121 archive members, including **all 17** Combat
objects. Its 12 directly linked objects each have one compiler dependency
file; the separate `link.d` is linker metadata, not another object. The
prior SDL2 proof described in [the Party/Encounters note](R14_PARTY_ENCOUNTERS.md)
reports 14 direct objects, not 15, plus `link.d`. This draft does not
infer independent SDL2 link selection solely from the symbol receipt.

All 160 project inputs in the retained headless dependency scan match
the freeze, including 26 headers. On this draft, 114 corresponding
integration inputs match byte for byte, 30 Spells C inputs are absent,
and 16 outer runtime inputs are outside the staged tree. This reuses a
frozen-overlay proof, not a standalone main-tree link or loader claim.

The retained whole-archive `-O2` attempt compiled all 17 Combat objects
but stopped at the two Save path-truncation diagnostics in `save/save.c`
([#2522](https://github.com/huntergdavis/poolrad-decomp/issues/2522)).
The `-O0` link is not an `-O2` full-build claim.

## Exact-source comparisons and limits

The earlier Combat area receipts do not match the frozen source hashes.
KEEP29 and KEEP29b both used the readable C reference
`dab5bba905ccd3109101f89109940c80b8040d99` and the same 151-file frozen
compile closure. The matched source and reference hashes, raw returning
observations in both modes, and the KEEP29b recorded parameter bindings
were checked against the sealed records. For the slot-field selector the
three bindings were X, Y and SHAPE, not interchangeable duplicates.

| Sealed pass | Distinct matched IDs | Equal observations per mode (`-O0` and `-O2`) |
| --- | ---: | ---: |
| KEEP29 (`957bb319`) | 10 | 4,645 |
| KEEP29b (`2f690b6e`) | 16 | 7,744 |
| Non-overlapping total | 26 | 12,389 |

Of the 123 mapped IDs, 96 were not run and one was attempted but unbound:
`OVL_0033_0810` stopped at `vary_eligible_terrain` with no completed rows.
KEEP29b excluded the earlier ten matches and the unbound attempt rather
than retrying or double-counting them. In the matched `RES_00BA_0000`
fixture, the item table is const rather than mutable and byte 6 has a
different declaration; the 16-byte stride and the read offsets 14, 11, 9
and 10 agree for the exercised cases. This is not general ABI or type
parity. The omitted paths include service, slot/shape, placement, AI,
and display contracts not established by the fixtures.

Equal means agreement at the exercised scripted boundaries, not
whole-function parity, live play, loader behavior, hardware or exhaustive
coverage. No bench was rerun, production route enabled, checker registered
or credit changed. Follow-ups: [#2518](https://github.com/huntergdavis/poolrad-decomp/issues/2518)
and [#2521](https://github.com/huntergdavis/poolrad-decomp/issues/2521).

## Required census updates

The aperture observability rows add 17 models and qualify inherited name
collisions with Display, Map, and Party. All 158 aperture pairs are
byte-identical. Six new flag groups are author-classified as game-data
false positives: one item-metadata byte in stats, one in targets, and
four terrain-class masks. None writes CPU FLAGS; no instruction agreement
or original-byte branch scan is claimed. Independent exact-head review
is still required.

## Horizontal pair right-edge wrap repair

At base `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad` (byte-identical on
`6db1d65bcf55f7f977cce672a143e8e770bbf01b`, `src/game/combat/terrain.c`
SHA-256 `309f94b5cf75f24b133344cfa4c4609830c0789cb2b4163e44339e758f0871f2`),
both horizontal right-byte writes clipped at `x == GRID_WIDTH - 1` (`49`):
`place_horizontal_terrain_pair` (original lines 176-177) and
`stamp_diagonal_terrain` (original lines 206-208). Relative to the readable
C reference `dab5bba905ccd3109101f89109940c80b8040d99`
(`src/game/combat/store_horizontal_grid_pair_and_increment_counter.c` and
`src/game/combat/roll_to_stamp_diagonal_grid_pairs.c`), legal diagonal
start column `26` reaches `(x, y) = (49, 23)`, where the reference widens
and writes flat terrain offset `23 * 50 + 49 + 1 = 1200` (`terrain[24][0]`):
`53` (`H_PAIR_RIGHT`) or `51` (`DIAG_RIGHT`).

This commit replaces `src/game/combat/terrain.c` with SHA-256
`73545bf474d39b5d10da3ef4026553f95e3a2899c818af043807c65ac85c0e02` (Git blob
`f9f926b2ac17ff5277772588b01e9b488bd085c8`; patch SHA-256
`33b573bfcc2eeffa769b6494a1694270eacc3ff6b0005a01bbe0664d480d5d81`), adding
`static void write_right_terrain_tile(struct grid *grid, int x, int y, uint8_t tile)`
for both right-byte sites only:

- For `x >= -1 && x < GRID_WIDTH - 1`, writes `grid->terrain[y][x + 1] = tile`.
- For `x == GRID_WIDTH - 1 && y + 1 < GRID_HEIGHT`, writes `grid->terrain[y + 1][0] = tile`.
- Never subscripts column `50`, never writes past row `GRID_HEIGHT - 1`, and
  does not flatten across subarray boundaries.
- Updates the stale clipping comment in `stamp_diagonal_terrain` and the
  summary comment on `place_horizontal_terrain_pair`. Public signatures,
  `if (y >= 0 && y < GRID_HEIGHT)`, `x == -1` right-only behavior, `x < -1`,
  `x >= GRID_WIDTH`, and `(49, 24)` exclusions, left-byte stores, pair
  counter increment, RNG calls, and call order are unchanged.

Differential bench counts are per optimization mode (`-O0` and `-O2`,
identical observations per mode) against base
`39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad` and readable reference
`dab5bba905ccd3109101f89109940c80b8040d99` (original discrepancy seal
`8140d8f8`, repair re-bench seal `40e2ce60`):

- Terrain (7 IDs): `933 / 938` -> `938 / 938` equal cases per mode. All
  `933` prior equal cases (including `928` original and `5` added controls)
  are unchanged; only the `5` previously failing cases changed, each with
  zero differing cells across all `1,250` terrain bytes and matching ordered
  calls, streams, and results:
  - `OVL_0033_0B97` (`257 / 258` -> `258 / 258`): seed `257` at `(49, 23)`,
    cell `1200` `23` -> `53` (readable `53`), pair count `1 / 1`, no draws,
    RNG `49652`.
  - `OVL_0033_0BDE` (`34 / 36` -> `36 / 36`): seeds `32` / `33` (initial
    `630` / `13754`), cell `1200` `23` -> `51` / `53` (readable `51` / `53`),
    `27` / `26` calls, `31` / `30` draws, final seeds `4103820049` /
    `3098597300`.
  - `OVL_0033_11B4` (`34 / 36` -> `36 / 36`): same seeds `32` / `33`; prior
    `549` / `501` differing cells (call traces diverged at bytes `13864` /
    `13897`) now `0` differing cells, cell `1200` `51` / `53`, `3595` / `3575`
    calls, `3599` / `3579` draws, final seeds `2185132385` / `3757242777`.
- Overall closure re-bench (29 unique IDs compiling `terrain.c`, **not**
  additive with earlier receipts or `KEEP29`/`KEEP29b` totals): `26` equal,
  `5,514` equal cases per mode, `0` different, `3` aborted/unscored:
  - Terrain: `7` IDs, `938 / 938`
  - Walls: `8` IDs, `2,688 / 2,688` (including `128` `OVL_0033_0810`)
  - Placement: `5` IDs, `1,440 / 1,440`
  - Battle: `6` of `9` IDs scored, `448 / 448` (`256` + `192`); all
    non-terrain observation and summary hashes unchanged.
  - Unchanged `3` unscored Battle aborts (unrelated): `OVL_002F_007A`,
    `OVL_0033_1244`, and `OVL_0033_1E31` (runner exit `-6`, unbound
    `load_tile_set_block`).

All re-bench runs used `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`, not a
separate run on `6db1d65bcf55f7f977cce672a143e8e770bbf01b`. Between those
commits only `src/game/display/party.c`, `src/game/display/tiles.c`,
`src/game/party/character.c`, `src/game/party/order.c`, and
`src/game/party/roster.c` changed under `src/` and `include/`; none is
compiled in the scored Combat closures above.

Limits and exclusions: these receipts cover the exercised scripted
boundaries only and make no claim of production gameplay equivalence, real
map frequency, arbitrary out-of-grid coordinates, final-row overflow,
invalid pointers or aliasing, arbitrary tile properties, non-current game
state, or full function/whole-file parity. Existing bounds and exclusions
remain unchanged (including deterministic `0` for unmatched class bytes in
`OVL_0033_08A4` vs original stack residue, static guards outside valid
pairs in `OVL_0033_0B97`, and the `3` unscored Battle aborts, which are not
proof of equality). Two non-author exact-head gates remain pending; no
credit or accounting change is made here.

## Entry-9 damage dice count latch repair

Commit `9004902231c4ba3bb57031d99343e4f63f436dd2` on base
`bf871d01c7415872997f077927207d355172befe` updates two combat sources
against the readable C reference `dab5bba905ccd3109101f89109940c80b8040d99`
and entry-9 specification [U9E_ENTRY9_ROLL_LATCH_0E2E.md](U9E_ENTRY9_ROLL_LATCH_0E2E.md)
(where `00B0:004D` / `OVL_009E_0E2E` writes the `uint8_t` dice count byte to
`PR_DAMAGE_DICE_COUNT` / `DS:681C` before reading count/range bytes and
calling direct entry 8 at `+0DE3`). This docs-only follow-up keeps both
repaired C files byte-identical:

| Source path | Base SHA-256 | Repaired SHA-256 | Base -> Repaired Git blob |
| --- | --- | --- | --- |
| `src/game/combat/actions.c` | `059bca156582b70807175999fb8aa2d5194caa6e85bbe2ebb066d2b5e91fa806` | `c5634ef8f3a7d992eedd36896703cdcc6e875178c339b0499be59fe1edb6a410` | `24fa19b1026f78375679326a8eea284ecfed0d46` -> `016a5229a0a3a13a6177f2514e5f30d01753aca0` |
| `src/game/combat/damage.c` | `c0d0eaaf9379a6e4dd24175a93d99c3f4463297bba4ab7eb83b256b78f6ef0f2` | `c13e44b4c06f99b5c4ce6cf2b29180f1bc2c5142d04298615b56283cfd0100db` | `419c69e741e1cfe3554666ed67fdd0ca9c259ce3` -> `c5d4fbee3a0f3a94fe9f0b2a6063802766fa0b6e` |

No checker script under `tools/overlay/*_audit.py` or `*_native.py` is
added or modified by this change, so `CHECKER_ROWS` registration does not
apply under `tools/overlay/check_body_doc_pairing.py`.

### Behavioral change

- `src/game/combat/damage.c` — `roll_and_dispatch_attack_damage`
  (`OVL_005E_0191`, lines 58–61): assigns `last_dice_count = atk->dice;`
  (`uint8_t`) as a separate statement immediately before
  `roll_dice_sum(atk->dice, atk->sides);`. There is no skip path before
  the roll; `atk->modifier` remains `int8_t` added mod 256 into
  `uint8_t game->pending_damage`.
- `src/game/combat/actions.c` — `apply_weapon_link_damage_bonus(game, false)`
  (`OVL_0038_2B20`, lines 285–291, [U38_LINK_ROLL_2B20.md](U38_LINK_ROLL_2B20.md)):
  assigns `last_dice_count = 1;` immediately before `roll_dice_sum(1, 6)`
  only when `weapon != NULL && weapon->type == LINK_MATCH_DAMAGE_PLUS_ONE`
  (`0x55`). Null or non-`0x55` weapons skip both latch and roll and leave
  `last_dice_count` and `game->pending_damage` unchanged.
- `src/game/combat/actions.c` — `apply_weapon_link_damage_bonus(game, true)`
  (`OVL_0038_2D38`, lines 293–298, [U38_RECORD_ROLL_2D38.md](U38_RECORD_ROLL_2D38.md)):
  assigns `last_dice_count = 3;` immediately before `roll_dice_sum(3, 8)`
  only when `weapon != NULL && weapon->type == LINK_MATCH_ROLL_3D8`
  (`0x56`). The independent `(game->damage_flags & 0x09) != 0` gate is
  preserved: on a matching weapon it adds the freshly written `3`, and on
  a skipped roll (`weapon == NULL` or `weapon->type != 0x56`) it continues
  to add the pre-existing `last_dice_count` mod 256.
- Direct entry 8 (`src/game/common/bridge.c:roll_dice_sum`, e.g.
  `OVL_0038_0FAC` via `00B0:0048`) and the RNG
  (`src/game/shared/shared.c:roll_dice`) are unchanged. The separate
  statement sequences the `last_dice_count` store before `roll_dice_sum`
  without introducing a link dependency on `src/game/spells/damage.c`.

### Synthetic returning pre/post evidence (`-O0` and `-O2`)

All reported suites compare `bf871d01c7415872997f077927207d355172befe`
and `9004902231c4ba3bb57031d99343e4f63f436dd2` against readable C
`dab5bba905ccd3109101f89109940c80b8040d99`, repeating the same synthetic
inputs at `-O0` and `-O2`. The readable fixture executes the actual
entry-9 latch instead of routing both sides through a non-latching
service; the typed service does not perform the write. Target hashes
documented in `docs/FABLE_AUDIT.md` are `START.EXE`
`d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` and
`GAME.OVR`
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

| Suite (seal prefix) | Scope | Pre -> Post per mode (`-O0` / `-O2`) | Notes |
| --- | --- | ---: | --- |
| Whole-file selector (`2504f477`) | 19 IDs (`actions.c`, `damage.c`) | `2,440/2,560` -> `2,560/2,560` | `actions.c` `808/832` -> `832/832` (`24` diffs in `OVL_0038_2D38`); `damage.c` `1,632/1,728` -> `1,728/1,728` (`96` diffs in `OVL_005E_0191`) |
| Focused probes (`930d40dd`) | 17 targeted cases (not additional whole-file seeds) | `11/17` -> `17/17` | Historical `OVL_0038_2B20` match started at count `1`, masking the defect; starting at `9` distinguishes the write. Gated `3d8` roll `17` now yields `20` instead of `26`. Direct `0048` and no-roll controls retained the old count. Separate unsaved `OVL_009E_1344` cases applied `7` damage (`HP 19 -> 12`); saved control kept `HP 19` |
| Linked regression (`bcd474fc`) | 35 previously returning fixture IDs across Aim, Attack, Menu, Tactics, and Targets | `7,150/7,232` -> `7,232/7,232` | `82` baseline call-trace differences split evenly between `005E:1406` and `005E:1884`; does not imply all paths in linked files ran |

This docs-only commit changes only `docs/re/R14_COMBAT.md` and does not
rerun those suites.

### Limits, held paths, and credit

- **No whole-file parity, native gameplay, or strict-credit claim.** No
  credit table, accounting file, or checker registration is changed.
- **Remaining non-latching sites in `src/game/combat/actions.c`:** active
  blood-drain (`OVL_0038_176F`) and acid-spit (`OVL_0038_2C1C`) damage
  paths still use non-latching `roll_dice_sum` calls and are outside this
  repair.
- **Unresolved coverage holds:** `OVL_005E_116A`, `OVL_005E_39D2`,
  `OVL_0086_30D9`, and `OVL_0038_1CAD` remain coverage holds.
- **Focused `OVL_009E_1344` bounds:** those checks do not cover save-half,
  spell interruption, or death/recheck.
- **Historical records:** no replacement of frozen historical evidence
  and no claim for unrerun dependent jobs.

## Entry-9 blood-drain and acid-spit latch repair

This candidate on base `4b780267bb187a8904a4e309df75f63779830af1`
(which includes PR `#2539` merge `1fad0056f`) updates the two remaining
non-latching `00B0:004D` (`OVL_009E_0E2E`) callers in
`src/game/combat/actions.c` noted in the `#2539` section above, against
readable C reference `dab5bba905ccd3109101f89109940c80b8040d99` and
entry-9 specification [U9E_ENTRY9_ROLL_LATCH_0E2E.md](U9E_ENTRY9_ROLL_LATCH_0E2E.md).
No other source, header, test, checker, or credit file is changed.

| Source path | Base SHA-256 | Candidate SHA-256 | Base -> Candidate Git blob |
| --- | --- | --- | --- |
| `src/game/combat/actions.c` | `c5634ef8f3a7d992eedd36896703cdcc6e875178c339b0499be59fe1edb6a410` | `ecc411dbb9c2f2d4b054a0556d3da7efc731813e15253982c383e833346d5b86` | `016a5229a0a3a13a6177f2514e5f30d01753aca0` -> `90aa234922b3d9a54996598b246b4937ce285eb8` |

Target hashes documented in `docs/FABLE_AUDIT.md`:
- `START.EXE`: `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`
- `GAME.OVR`: `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`

No checker script under `tools/overlay/*_audit.py` or `*_native.py` is
added or modified by this change, so `CHECKER_ROWS` registration does not
apply under `tools/overlay/check_body_doc_pairing.py`.

### Behavioral change (`+2 / -0` lines, matching `#2539` precedent)

- `OVL_0038_176F` — `apply_blood_drinking_effect` (`actions.c:221–222`,
  readable `src/game/spells/apply_blood_drinking_damage_effect.c:119–124`):
  assigns `last_dice_count = 1;` (`uint8_t`) as a separate statement
  immediately before `uint8_t amount = roll_dice_sum(1, 4);`. Inactive
  early exits still skip both latch and roll; `game->damage_flags` is
  still cleared to `0` before `apply_effect_scaled_damage`; the
  `uint16_t` charge test `(effect->time_left >> 4) > amount` and
  `amount << 4` decrement are unchanged.
- `OVL_0038_2C1C` — `execute_acid_spit_effect` (`actions.c:309, 324–325`,
  readable `src/game/spells/run_gated_acid_spit_effect.c:44–51, 110–115`):
  assigns `last_dice_count = 8;` (`uint8_t`) as a separate statement
  immediately before `uint8_t dmg = roll_dice_sum(8, 4);`. The initial
  `1d100` chance roll (`roll_dice(1, 100, &poolrad_random_seed)` at line
  `309`) maps to direct non-latching entry 8 (`00B0:0048`) and remains
  **unlatched** so chance-fail (`> 25`) and range-fail (`>= 4`) skips
  preserve the prior `last_dice_count`. `game->damage_flags` is not
  cleared before `apply_effect_scaled_damage(game, target, dmg, 2, saved)`.
- Direct entry 8 (`src/game/common/bridge.c:roll_dice_sum`) and the RNG
  (`src/game/shared/shared.c:roll_dice`) are unchanged.

### Focused synthetic paired evidence (`-O0` and `-O2`)

Independent focused paired run (result seal prefix `21d03856`, wrapper
plan seal prefix `681334ea`, diff prefix `64c1d624`) compared exact
baseline `4b780267bb187a8904a4e309df75f63779830af1` and candidate
`actions.c` (`ecc411db...`) against readable C
`dab5bba905ccd3109101f89109940c80b8040d99`, running the readable lane
first in each key. Only the typed `actions.c` source digest differs
between baseline and candidate compile inputs in both modes. Traces are
byte-identical across `-O0` and `-O2` within each pin:

- **Baseline (`4b780267`):** `5` equal / `6` latch-only differences per
  mode (receipt seals `3ce14140` `-O0`, `23ec389d` `-O2`; paired trace
  `5afef85ccdf762278a65cccd0f968c12b77ef0e7bdd06abf739c17cc2b35a215`).
- **Candidate (`ecc411db...`):** `11/11` equal per mode (receipt seals
  `950672eb` `-O0`, `32b5840e` `-O2`; paired trace
  `2b2b063779b708792530d5fcd084c55d0998cd7ad18d5055b816276271499995`).
- **Blood `OVL_0038_176F` (4 flag-zero active successes + 2 inactive controls):**
  each active success rolled real `1d4 = 4` and applied `4`
  (`HP 80 -> 76`). Baseline kept stale latch `9` through roll,
  downstream dispatch/application, and return; readable and candidate
  write `1` before the roll and retain it. Flags are `0x05` at the roll
  and clear to `0x00` before damage. Sufficient (`0x0053 -> 0x0013`) and
  high unsigned (`0xFFF3 -> 0xFFB3`) charges drain while preserving the
  low nibble with no self-removal; exact equality (`0x0047`) and
  exhausted (`0x003B`) retain the charge and remove `0x4B` after reset.
  Both inactive controls preserve stale latch `9`, RNG, flags, and HP,
  removing target `0x3A` then actor `0x4B` after clearing
  `trigger_on_removal`.
- **Acid `OVL_0038_2C1C` (5 paired cases across threshold, skip, and save paths):**
  direct `1d100` returns `25` or `26` with latch still `9` (no initial
  chance latch). Chance `26` stops before distance; chance `25` with
  range `4` or unsigned `0x83` stops before sprite/save/damage. Chance
  `25` and range `3` enter both success paths, executing signed
  projectile tuple `(-128, 127, 19, -7, 1, 30)` while latch is still
  `9`. Real `8d4` returns `15`. Baseline sees stale `9` at the damage
  roll and downstream; readable and candidate write `8` before the roll
  and retain it through `SAVE`, `APPLY`, and return. Unsaved applies
  `15` (`HP 80 -> 65`, flags `0x05`); saved mode `2` applies `7`
  (`HP 80 -> 73`, flags `0x01`). `0x79 -> 0x50` removal order is
  preserved. Both typed `SAVE` events were emitted via the scripted
  `--wrap=roll_saving_throw` wrapper with category `3`, modifier `0`,
  null source, and the two supplied result values (verifying
  interception and result use, not the real save procedure).

### Limits, unsupported `flag = 1`, and open retests

- **Unsupported readable-only `flag = 1` path (`OVL_0038_176F`):** one
  additional readable-only active/active case (not paired and not
  counted in the `11` paired cases) returned with latch `9`, HP `80`,
  flags `0x05`, unchanged trigger `0xA7`, no roll, target `0x3A`
  removal request, no actor `0x4B` removal, and actor sidecar `+0x10`
  set to `1`. The typed `apply_blood_drinking_effect` signature omits
  the flag parameter; this remains an open ABI gap.
- **Scripted synthetic boundary only:** real dice and linked `1344`/`2228`
  damage bodies establish bounded RNG/HP behavior only. Save result,
  UI, range, reset, projectile, selectors, and removal providers are
  declared synthetic boundaries. This does not establish native
  gameplay, the real save procedure, effect-list lifetimes, full-domain
  charge or damage, whole-file parity, or strict credit.
- **Whole-file and linked retests pending:** no whole-file selector or
  linked regression retest result is claimed for this candidate commit.
- **Unchanged holds and accounting:** `OVL_0038_1CAD`, `OVL_005E_116A`,
  `OVL_005E_39D2`, and `OVL_0086_30D9` remain holds; no credit table,
  accounting file, or checker registration is changed.
