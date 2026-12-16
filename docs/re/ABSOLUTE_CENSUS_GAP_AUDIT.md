# DOS v1.3 absolute function census: record-only gap audit

This document is a **count-only, record-only reconciliation** of the checked-in
function-accounting tables on `main` commit
`79e4806f8631eb48eb1bb0fef4217902792f4056` (2026-12-15). It adds **no game
code, no media, no byte dumps, no checker or harness changes, no identity
promotions, no strict credits, and no completion percentage**.

**Absolute closure is not asserted.** At `79e4806f`, the checked-in records
verify **359** strict full-C originals, **388** verified game identities, and
**449** remaining non-library canonical catalog candidates (of which **29**
have verified game identity and **420** remain ownership-unverified), inside an
**898**-row canonical queue and a historical **947**-start static census that
yields the PM-accepted **815**-start static policy ceiling. Because **427**
game-tier candidate starts (**420** in the canonical catalog plus **7**
census-only extras) still lack verified game authorship, segment-level Borland
library exclusions remain a policy boundary rather than per-function library
proof, both the whole-game
function count and the absolute whole-binary function total remain **open**.
Two different `unknown` counts must not be conflated: **421** is the *live*
checkpoint `unknown_ownership` figure (`420` non-library catalog unknowns
plus the one `0xAA2` overlay-manager row; Section 1), whereas **474** is the
*frozen* `game_ownership = unknown` count still recorded inside the stale
2026-10-26 `function_backlog_reconciliation.csv` snapshot (`898 - 335 - 89`).
Historical figures cited below — the **947**-start static census, its **49**
supplemental entries, **114** unexplained library chunks / **3,179** bytes
and the **1,060** scenario derived from them — are historical evidence only
and are **not** independently reproduced from checked-in `docs/re/` records
by the Section 8 script (see Sections 5 and 8).

---

## 1. Authoritative summary at `79e4806f`

The **core ledger figures** below (898-row queue, 90 excluded library rows,
808 non-library catalog, 359 strict, 388 verified, 449 remaining,
420 non-library ownership-unverified, live checkpoint 421 unknown,
7 census-only extras, 815 policy ceiling as `808 + 7`, 199 reviewed
identities, 5 entry aliases) are verified directly from checked-in
repository records on `79e4806f` (Section 8 gives the exact record-only
verification command for those assertions only). Historical figures in the
same table (`131` seeded library starts, `947` historical starts, `49`
supplemental entries with zero collisions) rest on
`FUNCTION_CEILING_CENSUS.md` and prior-session recall cited in Section 5,
**not** on an independent reproduction from `docs/re/`; git-history claims,
the `docs/BATTLE_CARD.md` snapshot state, and the file hashes tabulated in
Section 6 likewise require separate historical/git evidence and are not
reproduced by the Section 8 script.

| Metric | Overlay | Resident | Total | Authoritative source on `79e4806f` |
| --- | ---: | ---: | ---: | --- |
| Canonical queue rows | 673 | 225 | **898** | `function_backlog_reconciliation.csv` (`ff2891cb`), `function_accounting_checkpoint.json` (`5a8ec097`) |
| Excluded library rows in queue | 0 | 90 | **90** | `function_backlog_excluded.csv` (`ff2891cb`): 80 SYSTEM (`0xAF8`), 9 CRT (`0xA40`), 1 overlay manager (`0xAA2`) |
| Non-library canonical catalog | 673 | 135 | **808** | `898 - 90` |
| Strict full-C originals | 289 | 70 | **359** | `strict_full_c_addresses.csv` (`5a8ec097`), `credit_evidence_kind.csv` (`5a8ec097`), `function_accounting_checkpoint.json` (`5a8ec097`) |
| Verified game identities | 317 | 71 | **388** | `overlay_classification.csv` (`5a8ec097`), `resident_callable_ledger.csv` (`598fe68f`), `function_accounting_checkpoint.json` (`5a8ec097`) |
| Remaining non-library catalog (`808 - 359`) | 384 | 65 | **449** | `29` verified-uncredited + `420` ownership-unverified |
| — Verified identity, not strict-credited | 28 | 1 | **29** | `388 - 359` (28 overlay + `RPRO_000F6` / `RES_IMAGE_000F6`) |
| — Ownership-unverified non-library catalog | 356 | 64 | **420** | `808 - 388` (not a range; distinct catalog candidates) |
| Checkpoint `unknown_ownership` (live) | 356 | 65 | **421** | `420` non-library unknown + `1` `0xAA2` row (`RPRO_0AA20` / `RES_IMAGE_0AA20`); live figure, distinct from the **474** frozen `unknown` rows in the stale reconciliation CSV (Section 6) |
| Census-only game-tier extras (`address_only`) | 2 | 5 | **7** | `function_backlog_census_only.csv` (`8981d536`), `FUNCTION_CEILING_CENSUS.md` (`cea4d7ce`) |
| PM-accepted static policy ceiling (`808 + 7`) | 675 | 140 | **815** | `FUNCTION_CEILING_CENSUS.md` (`cea4d7ce`), `function_ceiling_census.json` |
| Historical seeded library starts (`90 + 41`) | 0 | 131 | **131** | `FUNCTION_CEILING_CENSUS.md` (`cea4d7ce`), historical supplement (`36041`/`36043`/`36044`/`36046`) |
| Excluded loader prefix label | 0 | 1 | **1** | `RES_0000_0006` (`main_block_prefix_of_0x00F6`, not a function) |
| Historical static census starts (`815 + 131 + 1`) | 675 | 272 | **947** | `898` canonical queue + `49` census-only supplement (zero collisions) |
| Whole-game / whole-binary absolute count | — | — | **open** | Not closed; see Section 7 |

### Key arithmetic checks

- **Strict-credit agreement (`359`):** `strict_full_c_addresses.csv` and
  `credit_evidence_kind.csv` contain the exact same 359 normalized original IDs
  (`289` overlay, `70` resident; zero string differences, zero duplicates). By
  evidence kind in `credit_evidence_kind.csv`: `262` `checker`, `65` `audit`,
  `32` `unit-test`. Every one of the 359 IDs is a subset of the 388 verified
  game identities and of the 808 non-library canonical catalog rows.
  `function_accounting_checkpoint.json` records the Batch 3 update (PR `#2239`,
  positions `354`–`359`) with `status: "conditional_unapproved"` and
  `approved_by: null`; this audit preserves that status verbatim.
- **Why `421` in `function_accounting_checkpoint.json` equals `420 + 1`**
  **(live) vs `474` frozen:** The *live* checkpoint figure `421` is obtained
  by joining the live verified set (`388`) against the 898-row queue: only
  `89` rows carry `game_or_library = library_inferred`
  (`80` SYSTEM + `9` CRT), leaving `898 - 89 - 388 = 421` rows with
  `game_ownership = unknown` once live identities are applied.
  That live derivation is
  distinct from the *frozen* `474` still recorded verbatim in the stale
  2026-10-26 `function_backlog_reconciliation.csv`, whose own
  `game_ownership` column reads `335` `game_verified` + `89`
  `library_inferred` + `474` `unknown` (`898 - 335 - 89 = 474`). The frozen
  `474` must not be quoted as the current unknown count, and the live `421`
  must not be attributed to the frozen CSV alone. One of the 421 live rows is `RES_IMAGE_0AA20`
  (`RPRO_0AA20`, segment `0xAA2` Borland Overlay manager), which has
  `classification = unresolved` in `resident_callable_ledger.csv` and
  `game_ownership = unknown` in `function_backlog_reconciliation.csv`, yet is
  excluded by segment policy in `function_backlog_excluded.csv`
  (`library_tier = overlay_manager`, authority `FUNCTION_CEILING_CENSUS.md`).
  Excluding all `90` library rows yields `808 - 388 = 420` ownership-unverified
  non-library catalog candidates, and `359 + 29 + 420 = 808`.
- **What `449` is and is not:** `449 = 808 - 359` is the count of remaining
  non-library catalog candidates (`29` verified game identities plus `420`
  ownership-unverified candidates). It is **not** a verified eligibility count,
  an ownership interval, or an absolute whole-game remaining total.
- **Role of `reviewed_function_identities.csv` (`199` rows):** All `199` rows
  are overlay IDs and all `199` are already strict-credited inside the `289`
  credited overlay rows; the remaining verified overlay identities come from
  earlier checked-in classification baselines merged into
  `overlay_classification.csv` (`317` total `game_verified` overlay rows).

---

## 2. Units and resident segments

### Overlay units (34 packed + 1 unpacked = 35 units, 675 starts)

`overlay_classification.csv` and `overlay_function_ledger.csv` cover **34**
packed `GAME.OVR` units totaling **673** starts (`317` `game_verified`, `276`
`game_evidenced`, `38` `helper_candidate`, `42`
`game_or_other_library_unresolved`). Unit `0x16` (`GAME.OVR` `[8, 212)`,
stub descriptor in expanded resident segment `0x16`) adds **2** starts
(`OVL_0016_0042` and `OVL_0016_00AC`) recorded in
`function_backlog_census_only.csv`, bringing the static overlay ceiling to
**675** starts across **35** units.

| Unit | Starts | Verified | Evidenced | Helper | Unresolved |
| --- | ---: | ---: | ---: | ---: | ---: |
| `0x16` *(census-only)* | 2 | 0 | 0 | 0 | 2 *(address_only)* |
| `0x17` | 4 | 0 | 2 | 1 | 1 |
| `0x19` | 2 | 0 | 1 | 1 | 0 |
| `0x1c` | 56 | 52 | 3 | 1 | 0 |
| `0x1e` | 12 | 0 | 11 | 1 | 0 |
| `0x20` | 12 | 2 | 9 | 1 | 0 |
| `0x23` | 5 | 1 | 3 | 1 | 0 |
| `0x25` | 33 | 25 | 5 | 2 | 1 |
| `0x2f` | 14 | 2 | 11 | 1 | 0 |
| `0x31` | 15 | 5 | 9 | 1 | 0 |
| `0x33` | 23 | 19 | 3 | 1 | 0 |
| `0x36` | 2 | 1 | 0 | 1 | 0 |
| `0x38` | 127 | 72 | 43 | 1 | 11 |
| `0x5e` | 39 | 8 | 26 | 1 | 4 |
| `0x68` | 14 | 8 | 5 | 1 | 0 |
| `0x6a` | 23 | 9 | 13 | 1 | 0 |
| `0x6c` | 19 | 7 | 10 | 2 | 0 |
| `0x6f` | 14 | 3 | 10 | 1 | 0 |
| `0x75` | 4 | 0 | 3 | 1 | 0 |
| `0x77` | 21 | 7 | 13 | 1 | 0 |
| `0x7d` | 15 | 5 | 9 | 1 | 0 |
| `0x7f` | 22 | 19 | 2 | 1 | 0 |
| `0x86` | 74 | 8 | 57 | 2 | 7 |
| `0x9b` | 5 | 4 | 0 | 1 | 0 |
| `0x9e` | 24 | 6 | 10 | 1 | 7 |
| `0x3b0` | 20 | 15 | 3 | 2 | 0 |
| `0x3b4` | 6 | 3 | 2 | 1 | 0 |
| `0x3b6` | 3 | 1 | 0 | 1 | 1 |
| `0x3b9` | 10 | 3 | 2 | 1 | 4 |
| `0x3bd` | 13 | 8 | 2 | 1 | 2 |
| `0x3c2` | 8 | 7 | 0 | 1 | 0 |
| `0x3c6` | 23 | 12 | 8 | 1 | 2 |
| `0x3ce` | 6 | 3 | 1 | 1 | 1 |
| `0x3d2` | 2 | 0 | 0 | 1 | 1 |
| `0x40c` | 3 | 2 | 0 | 1 | 0 |
| **Total (35 units)** | **675** | **317** | **276** | **38** | **44** *(42 queue + 2 census-only)* |

### Resident code segments (12 game-tier + 4 library = 16 segments)

Across `resident_callable_ledger.csv` (`145` non-SYSTEM rows), the `80` SYSTEM
closure seeds in `function_backlog_reconciliation.csv`, and the `47` resident
rows of the 49-entry historical supplement (`5` `0x8AE` + `1` prefix + `41`
library), every resident start partitions cleanly by unpacked linear segment:

| Segment | Tier | Queue (225) | Excluded in queue (90) | Non-lib catalog (135) | Live verified (71) | Live strict (70) | Live unknown (64) | Census supplement (47) | Historical total (272) |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `0x000` | game-tier | 1 | 0 | 1 | 1 | 0 | 0 | +1 prefix (`0x0006`) | 2 *(1 body + 1 prefix)* |
| `0x0BA` | game-tier | 52 | 0 | 52 | 32 | 32 | 20 | 0 | 52 |
| `0x3DA` | game-tier | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 |
| `0x3ED` | game-tier | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 |
| `0x3F1` | game-tier | 4 | 0 | 4 | 1 | 1 | 3 | 0 | 4 |
| `0x42B` | game-tier | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 |
| `0x464` | game-tier | 20 | 0 | 20 | 9 | 9 | 11 | 0 | 20 |
| `0x709` | game-tier | 20 | 0 | 20 | 14 | 14 | 6 | 0 | 20 |
| `0x802` | game-tier | 18 | 0 | 18 | 11 | 11 | 7 | 0 | 18 |
| `0x899` | game-tier | 5 | 0 | 5 | 3 | 3 | 2 | 0 | 5 |
| `0x8AE` | game-tier | 11 | 0 | 11 | 0 | 0 | 11 | +5 timer driver | 16 |
| `0xA31` | game-tier | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 |
| `0xA32` | library (DOS) | 0 | 0 | 0 | 0 | 0 | 0 | +2 | 2 |
| `0xA40` | library (CRT) | 9 | 9 | 0 | 0 | 0 | 0 | +8 | 17 |
| `0xAA2` | library (Overlay mgr) | 1 | 1 | 0 | 0 | 0 | 0 | +20 | 21 |
| `0xAF8` | library (SYSTEM) | 80 | 80 | 0 | 0 | 0 | 0 | +11 | 91 |
| **Total** | | **225** | **90** | **135** | **71** | **70** | **64** | **+47** | **272** *(140 + 131 + 1)* |

The **29 verified-but-uncredited identities** consist of **28** overlay bodies
(`26` in unit `0x1c` — `0001`, `02E0`, `03B4`, `0450`, `0817`, `0856`, `0951`,
`0994`, `0BD1`, `0C74`, `0F08`, `10D1`, `179B`, `19B0`, `1DB1`, `1EF8`, `25CB`,
`2775`, `2AA2`, `2AC1`, `2B33`, `2B7E`, `2CCF`, `2E10`, `2F2D`, `3171` — plus
`OVL_0036_002D` and `OVL_03BD_10C7`) and **1** resident body (`RES_IMAGE_000F6`
/ `RPRO_000F6`, the main program block).

---

## 3. Alias deduplication and ID normalization

1. **Overlay `+0x800` public-entry alias words (5 rows, +0 bodies):**
   `overlay_function_ledger.csv` records exactly five rows with `entry_alias = 1`
   and a `+0x800`-shifted `raw_alias_word`: `0x19:0x00fd` (`0x8fd`, grade `D`),
   `0x2f:0x007a` (`0x87a`, grade `A`), `0x31:0x000f` (`0x80f`, grade `A`),
   `0x36:0x002d` (`0x82d`, grade `D`), and `0x3d2:0x0004` (`0x804`, grade `A`).
   Each alias word resolves to the underlying unit offset (`word - 0x800`) and
   contributes zero additional starts.
2. **Overlay ID syntax (`0xuu:0xoooo` vs `OVL_UUUU_OOOO`):**
   `overlay_classification.csv` and `overlay_function_ledger.csv` key rows as
   `0x1c:0x0000`, whereas `strict_full_c_addresses.csv`,
   `credit_evidence_kind.csv`, `reviewed_function_identities.csv`, and
   `function_backlog_reconciliation.csv` key rows as `OVL_001C_0000`. All 673
   overlay rows map bijectively under `OVL_{int(unit,16):04X}_{int(off,16):04X}`.
3. **Resident linear image-offset normalization (`RES_IMAGE_%05X`):**
   `strict_full_c_addresses.csv`, `credit_evidence_kind.csv`, and
   `resident_callable_ledger.csv` identify resident routines by segment:offset
   (`RES_ssss_oooo`), prologue label (`RPRO_xxxxx`), or near-target label
   (`RNEAR_xxxxx`), whereas `function_backlog_reconciliation.csv` keys all 225
   resident rows by unpacked linear image offset `RES_IMAGE_%05X` (where
   `image_offset = seg * 0x10 + off`).
   - All **145** rows of `resident_callable_ledger.csv` map bijectively by
     `image_offset` onto the **145** non-SYSTEM resident rows of
     `function_backlog_reconciliation.csv`.
   - **`RES_0709_00A0` = `RES_IMAGE_07130` (`0x0709 * 0x10 + 0x00A0 = 0x07130`):**
     Among the 70 strict-credited resident routines, `RES_0709_00A0` is the
     sole routine whose live `RES_ssss_oooo` identifier does not yet appear in
     the `aliases` column of the frozen 2026-10-26
     `function_backlog_reconciliation.csv` (which still lists `RES_IMAGE_07130`
     with `aliases = RPRO_07130`, `game_ownership = unknown`,
     `strict_full_c = 0`). Joining resident tables by string equality instead of
     normalized `image_offset` silently misses or double-counts resident credits.
4. **Distinct addresses stay distinct (equal-byte families are not merged):**
   As recorded in `FUNCTION_CEILING_CENSUS.md` and `FUNCTION_ALIAS_AUDIT.md`,
   matching body bytes at distinct code addresses are never collapsed into one
   logical original:
   - `45` five-byte empty-init bodies (`fc1e97b8fe4158fd` prefix; `35` overlay
     entry-0 inits plus `10` resident unit inits);
   - `4` seven-byte unit-`0x38` bodies (`3d5d31028d8927cd` prefix);
   - `2` 108-byte bodies (`RES_0709_0C3F` and `RES_08AE_0000`, `a8e33767ba204b74`
     prefix).
   Collapsing those three equal-byte families would give `767` unique bodies as
   a porting-effort figure only, not an address denominator. The historical
   `FUNCTION_ALIAS_AUDIT.md` verified `2,200` IDs and aliases across the `898`
   canonical originals with zero duplicate logical originals and zero duplicate
   strict credits.

---

## 4. Confirmed vs candidate ingress

Start grades rank **static start and ingress evidence**, never game ownership
or translation completeness (`FUNCTION_CENSUS_QUEUE.md`).

### Overlay ingress (673 canonical rows in `overlay_function_ledger.csv`)

- **Grade A (`402`):** confirmed public entry slot (`399` rows), fixup-backed
  far call (`192` rows), or procedure-pointer constant (`169` rows); signals
  overlap.
- **Grade B (`269`):** decoded near-call target only (`354` rows total have
  `near_called > 0`); promoted by `validate_near_calls.py` only conditioned on
  the candidate prologue seeds being valid starts (`decoded_validated`).
- **Grade D (`2`):** `+0x800` public-entry alias word only (`OVL_0036_002D`,
  `game_verified`, uncredited; and `OVL_0019_00FD`, `game_evidenced`,
  ownership-unverified).

### Resident ingress (145 non-SYSTEM rows in `resident_callable_ledger.csv`)

- **By discovery kind:** `86` `overlay_called`, `48` `other_prologue`, `11`
  `near_only_start`.
- **By boundary evidence:** `84` `exact_pascal_prologue`, `48`
  `raw_pascal_prologue`, `11` `direct_near_target`, `2`
  `immediately_after_retf`.
- **Special ingress cases:**
  - `RPRO_000F6` (`RES_IMAGE_000F6`, main block): `init_fallthrough = 1` (the
    only non-library row entered by fallthrough from the 48 contiguous init far
    calls at loader entry `RES_0000_0006`).
  - `RPRO_0AA20` (`RES_IMAGE_0AA20`, segment `0xAA2`): the **only** row among
    the 145 with zero observed ingress (`overlay_far_sites = 0`,
    `loader_far_sites = 0`, `decoded_near_sites = 0`, `init_fallthrough = 0`,
    `start_grade = U` in `function_backlog_reconciliation.csv`).
- **Near-call qualification:** Resident near-call closure is
  `decoded_candidate_seeded` (conditioned on candidate start seeds).

### Ownership-unverified breakdown (`420` non-library catalog rows)

| Domain | Live classification | Grade A | Grade B | Grade D | Total |
| --- | --- | ---: | ---: | ---: | ---: |
| Overlay | `game_evidenced` *(provisional)* | 174 | 101 | 1 | **276** |
| Overlay | `game_or_other_library_unresolved` | 32 | 10 | 0 | **42** |
| Overlay | `helper_candidate` *(provisional)* | 36 | 2 | 0 | **38** |
| Resident | `unresolved` | 47 | 17 | 0 | **64** |
| **Total** | | **289** | **130** | **1** | **420** |

Adding the **7** `address_only` starts in `function_backlog_census_only.csv`
(`OVL_0016_0042` entry+procptr, `OVL_0016_00AC` entry+far_call, `RES_08AE_13EA`
INT 08h `setvect`, and four `0x8AE` near helpers `1477`/`14EC`/`157A`/`160B`)
gives **427** game-tier starts without verified game authorship.

---

## 5. Canonical 898 vs historical 947 starts, and the two runtime helpers

**Provenance note (historical only).** The `947`-start census, the exact
`49`-entry supplement and its zero-collision claim against the 898 queue,
the `114` unexplained library chunks / `3,179` bytes, and the derived
`1,060` scenario in this section are *historical* figures. They are not
independently reproduced from checked-in `docs/re/` records by the
Section 8 script: the standalone historical roster/CSVs behind the
947-start diff are unavailable in the public repository (Section 7), so
this section relies on `FUNCTION_CEILING_CENSUS.md` plus the prior-session
recall passages cited inline. Later reported work is consistent with, but
does not retroactively reproduce, that historical diff: a later
reconstruction reported reconciling all **45** historical resident-library
gap ranges against previously audited routines, internal code, and data
with **+0** functions added, while noting the original CSVs were
unavailable for fresh hashing (`sheep-recall:chunk:365060`). That
later reconstruction supports **198** linked library bodies
(`sheep-recall:chunk:350432`; verified via the same recall script), a
*later reconstructed-register* count that is **not** additive to the
`131` historically seeded library starts below and must not be summed
with the 898/947 ledger figures. Likewise, the later register at
`2db0f602` reporting **1,012** registered physical implementation bodies
as a supported physical floor (`sheep-recall:chunk:392421`; verified via
the same recall script) is a historical floor for that register —
**not** an absolute whole-binary total and **not** additive to the
Section 1 ledger policy counts (`815` ceiling / `947` historical starts).
Policy counts (`815`, the PM-accepted static ceiling) and physical-register
counts (`198`, `1,012`) answer different questions and are kept distinct
throughout this audit.

Reconciling the **898**-row canonical queue against the historical **947**-start
static census (`FUNCTION_CEILING_CENSUS.md`, local artifact SHA-256
`9efb9c49daec38ecc78d0431e5575db8813a0a44ee08e296efb79efeb7beea65`; prior
session recall cited below: `sheep-recall:chunk:36041`, `36043`, `36044`,
`36046`, and `412144`) shows that all 898 queue rows are present in the 947 set
and the exact **49**-entry census-only supplement has **zero collisions** with
the 898 queue:

| Supplement group | Count | Entries / segments | Counted in `815`? | Source basis |
| --- | ---: | --- | --- | --- |
| Missed overlay unit `0x16` | 2 | `OVL_0016_0042`, `OVL_0016_00AC` | Yes (+2) | `function_backlog_census_only.csv`, `FUNCTION_CEILING_CENSUS.md`, recall `36043` |
| Segment `0x8AE` timer driver | 5 | `RES_08AE_13EA`, `1477`, `14EC`, `157A`, `160B` | Yes (+5) | `function_backlog_census_only.csv`, `FUNCTION_CEILING_CENSUS.md`, recall `36043` |
| Loader main-block prefix | 1 | `RES_0000_0006` (`main_block_prefix_of_0x00F6`) | No (prefix) | `FUNCTION_CEILING_CENSUS.md`, recall `36041`/`36043` |
| Borland DOS unit (`0xA32`) | 2 | `RES_0A32_000B` (`0xA32B`), `RES_0A32_00A2` (`0xA3C2`) | No (library) | `FUNCTION_CEILING_CENSUS.md`, recall `36043` |
| Borland CRT (`0xA40`) | 8 | `012D`, `0143`, `030F`, `0477`, `047E`, `04D7`, `04F8`, `04FF` | No (library) | `FUNCTION_CEILING_CENSUS.md`, recall `36043` |
| Borland Overlay manager (`0xAA2`) | 20 | `0012`..`0553` (includes `0xABA8` and `0xAE8B` below) | No (library) | `FUNCTION_CEILING_CENSUS.md`, recall `36043` |
| Borland SYSTEM runtime (`0xAF8`) | 11 | `00AE`, `00D7`, `00DF`, `00E2`, `00E6`, `029C`, `04A9`, `0898`, `09AF`, `0D12`, `1593` | No (library) | `FUNCTION_CEILING_CENSUS.md`, recall `36043`/`36044` |
| **Total supplement** | **49** | `7` extras + `1` prefix + `41` library | **+7** | `898 + 49 = 947`; `808 + 7 = 815` |

### Resolution of the two runtime helpers (`0xABA8` and `0xAE8B`)

Prior session recall (`sheep-recall:chunk:36043` and `sheep-recall:chunk:412144`)
and direct verification against `function_backlog_reconciliation.csv`,
`resident_callable_ledger.csv`, and `resident_loader_ledger.csv` confirm:

- Neither `0xABA8` (`RES_0AA2_0188`) nor `0xAE8B` (`RES_0AA2_046B`) appears in
  the 898-row canonical queue or the checked-in resident ledgers.
- Both are **already cataloged once each** as distinct near-called library
  entries inside the 20 supplemental Borland Overlay manager (`0xAA2`) entries
  of the historical 49-entry supplement (`RES_0AA2_0188` at `0xABA8`, 14
  instructions; `RES_0AA2_046B` at `0xAE8B`, 19 instructions;
  `sheep-recall:chunk:36043`).
- **Net delta:** `+0` library starts, `+0` game-tier starts. Neither adds a new
  function to either the `131` seeded library starts or the `815` policy ceiling.

### Library tier vs unseeded library chunks

Segment-level library exclusion in `FUNCTION_CEILING_CENSUS.md` covers four
resident Borland segments totaling **131** seeded starts (`90` in the 898 queue
plus `41` in the historical supplement). Outside the seeded closure,
`FUNCTION_CEILING_CENSUS.md` and `sheep-recall:chunk:36046` record — as a
**historical-only** figure, not reproduced by Section 8 — **114**
terminator-delimited unexplained library chunks across those four segments:

| Library segment | Seeded starts (queue + supp) | Unexplained chunks | Unexplained bytes |
| --- | ---: | ---: | ---: |
| `0xA32` (DOS unit) | 2 (`0 + 2`) | 4 | 129 |
| `0xA40` (CRT) | 17 (`9 + 8`) | 34 | 880 |
| `0xAA2` (Overlay manager) | 21 (`1 + 20`) | 8 | 212 |
| `0xAF8` (SYSTEM runtime) | 91 (`80 + 11`) | 68 | 1,958 |
| **Total library tier** | **131** (`90 + 41`) | **114** | **3,179** |

Adding the historical `114` chunks to `946` seeded all-code starts (`815 + 131`) gives the
historical scenario figure `1,060`, which `FUNCTION_CEILING_CENSUS.md` explicitly notes is
**not** an unconditional upper bound (a chunk can hold zero, one, or multiple
library routines) and **not** a game denominator.

### Special non-credited dispositions inside the non-library catalog

Being inside the 808-row non-library catalog does not imply strict-credit
eligibility:
- `OVL_0068_0294` has a recorded bounded-model disposition (`OVL_0068_0294_DISPOSITION.md`): stays `game_evidenced`, uncredited, with hook callees and an AF boundary caveat.
- `RES_00BA_16EC` has recorded non-closable obligations (`RES_00BA_16EC_CLOSURE_STATUS.md`, `res16ec_closure_obligations.json`).
- Auxiliary model tables (`resident_runtime_models.csv`: 3 rows; `driver_internal_models.csv`: 9 rows in `0x8AE`; `partial_callee_models.csv`: 60 rows) track non-strict or callee models without granting strict credit. `conditionally_excluded_dependencies.csv` has `0` data rows.

---

## 6. Source revisions and staleness drift on `79e4806f`

Checked-in accounting files on `79e4806f` span multiple historical commits.
Consumers that read stale snapshots without joining the live ledgers observe
inconsistent totals. (The commit dates and SHA-256 prefixes in this table are
git-history/file-hash claims; they are not reproduced by the Section 8
record-only script, whose promise is restricted to the core ledger
assertions enumerated there.)

| Checked-in file | Last commit on `79e4806f` | Date | SHA-256 prefix | Recorded count state / role |
| --- | --- | --- | --- | --- |
| `docs/re/function_accounting_checkpoint.json` | `5a8ec097` | 2026-12-12 | `809a98128ccb1618` | Live checkpoint: **359** strict, **388** verified, **421** unknown (`conditional_unapproved` PR `#2239`) |
| `docs/re/strict_full_c_addresses.csv` | `5a8ec097` | 2026-12-12 | `f7475ee8da369c35` | Live strict map (**359** rows); matches checkpoint `full_c_map` |
| `docs/re/credit_evidence_kind.csv` | `5a8ec097` | 2026-12-12 | `eac48ce034f3e64f` | Live evidence kinds (**359** rows: 262 checker, 65 audit, 32 unit-test) |
| `docs/re/overlay_classification.csv` | `5a8ec097` | 2026-12-12 | `34fe7225954c8305` | Live overlay classes (**673** rows, **317** verified); matches checkpoint `classification` |
| `docs/re/reviewed_function_identities.csv` | `5a8ec097` | 2026-12-12 | `03e5ce552a07ef7b` | Live reviewed overlay identities (**199** rows); matches checkpoint `reviewed_identities` |
| `docs/re/resident_callable_ledger.csv` | `598fe68f` | 2026-12-09 | `4801866460c33534` | Live resident callable ledger (**145** rows, **71** verified, **9** CRT, **65** unresolved incl. `RPRO_0AA20`) |
| `docs/re/resident_loader_ledger.csv` | `598fe68f` | 2026-12-09 | `492326f91cd1e32c` | Resident loader ledger (**134** rows) |
| `docs/re/overlay_function_ledger.csv` | `40046d27` | 2026-10-20 | `6a4bd0a5029a2ee2` | Canonical overlay starts & grades (**673** rows); matches checkpoint `ledger` |
| `docs/re/function_ceiling_census.json` | `790bc23e` | 2026-10-16 | `e931283ab5344058` | PM-reviewed static policy ceiling metadata (**815**, `upper_bound`) |
| `docs/re/function_backlog_reconciliation.csv` | `ff2891cb` | 2026-10-26 | `7dbe1d51b23def1b` | **Stale snapshot** (`898` rows): frozen at **290** strict / **335** verified (lags by 69 strict, 53 identities) |
| `docs/re/function_backlog_excluded.csv` | `ff2891cb` | 2026-10-26 | `283842903d227542` | Excluded library rows (**90** rows: 80 SYSTEM, 9 CRT, 1 `0xAA2` overlay manager) |
| `docs/re/function_backlog_reconciliation.json` | `f3ed3c37` | 2026-10-26 | `1aaea529cda1006a` | **Stale metadata** for the 2026-10-26 reconciliation (`290` strict / `335` verified) |
| `docs/re/function_backlog_census_only.csv` | `8981d536` | 2026-10-26 | `c31656c3a679128e` | Census-only game-tier extras (**7** rows, `address_only`) |
| `docs/BATTLE_CARD.md` | `62a7a9d2` | 2026-10-25 | — | **Stale prose block** (`FUNCTION_ACCOUNTING`): frozen at **290** strict / **335** verified |
| `docs/re/FUNCTION_CEILING_CENSUS.md` | `cea4d7ce` | 2026-10-16 | — | PM-accepted static policy ceiling (**815**); historical interval `[143, 815]` |
| `docs/re/FUNCTION_CENSUS_QUEUE.md` | `b2ccf53f` | 2026-10-14 | — | Historical **68** strict / **130** verified queue specification |
| `docs/re/FUNCTION_ALIAS_AUDIT.md` | `b2ccf53f` | 2026-10-14 | — | Historical **66** strict / **128** verified alias audit (2,200 IDs/aliases) |
| `docs/re/FUNCTION_DENOMINATOR_RANGE.md` | `a245e939` | 2026-10-12 | — | Historical **62** strict audited denominator range |
| `docs/re/RESIDENT_CALLABLE_COVERAGE.md` | `a0cc185f` | 2026-10-11 | — | Historical resident callable coverage note |

All pinned media digests remain unchanged across these revisions:
`START.EXE` SHA-256
`d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` and
`GAME.OVR` SHA-256
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

---

## 7. Open uncertainties and remaining gaps blocking absolute closure

This audit **does not** declare an absolute whole-game or whole-binary function
count. Closing the count requires resolving the following concrete gaps:

1. **427 unverified game-tier candidate starts (`420` catalog + `7` census-only):**
   `420` non-library rows in the canonical queue (`276` provisional
   `game_evidenced`, `42` `game_or_other_library_unresolved`, `38` provisional
   `helper_candidate`, `64` resident `unresolved`) plus `7` `address_only`
   census-only extras (`2` in unit `0x16`, `5` in `0x8AE`) lack independently
   verified game authorship. Until each is classified as verified game code or
   third-party/linked library code, the verified game count (`388`) and static
   policy ceiling (`815`) cannot collapse to an exact whole-game denominator.
2. **Segment-level library policy vs per-function proof (`131` seeded + `114` chunks, historical):**
   Excluding `0xAF8` (SYSTEM), `0xA40` (CRT), `0xAA2` (Overlay manager), and
   `0xA32` (DOS) at segment granularity is a PM policy judgment
   (`FUNCTION_CEILING_CENSUS.md`), not an exact stock-TPU match for every routine.
   Separately, the historical `114` unexplained library chunks (`3,179` bytes,
   historical-only per Section 5) were a split of **45** ranges subsequently
   reconciled with **+0** functions added (`sheep-recall:chunk:365060`), so
   they are not open gaps. What prevents an exact whole-binary count is that
   seeded walks cannot exclude dormant or interior entries, so any
   registered physical total (such as the later `1,012` floor) is a floor,
   not an absolute. The later reconstructed `198` linked
   library bodies (`sheep-recall:chunk:350432`) and the `1,012` registered
   physical floor at `2db0f602` (`sheep-recall:chunk:392421`) are later
   register counts, not additions to the `131`/`815` policy counts.
3. **Unarchived historical local census artifacts:**
   The local 947-row starts CSV (`sha256: 9efb9c49…`), the original
historical gap CSVs (not freshly hashed for the later 45-range
reconstruction; `sheep-recall:chunk:365060`), and an independent
   checked-in 80-entry historical SYSTEM roster artifact outside
   `function_backlog_reconciliation.csv` are not checked into the public
   repository, and no standalone historical roster artifact is available;
   the Section 5 diff therefore cannot be re-run from `docs/re/` alone. Section 5 therefore relies on `FUNCTION_CEILING_CENSUS.md`,
   `function_backlog_reconciliation.csv`, and prior-session recall
   (`sheep-recall:chunk:36041`, `36043`, `36044`, `36046`, `412144`) for the
   41 supplemental library addresses, rather than a fresh media re-extraction.
4. **Stale checked-in reconciliation and battle-card snapshots:**
   `function_backlog_reconciliation.csv`, `function_backlog_reconciliation.json`,
   and `docs/BATTLE_CARD.md` remain frozen at `290` strict / `335` verified
   (including missing the `RES_0709_00A0` alias on `RES_IMAGE_07130`). Refreshing
   them requires a separate reviewed accounting-refresh workflow with media
   provenance (`FUNCTION_ACCOUNTING_REFRESH.md`).
5. **Residual static-analysis caveats:**
   Per `FUNCTION_CEILING_CENSUS.md`, two small ranges in segment `0x8AE` (19
   bytes at `+0x20E` and 23 bytes at `+0xF77`) are typed from layout rather than
   direct reference (independently bounded to 0 functions by the no-ingress
   proof), and near-call closure remains conditioned on seeded starts.
6. **Unapproved conditional status of Batch 3 in the checkpoint:**
   `function_accounting_checkpoint.json` still marks Batch 3 (PR `#2239`,
   positions `354`–`359`) as `status: "conditional_unapproved"` with
   `approved_by: null`. Resolving approval metadata is outside this read-only
   audit.

---

## 8. Reproducible record-only verification methodology

**Scope of the reproducibility promise (restricted).** The script below
reproduces **only** the actual core ledger assertions it encodes, reading
strictly checked-in files under `docs/re/` on `79e4806f` (no owner media,
no Capstone/Unicorn, and no external paths): the 898/90/808 queue partition,
the `359` strict set and its equality across the two strict maps, the
`317 + 71 = 388` verified set and subset relations, `449 = 29 + 420`, the
live checkpoint `unknown_ownership == 421` (distinct from the `474` frozen
`unknown` rows in the stale reconciliation CSV; Section 1), the `815`
figure as `808 + 7` census-only extras, the `199` reviewed identities as a
subset of strict, and the `5` entry-alias rows. The script does **not**
reproduce, and no such claim is made for: git-history claims (commit
dates/authors in Section 6), the `docs/BATTLE_CARD.md` stale-snapshot
state, the SHA-256 hashes tabulated in Section 6, the historical `49`
supplemental IDs or their zero-collision claim, the `947` historical
starts, the `114` chunks / `3,179` bytes / `1,060` scenario, the later
`198` linked library bodies, or the `1,012` registered physical floor.
Those items require separate historical evidence
(`FUNCTION_CEILING_CENSUS.md` and the recall passages cited in Sections 5
and 8) and are historical-only for purposes of this audit.

```sh
python3 - <<'EOF'
import csv, hashlib, json
from collections import Counter
from pathlib import Path

RE = Path("docs/re")
load = lambda n: list(csv.DictReader((RE / n).open(newline="")))

cp = json.loads((RE / "function_accounting_checkpoint.json").read_text())
strict = load("strict_full_c_addresses.csv")
credit = load("credit_evidence_kind.csv")
ovl_cls = load("overlay_classification.csv")
ovl_led = load("overlay_function_ledger.csv")
res_led = load("resident_callable_ledger.csv")
rev_id = load("reviewed_function_identities.csv")
recon = load("function_backlog_reconciliation.csv")
excl = load("function_backlog_excluded.csv")
extras = load("function_backlog_census_only.csv")

res_to_img = {r["id"]: f"RES_IMAGE_{int(r['image_offset'], 16):05X}" for r in res_led}
img_to_res = {v: r for r in res_led for v in [res_to_img[r["id"]]]}

def norm(fid):
    if ":" in fid:
        u, o = fid.split(":")
        return f"OVL_{int(u, 16):04X}_{int(o, 16):04X}"
    if fid in res_to_img:
        return res_to_img[fid]
    if fid.startswith("RES_") and not fid.startswith("RES_IMAGE_"):
        _, s, o = fid.split("_")
        return f"RES_IMAGE_{int(s, 16) * 16 + int(o, 16):05X}"
    return fid

strict_ids = {norm(r["id"]) for r in strict}
credit_ids = {norm(r["id"]) for r in credit}
ovl_ver = {norm(r["id"]) for r in ovl_cls if r["classification"] == "game_verified"}
res_ver = {img for img, r in img_to_res.items() if r["classification"] == "game_verified"}
ver_ids = ovl_ver | res_ver
excl_ids = {r["id"] for r in excl}
non_lib = {r["id"] for r in recon if r["id"] not in excl_ids}

assert len(recon) == 898 and len(excl_ids) == 90 and len(non_lib) == 808
assert strict_ids == credit_ids and len(strict_ids) == 359
assert len(ovl_ver) == 317 and len(res_ver) == 71 and len(ver_ids) == 388
assert strict_ids <= ver_ids <= non_lib
assert len(non_lib - strict_ids) == 449
assert len(ver_ids - strict_ids) == 29
assert len(non_lib - ver_ids) == 420
assert cp["unknown_ownership"] == 421 and "RES_IMAGE_0AA20" in excl_ids
assert len(extras) == 7 and len(non_lib) + len(extras) == 815
assert len(rev_id) == 199 and {norm(r["id"]) for r in rev_id} <= strict_ids
assert sum(1 for r in ovl_led if int(r["entry_alias"]) > 0) == 5

print("RECORD_ONLY_CENSUS_AUDIT OK:",
      f"queue={len(recon)} excl={len(excl_ids)} non_lib={len(non_lib)}",
      f"strict={len(strict_ids)} verified={len(ver_ids)}",
      f"rem={len(non_lib - strict_ids)} (ver_uncred={len(ver_ids - strict_ids)}, unk={len(non_lib - ver_ids)})",
      f"checkpoint_unk={cp['unknown_ownership']} extras={len(extras)} ceiling={len(non_lib) + len(extras)}")
EOF
```

### Prior-session recall cited

- `sheep-recall:chunk:36041`, `36043`, `36044`, `36046`: historical 947-start
  census vs 898-row queue diff (49 supplemental entries, per-segment totals,
  and 114 unexplained library chunks).
- `sheep-recall:chunk:412144`: historical overlap resolution confirming runtime
  helpers `0xABA8` (`RES_0AA2_0188`) and `0xAE8B` (`RES_0AA2_046B`) are already
  cataloged in the 49-entry supplement (`+0` library, `+0` game).
- `sheep-recall:chunk:365060`: later
  reconstruction reconciling all 45 historical resident-library gap ranges
  with +0 functions; original CSVs not freshly hashed.
- `sheep-recall:chunk:350432` (verified via the same recall script):
  later reconstructed subtotal of 198 linked library bodies
  (129 SYSTEM + 38 CRT + 26 overlay manager + 5 DOS).
- `sheep-recall:chunk:392421` (verified via the same recall script):
  `#2176` census result at `2db0f602` — 1,012 registered physical
  implementation bodies as a supported physical floor, not an absolute
  whole-binary total and not additive to the Section 1 policy counts.
