# 00BA:0BB8 equipment rebuild: the readied weapon sets attack and damage

This note supports a one-line correction in
[equipment.c](../../src/game/party/equipment.c):
`rebuild_equipment_and_derived_fields` (`RES_00BA_0BB8`) now calls
`update_attack_and_damage_from_weapon` (`RES_00BA_0000`). It compares native C
with the repository's recovered forms of the original. **No original
instruction ran for it, and no gameplay was observed.** It claims no credit,
count or original-byte parity, and every review hold stays.

## What was missing

The recovered rebuild always calls `00BA:0000`, with return address `0ED7h`:
after the Dexterity part of armor and the unarmed Strength step, before it
walks the items. Without a readied weapon that routine writes nothing. With
one it sets the attack rating and the primary attack's dice and modifier from
the weapon's table row, the character's Strength and Dexterity, the item's
bonuses and the elf bonus.

Native had the routine, but nothing called it. A character with a readied
weapon therefore kept the unarmed base values.

## Tests

| Test | Cases | Before | After |
| --- | ---: | ---: | ---: |
| Native rebuild against the recovered one, states fixed beforehand | 1,450 | 1,236 differ | 0 differ |
| Five mismatches recorded earlier for this place | 5 | 5 differ, as recorded | 0 differ |
| Native weapon routine alone against the recovered one | 1,251,354 | not changed | 0 differ |
| Independent reviewer, whole rebuilds with a readied weapon | 276,918 | 276,918 differ | 0 differ |
| Independent reviewer, weapon routine alone | 1,132,808 | not changed | 0 differ |

The author's first and third tests ran at `-O0`, `-O2` and with address and
undefined-behaviour sanitizers, his second at `-O0` and `-O2`. Both attacks
were compared in every state. A hundred rebuilds in a row give one state, and
putting the weapon away gives the unarmed values again. All table rows were
made up; no game data was used.

## Limits

- Covered: Strength 0 to 25, exceptional Strength 0 to 100, item types 0 to
  128. Outside the Strength range `00BA:11EA` returns an unset byte in the
  original and 0 in native. Characters whose readied weapon allows the Strength
  bonus now reach that routine from here too.
- A large negative weapon modifier can wrap to a high number, in native and in
  the recovered form alike: the damage, and also the attack rating. With a base
  of 40, a modifier of -45 stores 251. Whether real items go that low was not
  checked.
- The large-target dice step was run on both sides; attack rolls were not.
- The other known differences of the rebuild remain: base armor of `80h` and
  above, and armor sums above 127.
- No whole-game run was made.
