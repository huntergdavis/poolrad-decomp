# U77 character sheet: which character native reads, and the width of THAC0

This note supports corrections to three routines in
[sheet.c](../../src/game/display/sheet.c):

| ID | Native function |
| --- | --- |
| `OVL_0077_0608` | `display_active_character_combat_values` |
| `OVL_0077_050D` | `display_nonzero_active_character_wealth` |
| `OVL_0077_0901` | `draw_indexed_member_stat_row` |

It compares native C with the repository's recovered C forms of the original.
**No original instruction ran for it.** It claims no credit, count or
original-byte parity, and the review holds are unchanged. See also
[U77_WEALTH_050D_CPU.md](U77_WEALTH_050D_CPU.md) and
[U77_PARTY_0901_CPU.md](U77_PARTY_0901_CPU.md).

## The active character, not the viewed one

The original keeps two pointers: the active character at `DS:5D92` and the
viewed one at `DS:4716`. Both recovered forms of all three routines read only
the active one. Native `050D` and `0901` read the viewed one.

By reading, the two agree at every caller found: the sheet sets the viewed
character from the active one, and character creation, the stat editor, trading
and the view menu all show the sheet first. A source-level call graph finds no
command of the view menu, item use included, that changes either. Platform
callbacks are not followed. So no visible change is expected from this part.

## No index past a structure member

Native walked from `money.copper` and `abilities.strength` with an index, which
C does not define. Coins now come from `purse_get`, and scores from a switch
over the six names. The order is the original's: seven coin kinds from
`+88h`, shown from the last to the first, and six scores from `+10h`.

For a stat row above 5 the original would read the bytes after the scores. The
new code shows strength. No caller found passes such a row.

## THAC0 keeps one byte

`0608` shows 60 minus the attack rating. The original's number formatter
`00BA:1037` uses only the low byte of that value; native used 16 bits.

| Attack rating | 59 | 60 | 61 | 255 |
| --- | ---: | ---: | ---: | ---: |
| Original and corrected native show | 1 | 0 | 255 | 61 |

Native showed 65535 for a rating of 61. Under the tabletop rules that would be
a THAC0 of -1; the original's 255 is kept. Whether play can reach 61 is
unknown: game scripts and saved records can hold any base value.

## Tests

| Test | Cases | Result |
| --- | ---: | --- |
| Author: 0608, 050D, 0901 | 1,140, 736 and 996 | 0 differences between native, the recovered form and expectations fixed beforehand |
| Author: deliberate errors | 14 | all caught |
| Independent reviewer, own driver with the real number formatter | 1,389,681 checks in each build | 0 failures; 4 deliberate errors caught |

Each ran at `-O0`, `-O2` and with address and undefined-behaviour sanitizers.
Every attack rating from 0 to 255 is covered. Native was also run with an
unusable viewed pointer. The old indexing code was never run.

## Limits

- The screen, text, armour, hit point and equipment helpers were stand-ins.
  Labels were placeholders.
- The original reads the active pointer again at each access, native once per
  call. They agree while the screen and text routines leave it alone, which
  rests on reading.
- `OVL_0077_004A` and `OVL_006C_2033` are unchanged and compile to the same
  instructions. No whole-game run was made.
