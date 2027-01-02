# The flags behind the battle outcome screen: `DS:443A`, `443B`, `84D4`, `84DA`

This note supports four corrections in [battle.c](../../src/game/display/battle.c),
`display_battle_outcome`. It compares native C with the repository's recovered forms of
the original. **No original instruction ran for it, and no gameplay was observed.** It
claims no credit, count or original-byte parity.

## What was wrong

The screen tested four variables that start at 0; no code that sets them was found in
native. With them at 0 it shows the plain line and the plain amount, whatever had
happened. An interrupted defeat can skip the screen altogether.

| Original byte | Screen read before | Screen reads now | Set by |
| --- | --- | --- | --- |
| `443B` | `battle_fled_flag` | `party_fled_flag` | `0020:04C9`, native `process_post_combat_party_state` |
| `84DA` | `battle_special_cleared_flag` | `post_combat_awards_due` | `0020:04C9`, the same |
| `84D4` | `battle_special_flag` | `current_vm.force_combat_flag` | set by `0025:1A6F`, native `prepare_party_flags_and_clone`; cleared by `001C:179B`, native `ecl_enter_combat`, and at startup by `0036:040B` |
| `443A` | `battle_won_flag` | `loot_found_flag` | `0020:0000` and `0020:1527`, native `economy/treasure.c` |

Flight and "special, pending" also set the amount to 0. That now happens in native too.

## Same lifetime

Each byte is one byte wide and holds 0 or 1. `443A`, `443B` and `84DA` are written anew
in every pass through `0020:1527` before it opens the screen, which is the only way to
it; no earlier value can reach the screen. `84D4` is 0 after startup, and loading a game
does not touch it; native starts `current_vm` at 0 and does not touch the flag on loading.
For `84D4` this holds for a cold start; a second start inside one process was not looked
at. The writers listed are the direct ones, startup included; other readers exist too.

## Tests

The evidence here is an independent reviewer's program: native and both recovered forms,
each with one memory of its own, the same made-up inputs. Real on all sides: the script
request, entering combat, the post-combat state and the screen. The battle itself, awards
and text output are stand-ins with the real declarations.

| Runs | Triples of native and both forms | Result after the correction |
| --- | ---: | --- |
| The screen directly, 16 settings of the four bytes with four amounts | 64 | all equal |
| Through the whole entry, the screen nested in it | 14 | all equal |

With address and undefined behaviour sanitizers. Compared: the line, the amount and its
label in order, and the four bytes. The author's own larger runs are not used here, because
that program declared some routines it never called with a wrong type.

## Limits

- An entry without a fight was not run.
- **`443A` is unresolved as a pair.** Its real writer is in `economy/treasure.c`, which is
  frozen and was not run. A stand-in with the same variable set it in the test.
- The wording of the texts was not opened; they were compared by number.
- The four old variables are unused now. They stay, because a shared header declares them.
