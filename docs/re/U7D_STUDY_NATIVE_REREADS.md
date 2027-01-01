# U7D study routines: what native reads after a redraw and after a used-up scroll

This note supports two corrections in
[study.c](../../src/game/spells/study.c): `OVL_007D_0925`
(`complete_or_scan_memorization`) and `OVL_007D_09E7`
(`scribe_or_scan_scribing`). It compares native C with the repository's
recovered C forms of the original. **No original instruction ran for it.**
It claims no credit, count, or original-byte parity, and both routines keep
their review hold.

The recovered routines are described in
[U7D_MEMORIZE_0925_CPU.md](U7D_MEMORIZE_0925_CPU.md) and
[U7D_SCRIBE_09E7_CPU.md](U7D_SCRIBE_09E7_CPU.md).

## OVL_007D_0925: the slot is read again after the redraw

Both CPU forms and the readable form clear the pending mark, redraw the rest
time through `+05F0`, load a string, and only then read the same slot again
(the read at `+09B5`) for the message. Native kept the value from before the
redraw. It now reads `member->memorized_spells[i]` after the redraw.

| Redraw stand-in | Cases | Before | After |
| --- | ---: | ---: | ---: |
| Leaves the slots alone | 2,835 | 0 differ | 0 differ |
| Changes the slot, independent reviewer | 2,835 | 210 differ | 0 differ |

The 2,835 cases cover five routines of the file; 678 of them are for
`0925`. Each was run at `-O0` and `-O2`. By reading, neither `+05F0` nor
`+0565` writes a character record, so no visible change is expected. Not
settled: where the glyph printer `0709:01DF` writes in every video mode. Its
readable form is
[render_repeated_glyph_by_video_mode.c](../../src/game/display/render_repeated_glyph_by_video_mode.c).

## OVL_007D_09E7: what is read once a scroll is used up

One scribed spell, in the order of the recovered bodies:

1. `0086:328A` zeroes the last slot that holds the spell and lowers the count
   byte at `+30h` by one, as a byte.
2. If the count is then below `D2h`, unsigned, `00BA:1509` links the previous
   item to the next one, writes `0:0` to the scroll's own link at `+2Ah`, and
   then releases the scroll.
3. `09E7` continues. It reads each later slot while it has no result yet, and
   then always the link at `+2Ah`.

After step 2 the later slots hold their values from after the clear, and the
link is `0:0`. The rest of the used-up scroll is therefore still searched, and
the walk ends there. Later scrolls wait for the next call.

How long they wait depends on the caller. If nothing else is pending, it
stores a counter of 0, and the next tick makes that 255. A reviewer ran two
one-spell scrolls: the first was used up at tick 54, the second only at tick
310. The recovered caller has the same rule. This correction neither causes
nor changes it.

Native read the released item, which C does not allow. It now works out before
the clear which slots will be left and whether the scroll is used up, by the
same rule. It reads nothing from the scroll after its release, and keeps no
link from before it.

| Test | Cases | Result |
| --- | ---: | --- |
| Author, real `study.c`, `spellbook.c`, `roster.c` | 16 | 0 differences at `-O0`, `-O2` and with sanitizers |
| Author, deliberately wrong fixes | 5 | all caught, among them one that keeps the old link |
| Independent reviewer, two or three calls each | 7,072 | 0 differences in the same three builds; 5,683 releases |

The reviewer's cases cover every count byte, including 0, which wraps to
`FFh` and keeps the scroll, a spell listed twice, and later pending slots. The
uncorrected code was run only on the 8 author cases that release nothing.

### Assumption: nothing changes the released scroll before those reads

This rests on reading, not on a test:

- No routine called in between allocates or releases memory in its readable
  body. For this note the SYSTEM and CRT routines at the ends were identified
  by name only; several of the SYSTEM ones have recovered models
  in the repository.
- The release writes only the first eight bytes of the item
  ([SYSTEM_FREEMEM_0254_CPU.md](SYSTEM_FREEMEM_0254_CPU.md)).
- The driver's own timer handler writes only to its segment and the stack. It
  also passes control to the earlier timer vector
  ([RES_08AE_VECTOR_137C_CPU.md](RES_08AE_VECTOR_137C_CPU.md)), and it enables
  interrupts on entry. The message after a scribed spell can wait on a delay,
  so such interrupts can fall between the release and the reads. That the
  earlier vector, and anything it calls, leaves the game's heap alone is
  assumed. The handler's own exit from the program is not considered.
- Items lie above the overlay buffer. That is an inference:
  [RESIDENT_LOADER_0538.md](RESIDENT_LOADER_0538.md) records the word
  `DS:[43F8]=3996`, which is read here as the end of that buffer.

Not covered: a start with the smaller overlay buffer, the recorded value of the
heap origin, the overlay loader's full range of writes, and programs outside
the game.

## Limits

- Redraw, string copies and messages were stand-ins in all tests. No whole-game
  run was made.
- A used-up scroll with a later pending spell cannot come from generated
  scrolls. For item files and saved games this is unknown; the code handles it.
- The rule for when a scroll is used up now stands in `spellbook.c` and
  `study.c`. A change to one must change the other.
- Two links to one item were not tested.
