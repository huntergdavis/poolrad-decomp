# `OVL_0023_0030`: a long name covers the price, and an item can be a heading

This note supports two corrections in [shop.c](../../src/game/economy/shop.c): one in
`format_shop_item_prices` and one in `build_shop_menu_entries`. `select_shop_item` is the only caller
of both. The note compares native C with the repository's two recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit, count or original-byte
parity.

## First correction: name and price

A shop label has 30 columns: the name from the left, the price at the right end. Both recovered
forms write the price first and the name over it. Native wrote the name first and the price over
it. The two can differ only if name and price together are longer than 30.

| Name | Price | Together | Native before | Both recovered forms and native after |
| --- | --- | --- | --- | --- |
| 25 | 1500 | 29 | `ABCDEFGHIJKLMNOPQRSTUVWXY 1500` | the same |
| 26 | 1500 | 30 | `ABCDEFGHIJKLMNOPQRSTUVWXYZ1500` | the same |
| 27 | 1500 | 31 | `ABCDEFGHIJKLMNOPQRSTUVWXYZ1500` | `ABCDEFGHIJKLMNOPQRSTUVWXYZa500` |

So a price can be shown without its first digits. For the same item, overlap changes only the
text, not the amount charged; zero still becomes one and the links are unchanged.

## Second correction: heading rows

Both recovered forms hand the head of the item list itself to the picker
([readable form](../../src/game/economy/format_shop_list_labels_and_return_selection.c), call
`03C5:0034`). The recovered picker reads byte `+29h` of each row it considers. If it is not 0, the
row is a heading; the whole byte counts.

Native builds its own rows and left that byte at 0, so no shop row could be a heading, and with a
heading in the list another item could be offered than in the recovered forms. It now copies the
byte, as `pick_inventory_entry` in [bridge.c](../../src/game/common/bridge.c) already does. In the
native item it is still called `unknown_a`: the name is in a shared header, which this correction
does not touch.

- **Drawing:** in an ordinary redraw a heading has colour 13 instead of 10; the row with the cursor
  has colour 15.
- **Cursor:** it skips headings when it finds an unflagged row within its search limit.
- **Starting on a heading:** the search goes backward. Only if it passes the top of the page does it
  wrap to the last row of the page, or of a shorter list. Buying starts at the second row the first
  time the list opens, if it has two or more rows, and later at the last row used.
- **Headings at the head of the list** also decide when " Prev" is offered.
- **Every row of a page is a heading:** the search gives up after 19 steps. The cursor then rests
  on a heading, and B or Enter returns that item after all. Both recovered forms do the same.

## Tests

Two independent reviewers ran programs of their own on this `shop.c`, with the real native list
picker and the real `format_item_display_line` of this state of the code, against the readable and
the `batch16a` forms of `0023:0030`, `0361` and `053E`. Both at `-O0`, at `-O2` and with
address and undefined behaviour sanitizers.

| First reviewer | Cases | Differ from either form | Old `shop.c` differs |
| --- | ---: | ---: | ---: |
| names of 0 to 40 characters with 14 prices | 574 | 0 | 185 |
| every price from 0 to 65535, ten name lengths | 10,930 | 0 | 7,468 |
| no heading, headings first, in the middle, last, two together, 19 in a row; 1 to 21 rows | 1,920 | 0 | 1,680 |
| all 255 nonzero bytes, heading in the middle | 255 | 0 | 255 |
| random lists: stacks, buying from purse and pool, refusals, paging inside the list | 20,000 | 83, see Limits | 18,703 |

With a heading as the middle of three rows, the old file offered another item than both forms.
The second reviewer's program agreed in all 3,551 calls of `select_shop_item`, purchases from the
purse included. Earlier programs of the authors and of a third reviewer, on the same `shop.c`
before main was merged in, found the same.

## Limits

- **Shipped stock was not inspected.** Whether an item on sale has a nonzero byte `+29h`, or so long
  a name at such a price, is unknown. If none has, a player sees no change.
- The names of stacked items come from `RES_00BA_0442`, `format_item_display_line` in
  [battle.c](../../src/game/display/battle.c), which was corrected separately (#2569) and is in this state of the code.
- No empty list, failed allocation or paging beyond the end was run on purpose. Keyboard, drawing,
  purse and copying were stand-ins. Viewing and selling from the shop menu were not run.
- The 83 differences are all one-row lists opened with a leftover top index of 1 or more. The picker
  can then move past the only row: native returns no item, the recovered forms read a nil row. This
  is older than this correction and lies in the picker, not in the shop.
- The 30 fill characters of the label were taken to be spaces, as native has them.
- The inventory bridge already copies the byte; the loot and treasure pickers were not assessed here.
