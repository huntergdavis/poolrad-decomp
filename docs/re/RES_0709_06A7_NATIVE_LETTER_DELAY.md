# `RES_0709_06A7`: when text appears letter by letter

This note supports corrections in [display.c](../../src/game/encounters/display.c) and
[encounter.c](../../src/game/encounters/encounter.c). It compares native C with the
repository's recovered forms of the original. **No original instruction ran for it, and
no gameplay was observed.** It claims no credit, count or original-byte parity.

## The correction

The original has one switch, `DS:4A00`. The printer for wrapped text reads it after each
letter and waits if it is on. Nothing else reads it.

| Recovered writer | Sets |
| --- | --- |
| Startup, `0036:002D` | On |
| Script PRINT and PRINT CLEAR, `001C:0A09` | On before the text, **off** after it |
| Encounter menu, `001C:1EF8` | On at the start, **off** at the end |
| Treasure screen and ending, `0020:1527` | On |

Saving and loading leave the switch alone.

Native had two variables. The script commands wrote a field of `struct ecl_vm`, which
nothing read. The printer read the global `glyph_delay_enabled`, which nothing switched
off. So every wrapped text came letter by letter. The script commands now write the
global. The field stays in the structure for now, unused, like the two cursor fields
beside it. The test `poolrad_unused_text_cursor` keeps it unused.

## What a player will see

Script texts and the encounter menu's own texts still come letter by letter, 10 ms a
letter in native today. After one of them ends, these texts now appear **at once**:

- the question above a script's list of choices;
- damage that a script deals, and the text when the whole party has fallen;
- a character's name with a message, in and out of combat, such as spell effects;
- the result of an attack, and the weapon in the combat status box;
- prices, offers and the warning about pooled money in shops and temples;
- item questions: dropping, losing memorized spells, identifying.

A line of 40 letters took 0.4 seconds. After a treasure screen all of these come letter
by letter again, until the next script text or encounter menu ends. The same holds from
the start of the program to the first script text. Menus, the map and the status line
never waited.

The list is by reading the callers of `print_wrapped_text`.

## Tests

The author's program runs the real native startup, script commands and printer in one
program, next to the recovered ones. It records every letter with its place and color,
every wait, cleared box, menu and answer, in order. The clock only records. Ten
sequences, three sets of texts and three lengths of the wait make 90 cases. One text
overflows its window.

| At `-O0` and at `-O2` | Before | After |
| --- | --- | --- |
| Native differs | 72 | 0 |
| Native differs apart from the waits | 0 | 0 |

"Before" is the shared cursor draft (`e324b698`), which this change builds on. Controls
were found: PRINT not switching off (54), PRINT not switching on (36), and the encounter
menu not switching off (18). Address and undefined behaviour sanitizers were on.

`poolrad_script_text_cursor_tests` now also counts the waits. It fails on the sources
before this change.

## Limits

- **Unresolved: the treasure screen and the ending.** `treasure.c` sets the global and
  was neither changed nor run. When it does so was not compared with `0020:1527`. The
  test set the switch itself. The pace of that screen's own texts is also open.
- `economy/outside.h` declares the switch as `bool`; it is defined as `uint8_t`. That is
  older and not corrected here.
- Native's printer takes the length of the wait from `delay_scale`, which stays at 1. The
  game speed setting does not reach it. That is a separate, known fault.
- PRINT, the printer and its letter loop have one recovered form here. Startup, the list
  of choices and the encounter menu have two.
