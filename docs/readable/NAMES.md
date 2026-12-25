# Names for the readable C

**Generated** by `tools/readable/names_tool.py --write` from [names.csv](names.csv); do not edit by hand.
The header is `include/poolrad/recovered/names.h`. Every name quotes a short text from a merged document.
A name that is only an address has no known meaning. Nothing here is guessed.

- **proven**: the program's own text or a merged document says it.
- **derived**: worked out from callers or other anchors; the note lists them. Never fact.
- **unknown**: the address is the name.
- **conflict**: two merged documents disagree; the address is the name and both sources are shown.

Rows: 42 (30 proven, 2 derived, 9 unknown, 1 conflict).

## Data segment cells (DS offsets)

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `TARGET_PTR` | DS:6C95 | proven | `NINE_MORE_ROUTINES_IDENTITIES.md` | "Passes the target `DS:6C95/6C97`" | far pointer: offset word at 6C95h, segment word at 6C97h |
| `LIVE_MEMBER_PTR` | DS:5D92 | proven | `U1E_CURE_BLINDNESS_0249_CPU.md` | "through the live member at DS:5D92" | far pointer: offset word at 5D92h, segment word at 5D94h |
| `REMOVAL_FLAG` | DS:681F | proven | `U86_HEALING_2E4D_CPU.md` | "the removal flag on normal and interrupted paths" |  |
| `DS_681A` | DS:681A | unknown | `U5E_ENTRY2_0123_SOURCE_GATE.md` | "No semantic name is assigned to the DS global bytes." |  |
| `DS_681D` | DS:681D | unknown | `U5E_ENTRY2_0123_SOURCE_GATE.md` | "No semantic name is assigned to the DS global bytes." |  |
| `DS_49D6` | DS:49D6 | unknown | `U5E_ENTRY2_0123_SOURCE_GATE.md` | "through the far pointer at `DS:49D6`" | far pointer; the word at +06E4h behind it is read |

## Character record fields (C+offset)

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `CHAR_EFFECT_LIST_HEAD` | C+7Fh | proven | `EFFECT_LIST_NODE.md` | "C+7Fh/C+81h of a character record is a far pointer, null or the first node of a singly linked list" | offset word at +7Fh, segment word at +81h |
| `CHAR_FIELD_10Eh` | C+10Eh | unknown | `U5E_ENTRY2_0123_SOURCE_GATE.md` | "the `+011C` and `+010E` field names remain raw here" |  |
| `CHAR_FIELD_11Ch` | C+11Ch | unknown | `U5E_ENTRY2_0123_SOURCE_GATE.md` | "the `+011C` and `+010E` field names remain raw here" |  |
| `CHAR_FIELD_11Bh` | C+11Bh | conflict | `NINE_MORE_ROUTINES_IDENTITIES.md`; `formats/DOS_CHARACTER_EDITOR_LAYOUT.csv` | "`C+11Bh`, the current hit points" / "party_strength_input_a,unsigned byte,game-valid range UNVERIFIED,UNVERIFIED,SLOT_A_PARTY_INPUT.md: PARTYSTRENGTH input; no current-HP claim" | two merged documents disagree; kept as an address |

## Effect list node fields (N+offset)

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `NODE_EFFECT_NUMBER` | N+0 | proven | `EFFECT_LIST_NODE.md` | "The effect number. `OVL_009E_0E52` stores it at +0EDFh" |  |
| `NODE_FIELD_1` | N+1 | unknown | `EFFECT_LIST_NODE.md` | "A word that `OVL_009E_0E52` stores at +0EE8h. Its meaning is not shown here" |  |
| `NODE_FIELD_3` | N+3 | unknown | `EFFECT_LIST_NODE.md` | "A byte that `OVL_009E_0E52` stores at +0EFCh. Its meaning is not shown here" |  |
| `NODE_DISPATCH_ON_REMOVE` | N+4 | proven | `EFFECT_LIST_NODE.md` | "Tells `OVL_009E_0026` whether to call the dispatcher first" |  |
| `NODE_NEXT` | N+5 | proven | `EFFECT_LIST_NODE.md` | "Far pointer to the next node, or null" |  |

## Effect numbers

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `EFFECT_21H` | 21h | proven | `U86_CURE_BLINDNESS_2217_CPU.md` | "with target DS:6C95/6C97 and effect key 21h" | the number only; for a meaning see EFFECT_BLINDNESS |
| `EFFECT_37H` | 37h | proven | `U86_HEALING_2E4D_CPU.md` | "calls the lookup with key 37h and the live target" |  |
| `EFFECT_16H` | 16h | proven | `U86_HEALING_2E4D_CPU.md` | "requests effect 16h removal with a null node" |  |
| `EFFECT_BLINDNESS` | 21h | derived | `NINE_MORE_ROUTINES_IDENTITIES.md`; `U1E_CURE_BLINDNESS_0249_CPU.md` | "`OVL_0086_2217` \| "can see" \| Passes the target `DS:6C95/6C97`" / "# U1E +0249 Cure Blindness" | derived from callers: OVL_0086_2217 (Cure Blindness, text 'can see') and OVL_001E_0249 (Cure Blindness) both remove effect 21h; no document states the meaning |
| `EFFECT_POISON` | 37h | derived | `U1E_NEUTRALIZE_POISON_0751_CPU.md`; `U86_SLOW_POISON_185B_CPU.md` | "# U1E +0751 Neutralize Poison" / "# U86 Slow Poison caller at +185B" | derived from callers: OVL_001E_0751 (Neutralize Poison) and OVL_0086_185B (Slow Poison caller) both use effect 37h; no document states the meaning |

## Constants

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `ANSWER_YES` | 59h | proven | `U1E_CURE_BLINDNESS_0249_CPU.md` | "A hit or uppercase Y from the notice reaches +00BF" | the answer byte 'Y'; the code starts it at 59h and calls the next step only while it is still 59h |
| `CURE_PRICE` | 03E8h | proven | `U1E_CURE_BLINDNESS_0249_CPU.md` | "with the price word 1000" |  |

## Literals in the code segment (CS offsets)

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `LITERAL_IS_CURED` | CS:1078h (unit 9Eh) | proven | `SEVEN_OVERLAY_ROUTINES_IDENTITIES.md` | "`OVL_009E_1081` \| 1078h \| `is Cured`" |  |
| `LITERAL_CAN_SEE` | CS:220Fh (unit 86h) | proven | `NINE_MORE_ROUTINES_IDENTITIES.md` | "`OVL_0086_2217` \| 220Fh \| `can see`" |  |
| `LITERAL_IS_HEALED` | CS:2E43h (unit 86h) | proven | `NINE_MORE_ROUTINES_IDENTITIES.md` | "`OVL_0086_2E4D` \| 2E43h \| `is Healed`" |  |
| `LITERAL_022Ch` | CS:022Ch (unit 1Eh) | unknown | `U1E_CURE_BLINDNESS_0249_CPU.md` | "Two Pascal literals used by" | the text is not quoted here |
| `LITERAL_023Ah` | CS:023Ah (unit 1Eh) | unknown | `U1E_CURE_BLINDNESS_0249_CPU.md` | "Two Pascal literals used by" | the text is not quoted here |

## Routines

| Name | Address | Confidence | Source | Quoted text | Note |
|---|---|---|---|---|---|
| `effect_list_find` | RES_00BA_2199 | proven | `EFFECT_LIST_NODE.md` | "searches the list of a record for the first node whose byte +0 equals a key byte" |  |
| `effect_list_remove` | OVL_009E_0026 | proven | `EFFECT_LIST_NODE.md` | "So it removes a node from the list only if the pointer is in that list" | far stub 00B0:002A, local entry +0026h |
| `effect_list_append` | OVL_009E_0E52 | proven | `EFFECT_LIST_NODE.md` | "allocates nine bytes and appends the node" |  |
| `effect_dispatch` | OVL_009E_0000 | proven | `EFFECT_LIST_NODE.md` | "The dispatcher `OVL_009E_0000`, stub `00B0:0025`, calls handler n" |  |
| `remove_effect_with_message` | OVL_009E_1081 | proven | `NINE_MORE_ROUTINES_IDENTITIES.md` | "it searches the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) of that record for the key, has the node removed and returns 1, or returns 0" | far stub 00B0:006B; the message is the Pascal literal before the routine |
| `str_load` | RES_0AF8_0B0B | proven | `U86_CURE_BLINDNESS_2217_CPU.md` | "raw StrLoad copies the eight-byte Pascal literal" |  |
| `display_message` | RES_00BA_1FEB | proven | `U86_CURE_BLINDNESS_2217_CPU.md` | "The relocated :1FEB display boundary receives the string pointer, flag and target" |  |
| `apply_healing` | OVL_009E_175D | proven | `U86_HEALING_2E4D_CPU.md` | "calls the healing helper with mode zero" | far stub 00B0:0089 |
| `roll_dice` | 00B0:0048 | proven | `U86_HEALING_2E4D_CPU.md` | "raw dice supplies 1d4" | the code pushes the count 1 and the sides 4 |
| `cure_confirm` | OVL_001E_0013 | proven | `U1E_CURE_CONFIRM_0013_CPU.md` | "# U1E +0013" | named by the title of its document, 'CURE_CONFIRM' |
| `cure_payment` | OVL_001E_00BF | proven | `U1E_CURE_PAYMENT_00BF_CPU.md` | "# U1E +00BF" | named by the title of its document, 'CURE_PAYMENT' |
| `remove_disease` | OVL_0086_228A | proven | `U86_DISEASE_REMOVAL_228A_CPU.md` | "# U86 disease-removal helper at +228A" | named by the title of its document, 'DISEASE_REMOVAL' |
| `temple_cure_blindness` | OVL_001E_0249 | proven | `U1E_CURE_BLINDNESS_0249_CPU.md` | "# U1E +0249 Cure Blindness" | the temple service; see U86_CURE_BLINDNESS_2217_CPU.md: 'separate from the U1E temple service' |
| `spell_cure_blindness` | OVL_0086_2217 | proven | `U86_CURE_BLINDNESS_2217_CPU.md` | "# U86 +2217 Cure Blindness" | spell ID 37 |
| `spell_healing` | OVL_0086_2E4D | proven | `U86_HEALING_2E4D_CPU.md` | "Spell ID 58 selects DS:6C6C/6C6E." |  |

