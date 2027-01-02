# `OVL_0017_0627` and `OVL_0036_002D`: the first title wait and the first wall pair

This note supports two corrections in [startup.c](../../src/game/platform/startup.c). It compares native C with the repository's two recovered
forms of the original. **No original instruction ran for it, and no gameplay was
observed.** It claims no credit, count or original-byte parity.

## The first title picture

`gate_title_screen_palette` shows a picture and calls `0017:0000` with 5: wait nominally five
seconds or until a key is pressed. Native called a placeholder that only presented the
picture. It now calls `wait_for_key_or_timeout(5)`, which was there without a caller.

A key ends the wait but is **not taken** from the queue, as in the recovered forms. With the
credits corrected too, one early ordinary key ends every later title wait and is the first
key at the code word prompt.

## The first wall pair

`initialize_startup_windows_and_assets` sets `DS:6AB2` to 0 and `DS:6AB4` to 1: wall set 0
in slot 1, `loaded_wall_pairs[1]`. Native wrote the values to two variables nothing reads.

Saving a game writes the pairs out; restoring it asks for the wall sets they name if
`unknown_a` is below 2. An example where it matters: a game saved from the main menu before
anything has changed the pair. `load_wall_set` ignores slot 0, which native saved; now it
saves slot 1. No difference in play was observed.

## Tests

The evidence is an independent reviewer's program: native and both recovered forms on the
same made-up inputs, with a simulated clock and keyboard and recorded calls, address and
undefined behaviour sanitizers on. 12 cases each of the short title, the
long title and the credits, three jumps of the clock, one start with marked wall pairs.
Keys wait from the start, arrive during each stage, exactly at an end, after it, or never.
After the correction native equals both forms in the short title, the clock and the wall
pairs, and in the long title up to the last credits line; with the credits corrected too, to
the end. The pair went through the real header code of save and restore in memory, each of
the six words checked.

## Limits

- **A wait without a key can be far too long, as in both recovered forms.** The clock value
  falls back five times an hour (at minutes 11, 22, 33, 44 and 55) and at midnight. A wait
  of five seconds begun at ten minutes and 58 seconds past the hour lasted 660.36 seconds
  on the simulated clock, one begun at 23:59:58 more than 23 hours. Begun at 23:54:58 its
  end is above every value the clock reaches, so it does not end at all without a key. Any
  key ends it.
- Apart from the wall pairs, the startup routine was not compared.
- No save file was written and no wall set loaded. If the named set is missing from the
  game's files, loading it ends in the wall error, by reading in the recovered code too.
- With one picture, native also releases it. That difference is older.
- The headless player ends by itself after 20 seconds without a key, so it may not reach the
  end of a long title.
