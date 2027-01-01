# `OVL_007F_0CEB`: taking pooled money

This note supports one correction in [pool.c](../../src/game/economy/pool.c),
`take_selected_pooled_currency`. It compares native C with the repository's
recovered forms of the original. **No original instruction ran for it, and no
gameplay was observed.** It claims no credit, count or original-byte parity, and
review holds are unchanged.

## What was wrong

The player chooses a kind of coin in a list. The original leaves the screen when
nothing is selected or when the list returns key 0. Native ignored the returned
key and tested the list's redraw flag instead. The list always clears that flag,
so the screen closed right after the choice: no amount was asked and nobody
received money. The shop, the temple and the treasure screen use this routine.

| Form | Where |
| --- | --- |
| Readable | `src/game/economy/take_selected_pooled_resource.c`, lines 212 to 220 |
| CPU | `src/recovered/batch16c/`, `0E90` to `0EA3` |

Both recovered forms agree. The correction uses the returned key. The list
routine itself is unchanged.

## Tests

33 cases with expectations fixed beforehand. The native side used the real list,
key menu, number entry, load check and money code.

| Version | Result |
| --- | --- |
| Native before | 30 of 33 wrong; no case changed the purse |
| Native after, `-O0`, `-O2`, sanitizers | 33 of 33 right |
| Recovered CPU form, helpers answered by rules | 33 of 33 right |

They cover every kind of coin, cancel, no selection, amount zero, taking twice
and until the pool is empty. Seven of eight deliberately wrong versions were
caught; the eighth behaves the same, because the real list returns key 0 exactly
when it has no selection.

## Limits

- The prompt gets the low 16 bits of the pool, as in the original: with exactly
  65,536 of one kind, that kind cannot be taken.
- On cancel the recovered form does not free the list. Native frees it.
- The original has room for one character between two parts of the label; native
  prints two. The shipped text was not opened. Not changed here.
- The three screens that call this routine were read, not run. Empty and damaged
  lists were not tested.
