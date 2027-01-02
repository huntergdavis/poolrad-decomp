# `OVL_0023_0030`: a long name covers the price

This note supports one correction in [shop.c](../../src/game/economy/shop.c),
`format_shop_item_prices`, which `select_shop_item` calls. It compares native C with the
repository's two recovered forms of the original. **No original instruction ran for it, and no
gameplay was observed.** It claims no credit, count or original-byte parity.

## What was wrong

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

## Tests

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

## Limits

- The 30 fill characters of the original label were taken to be spaces, as native has them. Its
  length of 30 follows from the addresses around it.
- The frame, the list picker and the restoring of the labels were stand-ins.
- Whether the game sells an item with such a name and price was not looked at.
- An independent review is still to come.
