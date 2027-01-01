# U86 Strength spells: the target is read before the duration is worked out

This note supports a correction in
[strength.c](../../src/game/spells/strength.c) to `OVL_0086_12A5`
(`apply_spell_strength_pair`) and `OVL_0086_2EE5`
(`spell_fixed_strength_pair`). It compares native C with the repository's
recovered forms of the original. **No original instruction ran for it.** It
claims no credit, count or original-byte parity, and review holds are
unchanged. See also [U86_ENLARGE_12A5_CPU.md](U86_ENLARGE_12A5_CPU.md) and
[U86_STRENGTHEN_2EE5_CPU.md](U86_STRENGTHEN_2EE5_CPU.md).

## The order

All recovered forms agree by reading. Each routine shows its notice, pushes the
first target's pointer, calls the duration routine, and then appends the
Strength effect to the target it pushed.

| Routine | Target pushed | Duration call | Append |
| --- | --- | --- | --- |
| `2EE5` | `+2F29h`, `+2F2Dh` | `+2F39h` | `+2F44h` |
| `12A5` | `+1339h`, `+133Dh` | `+1349h` | `+1354h` |

Native read the target after the duration call. Both routines now take it
first. Nothing else changes; `OVL_0086_1F41` keeps its code.

## Tests

The order shows only if the duration call changes the first target, so the
tests use a stand-in that does.

| Test, target changed during the call | Cases | Before | After |
| --- | ---: | ---: | ---: |
| Author, `2EE5` | 5,276 | 5,276 differ | 0 differ |
| Author, `12A5` | 9,914 | 9,914 differ | 0 differ |
| Independent reviewer, both, target changed at each call in turn | 14,080 | 7,040 differ | 0 differ |

Every difference is in the append target only. With an ordinary duration
routine the results are the same as before the change, byte for byte. Each test
ran at `-O0`, `-O2` and with address and undefined-behaviour sanitizers.

For repeated use the author ran 24,000 casts, and the reviewer 30,000 random
runs of one to six casts: the traces before and after the change are equal.

## Limits

- By reading, no duration path changes the target, so no change in play is
  expected.
- The reviewed results are for spell 59 through `2EE5` and spell 12 through
  `12A5`. Spell 12's table values were made up, because the real ones are game
  data.
- For caster levels outside 1 to 6, `12A5` keeps the earlier exceptional
  Strength value, as the recovered form does.
- Every cast adds an effect, a refused one too, until effects expire. That was
  so before this change. What the original does when its heap is full was not
  examined.
- No whole-game run was made, and no rulebook comparison.
