# `OVL_0023_0030`: a long name covers the price, and an item can be a heading

This note supports two corrections in [shop.c](../../src/game/economy/shop.c): one in
`format_shop_item_prices` and one in `build_shop_menu_entries`. `select_shop_item` calls both. The
note compares native C with the repository's two recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit, count or original-byte
parity.

## First correction: name and price

A shop label has 30 columns: the name from the left, the price at the right end. The original
writes the price first and the name over it. Native wrote the name first and the price over it. The
two differ only if name and price together are longer than 30.

| Name | Price | Together | Native before | Original forms and native after |
| --- | --- | --- | --- | --- |
| 25 | 1500 | 29 | `ABCDEFGHIJKLMNOPQRSTUVWXY 1500` | the same |
| 26 | 1500 | 30 | `ABCDEFGHIJKLMNOPQRSTUVWXYZ1500` | the same |
| 27 | 1500 | 31 | `ABCDEFGHIJKLMNOPQRSTUVWXYZ1500` | `ABCDEFGHIJKLMNOPQRSTUVWXYZa500` |

So the original can show a price without its first digits. That is its behaviour, and native now
follows it. Only the label is affected, not the price that is paid. A price of 0 is still raised to
1, the label still has length 30, and the item list is unchanged.

### Tests of the first correction

The author wrote a paired program: made-up names of 0 to 40 characters with 15 prices from 0 to
65535, and 2,000 lists of up to 12 items, through native and both recovered forms. Every item's
length, text and price, the entries handed to the list picker, the order of calls, the result and
the state afterwards were compared.

| Per level | Comparisons | Native before | Native after |
| --- | --- | --- | --- |
| No name reaches its price | 1,562 | 0 | 0 |
| Some name reaches its price | 3,708 | 3,708 | 0 |

At `-O0` and `-O2`, and with address and undefined behaviour sanitizers. Five faults put into
copies of the corrected file were all found.

## Second correction: heading rows

The original has no separate list for the picker. Both recovered forms push the head of the item list
itself ([readable form](../../src/game/economy/format_shop_list_labels_and_return_selection.c), call
`03C5:0034`). The picker reads byte `+29h` of each record. If it is not 0, the row is a heading. All
bits count: every reader compares the whole byte with 0.

Native builds its own rows and left that byte at 0, so no shop row could be a heading. It now copies
the byte, as `pick_inventory_entry` in [bridge.c](../../src/game/common/bridge.c) already does. In the
native item it is still called `unknown_a`: the name is in a shared header, and this correction does
not touch it.

What a heading changes for the player, from reading the native
[picker](../../src/game/display/lists.c) and the recovered ones
([main loop](../../src/game/display/pick_linked_list_entry.c),
[scan](../../src/game/display/scan_list_cursor_to_unflagged_node_or_page_limit.c)). None of it was run:

- **Drawing:** the row is drawn in colour 13 instead of 10.
- **Cursor:** it skips the row, so the item cannot be chosen or bought.
- **First row is a heading:** if the picker opens with the cursor there, it searches backward. It
  wraps to the last row of the page and goes up from there to the first row that is no heading.
- **Every row of a page is a heading:** the search gives up after one page length, 19 steps. The
  cursor then rests on a heading, and Buy or Enter returns that item after all.

### Tests of the second correction

The author wrote a second paired program. It gives the same made-up lists to native and to both
recovered forms and compares row count, text, length, heading byte and row order, then the calls, the
result and the items afterwards. All 255 nonzero values occur.

| Per level | Lists | Before | After |
| --- | --- | --- | --- |
| No heading | 1,134 | 0 differ | 0 differ |
| At least one heading | 1,868 | 1,868 differ, only in the heading byte | 0 differ |

At `-O0` and `-O2`, and with address and undefined behaviour sanitizers. The row texts are the same as
after the first correction in all 3,002 lists, 2,418 of them with a name that reaches its price.
Eleven faults put into copies of the corrected file were all found.

### Other places

All other native code that builds picker rows was read, except `loot.c`, `treasure.c` and the loot
picker in `display/battle.c`, which were left alone. No second place in the code read leaves out a byte that the original takes from a record. Coins, temple services, script menus,
saved characters, character creation, spells and the effects list have rows of their own in the
original too, and native sets their heading byte as the original does.

## Limits

- **Values in the shipped items are unknown.** Nobody looked whether any item on sale has a nonzero
  byte `+29h`. If none has, the second correction changes nothing that a player sees.
- In the second program the first row was never a heading, and a row that is no heading was always
  chosen. Empty lists, missing rows and the paging keys were not run.
- The 30 fill characters of the original label were taken to be spaces, as native has them. Its
  length of 30 follows from the addresses around it.
- The frame, the list picker and the restoring of the labels were stand-ins.
- Whether the game sells an item with such a name and price was not looked at.
- An independent review of both corrections is still to come.
