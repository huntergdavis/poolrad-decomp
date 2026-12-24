# Seven routines with C on main: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md), for routines whose C was merged earlier without one. That C has since been rewritten to be easier to read; the arguments did not change. Their strict credit rests on the checker, `tests/recovered/check_dos16_handlers.py`, which runs the original instructions. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001E_0751` | [0751h,081Eh) | 4CC8h | 205 | 77 | `9a1cc69bbec57645539fe423b37b86849852122db0127ae77ff4b0442451d7ae` |
| `OVL_001E_083A` | [083Ah,090Ah) | 4DB1h | 208 | 72 | `f4f7c1f5b84c156e916b4562f8ae228bfc4a87255386daddfec368889997717e` |
| `OVL_0038_0FAC` | [0FACh,101Dh) | FC07h | 113 | 41 | `7fdce32e9c2572752ae62a3d0dab47f6aec34c857b3e0dfe380465a981b1bce9` |
| `OVL_0038_2866` | [2866h,28A5h) | 114C1h | 63 | 26 | `1a1e48462a2f074b55cadd681c95ee727bd3257aa4d9babb6c4fc3f511fa03d9` |
| `OVL_0038_28BF` | [28BFh,2901h) | 1151Ah | 66 | 27 | `b07f5ed32c9976fa08b3c3b1bb8d6b084a9cc3124ee5f6b326851223d9afc304` |
| `OVL_009E_1656` | [1656h,173Dh) | 2C540h | 231 | 93 | `6fbc9894259b2fbe43f1529305dc80c62eadc9cb0e882b12cb12c39d8836d48b` |
| `OVL_03C6_02D5` | [02D5h,03A0h) | 30A0Fh | 203 | 87 | `8d55da12dd956adfe6c2e2eee7859597616bc35cd4959614dd456162e489ff40` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)). Both have strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_2866` | +36B9h | `DS:69C0h` | none | `0041:01CE` | 86 |
| `OVL_0038_28BF` | +36C6h | `DS:69C4h` | none | `0041:01D3` | 87 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001E_0751` | near, `OVL_001E_09D7` +0BCCh | `game_evidenced` |
| `OVL_001E_083A` | near, `OVL_001E_09D7` +0BE2h | `game_evidenced` |
| `OVL_0038_0FAC` | near, `OVL_0038_1086` +10BAh; near, `OVL_0038_2901` +290Eh; near, `OVL_0038_2BC8` +2C08h | strict credit; `game_or_other_library_unresolved`; strict credit |
| `OVL_009E_1656` | far (stub `00B0:0084`), `OVL_0038_1AAA` +1B39h, +1B70h; far (stub `00B0:0084`), `OVL_0038_1BA8` +1C6Ch; far (stub `00B0:0084`), `OVL_0038_1E77` +1FC5h; far (stub `00B0:0084`), `OVL_0086_08C3` +0A63h; far (stub `00B0:0084`), `OVL_0086_1658` +17C5h; far (stub `00B0:0084`), `OVL_0086_206F` +21E7h; near, `OVL_009E_0AE7` +0BE1h, +0C30h | strict credit; strict credit; strict credit; `game_evidenced`; `game_evidenced`; strict credit; `game_evidenced` |
| `OVL_03C6_02D5` | far (stub `03E0:0034`), `OVL_002F_01F6` +02EAh; far (stub `03E0:0034`), `OVL_005E_20C3` +23CFh; far (stub `03E0:0034`), `OVL_005E_2DFA` +321Ah, +329Dh; far (stub `03E0:0034`), `OVL_005E_3389` +3405h; far (stub `03E0:0034`), `OVL_005E_3558` +378Ch; near, `OVL_03C6_0996` +0A8Ah | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_or_other_library_unresolved`; `game_evidenced`; `game_evidenced` |

## Factor 2: operates on documented game state

"C" is a character record. `C+BFh`, the party slot, and `C+C8h` and `C+108h`, runtime pointers, are in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv). In the handlers of unit 0x38, C is the record at `[BP+0Ch]` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)).

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001E_0751` | "Neutralize Poison" | Asks `RES_00BA_2199` for a node with key 37h in the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) of the active character `DS:5D92`. If there is none, loads "is not poisoned." and calls unit 0x1E `+0013`; ends unless that returns 59h. Loads "Neutralize Poison" and passes 3E8h to `+00BF`; ends unless that returns 59h. Sets `DS:681F` to 1, calls `00B0:002A`, the routine that removes a node, three times for the active character with a null pointer and the keys 37h, 16h and 0Fh, so that it searches the list for the key ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)), and sets `DS:681F` to 0 | +0767h..+077Eh; +0785h..+07A9h; +07ABh..+07CCh; +07CEh..+0815h |
| `OVL_001E_083A` | "Remove Curse" | Walks the list whose head is `C+C8h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the active character `DS:5D92` by the pointer at +2Ah of each node, and stops after the first node whose byte +36h is not 0; [OVL_0023_0239_CPU.md](OVL_0023_0239_CPU.md) describes this list of 63-byte records. If there is no such node, asks `RES_00BA_2199` for a node with key 24h in the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)); if there is none either, loads "is not cursed." and calls unit 0x1E `+0013`, and ends unless that returns 59h. Loads "Remove Curse" and passes 0DACh to `+00BF`. If that returns 59h, writes the pointer to the active character into the first entry of the target list `DS:6C95` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) and calls `0096:004D` | +084Fh..+0890h; +0892h..+08C5h; +08C9h..+08F1h; +08F3h..+0901h |
| `OVL_0038_0FAC` | Test with the text "Avoids it" | Ends if the two link words `C+CCh` and `C+CEh` ([RESIDENT_CHARACTER_LINK_FLAGS.md](RESIDENT_CHARACTER_LINK_FLAGS.md)) of the active character `DS:5D92` are 0. Passes the active character and the pointer at `[BP+8]` to `00BA:255B` and ends if that returns at most 1. Passes 1 and 64h to `00B0:0048` and ends if the byte that returns is above the byte at `[BP+6]`. Otherwise passes the pointer, "Avoids it", 0Ah and 1 to `00BA:16EC`, sets `DS:6818` to 0 and `DS:6822` to FFh and lowers `DS:6823` by 1 | +0FB2h..+0FC0h; +0FC2h..+0FD7h; +0FD9h..+0FE7h; +0FE9h..+1013h |
| `OVL_0038_2866` | Unit 0x38 effect handler | Passes C and its byte `C+32h` ([CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)) to `00B0:008E`. If that returns 0, passes C, 66h, byte +3 behind the pointer at `[BP+8]` and 1 to unit 0x38 `+001F`, and stores the low byte of what that returns in a frame byte that it does not read again | +286Ch..+287Ah; +287Fh..+289Ch |
| `OVL_0038_28BF` | Unit 0x38 effect handler | Sets byte +4 behind the pointer at `[BP+8]` to 0. When the handler is called with a node of the effect list, that is the byte that tells `OVL_009E_0026` whether to call the dispatcher as it removes the node ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). Passes C, 3 and 0 to `03E0:007F`, then C, 3 and "Turns gaseous and escapes" to `00B0:0057` | +28C5h..+28C8h; +28CDh..+28D9h; +28DEh..+28F6h |
| `OVL_009E_1656` | Appends a node to the effect list, after removing a node with the same key under a condition | Copies up to 28h characters of the text behind `[BP+6]` to the frame. Stores the byte at `[BP+14h]`, the key, in the latch `DS:6817` ([U38_CLEAR_CYCLE_2E08_CPU.md](U38_CLEAR_CYCLE_2E08_CPU.md)) and passes 9 and the record at `[BP+16h]` to unit 0x9E `+02FA`. If the latch is then 0, or if the byte at `[BP+0Ah]` is not 0 and the one at `[BP+0Ch]` is 1, passes the record, "is Unaffected", 0Ah and 1 to `00BA:16EC` and ends. Otherwise asks `RES_00BA_2199` for a node with the key in the record's effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). If there is one, compares its word +1 with the word w at `[BP+12h]`: if w is 0, or if the node's word is not 0 and w is above it, passes the record, the key and the node to `+0026`, which removes it ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). Then passes the record, the key, w and two bytes to `+0E52`, the append routine ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md)). If the text is not empty, passes the record, 1 and the text to `00BA:1FEB` and calls `00BA:17E3` | +165Ch..+167Fh; +1682h..+16B0h; +16B8h..+16CEh; +16D0h..+16FDh; +1700h..+1716h; +1719h..+1732h |
| `OVL_03C6_02D5` | Passes on what belongs to one record slot | Subtracts the bytes +2 and +3 behind the pointer `DS:6716` from the bytes at `[BP+8]` and `[BP+6]` and passes the low bytes of both results, and 0, to unit 0x3C6 `+052B`. Passes the two argument bytes and two frame addresses to `+04BE`; s is the byte it stores at the first. If s is not 0, loads the far pointer to a record stored at `DS:65B9` + 4 * s ([U3C6_SLOT_GETTERS_CPU.md](U3C6_SLOT_GETTERS_CPU.md)). If `+071A` returns nonzero for it and 0, passes the bytes at `DS:604A` + s and `DS:6092` + s, byte +9 behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), 0 and the party slot `C+BFh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) to `03E9:0039` | +02DBh..+030Fh; +0312h..+032Ch; +032Eh..+034Ah; +034Ch..+0395h |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_001E_0751` | 072Eh | `is not poisoned.` |
| `OVL_001E_0751` | 073Fh | `Neutralize Poison` |
| `OVL_001E_083A` | 081Eh | `is not cursed.` |
| `OVL_001E_083A` | 082Dh | `Remove Curse` |
| `OVL_0038_0FAC` | 0FA2h | `Avoids it` |
| `OVL_0038_28BF` | 28A5h | `Turns gaseous and escapes` |
| `OVL_009E_1656` | 1648h | `is Unaffected` |

## Checks

`check_dos16_handlers.py ROW` passes for all seven, with every instruction reached by cases that run to the end.

Each of 567 changes to the C was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Changes |
|---|---|
| The checker reports a difference | 529 |
| The changed C never ends: its loop comes back to an identical state | 1 |
| The changed C does not compile | 23 |
| Not noticed | 14 |

SHA-256 of the result file: `017dca7341407785a7fdd269a0f561aab57eb4c2693879f902224f966ed4b3ca`. The endless one is in the loop of `OVL_001E_083A`: a pass had exactly the registers and the 1 MiB of RAM of an earlier one, with no outside call between.

The 14, by line of the C file (11 lines; on 3 of them both the constant and the statement went unnoticed). The statements stay in the C because the original has them.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001E_0751` | 70 | AL keeps its value; the comparison on line 75 sets FLAGS again before use |
| `OVL_001E_0751` | 75 | If the byte is 0, AL was 0 too, and the `OR` on line 70 left the same FLAGS; if not, FLAGS are set again before use. The FLAGS are those of the checker's model: a processor may leave AF undefined after `OR`. |
| `OVL_001E_083A` | 51 | AX already holds this value; the write of the segment word on line 48 or 71 does not touch the offset word |
| `OVL_001E_083A` | 57, 63 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_001E_083A` | 67 | Reload of a pointer that is still in ES:DI; the write on line 65 does not touch the stored pointer |
| `OVL_001E_083A` | 75 | If the byte is 0, the loop ended at the null pointer, and the `OR` on line 52 left the same FLAGS; if not, FLAGS are set again before use. The FLAGS are those of the checker's model: a processor may leave AF undefined after `OR`. |
| `OVL_009E_1656` | 96 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_009E_1656` | 100 | Reload of a pointer that is still in ES:DI; nothing is written in between |
| `OVL_03C6_02D5` | 106 | The index at `[BP-3]` is still in DI and in the variable. It would matter only if the push on line 104 had changed that byte |
| `OVL_03C6_02D5` | 116 | Doing it again gives the same offset and FLAGS, and the next line loads DI anew. It would matter only if a push since line 109 had changed the byte at `[BP-3]` |

## Limits

- `OVL_001E_0751` reads no field itself: it uses the effect list only through the search and the removal routine.
- `OVL_0038_28BF` changes a node only when it is called with one. Its other callers are not traced here.
- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- `OVL_009E_1656` enters `+0E52` with SP 4Eh below its own entry SP. The limit of `+0E52` for the entry SPs 000Eh, 000Fh, FFFEh and FFFFh is therefore one of `OVL_009E_1656` for 005Ch, 005Dh, 004Ch and 004Dh. [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md) asks for this window; it was not run. The game's own stack does not reach it ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md), "Reachability").
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
