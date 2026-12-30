# Party loot picker and hidden-share message evidence

The native changes cover the item-picker boundary (`OVL_0020_0C06`) and the NPC name prefix on hidden-share messages (`OVL_0020_12E8`). The other four bindings in `src/game/party/loot.c` were exercised as bounded regressions. This note describes synthetic ordered comparisons, not production UI, transfer assurance, whole-file equivalence, or credit.

## Pins

- Native parent: `dabcf3f853cb94ddaa1c6fdd35174c4de49ded81`.
- Supplied readable reference: `dab5bba905ccd3109101f89109940c80b8040d99`.
- SHA-256 of the tested three-file patch: `10c4444d1f22994b565bfcb65ba492873997afe5f6b7e473d6483e7c0c170f69`.

| Tested native file | SHA-256 |
| --- | --- |
| `src/game/party/loot.c` | `512c6b2a07406cbac91439aa6aaceb8fea288d6f311e4088a57c1b8461ab198a` |
| `src/game/display/battle.c` | `e07c7998d5325aae98320f42da0328e8a36bae2cd59da5d8efb6ed32cf037622` |
| `src/game/display/display.h` | `118a2e2a930aad898344be5fc887be93a1416c8972c6af81f72c445973cbb05b` |

## Item picker

`take_selected_loot_items` keeps one numeric index across rejection and repick, with a fresh output slot for each selected item. The picker builds temporary, properly typed menu nodes from the current list and maps the selected row back to the original live item. The nodes are freed before the caller can append or dispose an item. The wrapper copies the formatted payload by length, adds a C terminator, and takes its flag from the raw item byte mapped to DOS `+0x29` (`item.unknown_a`), not the item type. Native item and menu-node layouts differ: on the tested arm64 layout the item link is at byte 64 and the menu-node link at byte 48. Treating an item as a menu node also misreads its length-prefixed text and flag.

The paired cases ran the real native picker (`display/lists.c`) and indexed lookup (`shared/shared.c`), and the readable `0C06`, nested `0B14`, lower `03B0:0D9A`, and its count, cursor step, scan, and lookup handlers. The native observer passed the typed list, index, and outputs through unchanged; it did not supply a chosen item or index. The fixtures cover rejection/retry, head/middle/tail removal with survivors, sole take, direct exit, and a nonzero selector flag distinct from the item type. On tail removal the carried index `2` reaches the lower picker on the shortened two-node list; the lower picker normalizes it to `1` and returns the surviving item at that index. There is no wrapper clamp. E, Escape, and NUL cancellation were observed on the synthetic paths.

Earlier comparisons had ordered retry/repick mismatches. An intermediate index repair used a lower-picker test substitute that cast back to the item type and did not exercise the invalid production traversal. The earlier layout HOLD and negative receipts apply to their respective earlier versions; the invalid old overlay was not executed to obtain this evidence.

## Hidden-share text

The message prefixes the stored character name (bounded by the 15-byte name field) to the existing suffix, without rewriting the suffix or changing geometry, call order, or share arithmetic. The immutable seven-pair test previously returned on both sides with three text mismatches per mode (four missing prefixes). The revised output matches all seven pairs per mode: one named row, two named rows in order, a zero-quotient message case, and four no-message controls. The candidate's complete raw output is unchanged from the separately tested prefix fix. The distinct native and readable menu scratch inputs are retained, not compared as equal.

## Bounded results

Both sides returned in every paired case below, with matching ordered observations in the compared domains. These are **24 paired cases per optimization mode**, not 48 distinct cases. Builds used Apple clang 16 on Darwin arm64 at `-O0` and `-O2`.

| Binding | `-O0` matches/returns | `-O2` matches/returns | Synthetic coverage |
| --- | ---: | ---: | --- |
| `OVL_0020_0355` | 2/2 | 2/2 | Class and prime-stat XP adjustments, eligibility, odd negative award |
| `OVL_0020_0C06` | 7/7 | 7/7 | Typed picker and index behavior, selected identity, ordered append/unlink/dispose/redraw under the fixture providers |
| `OVL_0020_12E8` | 7/7 | 7/7 | Hidden-share state and complete synthetic UI text, including two names and a zero quotient |
| `OVL_007F_0508` | 2/2 | 2/2 | Eligible members, skipped member, clearing, modeled load updates, and empty party |
| `OVL_007F_063A` | 2/2 | 2/2 | Roomy and tight capacity fixtures, share and remainder passes, pool flag |
| `OVL_007F_0F7E` | 4/4 | 4/4 | Four distinct cash/item presence combinations |

The ten cases from the four unchanged bindings reproduced prior raw outputs. The fresh suites used synthetic key, text, display, inventory, and load services. Native formatted rows and display-service arguments were checked; readable drawing and item formatting were modeled. Returns are observed completion, not ABI identity. The separate native-only temporary-row allocation failure canceled safely in both modes; it has no reference pair and is excluded from the counts.

The pre-existing independent inventory-copy allocation failure ([#2525](https://github.com/huntergdavis/poolrad-decomp/issues/2525)) is distinct: a failed copy can leave the rejection output clear, after which the caller can remove the source item. This change neither repairs nor provides coverage for that path. There were no production keyboard, renderer, pixel, or actual inventory-transfer tests. General wrapping, paging, arithmetic extremes, and malformed lists were not established. Exact historical `c07` replay is **NOTRUN**: the retained harness needs original-derived inputs that are not part of the synthetic fixtures. No original game media or private captures were used.
