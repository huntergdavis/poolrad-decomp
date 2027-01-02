# `DS:6DDA`, messages during rest, and `DS:49F7`, the debug line

This note supports two corrections: `show_character_message` in
[messages.c](../../src/game/display/messages.c) and `show_debug_triple` in
[prompts.c](../../src/game/display/prompts.c). It compares native C with the repository's
recovered forms of the original. **No original instruction ran for it, and no gameplay was
observed.** It claims no credit, count or original-byte parity.

## What was wrong

| Original byte | Set by | Read by | Native read before | Native reads now |
| --- | --- | --- | --- | --- |
| `6DDA` | rest `007D:0C9A`: 1 before the rest menu, 0 at the end; startup 0 | message window `00BA:16EC` | `alternate_message_window_flag`, 0 from the start, no writer found | `resting_active`, set by `run_party_rest_ticks` |
| `49F7` | key reader `0899:0059`: Ctrl-D as the first key turns it on and off if argument 1 is the debug word; startup 0 | debug line `03D2:0004` | `debug_prompt_enabled`, 0 from the start, no writer found | `debug_hotkey_flag`, set by `read_key_with_hotkeys` |

- **Rest:** outside combat, a message through this window while the party rests starts one
  row lower and draws no border, so it spares the row with the rest clock.
- **Debug line:** its only direct native caller found is the level drain in
  `spells/drain.c`.

Each byte is one byte wide; the direct writers store 0 or 1. Both recovered forms clear both at
startup. Native clears `debug_hotkey_flag` there; `resting_active` is 0 when the program
starts and after each rest, but native's startup code does not clear it. That could only
matter if startup ran again in one process during a rest; no such path was found.

## Tests

The evidence is an independent reviewer's: native, the readable form and the second
recovered form ran the same made-up sequence, each with one memory, with address and
undefined behaviour sanitizers.

- One rest with one step of five minutes, then a cancelled one. Nine messages were sent to
  the window before, during and after them, in combat mode too, and seven more by level
  drains: rows and borders as in both recovered forms.
- Seven direct calls of the debug line and seven through a level drain: only the two after
  the first Ctrl-D with the right argument 1 write a line. Without that argument, or after
  a second Ctrl-D, none does.
- An artificially set rest byte is cleared by the recovered startup and not by native's.

Call arguments were observed, not waits or pixels. Messages, menu keys, parts of the
formatting and of the class update were made up.

## Which messages it concerns

By reading only, not a full list: an effect that runs out during rest can announce
weakness after a disease, full or partial healing, or rot. The healing banner, the
interruption and the end of study do not use this window.

## Limits

- No message of a real effect ran during a rest.
- `alternate_message_window_flag` and `debug_prompt_enabled` are unused now and stay,
  because a shared header declares them.
