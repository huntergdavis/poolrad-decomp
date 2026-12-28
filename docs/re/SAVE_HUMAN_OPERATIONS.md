# Inactive SAVE area: archived comparison evidence

[`save.c`](../../src/game/save/save.c) and its two interface headers are staged under the [file plan](../model/files.csv). The existing providers and build entries are unchanged. The staged source is not linked into production and earns no new recovery credit.

## Candidate and reference

The archived `save-read-ec6f2fb4` receipt (manifest SHA-256 `6ae169cd431e480a2932a5c8ef370b5146c959d5edc6bda3681e3cad7714f4ea`) pins the exact staged candidate (`save.c` SHA-256 `be876713717fa197aad1a814e7c7f93bd7b07856e31aa849ac1ea1d585acd363`) and its interface headers. All 37 manifest entries were checked. The two optimization modes record identical dependency hashes. The reference compiled the seven existing model providers at `dab5bba905ccd3109101f89109940c80b8040d99`; each provider source was confirmed byte-identical to its counterpart at staging base `151d831a5d6b7b7f9712bae5e04bbbf1812dcc51`. This is a comparison with the pinned C providers, not a direct DOS replay.

| Original ID | Candidate entry point | Reference source under `src/game/save/` | Exact cases in each mode | Ledger |
| --- | --- | --- | ---: | --- |
| `OVL_006F_0010` | `read_roster_names_and_mark_party` | `read_roster_names_and_mark_party.c` | 16/16 | sure |
| `OVL_006F_01B8` | `write_roster_text_file` | `write_roster_text_file.c` | 16/16 | sure |
| `OVL_006F_02AE` | `check_save_directory` | `check_save_directory_and_prompt_until_accepted_status.c` | 16/16 | sure |
| `OVL_006F_069E` | `write_character_files` | `write_character_files.c` | 16/16 | sure |
| `OVL_006F_0AEC` | `load_character_items_and_effects` | `load_character_items_and_effects.c` | 16/16 | sure |
| `OVL_006F_1602` | `restore_selected_saved_game` | `restore_selected_saved_game.c` | 16/16 | unsure |
| `OVL_006F_1D58` | `save_game_to_selected_slot` | `save_game_to_selected_slot.c` | 18/18 | unsure |
| **Total** | | | **114/114** | **7 IDs** |

The O0 (instrumented) and O2 runs each recorded exact results on all listed cases. O0 took 115 of 146 reported wrapper branch edges (78.77%). The recorded restore/save-again fixture uses six party members with item and effect data, comparing 19 files (15,279 bytes) and 588 events per side. The disk is scripted by path, allocation locations are fixed, and the stack starts fresh. The receipt pins four generated bench headers and two bench-local inputs whose bytes were not independently rechecked during staging. No new bench run was performed.

## Limits and interfaces

- `OVL_006F_1602` and `OVL_006F_1D58` remain unsure: the meaning of `post_load_selector` and some packed fields in window buffers 0 and 1 is unresolved. The archived result supplies the rerun requested by the static area read for these exact bytes; it does not resolve those findings or the existing opaque service interfaces.
- All 32 distinct text IDs referenced by the candidate (43 lookup calls) have matching enum values in the archived and staging headers. No shared text-role change is needed for this staging. The receipt's text lookup provider is a bench dependency, not a production linkage result.
- This evidence does not establish physical-disk behavior, exhaustive coverage, live-game or DOS parity, or production activation. The aperture census classifies the staged body as flat; aperture behavior was not observed in these comparisons.
