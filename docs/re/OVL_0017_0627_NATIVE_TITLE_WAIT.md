# `OVL_0017_0627` and `OVL_0036_002D`: the first title wait and the first wall pair

This note supports two corrections in [startup.c](../../src/game/platform/startup.c).
It compares native C with the repository's two recovered forms of the original. **No
original instruction ran for it, and no gameplay was observed.** It claims no credit,
count or original-byte parity.

## The first title picture

`gate_title_screen_palette` shows a picture and calls `0017:0000` with 5. That routine
waits five seconds or until a key is pressed. Native called a placeholder that only
presented the picture, so the first picture was gone at once. It now calls
`wait_for_key_or_timeout(5)`, which was already in native and had no caller. The
argument is in **seconds**. The clock counts hundredths.

A key ends the wait but is **not taken** from the queue, in native as in the recovered
forms. One early key therefore ends every later title wait too, and reaches the code
word prompt as its first key.

## The first wall pair

`initialize_startup_windows_and_assets` sets `DS:6AB2` to 0 and `DS:6AB4` to 1: wall
set 0, in slot 1. That is `loaded_wall_pairs[1]`. Native wrote the values to
`startup_word_c` and `startup_word_d`, which nothing reads, and the pair stayed 0, 0.

Loading a wall set overwrites the pair. Saving a game writes it out, and loading that
game asks for the wall set it names. So it matters in one case: a game saved from the
main menu **before any walls were loaded**. Native saved slot 0, and `load_wall_set`
ignores slot 0. Now it saves slot 1, and loading asks for wall set 0 there, as the
recovered code does. Whether a player sees a difference depends on what the game's
script loads next. That was not tested.

## Tests

The author wrote a paired program with a made-up clock, keys and texts. It compares
every clock read, key check, picture, palette change, delay, credit line and path, in
order, with the time. Starts, steps and screen modes vary. Keys come before the start,
at it, during, just before, at and after each end, or never.

| Differences, at `-O0` and at `-O2` | Cases | Before | After | After, with the credits correction |
| --- | --- | --- | --- | --- |
| The wait alone | 324 | 0 | 0 | 0 |
| Title with one picture | 108 | 108 | 0 | 0 |
| Title with both pictures, up to the last wait | 108 | 108 | 0 | 0 |
| The same, to the end | 108 | 108 | 108 | 0 |
| Wall pairs 1 to 3 | 3 | 3 | 0 | 0 |

The last wait belongs to the credits, a separate correction in `scenes.c`. Named controls
were found: a wait of 4 seconds, slot 0, the key checked before the clock, a deadline that
must be passed, and minutes not cut to 16 bits. Address and undefined behaviour
sanitizers were on. On the headless platform, whose clock is simulated, the device code
presents the picture at the start of the wait and keeps the key.

## Limits

- **A wait without a key can be far too long, as in the recovered forms.** The original's
  clock value falls back five times an hour (minute 10 to 11, 21 to 22, 32 to 33, 43 to
  44, 54 to 55) and at midnight. If that happens during the wait, it lasts about 11
  minutes, about 5 minutes at 54 to 55, and about 23 hours at midnight. Any key ends it.
- The clock routine has one recovered form here, used for both comparisons.
- Apart from the wall pairs, the startup routine was run but not compared.
- Saving and loading were read, not run. If wall set 0 is missing from the game's files,
  loading such a save stops with the wall error, in the recovered code too.
- With one picture, native also releases it. That difference is older and intended.
- While waiting, the interactive player keeps one processor busy.
