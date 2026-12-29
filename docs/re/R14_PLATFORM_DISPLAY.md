# R14 Platform, Display, and runtime foundation

This is the first standalone source slice on main
`633b989bfd237c450b8c50ae19bac8a47589ce33`. It carries the Platform and Display
bodies together with their Common, Map, Shared, Economy, and Save runtime
foundation. Combat, Encounters, Party, and Spells contribute interfaces only.
The nine runtime model headers are byte-identical to the existing public model
headers; their separate include root is used by the frozen runtime build.

The 51-file C inventory consists of 19 transformed files at existing paths,
22 Display bodies, and 10 auxiliary units. One auxiliary is a byte-identical
move from `src/game/map/human/directions.c` to `src/game/map/directions.c`.
The existing model test and its documentation now use that single path. No
legacy checker implementations are linked into the R14 overlay by this change.

## Source and build evidence

- Freeze manifest SHA-256:
  `732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`.
  The complete manifest verified. The text location include describes 783
  source/offset/length/encoding entries; it does not store game text.
- In a separate build tree, overlay the candidate files on the matching frozen
  integration sources. Run the frozen archive Makefile with its default O0
  settings (`make -j2`), then configure its driver with SDL2 enabled and the
  rebuilt archive's integration root and build the existing `poolrad_r1`
  target. Repeat with SDL2 disabled for the headless link. GNU C 15.2 and SDL2
  2.32.10 built a 122-member archive that was byte-identical to the frozen
  archive. Both executables also matched their frozen counterparts: SDL2
  `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b`;
  headless `5d2090f5ac7d1d0eef4f2de846e4827283100dadfb53c21122a0d5ebdfa3e982`.
  The O2 attempt failed under the unchanged warning policy on two potential
  path truncations in `save/save.c` (#2522); this is not an O2 build claim.
- A separate sealed link inventory found 714 planned names defined by the
  expected archive members. Both the SDL2 and headless links contain 708 of
  those names, under normal static-archive extraction. The six omitted names
  are from the Shared ECL member, including `ecl_compare_strings`. Archive
  membership and linked symbol presence do not show execution.

## Limits and follow-up

The existing model suite passed 16 tests on the frozen-source slice. The
required checker fix (#2518) qualifies ambiguous model keys, so the census
keeps separate rows for Common/Map `state.c` and Display/Platform `video.c`.
The aperture regeneration adds 32 observations and removes the bare `video.c`
key; the pair table is unchanged. The flag regeneration retires the old Shared
search-loop hash, adds six author-proposed classifications for C menu data or
encounter state rather than x86 FLAGS writes, and reproduces four `files`-only
metadata changes already found on clean main. These classifications are not
independent reviews. `git diff --check` reports three frozen blank lines at
EOF in `common/state.c`, `display/menus.c`, and `shared/gameplay.c`; the source
bytes are preserved. No check or warning policy is relaxed here.

The full link uses the remaining frozen area and driver sources as private
build inputs; the public slice alone is not a complete executable. No runtime
route was exercised here and no bench comparison was rerun. The initial #29
checkpoint covers a 272-ID PR1 scope across six areas: 141 IDs matched in both
O0 and O2, one differed, and 130 were not run in this checkpoint (including
some with earlier scoped evidence). Of 51,985 returning cases in each mode,
51,937 matched. The separate bench reported an archive call-argument mismatch
for `display/tiles.c`,
`OVL_03CE_0022`: reference `(0,0,1)` vs. frozen `(0,1,0)`, with **0/48**
matches at O0 and **0/48** at O2 (#2523). That row is pending audit and is not
claimed equal; no visual or general equality is claimed. Receipt reconciliation
is tracked in #2521. There is no new checker registration, callable-denominator
change, or strict-credit delta.

## Display follow-up: archive arguments and status box text

This follow-up preserves all frozen evidence recorded above verbatim and documents
two single-call fixes landed on top of `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`
in commit `b09d42b9bf3f431d1511db251b4b55ec0f8b4710` (tree
`ccd258ce0de31f973c712ced1c216769d0c1b90f`):

- `src/game/display/tiles.c` (`OVL_03CE_0022`, `load_tile_set_block`, #2523):
  changed line 34 from `load_bitmap_from_archive(&temp, 0, 1, 0, name_buf);` to
  `load_bitmap_from_archive(&temp, 0, 0, 1, name_buf);`. In the
  `match_color, create_flags, archive_id` parameter order declared by
  `src/game/display/display.h` and implemented by `RES_0464_0111`
  (`src/game/display/load_bitmap_object_from_archive_block.c`), this matches
  the `1, 0, 0` pushes before the slot pointer in
  `dab5bba905ccd3109101f89109940c80b8040d99:src/game/display/load_picture_block_into_24x24_tile_set.c`
  lines 86-93. File SHA-256 changed from
  `da4350e6ae7bf116096b76bfdf00cfc62ee121565e40dec44b5cba77122ab104` (blob
  `8bbe05a3538ef8ea9b54128c5f64ee8f2998ad5e`) to
  `84c3f7be2cdea1416a9c9b6a3e046842b6ab1ecda28715d6599b99af3b06db0d` (blob
  `145d029ea6d387100e947db56a06998479a5912f`).
- `src/game/display/party.c` (`RES_00BA_09E3`, `draw_combatant_status_box`):
  changed line 140 from `show_character_message(combatant, "", row, 0);` to
  `show_character_message(combatant, game_text(TEXT_COMBATANT_NAME_SPACE), row, 0);`.
  This restores the existing catalog lookup at
  `src/game/common/text_locations.inc:733` (`RESIDENT`, offset `0x01569`,
  length `1`) matching the copy from `CS:09C9` in
  `dab5bba905ccd3109101f89109940c80b8040d99:src/game/display/draw_combatant_status_box.c:63`;
  no literal game text is added. File SHA-256 changed from
  `8e85d5bec8efece485f6eef4f3e44914e2fa87305e6d78e73362ab119bce7758` (blob
  `ecdd4043c368842d9d7b8ac69b144c2dbda9b044`) to
  `2d4c89e396c7e7d366081d745676ba8748d8b934c4efc81092b9ea33fe05844f` (blob
  `9b5447c79fe172fe341dd06e6d97db00609e7d0c`).

### Expanded scripted bench summary (per mode, `O0` and `O2`)

Measured against `dab5bba905ccd3109101f89109940c80b8040d99` and recorded in
`expanded.tsv` (SHA-256
`30f6fa33a4bce5a0f5ab0722da689414d22fa73ca3c9c125613ac9d5184609e8`) and
`expanded.sha256` (SHA-256
`dd9627643449c04b38da0210270c2544352c9e41558854f15a51acdf20db1b9e`). Counts are
identical at `O0` and `O2` per mode:

| File | IDs | Baseline (`39d9f5f2`) | Fixed (`b09d42b9`) | Target ID change |
| --- | ---: | ---: | ---: | --- |
| `display/party.c` | 5 | 672/736 | 736/736 | `RES_00BA_09E3`: 0/64 to 64/64 |
| `display/tiles.c` | 7 | 288/336 | 336/336 | `OVL_03CE_0022`: 0/48 to 48/48 |
| `display/strings.c` | 5 | 840/840 | 840/840 | unchanged |

The earlier `592/592` repair subset (`display/party.c` `256` plus
`display/tiles.c` `336`) overlaps these expanded totals and is **not additive**.
The baseline `OVL_03CE_0022` expanded run records `archive metadata added`
(retaining all 48 first differences at offset 10); the fixed run matches 48/48
with `subset_raw = same`.

### Scope and limits

These results cover the scripted cases above only and do not establish
whole-file parity, live rendering parity, executable replay parity, or allocator
parity. Uncovered boundaries include cursor handling, string/name termination
edge cases, and multi-digit archive-ID formatting paths. No checker
registration, callable-denominator change, strict-credit delta, CI edit, or
other C change is included.

## Movement calendar and area-transition repair (#61)

This follow-up preserves all frozen evidence above verbatim and documents four
targeted fixes in `src/game/map/movement.c` on top of
`6db1d65bcf55f7f977cce672a143e8e770bbf01b` (where `movement.c` was unchanged
from `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`), compared against readable
reference `dab5bba905ccd3109101f89109940c80b8040d99`:

- Base `src/game/map/movement.c`: SHA-256
  `6c613e591dcb1d6480d72b2bbaba89c7749777033af73a0967ede772c81a7550` (blob
  `5c740640c74ff94bf2d82cddf4f43e5371ab0b34`).
- Calendar-only intermediate: SHA-256
  `5d548a29d723556e375758b2506331d56fe0220621faa25b4aba6dfda12a39af` (blob
  `d07db01b310f928aed77e533f393fd251042e50b`).
- Combined repair: SHA-256
  `ea399c3bee2ee441d337d27bbf10b6ffb4d9951e8d2a5783647b18d8efa5947d` (blob
  `054883fb8a15dc94850ac0faa4cb4bc1078b016a`).

Changes in `src/game/map/movement.c`:

- Calendar argument order for `OVL_007D_03D5` (`BP+6` column, `BP+8` count;
  forwarded unchanged by `src/game/common/bridge.c:45-48` to the seven-word
  array in `src/game/party/rest.c:8,108-124`):
  - `OVL_0068_073B` (`commit_wrapped_party_step`, vs
    `dab5bba9:src/game/map/commit_wrapped_party_step.c:114-126`): bit 0 of
    `variables.unknown_b[8]` selects column `2` (set) or `1` (clear) with count
    `1` (previously column `1` with count `2` or `1`).
  - `OVL_0068_0818` (`try_tile_map_step`, vs
    `dab5bba9:src/game/map/try_tile_map_step.c:140-142`): column `3`, count
    `12` (previously column `12`, outside the seven-word array, count `3`).
  - `OVL_0068_0989` `'L'` (`trigger_search_action`, vs
    `dab5bba9:src/game/map/dispatch_exploration_map_keys.c:74-86`): column `2`,
    count `1` (previously column `1`, count `2`).
- `OVL_006F_22D5` (`prompt_area_transition`, vs
  `dab5bba9:src/game/encounters/prompt_area_transition.c:19-76,112-138` and
  `docs/re/U6F_22D5_TRANSITION_PROMPT.md`): copy at most 40 bytes into a local
  `char[41]` before `probe_file_exists` (non-null domain preserved); format the
  leading decimal digit of `game->resource_file` (`0..255`) into a `char[41]`
  prompt buffer (menu args and early-return unchanged); perform modulo-256 byte
  subtraction for `party->x`/`party->y` followed by portable unsigned checks
  (`>= 128` to `15`, `else > 15` to `0`). Shared `wrap_map_edge` is unchanged.

### Paired scripted bench summary (per mode, `O0` and `O2`)

Counts are identical at `O0` and `O2` per mode and are not pooled. Seals:
baseline `mr2` `FINAL.sha256`
`f94372e7b68df14895f8219514c56c25c0f679928a1207de58eb17e89da3e274`;
calendar-only `repair-movement-5d548a29/SHA256SUMS`
`47b0e285e0e4a0c4f40fdaa271bfa3cf3e9a74ab60966d9ba7d54b576f783c90`;
combined `repair-movement-ea399c3b/REPORT.md`
`d3e69fe085796386098f1ad7812b9af5a5a127073709e36e99ac5345f91b1bf2` and
`repair-movement-ea399c3b/SHA256SUMS`
`d647247053089095f8607bdfeb7b27255745bb9185ec220e311547825611a307`;
independent static review `review-movement-c-ea399c3b/REPORT.md`
`8ee6921eda9ba28dad3334f83e6e799df652ab7c53e596b3aa9f7eddc0297af6`.

| ID | Cases | `mr2` (`6c613e59`) | Calendar-only (`5d548a29`) | Combined (`ea399c3b`) |
| --- | ---: | ---: | ---: | ---: |
| `OVL_0025_19DB` | 1024 | 1024 | 1024 | 1024 |
| `OVL_0068_068D` | 3888 | 3888 | 3888 | 3888 |
| `OVL_0068_073B` | 1024 | 512 | 1024 | 1024 |
| `OVL_0068_0818` | 6912 | 872 | 6912 | 6912 |
| `OVL_0068_0989` | 384 | 312 | 330 | 330 |
| `OVL_0068_0D6D` | 2112 | 1555 | 2064 | 2064 |
| `OVL_006F_22D5` | 1320 | 477 | 477 | 1320 |
| Total | 16664 | 8640 | 15719 | 16562 |

All 843 prior `OVL_006F_22D5` failures became equal (`440` probe-first, `401`
choices-first, `2` state-first), while the 477 prior matches and all six other
IDs' raw hashes, per-seed hashes, outcomes, offsets, and failures remained
unchanged from the calendar-only predecessor.

Supplemental `cal2` (actual typed `rest.c` vs readable `007D:03D5`/`02F2`,
not additive case credit): `7785` paired calls (`3876` carrying into the next
word), `8854` neither, and `25` reference-only clock calls (`12` column `1`,
`13` column `2`, postcondition mask `261`) within the `0D6D` decision
differences.

### Remaining differences and limits

- `102` differences remain per mode, with no exceptions granted:
  - `OVL_0068_0989`: `54` mode-0 stack-residue result differences (first seed
    `135`: preseeded inactive key `71` vs initialized `0`).
  - `OVL_0068_0D6D`: `48` injected decision-field differences (first seed
    `260`, offset `69`; includes the `25` reference-only clock calls above).
- Separate `src/game/encounters/effects.c` (`OVL_001C_2AC1`) clock repair is
  not included here.
- These results do not claim whole-file parity, true effect-countdown
  mutations, full runtime bridge equivalence, filesystem/save/quit execution,
  or end-to-end gameplay equivalence.

## Platform startup follow-up: assets, code-word prompt, gate flag, and bitmap lifetime

All earlier frozen and historical evidence above is preserved verbatim,
including the prior `RES_0000_00F6` **0/24** failure on its old closure (first
differing event #7 zero-based: symbol loads `(4,202),(0,203)` vs. palette
updates `(202,4),(203,0)`; 12 reversed picture pairs; 12 title paths calling
extra credits instead of the code-word prompt). Earlier unpublished candidates
(`a5a0c2be` and manifest `bf9fe945`) remain superseded history: the former left
`gate_title_screen_palette` reading `title_gate_enabled`, and the latter made a
local bitmap leak reachable on the normal non-`F` path.

### Final source changes over `1fad0056ff03bc22c38ac1ba618467af365a5230`

Reference: `dab5bba905ccd3109101f89109940c80b8040d99`. Candidate manifest
`64bd280ab54ddf1230cb087f2bb83250f7bdd38e5aea1760fd526e19f8f4f1f5` (6
insertions, 5 deletions across the two C files; base startup/runtime bytes
unchanged from `6db1d65b` and `bf871d01`):

- `src/game/platform/startup.c` (`+5/-4`; SHA-256
  `d3642b5c493995e48f7df945217667cebb0e48165522d81a19e79cc0079805c2` to
  `b097c519e410708382b6873f443e8282034965e08536d44743f7b545cc6d41df`, blob
  `54291993874ed90afe229041891768915e636745`):
  - Lines 389-390: replace two `update_palette_register` calls with
    `load_symbol_set(4, 202)` and `load_symbol_set(0, 203)`, matching
    `initialize_startup_windows_and_assets.c:274-280` and `OVL_040C_003B`
    (`BP+6` slot, `BP+8` disk).
  - Line 399: swap `load_picture_pair` loop arguments to
    `((uint8_t)(i + STARTUP_PICTURE_FIRST_SLOT), i)` (slots `13..24`, base IDs
    `0..11`; final symmetric pair `25, 25` unchanged), matching
    `initialize_startup_windows_and_assets.c:304-310` and `OVL_03CE_01C8`
    (`BP+6` slot, `BP+8` base ID).
  - Line 429: read `fast_mode_flag == 0` instead of `title_gate_enabled == 0`
    so the consumer reads the same byte written by `initialize_startup_config`
    at line 339, matching `DS:49D1`
    (`initialize_startup_configuration_and_display_state.c:345-351`,
    `gate_title_screen_palette.c:170-172`). Unused `title_gate_enabled` stays
    untouched to avoid broadening fixture contracts.
  - Line 432: add `release_bitmap_object(&title_bitmap);` after restoring and
    terminating `archive_base_path` and before returning on the non-`F` path.
    Both `release_bitmap_object` (`game/src/device_tables.c:731-738`) and
    `release_bitmap` (`src/game/display/bitmap.c:63-80`) are null-safe and
    clear the owning field.
- `src/game/platform/runtime.c` (`+1/-1`; SHA-256
  `772e93e2009b981e86d363c3b633177d31f13be14d22ff568888db89319d3c3e` to
  `728e7f19ac1281f6a6180be7e0f8e02d9860f99541d664640948e42e0e58887f`, blob
  `e2e1b1785e7934dcc253de10c0885e9078ba9d30`):
  - Line 46: replace the extra `draw_title_credits()` call with
    `prompt_startup_code_word()` after `gate_title_screen_palette()`, matching
    `enter_main_program.c:39-44` and preserving title gating, call order, error
    handling, and both `&current_game` arguments (`dispatch_main_party_menu`,
    `run_gameplay_loop`).

### Bounded evidence summary (`O0` and `O2`)

- **Focused native bitmap lifetime regression** (held negative control seal
  `05c91de19e72ab7bff2cc45fd3e3414f6e2245a8ed510ace3b2aa010816e794e`, successor
  seal `0dcc385bb9343cc557ef66626618a4b4bbc35eb219ca4d1b64650092aea2f5b2`):
  forwards real `device_tables.c`, `device_runtime.c`, and `bitmap.c`
  allocation, replacement, and release code with synthetic archive bytes and a
  synthetic display sink. Per mode: **16 ordered scenarios** match the sealed
  reference trace SHA-256
  `d05b4c26a973cd39cacaf79e226388791743fe8b0e14ec900c66528007cd5ed3` after
  removing only `LIFETIME ` records, plus **4 separate empty-archive
  controls** (**20 ownership checks per mode**; ordered and ownership summaries
  are not additive). Held recorded `14/20` balanced with **6 confirmed non-`F`
  slot-1 leaks** before teardown per mode; successor recorded **20/20
  balanced**, zero live owners, zero teardown frees, and heap restored to
  baseline in every case (6 non-`F` explicit frees, 6 `F` replacement frees
  before slot-2 fetch plus explicit slot-2 releases, 4 skip cases with no title
  allocations or frees, and 4 empty controls with no nonexistent frees).
  Combined logs match across `O0`/`O2` (`cc420cf9...` held, `9cbaf7ff...`
  successor).
- **Historical returning floor with cleanup-token guard** (seal
  `57a3201be41a39a91ec2b90b3d4766371f61ea1d5d67c141b3f091e77a77673f`):
  **25/25 selectors** and **1063/1063 returning comparisons** per mode across
  `platform/runtime.c` (`6/192`, incl. `RES_0000_00F6` `24/24`),
  `platform/startup.c` (`5/120`, incl. assets `24/24` and direct codeword
  `24/24`), linked `platform/files.c` (`8/463`), and linked `platform/video.c`
  (`6/288`). The cleanup-token guard checks synthetic object identity, path
  restoration, and call ordering on the returning disabled path only (`24`
  direct, `12` composed cleanup, `12` composed skip-zero per mode); it is
  **not** a native allocator and is not native ownership evidence.

### Limits and boundaries

- External boundaries (file I/O, archive bytes, seeded header, display sink,
  video, keys, clock, prompt editor, menu, and loop) remain scripted; the
  script buffer is embedded rather than allocated, and the historical floor
  exercises only the returning disabled title branch.
- Not claimed: `048F` execution, real asset decode/media rendering, prompt
  answer validation, host clock/keyboard timing or rollover, file-miss retry or
  text-load failure recovery, allocator-failure or nonreturning-exit behavior,
  game disk writes, live gameplay, whole-file or broad parity, exhaustive
  coverage, strict credit, or callable-denominator changes.
- Separate exact-head commit and PR review gates remain required. No checker
  registration, CI change, header edit, or other source change is included.

## Display strings follow-up: forward-scan loop termination

All earlier frozen and historical evidence above is preserved verbatim. This
change updates `src/game/display/strings.c` only (SHA-256
`65340ad1526d9b6149eb37778caefcaa822d859f3b568faf98d69a5363d2feb4` to
`e21cdcb3aa0e1e51d208c2c4b718e89c90583eb32e952f152042ab898ad259ee`, blob
`bbd7cd4ae784768faa5cec65b7993264b8706753`; candidate manifest
`942063c943e894f8c938d18419710072b0a0272ec32d59e65be495d3a8cda019`) against
`fae9c2da4765d0cf64908e76c8762ee4d02677cb` and readable reference
`dab5bba905ccd3109101f89109940c80b8040d99`.

### Static loop fix (`RES_0802_0356` and `RES_0802_0425`)

- `remove_matching_slices` retains `uint8_t scan_end = (uint8_t)((src_len - pat_len) + 1u);`,
  matching the original unsigned byte subtraction and modulo-256 wrap.
- Previously, `for (uint8_t pos = 1; pos <= scan_end; pos++)` could not
  terminate when `scan_end == 255` (for example lengths `1/3` and `255/1`, or
  `254/0` when `pat_len == 0`).
- The updated loop guards entry with `if (scan_end >= 1)` (explicit zero skip)
  and breaks on `if (pos == scan_end)` before `pos++` (inclusive `1..255` with
  no wrap at `255`), matching
  `src/game/display/remove_matching_text_slices_with_forward_scan.c:75-109`
  (lines 100-108). This closes both former wraparound holds for
  `RES_0802_0356` and its caller `RES_0802_0425` (`clean_and_uppercase_name`)
  **statically only** (review manifest
  `05e5f4ba75e46dde899882f21f21a72e18dc7e06d5afdd8111d6bce68a601adf`).

### Regression summary (`O0` and `O2`, seal `e5902cca55fc13272507ec64f96590361b6c2cadc366728fbbe44dff7aa72915`)

Five ledger IDs mapping to three native functions (three `format_decimal`
variants: `RES_00BA_1037` unsigned 8-bit, `RES_00BA_1073` unsigned 16-bit,
`RES_00BA_10AD` signed 32-bit; plus `RES_0802_0356` `remove_matching_slices`
and `RES_0802_0425` `clean_and_uppercase_name`) each matched **168/168** per
mode (**840/840 per mode** total) against
`dab5bba905ccd3109101f89109940c80b8040d99`.

### Limits

- `RES_0802_0356` repeats six short texts (1-11 bytes) with a single-character
  pattern; `RES_0802_0425` uses synthetic ten-byte single-character filters.
- **Neither `scan_end == 0` nor `scan_end == 255` was exercised dynamically**;
  zero-skip and `255` termination are established statically only.
- No DOS parity, integrated `save.c` route parity, embedded-NUL or non-C-locale
  parity, full-input parity, strict credit, or callable-denominator change is
  claimed. Prior hold/stop records are preserved separately.
