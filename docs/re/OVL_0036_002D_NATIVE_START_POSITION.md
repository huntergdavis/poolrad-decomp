# `OVL_0036_002D`: where a new party stands

This note supports a correction in [startup.c](../../src/game/platform/startup.c). It
compares native C with the repository's two recovered forms of the original. **No
original instruction ran for it, and no gameplay was observed.** It claims no credit,
count or original-byte parity.

## The correction

Startup clears the five bytes `DS:6AAD` to `DS:6AB1`, then sets the first three to 15,
1 and 6. They are the party's x, y, facing, the wall ahead, and the map cell. Facing
counts eighths of a turn, so 6 is **west**.

Native wrote these values to `default_party_x`, `default_party_y`,
`default_party_facing` and `startup_zero_e`. Nothing read them, and the party stood at
0, 0, facing north. Startup now sets `current_game.party` itself. The four variables that
held these values before are unused now and stay, because a shared header declares them.

## Who writes the position

| When | Recovered | Native |
| --- | --- | --- |
| Startup, once per run | `0036:002D` | `initialize_startup_windows_and_assets` |
| A script stores it | `0025:0C77` | `store_classified_ecl_value` |
| Loading a game | `006F:1602` | `restore_selected_saved_game` |
| Steps and turns | `0068:073B`, `0068:0989` | `movement.c` |
| A script moves the party one step | `0025:19DB` | `movement.c`, called from `script.c` |
| Up at the edge of the map | `0068:068D` | `movement.c` |
| Choosing S when a script asks for another disk: one step back, then save and quit | `006F:22D5` | `movement.c` |

The main menu (`006C:0161`) does not write it. When a script returns to that menu, the
party stays where it is, in both.

## Who reads it before a script sets it

- **Saving from the main menu.** The five bytes go into the file, and loading puts them
  back. Native saved 0, 0, north.
- **The opening script**, if it asks for the position.
- If that script never sets a position: the first view, the map, the status line, steps,
  doors and fights.

Whether the opening script always sets one **cannot be decided without the scripts**.
A player sees no difference if it overwrites
the whole position before anything reads or saves it. Nothing single is always the first
reader.

By reading, nothing in native relies on 0, 0, 0. The new place is inside the 16 by 16
map.

## Tests

The author's program runs the real native startup, script word reader and writer, save
and load in one program, next to both recovered forms of startup and the readable forms
of the script reader and writer. The cells held 00, 05 or FF before.

| Native differs, of 3 cases, at `-O0` and at `-O2` | Before | After |
| --- | --- | --- |
| The five cells after startup | 3 | 0 |
| What a script reads | 3 | 0 |
| The five bytes in a saved file | 3 | 0 |
| The cells after loading that file | 3 | 0 |
| The place after a script stores one | 0 | 0 |
| The cells after a second start | 3 | 0 |

Controls were found: x 14, facing 3, and the cell not cleared. Address and undefined
behaviour sanitizers were on.

## Limits

- An independent reviewer repeated the start, a save and load of the words in memory and a
  second start with an own program: pass.
- The recovered save and load routines were read, not run. The saved bytes were compared
  with the recovered cells.
- Loading the map and the wall sets was left out. By reading, neither writes the position.
- A game that native saved from the main menu before this change still holds 0, 0, north.
