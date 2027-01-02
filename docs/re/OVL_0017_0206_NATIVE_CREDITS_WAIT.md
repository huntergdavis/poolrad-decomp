# `OVL_0017_0206`: how long the title credits stay

This note supports one correction in [scenes.c](../../src/game/display/scenes.c),
`draw_title_credits`. It compares native C with the repository's two recovered forms of
the original. **No original instruction ran for it, and no gameplay was observed.** It
claims no credit, count or original-byte parity.

## What was wrong

After the two boxes and 33 lines, the original calls `0017:0000` with 10: wait ten
seconds or until a key is pressed. Native passed the 10 on under the name of a colour.
The device code ignored it and waited for a key without end, so the title never went on
by itself. Native now calls `wait_for_key_or_timeout(10)`. The argument is in seconds.

A key now ends the wait **without being taken** from the queue, as in the recovered
forms. It reaches the code word prompt as its first key. Before, the credits took it.

## Tests

The author wrote a paired program with a made-up clock, keys and texts. It compares the
boxes, the lines with place and colour, every clock read and key check, and the time, in
order. Keys come before the start, at it, during, just before, at and after the end, or
never.

| Version | Of 108 credits cases, at `-O0` and at `-O2` |
| --- | --- |
| Native before | 108 differ, all only in the last wait |
| Native after | 0 |
| Control: 9 seconds | 66 |

With the first title wait in `startup.c` corrected as well, the whole title agrees in all
216 cases. Without any key it then ends by itself: after 5 seconds with one picture,
after 20 with both. Address and undefined behaviour sanitizers were on. On the headless
platform, whose clock is simulated, the device code presents the picture at the start of
the wait and keeps the key.

## Limits

- **A wait without a key can be far too long, as in the recovered forms.** The original's
  clock value falls back five times an hour and at midnight. If that happens during the
  wait, it lasts minutes, or at midnight most of a day. Any key ends it.
- `finish_title_credits` in the device code has no caller left. With it goes the "credits"
  picture of `--dump-milestones`. Nothing in the repository reads that picture.
- While waiting, the interactive player keeps one processor busy.
- The texts were made up. The real wording was not opened.
