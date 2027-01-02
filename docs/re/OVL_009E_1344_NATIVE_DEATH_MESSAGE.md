# `OVL_009E_1344`: the message when a character goes down

This note supports one correction in [damage.c](../../src/game/combat/damage.c),
`handle_damage_death`. It compares native C with the repository's two recovered
forms of the original. **No original instruction ran for it, and no gameplay was
observed.** It claims no credit, count or original-byte parity.

## What was wrong

When an attack leaves a character inactive, the original takes the text at
`9E:1301`. For condition 5 it **appends** the text at `9E:130B`. Native replaced
the first text with the second. If the condition is in the set at `9E:131A`, both
then show the text at `9E:133A` instead. Hit points and conditions are unchanged.

## Tests

A reviewer, not the author, wrote a paired program: the same made-up inputs through
native and both recovered forms, distinct made-up texts, the final text handed to
the display compared together with place, order of calls and state afterwards.

| Version | Of 1,046 paired cases, per level | Differences |
| --- | --- | --- |
| Native before | condition 5, not in the made-up set | 7 |
| Native after | all | 0 |

At `-O0` and `-O2`, with address and undefined behaviour sanitizers.

## Limits

- The set at `9E:131A` was not opened. If it holds condition 5, both versions always
  showed the third text and the fault was never visible.
- Older accepted evidence for this routine never ran this path.
- The wording of the texts was not opened.
