# DS:681B: the current spell ID

This document defines one global byte. It claims no function identity and no credit.

**Definition.** `DS:681B` holds the ID of the spell being resolved. `OVL_0086_0C20` stores it, uses it as the index into the table of spell handlers, and clears it when the handler returns.

## Evidence from the original bytes

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x86 code starts at file offset 27018h.

| Unit 0x86 | Effect |
|---|---|
| +0EACh..+0EAFh | loads the byte argument `[BP+0Eh]` and stores it in `DS:681B` |
| +0EB2h..+0EBBh | reads `DS:681B`, zero-extends it and multiplies it by 4 |
| +0EBDh | calls the far pointer at `DS:[6B84h + 4*ID]` |
| +0EC1h | stores 0 in `DS:681B` after the handler returns |

Span +0EACh..+0EC6h: 26 bytes, SHA-256 `63cb83e4e260a942cd5e951bb4a556fb3a764a6beac0952874c23e350abf6bc4`. In the lift, the two stores are at `src/recovered/batch16c/vm_ovl_0086_0c20_cpu.c:1075` and `:1107`.

**The table holds the spell handlers.** Credited `OVL_0086_3413` ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)) installs the far pointers in cells `DS:6B88..6C93`, which are IDs 1 to 67. A retained capture of the original game casting Detect Magic, spell ID 5, reached the handler at +10E9h with return address +0EC1h, the instruction after this dispatch ([U86_DETECTION_10E9_CPU.md](U86_DETECTION_10E9_CPU.md)).

**Other access.** A search of the code of all 34 overlay units in GAME.OVR for the literal address 681Bh finds three stores: the two above, and one in `OVL_0038_1E77`, which writes 0Ah at +1F70h ([U38_HANDLER_1E77.md](U38_HANDLER_1E77.md)). The search does not cover START.EXE, which is packed, or stores through a computed address. `OVL_0038_09C0` (merged model, not credited) returns when the byte is 0, which agrees with 0 meaning that no spell is being resolved ([OVL_0038_09C0_CPU.md](OVL_0038_09C0_CPU.md)).

## Slot arithmetic for the 16 same-shape handlers

Stub offset = `20h + 5*entry`. Spell ID = (cell - `6B84h`) / 4. "Store" is the installer instruction in `OVL_0086_3413` that writes the cell's offset word. Each handler reads `DS:681B` itself, 6 bytes after its entry. A handler with several IDs is one callable.

| Handler | Stub | Spell ID(s) | Store(s) |
|---|---|---|---|
| `OVL_0086_10E9` | `0096:006B` | 5, 11, 18, 22, 29 | +3474h, +34C2h, +351Dh, +3551h, +35ACh |
| `OVL_0086_1123` | `0096:0070` | 6, 7, 16, 17, 52, 53, 54 | +3481h, +348Eh, +3503h, +3510h, +36D7h, +36E4h, +36F1h |
| `OVL_0086_1162` | `0096:0075` | 8 | +349Bh |
| `OVL_0086_1499` | `0096:0098` | 19 | +352Ah |
| `OVL_0086_17E9` | `0096:00AC` | 24 | +356Bh |
| `OVL_0086_1822` | `0096:00B1` | 25 | +3578h |
| `OVL_0086_1A16` | `0096:00C5` | 30, 50 | +35B9h, +36BDh |
| `OVL_0086_1A4F` | `0096:00CA` | 31 | +35C6h |
| `OVL_0086_1ACC` | `0096:00D4` | 33 | +35E0h |
| `OVL_0086_225D` | `0096:00ED` | 38 | +3621h |
| `OVL_0086_234C` | `0096:00F7` | 40 | +363Bh |
| `OVL_0086_2604` | `0096:0106` | 44 | +366Fh |
| `OVL_0086_263D` | `0096:010B` | 45 | +367Ch |
| `OVL_0086_2F99` | `0096:013D` | 61 | +374Ch |
| `OVL_0086_302A` | `0096:0147` | 63 | +3766h |
| `OVL_0086_30A2` | `0096:0156` | 67 | +379Ah |

## Limits

- Static reading, apart from the one capture cited above. The meanings of IDs other than 5 are not established here.
- This does not cover the unit 0x38 effect records, or what the shared worker at +08C3h does with the ID.
