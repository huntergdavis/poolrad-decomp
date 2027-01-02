# Startup: title wait, wall pair, start position, drive letters and the memory message

This note supports five corrections in [startup.c](../../src/game/platform/startup.c). It
compares native C with the repository's recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit, count or
original-byte parity. None of the three routines was compared as a whole.

| Routine | Native | Corrected |
| --- | --- | --- |
| `OVL_0017_0627` | `gate_title_screen_palette` | The wait at the first title picture |
| `OVL_0036_002D` | `initialize_startup_windows_and_assets` | The first wall pair, and where a new party stands |
| `RES_042B_00A4` | `initialize_startup_config` | The drive letters in disk prompts, and the message about too little memory |

## The first title picture

`0017:0627` shows a picture and calls `0017:0000` with 5: wait nominally five seconds or
until a key is pressed. Native called a placeholder that only presented the picture. It now
calls `wait_for_key_or_timeout(5)`.

The waits only peek at the keyboard. On the normal path, a single queued ordinary key ends any
remaining title and credits waits and is still there for the code-word editor.

**Without a key a wait can be far too long, as in both forms.** The clock value falls back
five times an hour, at minutes 11, 22, 33, 44 and 55, and at midnight. On a simulated clock
a wait of five seconds begun at ten minutes and 58 seconds past the hour lasted 660.36
seconds. Begun at 23:54:58 it does not end at all without a key. Any key ends it. A wait can
also be **too short**, because the value jumps forward at most full hours: begun at 14:59:58, the
five seconds end after two, in both forms and in native.

## The first wall pair

Startup sets `DS:6AB2` to 0 and `DS:6AB4` to 1: wall set 0 in slot 1, which is
`loaded_wall_pairs[1]`. Native wrote the values to two variables nothing reads.

Saving writes pairs 1–3. If `unknown_a < 2`, loading calls `load_wall_set` for each nonnegative
set ID. Before any pair change, a fresh main-menu save used to record (0, 0) for pair 1; it now
records (0, 1). Slot 0 is ignored.

## Where a new party stands

Startup clears `DS:6AAD` to `DS:6AB1`, then sets the first three to 15, 1 and 6. They are
the party's x, y, facing, the wall ahead, and the map cell. Facing counts eighths of a turn,
so 6 is **west**. On a fresh start native wrote the defaults to unused variables, leaving the live
party at 0, 0, north. Startup now sets `current_game.party` itself.

| Who writes the position | Recovered | Native |
| --- | --- | --- |
| Startup, once per run | `0036:002D` | `initialize_startup_windows_and_assets` |
| A script stores it | `0025:0C77` | `store_classified_ecl_value` |
| Loading a game | `006F:1602` | `restore_selected_saved_game` |
| Steps and turns | `0068:073B`, `0068:0989` | `movement.c` |
| A script moves the party one step | `0025:19DB` | `movement.c`, called from `script.c` |
| Up at the edge of the map | `0068:068D` | `movement.c` |
| Nonextended S at the missing-area prompt: step back, attempt to save, then quit | `006F:22D5` | `movement.c` |

A fresh main-menu save can record the position before any script runs. On Begin, the opening
script runs before the usual first map view and can read or change the position. If it replaces
the whole position before any dependent read or save, the start values make no visible
difference. We did not inspect the scripts.

## The drive letters

Setup reads the game and save paths into length-prefixed strings at `DS:547C` and `DS:537A`. The
listed prompts use the next byte, at `DS:547D` or `DS:537B`. For nonempty text paths, native now
copies the first character as-is instead of always using C. Filename construction and host lookup
are unchanged. `initialize_startup_config` sets both letters.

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

## The message about too little memory

On the low-memory path the recovered setup restores the video mode, writes the prefix, asks
`0AA2:01F2` for the buffer size **again** and passes 100352 minus that answer to the signed
decimal writer, then writes the suffix. Native asked once and printed its first number, unsigned.
It now asks again after restoring the mode, then writes the whole line at once, with a signed
number. The number differs only if the size changes between the two questions, and nothing in
native changes it there.

## Tests

Address and undefined behaviour sanitizers were on in all of them.

- **Title, clock and wall pair.** An independent reviewer's program ran native and both
  recovered forms on the same made-up inputs, with a simulated clock and keyboard: 12 cases
  each of the short title, the long title and the credits, three jumps of the clock, and one
  start with marked wall pairs. Keys wait from the start, arrive during each stage, exactly
  at an end, after it, or never. On the merged sources all 40 native rows at `-O0`, `-O1` and
  `-O2` matched both recovered forms built at `-O1` and `-O2`. Four seconds and no wait changed
  the traces; writing slot 0 tripped the sentinel assertion.
- **Start position.** In the earlier position tests, both recovered startup forms agreed. At
  `-O0` and `-O2`, the five-byte block, script reads, native saved bytes and restored position
  differed in all three cases before the fix and none after. The script reader and writer used the
  readable recovered form. Native save and load used memory. A reviewer separately checked
  packing, unpacking and a second start.
- **Drive letters.** The earlier drive tests crossed nine game paths with nine save paths. Before,
  each of the first five prompts differed in 63 of 81 cases; after, in none, at `-O0` and `-O2`.
  The write error prompts were read, not run. A reviewer separately checked both letters on 81 path
  pairs and the native archive prompt.

## Limits

- Startup sets many more cells than these. Two are known to differ still, by reading:
  - `DS:6B29`, the first row a list shows, starts at 1 in the forms and at 0 in native. The
    visible effect needs a second witness before anything is changed.
  - `DS:49E2` starts at 1 in the forms. Native saves and restores `delay_calibration`
    (initially 1) for calibrated delays. The speed menus instead edit `game_speed_setting`
    (initially 5), also used for scene timing.
- Setup passes a far pointer to a copy of the text at 042B:0000 to the overlay manager at
  0AA2:0012. That callee has no recovered C body here. Native calls an empty stand-in with no
  argument; initialization and failure effects were not compared.
- The palette sequence of the long title was not run: the test used the display mode without it.
- With one picture, native also releases it. The forms do not. That difference is older.
- The recovered whole-game save and restore routines were inspected, not run. No disk save was
  written, no wall set loaded and no player setup file opened. Test text was synthetic.
- The tests ran one recovered form of the setup routine and of the archive opener.
- Loading preserves the stored position; a save from before this change that holds 0, 0, north is
  not migrated.
- `default_party_x`, `default_party_y`, `default_party_facing`, `startup_zero_e`,
  `startup_word_c` and `startup_word_d` are unused now. They stay, because a shared header
  declares them.
- The headless command line player schedules its idle quit on an input wait 20 simulated seconds
  after the last scripted event, or from time zero with no events. This can interrupt the long title.
