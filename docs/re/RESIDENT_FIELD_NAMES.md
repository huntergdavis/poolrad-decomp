# Character and item fields in resident segment 00BA

The [catalogue](../readable/names.csv) identifies 21 field accesses in 12
registered DOS16 handlers. Each change names one local enum member and its
one executable use. The enum values, pointer loads, helper calls and argument
order stay the same. A field key includes **the routine and the far-pointer
argument**: the same displacement can name unrelated data.

## Instruction witnesses

The site is the original instruction, not a C line number. The middle column
gives the stack slot of the pointer and then the displacement from ES:DI,
both hexadecimal. R and W denote reads and writes; 8 and 16 are widths in
bits. The catalogue has the source quotations, corroborating uses and types.
Its nine new terms and twelve `same_as` links yield 17 distinct C identifiers
in this selection. A link reuses a term, not an assumption of pointer identity.

| Rank | Site | Pointer and field | Access | Local name |
| ---: | --- | --- | --- | --- |
| 151 | `RES_00BA_0000:01F0` | `BP+6 +117` | W8 | `PR_CHARACTER_DAMAGE_DIE_SIDES` |
| 152 | `RES_00BA_0000:0031` | `BP+6 +2D` | R8 | `PR_CHARACTER_BASE_ATTACK_RATING` |
| 153 | `RES_00BA_01FB:0257` | `BP+6 +32` | R8 | `PR_ITEM_MODIFIER` |
| 154 | `RES_00BA_01FB:0217` | `BP+6 +37` | R16 | `PR_ITEM_UNIT_ENCUMBRANCE` |
| 155 | `RES_00BA_01FB:0228` | `BP+A +72` | R8 | `PR_CHARACTER_BASE_MOVEMENT_RATE` |
| 156 | `RES_00BA_0282:0330` | `BP+E +33` | R8 | `PR_ITEM_SAVING_THROW_MODIFIER` |
| 157 | `RES_00BA_03A0:03B8` | `BP+6 +102` | R16 | `PR_CHARACTER_ENCUMBRANCE` |
| 158 | `RES_00BA_0973:0985` | `BP+C +32` | R8 | `PR_CHARACTER_MAXIMUM_HP` |
| 159 | `RES_00BA_0BB8:0E3C` | `BP+6 +101` | W8 | `PR_CHARACTER_SAVING_THROW_MODIFIER` |
| 160 | `RES_00BA_0BB8:0FFE` | `BP+6 +112` | W8 | `PR_CHARACTER_ALTERNATE_ARMOR_RATING` |
| 161 | `RES_00BA_0BB8:0E5C` | `BP+6 +11C` | W8 | `PR_CHARACTER_MOVEMENT_RATE` |
| 162 | `RES_00BA_0BB8:0E64` | `BP+6 +2D` | R8 | `PR_CHARACTER_BASE_ATTACK_RATING` |
| 163 | `RES_00BA_0BB8:0E55` | `BP+6 +72` | R8 | `PR_CHARACTER_BASE_MOVEMENT_RATE` |
| 164 | `RES_00BA_0BB8:0E45` | `BP+6 +A9` | R8 | `PR_CHARACTER_BASE_ARMOR_RATING` |
| 165 | `RES_00BA_10E6:10EF` | `BP+6 +13` | R8 | `PR_CHARACTER_DEXTERITY` |
| 166 | `RES_00BA_1168:1171` | `BP+6 +13` | R8 | `PR_CHARACTER_DEXTERITY` |
| 167 | `RES_00BA_11EA:1212` | `BP+6 +16` | R8 | `PR_CHARACTER_STRENGTH_SUFFIX` |
| 168 | `RES_00BA_1282:129C` | `BP+6 +AA` | R8 | `PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED` |
| 169 | `RES_00BA_1325:133F` | `BP+6 +AA` | R8 | `PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED` |
| 170 | `RES_00BA_1816:181F` | `BP+C +10D` | R8 | `PR_IS_CHARACTER_ACTIVE_IN_COMBAT` |
| 171 | `RES_00BA_1816:1830` | `BP+C +10E` | R8 | `PR_CHARACTER_COMBAT_SIDE` |

## Why the distinctions matter

* **Item or character?** In `01FB`, BP+6 supplies the item and BP+A the
  character. The unsigned item weight at +37 selects a movement bracket;
  a nonzero modifier at item +32 can permit an increase. The lightest
  bracket copies the character's base rate. By contrast, `0973` uses +32
  on its BP+C character as the HP threshold. The [healing and display
  evidence](CHARACTER_FIELD_032.md) identifies maximum HP. Neither this
  threshold nor the character's total load at +102 in `03A0` is an item
  field.
* **Source or destination?** In `0BB8`, one `copy_character_byte` call
  reads +72 at 0E55 and writes +11C at 0E5C. Those are separate keys.
  The adjacent copies name only the sources +A9 and +2D, not the working
  destinations +111 and +110. The fixed +112 write at 0FFE is the low byte
  of the last three terms' sum minus two, not an indexed source counter.
  `0000` reads the same base attack term; its damage die sides at +117
  come from the unchanged `DS_558C` column, not the count or modifier.
* **Contribution or total?** In `0282`, the helper reads signed item +33
  via BP+E and adds it to character +101 via BP+12. Only its source changes
  name here. The +101 access in `0BB8` is a reset; the separate saving-throw
  path reads the cumulative value at `OVL_009E_0D63:0D96`.
* **Inputs or results?** `10E6` and `1168` read the unsigned Dexterity score,
  not the adjustment. `11EA` consults the Strength suffix in the 18 branch;
  the observed partition does not establish a legal range. The adjacent
  +10 observation and guess remain. In `1282` and `1325`, nonzero +AA
  permits the Strength adjustment, with zero skipping the mapping.
* **State or side?** `1816` tests activity before comparing side with one.
  The [counting path](RESIDENT_PARTY_COUNT.md) uses the side as an index,
  not a Boolean. Neither lower-case local was renamed.

Four existing catalogue quotations moved with the affected C tokens. The
other existing catalogue cells are unchanged. Regenerating the
[unknown index](unknown_names.csv) removes only the 21 resolved observations
(492 to 471). All 37 observations added in 14 of the 19 new handlers in
[batches 8 and 9](READABLE_BATCH_8_9.md) remain. Every retained observation,
including any guess, keeps its line number and order. The [ledger](readable_c.csv)
still counts 771 of 771 routines as readable, including 33 with A-LIMITED
scope. No registration, fixture or credit changes.

## Checks and limits

At base `02a38f9a753157dc3446750eaa128af95325711a`, GCC 15.2.0
(x86_64-linux-gnu) produced **12/12 SAME at -O2** and **12/12 SAME at -O0**
using the unchanged [comparator](../../tools/readable/same_code.py).
The two inputs had independent source and header roots. Per-compilation
dependency sets matched and all shared headers were byte-identical.
All 12 pairs were compiled afresh with the batches 8 and 9 version of
`dos16_handlers.h` on both sides (SHA-256
`7f6fb0658708103c12233f88c4cf8a35894dd1b3de4c237e5da4188ab0a1e2fe`).
The deciding comparison is C11 -O2; -O0 is diagnostic. The comparison
covers allocated sections, relocations and nonlocal symbols, not arbitrary
linker behavior or a different compiler.

The CLI also matched the real pairs for `01FB` and `0BB8`. In disposable
copies, changing item +37 to +36 produced DIFFERENT at `.text+0x25E`;
swapping the +72 and +11C copy arguments produced DIFFERENT at
`.text+0x24DE`. These controls test offsets and direction, not the meanings
of the names.

The [registered checker](../../tests/recovered/check_dos16_handlers.py)
passed 330 original-byte full-state cases across the 12 handlers.
The checker still reports the unrun start `0F3F` in `RES_00BA_0BB8`.
Separately, five of the 12 handlers retain **A-LIMITED** branch directions
in the ledger: `01FB`, `03A0`, `0BB8`, `1168` and `11EA`. Passing the
registered cases does not close those gaps or establish gameplay parity.

To repeat the comparisons on this isolated change, run from its clean head.
The CLI can share the checkout's include paths here because no header changed.
The optional per-row checker requires the original game files.

```sh
set -eu
base=02a38f9a753157dc3446750eaa128af95325711a
git diff --quiet "$base" HEAD -- '*.h' tools/readable/same_code.py
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
git diff --name-only "$base" HEAD -- 'src/recovered/*.c' > "$tmp/files"
test "$(wc -l < "$tmp/files")" -eq 12
while IFS= read -r file; do
    git show "$base:$file" > "$tmp/base.c"
    python3 -B tools/readable/same_code.py "$tmp/base.c" "$file" --cc gcc
done < "$tmp/files"
```
