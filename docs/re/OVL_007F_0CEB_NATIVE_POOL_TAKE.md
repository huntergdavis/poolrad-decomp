# `OVL_007F_0CEB`: taking pooled money

This note supports one correction in [pool.c](../../src/game/economy/pool.c),
`take_selected_pooled_currency`. It compares native C with the repository's
recovered forms of the original. **No original instruction ran for it, and no
gameplay was observed.** It claims no credit, count or original-byte parity, and
review holds are unchanged.

## What was wrong

The player chooses a kind of money or valuable in a list. Both recovered forms
return if the selected entry is null or the returned key is 0. Native ignored the
returned key and tested the list's redraw flag instead. On a list with entries the
list routine clears that flag before it accepts input, so even a valid choice
returned without asking an amount or moving anything. The shop, the temple and the treasure screen use this routine.

| Form | Where |
| --- | --- |
| Readable | `src/game/economy/take_selected_pooled_resource.c`, lines 212 to 220 |
| CPU | `src/recovered/batch16c/vm_ovl_007f_0ceb_cpu.c`, `0E90` to `0EA3` |

Both recovered forms agree. The correction uses the returned key. The list
routine itself is unchanged.

## Tests

33 cases; dates and hashes are consistent with expectations fixed before the test
program. The native side used the real list, key menu, number entry, load check and
money code; texts, screen and input were made up.

| Version | Result |
| --- | --- |
| Native before | 30 of 33 traces wrong; no case changed the purse |
| Native after, `-O0`, `-O2`, sanitizers | 33 of 33 right |
| Recovered CPU form, helpers answered by rules | 33 of 33 right |

They cover all seven kinds, cancel, amount zero, taking twice and until the pool is
empty. Seven of eight deliberately wrong versions were caught; in these cases key 0
and no selection always came together, so the eighth looked the same.

An independent reviewer repeated it with own input through the same real routines:
pass with limits. An empty list was tried on the native side only.

## Limits

- The prompt gets the low 16 bits of the pool, as in the original: with exactly
  65,536 of one kind, that kind cannot be taken.
- On cancel the recovered form does not free the list. Native frees it.
- The original has one byte of text between two parts of the label; native prints a
  colon and a space. The shipped text was not opened. Not changed here.
- The three screens that call this routine were read, not run. Damaged lists were not
  tested.
