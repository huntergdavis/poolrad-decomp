# Battle screens: victory amounts and keys, item names, speed menu

This note supports seven corrections, in three functions of
[battle.c](../../src/game/display/battle.c). It compares native C with the repository's
recovered forms of the original. **No original instruction ran
for it, and no gameplay was observed.** It claims no credit, count or original-byte
parity, and review holds are unchanged. Independent reviewers ran
programs of their own; their figures stand here. `OVL_0020_0916` and `RES_00BA_0442` have
two live recovered forms, `OVL_002F_10F6` three, `src/recovered/overlay_u2f_speed_10f6_cpu.c`
among them.

| ID | Native before | All live recovered forms |
| --- | --- | --- |
| `OVL_0020_0916` `display_battle_outcome` | amounts printed unsigned; extended keys not allowed | signed, at most ten characters; extended keys allowed, so arrow keys and the digits 1 to 9 also leave the screen |
| `RES_00BA_0442` `format_item_display_line` | the word separator rules compared the first name part; a 40-character text was printed past its end | the rules compare the item type; at most 40 characters |
| `OVL_002F_10F6` `show_combat_speed_menu` | Enter not accepted | Enter accepted, because the second or third colour is not 0; the menu is then shown again |

## Tests

The latest independent reviewer's programs, native against every live recovered form, at
`-O0` and `-O2`, each also with address and undefined behaviour sanitizers:

| ID | Cases | Before | After |
| --- | ---: | --- | --- |
| `0020_0916`, with the real key routine | 204 | all 204 differ | 0 differ |
| `00BA_0442` | 372, two not run on the old code | 76 differ | 0 differ |
| `002F_10F6`, three forms, real key menu | 31 | all 31 differ | 0 differ |

The 204 are 192 settings of flags and amounts and 12 keys, arrows and digits among them.
The 372 vary the item type and the first name part independently, with stacks, and texts
of 39, 40 and more characters. The recovered forms agreed with each other in every case.

## Limits

- No way for play to reach a negative amount was found.
- That the second separator is the plural ending is assumed; name texts were made up.
- The old code was not run on a full 40-character text, it is undefined there.
- The keys that leave the speed menu rest on `U2F_SPEED_10F6_CPU.md`.

## The flags behind the battle outcome screen: `DS:443A`, `443B`, `84D4`, `84DA`

The screen tested four variables that start at 0; no code that sets them was found in
native. With them at 0 it shows, whenever it is opened, the plain line and the plain amount.
An interrupted defeat can skip the screen altogether.

| Original byte | Screen read before | Screen reads now | Set by |
| --- | --- | --- | --- |
| `443B` | `battle_fled_flag` | `party_fled_flag` | `0020:04C9`, native `process_post_combat_party_state` |
| `84DA` | `battle_special_cleared_flag` | `post_combat_awards_due` | `0020:04C9`, the same |
| `84D4` | `battle_special_flag` | `current_vm.force_combat_flag` | set by `0025:1A6F`, native `prepare_party_flags_and_clone`; cleared by `001C:179B`, native `ecl_enter_combat`, and at startup by `0036:040B` |
| `443A` | `battle_won_flag` | `loot_found_flag` | `0020:0000` and `0020:1527`, native `economy/treasure.c` |

Flight and "special, pending" also set the amount to 0. That now happens in native too.

### Same lifetime

Each byte is one byte wide and holds 0 or 1. `443A`, `443B` and `84DA` are written anew
in every pass through `0020:1527` before it opens the screen, which is the only way to
it; no earlier value can reach the screen. `84D4` is 0 after startup, and loading a game
does not touch it; native starts `current_vm` at 0 and does not touch the flag on loading.
For `84D4` this holds for a cold start; a second start inside one process was not looked
at. The writers listed are the direct ones, startup included; other readers exist too.

### Tests of the flags

The evidence here is an earlier independent reviewer's program, which compiled this very
`battle.c`: native, the readable and the `batch16a` forms, each with one memory of its own,
the same made-up inputs. The third live form of `0025:1A6F`,
`src/recovered/overlay_u25_entry18_1a6f.c`, was not part of it. Real on all sides: the script
request, entering combat, the post-combat state and the screen. The battle itself, awards
and text output are stand-ins with the real declarations.

| Runs | Triples of native and these two forms | Result after the correction |
| --- | ---: | --- |
| The screen directly, 16 settings of the four bytes with four amounts | 64 | all equal |
| Through the whole entry, the screen nested in it | 14 | all equal |

With address and undefined behaviour sanitizers. Compared: the line, the amount and its
label in order, and the four bytes: in the direct runs right after the screen; through the
whole entry before the screen, right after it, and once more after the entry has returned,
when `84D4` is cleared. The author's own larger runs are not used here, because
that program declared some routines it never called with a wrong type.

### Limits of the flags

- An entry without a fight was not run.
- **`443A` is unresolved as a pair.** Its real writer is in `economy/treasure.c`, which is
  frozen and was not run. A stand-in with the same variable set it in the test.
- The wording of the texts was not opened; they were compared by number.
- The four old variables are unused now. They stay, because a shared header declares
  them and `game/src/device_tables.c` defines them.
