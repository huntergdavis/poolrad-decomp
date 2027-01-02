# Battle screens: victory amounts and keys, item names, speed menu

This note supports three small corrections in [battle.c](../../src/game/display/battle.c). It compares native C with
the repository's recovered forms of the original. **No original instruction ran
for it, and no gameplay was observed.** It claims no credit, count or original-byte
parity, and review holds are unchanged. An independent reviewer repeated the tests
with own cases: pass with limits for each correction.

| ID | Native before | Both recovered forms |
| --- | --- | --- |
| `OVL_0020_0916` `display_battle_outcome` | amounts printed unsigned; extended keys not allowed | signed, at most ten characters; extended keys allowed, so arrow keys and the digits 1 to 9 also leave the screen |
| `RES_00BA_0442` `format_item_display_line` | the word separator rules compared the first name part; a 40-character text was printed past its end | the rules compare the item type; at most 40 characters |
| `OVL_002F_10F6` `show_combat_speed_menu` | Enter not accepted | Enter accepted, because the second or third colour is not 0; the menu is then shown again |

## Tests

Expectations were fixed beforehand; `-O0`, `-O2` and sanitizers give the same.

| ID | Cases | Before | After |
| --- | ---: | --- | --- |
| `0020_0916` | 192 | the argument for extended keys wrong in 192, amount in 60 | 0 differ |
| `00BA_0442` | 214 | 56 of the 211 it may run differ | 0 differ |
| `002F_10F6` | 46, real key menu | 46 differ in the Enter flag | 0 differ |

## Limits

- No way for play to reach a negative amount was found.
- That the second separator is the plural ending is assumed; name texts were made up.
- The old code was not run on a full 40-character text, it is undefined there.
- The keys that leave the speed menu rest on `U2F_SPEED_10F6_CPU.md`.
