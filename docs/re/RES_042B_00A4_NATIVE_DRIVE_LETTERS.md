# `RES_042B_00A4`: the drive letters in disk prompts

This note supports a correction in [startup.c](../../src/game/platform/startup.c). It
compares native C with the repository's recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit, count or
original-byte parity.

## The correction

The setup file holds two paths: one for the game's files, at `DS:547C`, and one for
saved games, at `DS:537A`. Each begins with a length byte. The prompts that name a drive
print the byte after it, `DS:547D` or `DS:537B`. So the drive letter **is the first
character of the path**.

Native kept the letters in `active_drive_letter` and `save_drive_letter`. Nothing set
them, so every prompt said C. `initialize_startup_config` now sets both from the paths
it has just read. `save.c` already read them and is unchanged.

| Prompt | Letter from | Recovered |
| --- | --- | --- |
| Startup data missing | Game path | `0036:002D` |
| Archive missing | Game path | `0802:05CD` |
| Character missing, game folder | Game path | `006F:0AEC` |
| Character missing, save folder | Save path | `006F:0AEC` |
| Save folder not reachable | Save path | `006F:02AE` |
| Error writing the roster, a character or a saved game | Save path | `006F:01B8`, `069E`, `1D58` |

The character is used as it is: a small letter stays small, and a path without a drive
gives its first character. The recovered code does the same.

## Tests

The author's program runs the real native setup, startup, file and save code next to the
recovered routines. Nine first lines are combined with nine second lines: drives A, C,
D, E and Z, a small c, no drive, an empty line, and a path longer than 40 characters.

| Native differs, of 81 cases, at `-O0` and at `-O2` | Before | After |
| --- | --- | --- |
| The two paths | 0 | 0 |
| Each of the first five prompts in the table above | 63 | 0 |

Controls were found: the two letters swapped (70), and an empty line taken as a letter
(9). Address and undefined behaviour sanitizers were on.

## Limits

- **An empty line.** The recovered read then leaves the letter's byte as it was. Native
  does the same, and its letter starts as C. What the original's byte holds before the
  read is not known. The test started both sides at C.
- The write error prompts were read, not run. They use the same variable.
- The test ran one recovered form of the setup routine and of the archive opener, two of
  startup, the character load and the save folder check.
- The texts in the test were made up. The player's own setup file was not opened.
