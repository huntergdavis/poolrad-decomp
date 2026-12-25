# One template for a family: unit 38h effect entries

Families are found by `tools/readable/families.py` ([FAMILIES.md](FAMILIES.md)). The point: do the readable work once per family, not once per routine. Here is one family done, to show the method. It is a demonstration, not a claim about the game: nothing here says what the entries mean.

## The family

Five unit 38h entries, in two shapes (similarity 0.97 inside each, 3-gram Dice, see FAMILIES.md):

| Shape | Members | What the code does | What differs |
|---|---|---|---|
| "call a near routine with the record pointer and one byte" | `OVL_0038_165D`, `OVL_0038_1671`, `OVL_0038_170B` | pushes the record's far pointer from the frame, puts one byte in AL, pushes AX, calls near `1545`, returns with `RETF 0Ah` | the entry offset, the byte (0, 4, 0FEh) and the return offset after the call |
| "roll dice, then call a near routine with the result" | `OVL_0038_1699`, `OVL_0038_16E6` | rolls dice through `00B0:0048` (count and sides), clears AH, optionally adds a bonus, pushes the result and a mode byte, calls near `15EB`, returns with `RETF 0Ah` | entry offset, dice (2 and 8 against 1 and 9), a bonus (none against +0Ah), the mode byte (0 against 0FEh), the two return offsets |

## The template

`include/poolrad/readable/family_u38_entries.h` holds the code once, as two macros: `U38_RECORD_VALUE_ENTRY` and `U38_DICE_THEN_NEAR_ENTRY`. The parameters are exactly the things in the "what differs" column plus the near routine and the frame slot of the record pointer. The macros expand to the original's own text (the helpers inside are the macros `PUSH_FAR_POINTER_AT` and the like), so nothing about the machine code is left to chance.

Each member is then one invocation, for example `src/readable/families/overlay_u38_handler_1671_dos16.c`:

```c
DOS16_CALL_NEAR(1545)

U38_RECORD_VALUE_ENTRY(ovl_0038_1671, 0x1671u, call_near_1545, 0x04, 0x1681, 0x00C, 0x0A)
```

and `OVL_0038_16E6`:

```c
U38_DICE_THEN_NEAR_ENTRY(ovl_0038_16e6, 0x16E6u, call_near_15EB, 1, 9, 1, 0x000A, 0xFE, 0x16FA, 0x1707, 0x0C, 10)
```

## Proof

Every member compiles to the same machine code as its recovered original: five of five SAME at `-std=c11 -O2` ([PILOT.md](PILOT.md), the rows `families/...`). `-O0` is DIFFERENT for all of them, as for the pilot; `-O2` is the proof. The bonus switch needed no special case: `if (HAS_BONUS)` with a constant 0 disappears before code generation, so the member without a bonus has exactly the original's instructions.

## What it costs and what it saves

- Five routines of 28 to 51 lines become five lines plus 60 lines of template. The saving is small here because the family is small; the near families of the corpus are larger when the rule is looser (FAMILIES.md: 72 routines in 34 families at Dice 0.80).
- The names of the parameters are the only documentation the template carries. No game meaning is given to the byte or to the dice: the identity documents for these entries ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](../re/OVERLAY_UNIT38_EFFECT_ENTRIES.md)) do not name them either.
- The template works because the members are alike in every operation. The tool, not the template, decides each member: a member that differs in one extra instruction gets its own `if (FLAG)` parameter, or stays outside the family.
