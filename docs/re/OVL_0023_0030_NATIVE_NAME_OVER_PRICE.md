# `OVL_0023_0030`: a long name covers the price, and an item can be a heading

This note supports two corrections in [shop.c](../../src/game/economy/shop.c): one in
`format_shop_item_prices` and one in `build_shop_menu_entries`. `select_shop_item` calls both. The
note compares native C with the repository's two recovered forms of the original. **No original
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

- **Drawing:** in an ordinary redraw a heading has colour 13 instead of 10.
- **Cursor:** it skips headings when it finds an unflagged row within its search limit.
- **Starting on a heading:** the search goes backward and wraps to the last row of the page. Buying
  starts at the second row.
- **Every row of a page is a heading:** the search gives up after 19 steps. The cursor then rests
  on a heading, and B or Enter returns that item after all. Both recovered forms do the same.

## Tests

An independent reviewer's program, with address and undefined behaviour sanitizers, ran native and
both recovered forms of `0023:0030`, `0361` and `053E` on the corrected file, with the real
native picker and its readable recovered form.

| Runs | Picker calls | What | Result |
| --- | ---: | --- | --- |
| 36 | 60 | overlap, a heading in the middle, both, neither | text, offered item and restored labels agree |
| 96 | 156 | headings first, last and in the middle; Home and End; B and Enter | agree |
| 36 | 60 | 20 rows, the first 19 of them headings | agree, the heading is returned |

Before the corrections, overlap changed the text and a heading in the middle changed the offered
item. Runs count native and each form separately.

The authors' programs compared labels and rows with a scripted picker: 5,270 comparisons for the
first correction, 3,708 of them different before and none after; 3,002 lists for the second, 1,868
of them with a heading, all different before and none after, with all 255 nonzero byte values. In
the second program the first row and the scripted candidate were unflagged; cancel returned no item.

## Limits

- **Shipped stock was not inspected.** Whether an item on sale has a nonzero byte `+29h`, or so long
  a name at such a price, is unknown. If none has, a player sees no change.
- The names of stacked items come from `RES_00BA_0442`, `format_item_display_line` in
  [battle.c](../../src/game/display/battle.c), which was corrected separately.
- No empty list, missing row, paging key, successful purchase or failed allocation was run. Frame,
  keyboard, purse and copying were stand-ins.
- The 30 fill characters of the label were taken to be spaces, as native has them.
- The inventory bridge already copies the byte; the loot and treasure pickers were not assessed here.
