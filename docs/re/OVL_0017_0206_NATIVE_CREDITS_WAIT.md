# `OVL_0017_0206`: how long the title credits stay

This note supports one correction in [scenes.c](../../src/game/display/scenes.c),
`draw_title_credits`. It compares native C with the repository's two recovered
forms of the original. **No original instruction ran for it, and no gameplay was
observed.** It claims no credit, count or original-byte parity.

## What was wrong

After the two boxes and 33 lines, both recovered forms call `0017:0000` with 10: wait
nominally ten seconds or until a key is pressed. Native passed the 10 on as a colour; the
device code ignored it and waited for a key without a limit. Native now calls
`wait_for_key_or_timeout(10)`.

A key now ends the wait **without being taken** from the queue, as in the recovered forms.
Before, the credits took it.

## Tests

The evidence is an independent reviewer's program: native and both recovered forms on the
same made-up inputs, with a simulated clock and keyboard and recorded calls, address and
undefined behaviour sanitizers on. 12 credits cases, with a
key waiting from the start, during, exactly at the end, after it, or none: boxes, lines
with place and colour, every clock read and key check equal both forms.

## Limits

- **The ten seconds are nominal, as in both recovered forms.** The clock value falls back
  five times an hour (at minutes 11, 22, 33, 44 and 55) and at midnight, and jumps forward
  at every other full hour. On the simulated clock, without a key, credits begun at ten
  minutes and 58 seconds past the hour lasted 1,320.72 seconds, credits begun at 09:59:55
  lasted 5.00. Begun in the last hour from 23:54:50 on, before minute 55, their end is above
  every value the clock reaches: they do not end at all without a key. Any key ends them.
- **One key now passes through.** A key pressed at the title ends title and credits and is
  then read by the code word prompt; Enter submits an empty answer there. Both recovered
  forms lead there too.
- `finish_title_credits` in the device code has no caller left, so the developer option
  `--dump-milestones` writes no picture of the credits any more. Its help speaks of milestone
  pictures in general; no document, test or workflow here asks for that one.
- The texts were made up. The real wording was not opened.
