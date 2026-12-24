# Seven overlay routines with C on main: one identity argument, and names without one

One of the seven has an identity argument under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). For the other six nothing documented was found; the VP approved them by name as rows without a game identity ([CREDIT_WITHOUT_IDENTITY.md](CREDIT_WITHOUT_IDENTITY.md)). Each row stands or falls on its own. The C was merged earlier and does not change here.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_0038_017F` | [017Fh,01C3h) | EDDAh | 68 | 31 | `62eda393ae8de0e238aba4c49606f91f4604171887ff26c3dd2695a381139fe8` |
| `OVL_0038_12FB` | [12FBh,133Fh) | FF56h | 68 | 29 | `350c468c5c14d41f120f72f8ae62746b6e837767389a38ff1fabc1c956a8aeda` |
| `OVL_0038_1699` | [1699h,16BBh) | 102F4h | 34 | 17 | `26dcadfce0b6eea4f5c1f898eb4eae5ddba59c48914064cf0c9a946f1dcf14ff` |
| `OVL_0038_16E6` | [16E6h,170Bh) | 10341h | 37 | 18 | `26319a64c3724af34e74edb22250387fe28a05e17d3be802e26ef2db1f2bbcee` |
| `OVL_0038_2EDA` | [2EDAh,2F4Bh) | 11B35h | 113 | 47 | `e75c9f7ebfcd4235a1a5a11b6d77ae544c0bd64a3c3f8ade8c5fac454757ecd3` |
| `OVL_005E_0C6A` | [0C6Ah,0D23h) | 13465h | 185 | 72 | `73556f6acaf5e6c51888d04d8b0a1fe24f59528cd287f824231450fcc1e6f869` |
| `OVL_009E_1081` | [1081h,10E4h) | 2BF6Bh | 99 | 41 | `a75691411c86d02b21a163db942f0564c574b6ab4f97f4cecb4b90c6c5b4c0fc` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0038_31A2` stores the effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)) and has strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_017F` | +31CCh | `DS:6838h` | none | `0041:0039` | 5 |
| `OVL_0038_12FB` | +3422h | `DS:68F0h` | none | `0041:00F2` | 42 |
| `OVL_0038_1699` | +34FFh | `DS:6934h` | none | `0041:0133` | 55 |
| `OVL_0038_16E6` | +3519h | `DS:693Ch` | none | `0041:013D` | 57 |
| `OVL_0038_2EDA` | +380Bh | `DS:6A28h` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +3818h | `DS:6A2Ch` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +3825h | `DS:6A30h` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +384Ch | `DS:6A3Ch` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +3859h | `DS:6A40h` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +3873h | `DS:6A48h` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +388Dh | `DS:6A50h` | none | `0041:024B` | 111 |
| `OVL_0038_2EDA` | +389Ah | `DS:6A54h` | none | `0041:024B` | 111 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_005E_0C6A` | far (stub `0068:0039`), `OVL_002F_09DF` +0C39h; far (stub `0068:0039`), `OVL_0031_07F2` +096Dh | `game_evidenced`; `game_evidenced` |
| `OVL_009E_1081` | far (stub `00B0:006B`), `OVL_0086_136E` +139Dh; far (stub `00B0:006B`), `OVL_0086_2217` +2228h; far (stub `00B0:006B`), `OVL_0086_228A` +22A4h, +22BCh, +2300h; far (stub `00B0:006B`), `OVL_0086_2540` +2551h; far (stub `00B0:006B`), `OVL_0086_2764` +27DFh; far (stub `00B0:006B`), `OVL_0086_2E02` +2E13h; far (stub `00B0:006B`), `OVL_0086_2E4D` +2E5Eh | strict credit; `game_evidenced`; `game_or_other_library_unresolved`; strict credit; `game_or_other_library_unresolved`; strict credit; `game_evidenced` |

The status is that of [function_backlog_reconciliation.csv](function_backlog_reconciliation.csv), before this credit. The identity of `OVL_009E_1081` lifts two of its callers, `OVL_0086_228A` and `OVL_0086_2764`, in [overlay_classification.csv](overlay_classification.csv) from `game_or_other_library_unresolved` to `game_evidenced`, because they call a routine that is now verified.

## Factor 2: operates on documented game state

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_009E_1081` | "is Cured" | Asks `RES_00BA_2199` for the node with the key at `[BP+6]` in the effect list of the record at `[BP+8]` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)); the search writes the pointer to the frame cell `[BP-5]`. If there is one, passes the record and "is Cured" to `00BA:16EC`, passes the record, the key and that node to `OVL_009E_0026`, which removes it from the list, and returns 1. Otherwise returns 0 | +1087h..+10A1h; +10A3h..+10BEh; +10C3h..+10D4h; +10D7h..+10DBh |

## Without a game identity, by name

In the handlers of unit 0x38 the record is the pointer at `[BP+0Ch]`, in `OVL_005E_0C6A` the one at `[BP+6]`.

| Name | Looked for, not found |
|---|---|
| `OVL_0038_017F` | Passes the record and a text to `00BA:16EC`, and the record with constants to `00B0:0052`. Reads no field and no DS address |
| `OVL_0038_12FB` | Passes the record to three routines. It reads one byte, +3 behind `[BP+8]`. When the handler is called with a node of the effect list, that is a node field, but [EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md) does not show its meaning |
| `OVL_0038_1699` | Passes the record and what `00B0:0048` returns for 2 and 8 to unit 0x38 `+15EB`. Reads no field and no DS address |
| `OVL_0038_16E6` | Passes the record and what `00B0:0048` returns for 1 and 9, plus 0Ah, to unit 0x38 `+15EB`. Reads no field and no DS address |
| `OVL_0038_2EDA` | Passes the record on. It reads one byte, +3Dh behind `[BP+8]`. Such a pointer is not a node ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)), and no merged document defines the record |
| `OVL_005E_0C6A` | Halves the byte that unit 0x5E `+0123` returns for the record, compares it with the one that `+2908` returns, shows one of two texts and passes the record on. Reads no field and no DS address |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_0038_017F` | 016Fh | `starts to train` |
| `OVL_005E_0C6A` | 0C4Fh | `Got Away` |
| `OVL_005E_0C6A` | 0C58h | `Escape is blocked` |
| `OVL_009E_1081` | 1078h | `is Cured` |

### `OVL_009E_1081`: the node is one of the record's list

[EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md) asks a caller that hands `OVL_009E_0026` a pointer to show that the key is byte +0 of the node and that the node is in that record's list.

- The search and the removal get the same record, `[BP+8]/[BP+0Ah]` (+108Bh, +108Eh and +10C3h, +10C6h), and the same key, `[BP+6]` (+1091h and +10C9h). The body does not write to either.
- The pointer for the removal, `[BP-3]` and `[BP-5]` (+10CDh, +10D0h), is the one the search wrote through the address given at +1095h. The removal runs only if the search returned a nonzero AL (+109Fh).
- Two calls run in between: `0AF8:0B0B` at +10B3h, which copies the text to the buffer at `[BP-0Eh]`, and `00BA:16EC` at +10BEh, which gets the record and the text. From `[BP-0Eh]` to the pointer at `[BP-5]` there are 9 bytes. The byte at 1078h is 08h and the eight characters of "is Cured" follow, so the text takes 9 bytes and ends just before the pointer. `00BA:16EC` uses the address of the text once, as the source of a copy into its own frame (16F3h..1702h). The routines it calls are not traced here.

## Checks

`check_dos16_handlers.py ROW` passes for all seven, 308 cases, with every instruction reached by cases that run to the end.

The C and the cases are those of #2350. That PR changed the C one change at a time and explains every change that the checker does not notice: [U_MIXED_HELIUM_4_IDENTITIES.md](U_MIXED_HELIUM_4_IDENTITIES.md).

## Limits

- `OVL_0038_017F` and `OVL_0038_2EDA` enter `+0E52` of unit 0x9E, through `00B0:0052`, with SP 22h and 16h below their own entry SP. The limit of `+0E52` for the entry SPs 000Eh, 000Fh, FFFEh and FFFFh is therefore one of `OVL_0038_017F` for 0030h, 0031h, 0020h and 0021h, and of `OVL_0038_2EDA` for 0024h, 0025h, 0014h and 0015h. [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md) asks for this window; it was not run. The game's own stack does not reach it ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md), "Reachability").
- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
