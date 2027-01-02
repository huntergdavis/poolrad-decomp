# Startup: title wait, wall pair, start position and drive letters

This note supports four corrections in [startup.c](../../src/game/platform/startup.c). It
compares native C with the repository's recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit, count or
original-byte parity. None of the three routines was compared as a whole.

| Routine | Native | Corrected |
| --- | --- | --- |
| `OVL_0017_0627` | `gate_title_screen_palette` | The wait at the first title picture |
| `OVL_0036_002D` | `initialize_startup_windows_and_assets` | The first wall pair, and where a new party stands |
| `RES_042B_00A4` | `initialize_startup_config` | The drive letters in disk prompts |

## The first title picture

`0017:0627` shows a picture and calls `0017:0000` with 5: wait nominally five seconds or
until a key is pressed. Native called a placeholder that only presented the picture. It now
calls `wait_for_key_or_timeout(5)`.

A key ends the wait but is **not taken** from the queue. So one early ordinary key ends
every later title wait and is the first key at the code word prompt, as in the forms.

**Without a key a wait can be far too long, as in both forms.** The clock value falls back
five times an hour, at minutes 11, 22, 33, 44 and 55, and at midnight. On a simulated clock
a wait of five seconds begun at ten minutes and 58 seconds past the hour lasted 660.36
seconds. Begun at 23:54:58 it does not end at all without a key. Any key ends it.

## The first wall pair

Startup sets `DS:6AB2` to 0 and `DS:6AB4` to 1: wall set 0 in slot 1, which is
`loaded_wall_pairs[1]`. Native wrote the values to two variables nothing reads.

Saving writes the pairs out, and loading asks for the wall sets they name if `unknown_a` is
below 2. It matters, for example, for a game saved from the main menu before anything has
changed the pair. `load_wall_set` ignores slot 0, which native saved; now it saves slot 1.

## Where a new party stands

Startup clears `DS:6AAD` to `DS:6AB1`, then sets the first three to 15, 1 and 6. They are
the party's x, y, facing, the wall ahead, and the map cell. Facing counts eighths of a turn,
so 6 is **west**. Native wrote these values to variables nothing read, and the party stood
at 0, 0, facing north. Startup now sets `current_game.party` itself.

| Who writes the position | Recovered | Native |
| --- | --- | --- |
| Startup, once per run | `0036:002D` | `initialize_startup_windows_and_assets` |
| A script stores it | `0025:0C77` | `store_classified_ecl_value` |
| Loading a game | `006F:1602` | `restore_selected_saved_game` |
| Steps and turns | `0068:073B`, `0068:0989` | `movement.c` |
| A script moves the party one step | `0025:19DB` | `movement.c`, called from `script.c` |
| Up at the edge of the map | `0068:068D` | `movement.c` |
| Choosing S when a script asks for another disk: one step back, then save and quit | `006F:22D5` | `movement.c` |

Saving from the main menu reads the position before any script runs. After that the opening
script is the first that can read or set it. Whether it always sets one **cannot be decided
without the scripts**. A player sees no difference if it overwrites the whole position
before anything reads or saves it.

## The drive letters

The setup file holds a path for the game's files, at `DS:547C`, and one for saved games, at
`DS:537A`. Each begins with a length byte. The prompts that name a drive print the byte after
it, so the drive letter **is the first character of the path**, used as it is. Nothing set
native's `active_drive_letter` and `save_drive_letter`, so every prompt said C.
`initialize_startup_config` now sets both.

| Prompt | Letter from | Recovered |
| --- | --- | --- |
| Startup data missing | Game path | `0036:002D` |
| Archive missing | Game path | `0802:05CD` |
| Character missing, game folder | Game path | `006F:0AEC` |
| Character missing, save folder | Save path | `006F:0AEC` |
| Save folder not reachable | Save path | `006F:02AE` |
| Error writing the roster, a character or a saved game | Save path | `006F:01B8`, `069E`, `1D58` |

After an empty line the letter's byte stays as it was, in both. Native's letter starts as C.
What the original's byte holds before the read is not known.

## Tests

Address and undefined behaviour sanitizers were on in all of them.

- **Title, clock and wall pair.** An independent reviewer's program ran native and both
  recovered forms on the same made-up inputs, with a simulated clock and keyboard: 12 cases
  each of the short title, the long title and the credits, three jumps of the clock, and one
  start with marked wall pairs. Keys wait from the start, arrive during each stage, exactly
  at an end, after it, or never. The author of this package ran that program again on the
  merged sources: all 40 cases are equal at `-O0`, `-O1` and `-O2`. A wait of four seconds,
  no wait, and the pair in slot 0 were each found.
- **Start position.** The author's program ran the real startup, script word reader and
  writer, save and load next to the recovered forms. Before the correction native differed in
  all 3 cases in the five cells, in what a script reads, in the saved bytes and after
  loading; after it in none, at `-O0` and `-O2`. A reviewer repeated the start, a save and
  load in memory and a second start with an own program.
- **Drive letters.** Nine first lines were combined with nine second lines. Before, each of
  the first five prompts differed in 63 of 81 cases; after, in none, at `-O0` and `-O2`. The
  write error prompts were read, not run.

## Limits

- Startup sets many more cells than these. Two are known to differ still, by reading:
  - `DS:6B29`, the first row a list shows, starts at 1 in the forms and at 0 in native. The
    visible effect needs a second witness before anything is changed.
  - `DS:49E2`, the game speed, is one cell in the forms and starts at 1. Native has two:
    `delay_calibration`, which starts at 1, sets the delays and is saved; and
    `game_speed_setting`, which starts at 5 and is what the speed menus show and change.
- The chime of the long title was not run: the test used the display mode without it.
- With one picture, native also releases it. The forms do not. That difference is older.
- The recovered save and load routines were read, not run. No save file was written, no wall
  set loaded, and no setup file of a player opened. The texts in the tests were made up.
- The tests ran one recovered form of the setup routine and of the archive opener.
- A game that native saved from the main menu before this change still holds 0, 0, north.
- `default_party_x`, `default_party_y`, `default_party_facing`, `startup_zero_e`,
  `startup_word_c` and `startup_word_d` are unused now. They stay, because a shared header
  declares them.
- The headless player ends by itself after 20 seconds without a key, so it may not reach the
  end of a long title.
