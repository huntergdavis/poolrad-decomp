# r14 KEEP: PARTY and Encounters sources

This stages the PARTY and Encounters C sources from the frozen r14 KEEP
integration. The freeze manifest SHA-256 is
`732400f5a6fb424974a5e7bdb78a800801aab703984a958e4f00ae2dc05d3d31`.
The 21 planned files map to 147 identities and 145 functions: PARTY has
77 identities and 75 functions; Encounters has 70 identities and 70
functions. Three support translation units are included but are not counted
as additional identities. This change does not add a checker, change any
credit, register a production route, or bring in headers or game payloads.

## Source hashes

Paths are relative to `src/game/`. The staged source files match the
frozen manifest and the file hashes in the KEEP inventory for all mapped
identities.

| File | SHA-256 |
| --- | --- |
| `encounters/display.c` | `ed4dd5802ade5fbbda0d0010c56448a1041cb06c94d48531a8aed4fec34ee0f2` |
| `encounters/effects.c` | `9788ba5d57b238544359c84a8a3e5e278b868589a899c4287791ed6a61d4843f` |
| `encounters/encounter.c` | `119a0d92d4f4dc18295263a08520ef2d57dd50ca929aa37a5da5ece7a4993a4e` |
| `encounters/flow.c` | `ebb3bf3d78dc8f2dae27190fcfbfa3c0a8f4d1a565f121be2d366368be3fee3c` |
| `encounters/monsters.c` | `f1cfe2d3a32d8950acd3a89112fbc920025e5cc6528ff649168c52f29bef48d5` |
| `encounters/party.c` | `58d6bc5c9e18d9dc9aa52434708954b0004e4e15f97c323dd62af54a1dfe10b1` |
| `encounters/prompts.c` | `e4f35eeeb11c62c5951ff3f408659ad44f555fb7452bf743be5961bdb7db7a84` |
| `encounters/script.c` | `58d7a46ff509ae8221b5aebe68ef75760e7cb25056289be41242c06790e30531` |
| `encounters/state.c` (support) | `ba76e92f8622b8435cd1797665dc31aa5daa37239ea2907931d709395a25d564` |
| `encounters/values.c` | `9bfd9e5d497f93c331f1fd572513fe6d5cf6e62a49cf4509730e9dfe1e92cd6a` |
| `encounters/variables.c` | `d72d4f3145412eba0684dcbdba4b93c17cc4d69d15883b232f2cbb88b36b1ee3` |
| `encounters/word_slots.c` (support) | `5cc2e620390bea1d2f43e56e0307c4fd9e6962b9ea8f2fd8511ea4a42c2b9d93` |
| `party/camp.c` | `dd8fc431b32c955cd77dfdc41bc7fa219ac7dc8bc279eebff02b1c97fbd92b57` |
| `party/character.c` | `3f18d4badd2ca25b231a71a7694a61ccbfda5b471a601c0d9312e0257cc7314f` |
| `party/checks.c` | `3d71424a0931d1e9ca1ffc1eac9945abda8a0911564398879b8a36a6081c68bb` |
| `party/creation_state.c` (support) | `0f54228bf982adccf6ae07b20fb4939636c2e616292da2af7c8895a730842065` |
| `party/equipment.c` | `ec9b798c34375dcecccaca5a4effaa50fc0daa273573435500fa37a3ee4acea5` |
| `party/inventory.c` | `4721d011db7ea171abeccba131333d49a4a3e28dd966d70965b81691ad2dd2a9` |
| `party/load.c` | `cba67e25cae167d7d8c9a8f8a9b956e0124420a47054d8a4d3a01a254ae793b0` |
| `party/loot.c` | `698c40444ac5de56325756216a4dbc87c9dff1da8cb66c947eb7c3951f3da239` |
| `party/order.c` | `fd53559cfde83e4bbe6d02dd2816b3eb8f905d29c607e27929b4fd22c9e6128c` |
| `party/rest.c` | `8528a88ee340caa80b3a0e144b67234fc06774bf0ef713f29e90564e3a16da17` |
| `party/roster.c` | `b9933d9541e3af5c21d4ca851bff9a0a3ef93c32d47c3b0b5e630a826507a9d5` |
| `party/stats.c` | `02459477abd4c5d0c17736d8c87fba9b97c2bc0331df299a6141712ab4b21c3f` |

## Build proof

In a disposable export of the frozen integration sources and headers, use
its existing integration Makefile (`make OPT=0 all`), configure the existing
CMake project with SDL2 enabled and SDL3 disabled, then build only
`poolrad_r1`. The proof used SDL2 2.32.10. It rebuilt all 24 candidate
objects. Each was present once in the rebuilt archive and selected by the
final link. The archive matches the frozen archive byte-for-byte, and the
executable matches the binary selected by the frozen play launcher and its
frozen build artifact byte-for-byte.

| Artifact | SHA-256 |
| --- | --- |
| `libpoolrad.a` | `a55a63bebc5c6e37aa5250dd47edf8b07442db08aa002868a866c792f33f9af7` |
| linked `poolrad_r1` | `3b710df28814a1c72a9a9d25f207d66c7f614c593a88daa5851055875d7f088b` |

The existing proof was checked after the header synchronization on
`57ac7a5ffdaf650600a7d2d7ce188f07e13a7410`, not rebuilt. The link command
names 14 directly linked objects, each with one compiler dependency file;
the separate `link.d` is linker metadata. The archive has 122 members;
the link map selects 121, including all 24 in this change. All 166 sealed
project inputs in the dependency closure match the freeze, including 27
headers. The 98 mapped inputs available on this tree are byte-identical.
The other 47 frozen integration inputs belong to Combat and Spells and are
not in this tree; the launcher and build inputs stay in the frozen export.
This reuses the frozen link proof only. It does not establish an independent
main-tree link, loader behavior, or a fresh execution.

## Comparison limits and follow-up

The 147 historical area-receipt source hashes do not match these bytes.
The two later KEEP passes compare the exact staged implementation hashes
with the readable C reference at `dab5bba905ccd3109101f89109940c80b8040d99`.
The per-ID results and raw comparison records were checked against both
sealed manifests at `-O0` and `-O2`. The match sets do not overlap.

| Sealed pass | PARTY IDs / equal observations | Encounters IDs / equal observations | Total IDs / equal observations |
| --- | ---: | ---: | ---: |
| KEEP29 (`957bb319`) | 7 / 992 | 25 / 5,120 | 32 / 6,112 |
| KEEP29b (`2f690b6e`) | 20 / 1,920 | 7 / 1,216 | 27 / 3,136 |
| Combined, per mode | 27 / 2,912 | 32 / 6,336 | 59 / 9,248 |

These are equal observations at exercised scripted boundaries only, not
whole-function parity. Of the 147 planned identities, 88 are outside
these match sets: 84 not run and four prior scoped exclusions. KEEP29b
also excluded the 32 earlier matches rather than counting them twice.
The four prior PARTY scopes are `OVL_006A_1C59` direct, `OVL_006C_056C`
accepted and cancellation routes with the lifetime difference,
`OVL_006C_33E7` nested, and `OVL_006C_382D` nested with bounded CR. Those
scopes are not added to the table.

On cancellation, the candidate retains safe menu and character cleanup;
the raw DOS lifetime trace remains different. Neither that boundary nor
scripted allocations cover allocator longevity. The 38 Encounters IDs
outside the match sets include operations whose picture, VM, prompt, record
or provider contracts were not established by the fixtures. The uninitialized
slot probe was not extended. Scripted callbacks do not prove real rendering,
persisted data, or end-to-end encounter execution. No bench was rerun and no
new credit is claimed. Public follow-ups:
[#2519](https://github.com/huntergdavis/poolrad-decomp/issues/2519) and
[#2521](https://github.com/huntergdavis/poolrad-decomp/issues/2521).

## Required census updates

The aperture update adds the new sources and qualifies colliding names.
The 158 existing aperture pairs are unchanged. Two new flag groups are
author-classified as non-CPU writes: `character.c:111` sets the creation
title node's UI byte to one, and `encounters/prompts.c:82` zeros each
vertical menu option's UI byte before the picker. Both write the
`uint8_t` member declared in `common/types.h:149`, not an x86 FLAGS
register. The inherited Display `camp.c` row changes its file key only;
its judgment is unchanged. Independent review is pending.

## Party menu set-membership polarity repair

At base `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`, the three party menu
handlers below had inverted `party_set_contains` predicates relative to the
DOS set-test service `0AF8:0DC0` and the readable C reference at
`dab5bba905ccd3109101f89109940c80b8040d99`. Service `0AF8:0DC0` executes
`cmp8(set[key >> 3] & (1 << (key & 7)), 0)`, so `ZF = 1` (`flag_z(c)`) means
not a member and `ZF = 0` (`!flag_z(c)`) means member (matching the legacy
inverse helper `char_in_set`, which returned `!bit`). By contrast,
`party_set_contains` (`src/game/common/runtime.h:623-626`) returns positive
membership (`(set[key >> 3] & (1u << (key & 7))) != 0`).

Three single-character `!` corrections restore matching decisions:

| Overlay ID | Main site | Readable reference | Service condition | Corrected C predicate |
| --- | --- | --- | --- | --- |
| `OVL_006A_1780` | `src/game/party/order.c:142` | `src/game/party/run_party_order_menu_and_dispatch_moves.c:50,86-87` | return early on `flag_z(c)` (non-member) | `if (!party_set_contains(key, msg_order_ignore_keys))` (`+!`) |
| `OVL_0077_0AB3` | `src/game/party/character.c:1111` | `src/game/party/dispatch_character_view_menu.c:201-204` | redraw via `near 004A` on `!flag_z(c)` (member) | `if (!*done && party_set_contains(key, msg_view_redraw_keys))` (`-!`, retaining `!*done`) |
| `OVL_006C_0161` | `src/game/party/roster.c:228` | `src/game/party/dispatch_main_party_menu.c:256-260` | clear `DS_557D` on `flag_z(c)` (non-member) | `if (!party_set_contains(key, msg_main_menu_keep_dirty_keys))` (`+!`) |

Re-check counts are per optimization mode (`-O0` and `-O2`, identical per ID)
against base `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad` and readable
`dab5bba905ccd3109101f89109940c80b8040d99` (baseline seal `90c977da`, repair
re-bench manifest `2a325916`, dependency-closure manifest `ae6d4906`):

- Repair re-bench (22 IDs): `1808` → `2008 / 2008` equal cases per mode
  - `src/game/party/order.c` (6 IDs): `480` → `576 / 576` (`OVL_006A_1780`: `0` → `96 / 96`)
  - `src/game/party/character.c` (7 IDs): `560` → `656 / 656` (`OVL_0077_0AB3`: `0` → `96 / 96`)
  - `src/game/party/roster.c` (9 IDs): `768` → `776 / 776` (`OVL_006C_0161`: `0` → `8 / 8`)
  - All 19 previously passing IDs (`1808` cases per mode) retained identical
    stdout hashes and outcome records apart from the candidate source pin.
- Dependency-closure re-bench (`ae6d4906`): 35 non-overlapping IDs (`3396 / 3396`
  per mode) unchanged byte-for-byte vs baseline (checks `8/768`, stats `8/768`,
  equipment `5/516`, loot `6/576`, inventory `8/768`), plus a 6-ID order repeat
  (`576 / 576` per mode; not additive with the 22-ID repair re-bench).

All bench receipts above ran on `39d9f5f29cc40a4f8cba361d2b29c7a4ed4e17ad`, not
as a new run on `5b3afc6a7103dddaebfafdcdd19f3aef46026d6c`. Between those two
commits only `docs/re/R14_PLATFORM_DISPLAY.md`, `src/game/display/party.c`, and
`src/game/display/tiles.c` changed; every party source and header recorded in
the bench dependency tables is byte-identical on
`5b3afc6a7103dddaebfafdcdd19f3aef46026d6c`.

The documented `OVL_006C_056C` cancellation lifetime exception remains `HOLD`.
These counts cover the exercised scripted boundaries only and do not claim
whole-file parity or end-to-end gameplay equivalence.
