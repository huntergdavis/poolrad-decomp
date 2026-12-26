# Derived names (naming by anchors along the call graph)

**Generated** by `tools/readable/derive_names.py --write`; do not edit by hand. Graph: `graph.json` of draft #2373 (blob 6914a5cd7645637fa64cf2181e63b33ef29c7c63); 245 anchored routines.

Every name here is **derived**: worked out from the anchors that call the routine, never fact. The rule is the owner's: a routine reached from ONE anchor takes that anchor's context; reached from SEVERAL, only the words they have in common; reached from almost everywhere, a neutral technical name; no anchor above it: unknown, the id stays the name. Names already in [NAMES.md](NAMES.md) are not touched.

Anchors ([anchors.tsv](anchors.tsv), `tools/readable/anchors.py`): 405 rows for 245 routines (170 literal, 39 spell, 10 text, 186 title).

## Coverage of the 771 routines of the graph

| Group | Routines |
|---|---:|
| have an anchor of their own (or a proven name) | 223 |
| derived, one nearest anchor | 64 |
| derived, several anchors with common words | 11 |
| derived, several anchors, nothing in common (neutral name) | 76 |
| derived, reached from at least 25% of all anchors (neutral name) | 0 |
| unknown (no anchor above them) | 397 |

Derived total: 151 (20%). The full list with the anchors each name rests on is [derived_routines.csv](derived_routines.csv).

## A sample (first 25 by address)

| Routine | Derived name | Rule | Nearest anchors |
|---|---|---|---|
| `OVL_001E_0D09` | `bacpac_helper_0D09` | one nearest anchor | OVL_001C_179B (BACPAC) |
| `OVL_0020_04C9` | `press_key_continue_helper_04C9` | one nearest anchor | OVL_0020_1527 (Press any key to continue) |
| `OVL_0020_0916` | `press_key_continue_helper_0916` | one nearest anchor | OVL_0020_1527 (Press any key to continue) |
| `OVL_0020_0ECD` | `press_key_continue_helper_0ECD` | one nearest anchor | OVL_0020_1527 (Press any key to continue) |
| `OVL_0023_053E` | `bacpac_helper_053E` | one nearest anchor | OVL_001C_179B (BACPAC) |
| `OVL_0025_0000` | `util_0000` | several nearest anchors, nothing in common | OVL_001C_0856 (PIC); OVL_001C_25CB (~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE) |
| `OVL_0025_0136` | `util_0136` | several nearest anchors, nothing in common | OVL_001C_0856 (PIC); OVL_001C_25CB (~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE) |
| `OVL_0025_0482` | `bacpac_helper_0482` | one nearest anchor | OVL_001C_179B (BACPAC) |
| `OVL_0025_0511` | `pic_helper_0511` | one nearest anchor | OVL_001C_0856 (PIC) |
| `OVL_0025_06AF` | `haughty_sly_nice_helper_06AF` | one nearest anchor | OVL_001C_25CB (~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE) |
| `OVL_0025_0C77` | `haughty_sly_nice_helper_0C77` | one nearest anchor | OVL_001C_25CB (~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE) |
| `OVL_0025_1684` | `haughty_sly_nice_helper_1684` | one nearest anchor | OVL_001C_25CB (~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE) |
| `OVL_002F_007A` | `bacpac_helper_007A` | one nearest anchor | OVL_001C_179B (BACPAC) |
| `OVL_0033_0810` | `battle_begins_helper_0810` | one nearest anchor | OVL_0033_1E31 (A battle begins...) |
| `OVL_0033_11B4` | `battle_begins_helper_11B4` | one nearest anchor | OVL_0033_1E31 (A battle begins...) |
| `OVL_0033_1244` | `battle_begins_helper_1244` | one nearest anchor | OVL_0033_1E31 (A battle begins...) |
| `OVL_0033_12E1` | `battle_begins_helper_12E1` | one nearest anchor | OVL_0033_1E31 (A battle begins...) |
| `OVL_0033_19F5` | `battle_begins_helper_19F5` | one nearest anchor | OVL_0033_1E31 (A battle begins...) |
| `OVL_0038_0058` | `util_0058` | several nearest anchors, nothing in common | OVL_0038_1399 (Dies rots away); OVL_0038_1545 (is Poisoned); OVL_0038_1CAD (gazes...); OVL_0038_2610 (Falls dead) |
| `OVL_005E_0123` | `util_0123` | several nearest anchors, nothing in common | OVL_005E_0000 (party member setup); OVL_005E_0C6A (Escape is blocked) |
| `OVL_005E_0D23` | `party_member_setup_helper_0D23` | one nearest anchor | OVL_005E_0000 (party member setup) |
| `OVL_005E_0E52` | `party_member_setup_helper_0E52` | one nearest anchor | OVL_005E_0000 (party member setup) |
| `OVL_005E_0E82` | `weapon_helper_0E82` | one nearest anchor | OVL_002F_0D45 (Not with that weapon) |
| `OVL_005E_17F6` | `weapon_helper_17F6` | one nearest anchor | OVL_002F_0D45 (Not with that weapon) |
| `OVL_005E_1884` | `util_1884` | several nearest anchors, nothing in common | OVL_002F_0D45 (Not with that weapon); OVL_005E_39D2 (combat effect 73) |
