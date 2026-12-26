# Packet 7b, part 6: identity arguments for 9 routines

The rows have proposed identities under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). None is here by name alone. The VP approved the division into identities and names on 2026-12-25 (packet 7b, batches 2 to 5; `OVL_005E_2908` in the proposal for 72 further rows). This change gives no credit. Each row stands or falls on its own.

The C headers identify Gemini Helium as the author except for `OVL_005E_2908`, which is by Qwen3.8-Flash-Next Coder. Helium rewrote Qwen's C for `OVL_0031_0B3C` and `OVL_0077_0AB3`. For the unchanged Helium bodies the two static readings are by Claude Opus 5.5 and Opus 5.6, from the same family. The owner's allowance of a second Claude reading applies to Gemini-authored bodies, not to the Qwen row.

For `OVL_005E_2908`, the separate gpt-6.2-sol report covers 44 instructions. It found the planted reversal at C line 79. It also noted that the original reloads the pointer at `+293Ch` and the C does not reload it on that edge; no call or write lies between the two original loads. For `OVL_0086_2C43`, the installed version is the repair from `9d64a96784033dea02e050173a1e808b78232f50`. The two reread reports (gpt-6.2-sol and gpt-6.3-astra) each compare 158 instructions on a planted copy. They record the planted changes and describe exact-read differences separately from changed results. The packet uses the repaired sweep and the 71-case fixture from `768089adaca230131496901549c1f42f72993a67`.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`. Calls into the packed START.EXE are identified against SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_19B0` | [19B0h,1DB1h) | 26F6h | 1025 | 405 | `39928cbb9dda02b9069ac021941cd16d29963c1a2fcaa77f434aafb27db2240c` |
| `OVL_001E_0510` | [0510h,072Eh) | 4A87h | 542 | 170 | `728f4e2488b64cf8f22508094f2772a6bbc5096598a74596f5cf514f79084e76` |
| `OVL_0020_0ECD` | [0ECDh,11ACh) | 644Bh | 735 | 297 | `9175d30ce0903704a6877d1f75e084f7f9785d3d182959b525b4885c52035f4a` |
| `OVL_002F_09DF` | [09DFh,0D30h) | A1E6h | 849 | 310 | `98807fe9b512d51acc9811e9ec8124e74923a1d5aafa51f22e7c7472a3a6159e` |
| `OVL_0031_0B3C` | [0B3Ch,0F4Fh) | B6FCh | 1043 | 353 | `1b4b161741c25c8f2f8c7e2411619b4b43ccc5472863253d82ffeed135ea1b13` |
| `OVL_0038_2122` | [2122h,23A4h) | 10D7Dh | 642 | 238 | `b8164fbffd36f9a082e39d53adcaf1b970e771b4f5d46b07fd29ee2176695f76` |
| `OVL_005E_2908` | [2908h,298Ah) | 15103h | 130 | 44 | `4ab8fee2738dbc71a8566a89ae3edf4c3c171da1ee83cb8e708db9a6977ae2ed` |
| `OVL_0077_0AB3` | [0AB3h,0D20h) | 21AEDh | 621 | 243 | `31fa8bdc67e6ca44cc4b66fc017e5686dd4eed86c15bed1ca5a95ada9ad94187` |
| `OVL_0086_2C43` | [2C43h,2DF8h) | 29C5Bh | 437 | 158 | `f11d0e11061e114b00ddac3a13f6264f05b471a48fd9ceb6d82096fb0267c5f5` |

## Factor 1: reached from game code

The direct sites below are reached instructions in the caller's body; far sites have a relocation on the segment word. A stored handler reference is shown separately from a call.

| Function | Caller or installer and site | Caller status |
|---|---|---|
| `OVL_001C_19B0` | near, `OVL_001C_2F2D` +3098h | game_verified |
| `OVL_001E_0510` | near, `OVL_001E_09D7` +0BD7h | game_evidenced, strict credit without a game identity |
| `OVL_0020_0ECD` | near, `OVL_0020_1527` +1569h | game_evidenced, strict credit |
| `OVL_002F_09DF` | near, `OVL_002F_031A` +03AAh | game_evidenced |
| `OVL_0031_0B3C` | near, `OVL_0031_000F` +01E6h | game_evidenced, strict credit |
| `OVL_0038_2122` | near, `OVL_0038_23A4` +23BBh; near, `OVL_0038_23C2` +23D9h | game_or_other_library_unresolved, strict credit; game_or_other_library_unresolved, strict credit |
| `OVL_005E_2908` | far (stub `0068:0084`), `OVL_0031_10D7` +11F6h; near, `OVL_005E_0C6A` +0CA4h | game_evidenced, strict credit; game_evidenced, strict credit without a game identity |
| `OVL_0077_0AB3` | far (stub `0085:0039`), `OVL_001E_0D09` +0DCAh; far (stub `0085:0039`), `OVL_0020_0ECD` +1036h; far (stub `0085:0039`), `OVL_0023_053E` +0639h; far (stub `0085:0039`), `OVL_002F_031A` +03B9h; far (stub `0085:0039`), `OVL_0068_0989` +0A4Dh, +0C65h; far (stub `0085:0039`), `OVL_006A_1E6F` +1F82h; far (stub `0085:0039`), `OVL_006C_0161` +03A4h | game_evidenced, strict credit; game_evidenced; game_evidenced, strict credit; game_evidenced; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_0086_2C43` | `OVL_0086_3413` `+3705h` stores stub `0096:0124` into `DS:6C64h` | game_verified, strict credit |

## Factor 2: operates on documented game state

“C” means a character record, not necessarily the routine's argument. The addresses are offsets in the routine's unit. Undocumented fields are identified so they can be checked; their meanings are not part of the argument.

| Function | What it does | State it reads or changes |
|---|---|---|
| `OVL_001C_19B0` | Populates the treasure totals and item list on a script path. | Writes two words of an indexed entry at `DS:67F4` (`+19E4h`, `+19E8h`; the seven dword totals in [OVL_007F_0A88_CPU.md](OVL_007F_0A88_CPU.md)). Tests both words of the item-list head `DS:6810/6812` (`+1AA9h`, `+1AACh`); one file-path arm stores a head (`+1ABBh`, `+1ABEh`), and the arm with a nonzero previous head writes the link at node +2Ah/+2Ch (`+1B13h`, `+1B17h`). [U1C_CLEARMONSTERS_125D.md](U1C_CLEARMONSTERS_125D.md) and [OVL_0023_0239_CPU.md](OVL_0023_0239_CPU.md) document the head and link. |
| `OVL_001E_0510` | Runs the temple's Raise Dead option. | Reads the active character from `DS:5D92/5D94` (`+0517h`, `+051Ah`; [DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)). The byte `C+10Ch` is tested against 6 and 1 (`+0539h`, `+0545h`); this comparison selects a path, not a new meaning for the byte. After the service accepts and the eligibility byte is nonzero, writes 1 to `C+11Bh`, 0 to `C+10Ch`, and 1 to `C+10Dh` (`+05E5h`, `+05EFh`, `+05F9h`; [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv), [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). The following nonzero check can permit decrementing displayed CON at `C+14h` (`+0603h`, `+060Eh`; [DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)). |
| `OVL_0031_0B3C` | Selects and carries out an action for a combatant. | Follows the character runtime pointer at `C+108h` (`+0B6Eh`; [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). On the candidate-selection path it checks character bytes `C+10Dh` and `C+10Eh` separately (`+0C91h`, `+0C9Ch`); those fields are used in the [party count](RESIDENT_PARTY_COUNT.md) and [zero predicate](RESIDENT_CHARACTER_FIELD_ZERO.md). The word pair at `DS:6716/6718` is pushed for the call of stub `03DB:0039`, which leads to `03C2:0422` ([U3C2_ENTRY5_0422.md](U3C2_ENTRY5_0422.md)) (`+0D17h`, `+0D1Bh`, `+0D1Fh`); [U3C6_1298_RECORD.md](U3C6_1298_RECORD.md) documents the pointer. The bytes at `DS:443C`, `DS:443D` and `DS:443E` are written at entry (`+0B42h`, `+0B47h`, `+0B4Ch`); no meaning for those cells is needed here. |
| `OVL_0077_0AB3` | Builds and dispatches the character View menu. | Reads the active character at `DS:5D92/5D94` (`+0AD1h`, `+0AD4h`) and, when testing which choices to offer, reads through the separate display pointer `DS:4716/4718` (`+0B5Ah`; both in [DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)). Offers Items when the item-list pointer `C+C8h`/`C+CAh` is nonzero (`+0B5Eh`, `+0B63h`; [OVL_0023_0239_CPU.md](OVL_0023_0239_CPU.md)). The Trade path can be suppressed by the mode byte `DS:49F3` (`+0BEAh`; [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)). |
| `OVL_0038_2122` | Runs the level-drain handler and emits its result text. | C is its pointer argument. Both callers take it from the far pointer at `+0Ah/+0Ch` behind `+108h` of their record argument (`OVL_0038_23A4` +23A7h to +23B9h, `OVL_0038_23C2` +23C5h to +23D7h); [U38_EFFECT_SLOT_IDENTITIES.md](U38_EFFECT_SLOT_IDENTITIES.md) and [U38_HANDLER_1935.md](U38_HANDLER_1935.md) describe this chain to the target of an effect. On its reduction path decrements `C+32h` and `C+11Bh` only when their respective bytes are nonzero (`+2274h`, `+227Eh`, `+2298h`, `+22A3h`; [CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)). At `+231Ch` it decrements an indexed byte among the level-display slots beginning at `C+96h` ([DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)); that is a separate path from the conditional zero store at `+2309h`. It also increments `C+74h` at `+21F1h` and `C+75h` at `+22ABh`; their meanings are not needed here. |
| `OVL_002F_09DF` | Prompts for the combat Move/Attack direction and dispatches the selected path. | Follows the combatant's runtime pointer `C+108h` (`+0A7Dh`; [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). The byte it reads at runtime-record +06h (`+0A82h`) is the one formatted alongside the move-left prompt; the ending path separately clears that byte if it is below two (`+0D16h`, `+0D25h`). It tests the character byte `C+10Dh` after each of two different calls (`+0C9Ah`, `+0CC7h`); [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md) documents its use as a count predicate. |
| `OVL_0020_0ECD` | Runs the treasure menu, with choices that depend on availability and the active character. | Reads the active-character pointer `DS:5D92/5D94` (`+0F42h`, `+0F55h`, `+0F6Dh`; [DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)). It searches the 21 bytes `C+17h` to `C+2Bh` for 5 and 0Bh (`+0F48h`, `+0F5Bh`, index 0 to 14h); a hit opens the path that can offer Detect. No meaning is asserted for the bytes. On the G and O paths calls the credited character selector (`+116Fh`, `+118Ch`; [U77_ACTIVE_SELECT_27DF.md](U77_ACTIVE_SELECT_27DF.md)), then fetches the active pointer again (`+1174h`, `+1178h`, `+1191h`, `+1195h`). |
| `OVL_0086_2C43` | Runs the restoration path announced with “is restored”. | Loads the target-list head `DS:6C95/6C97` (`+2C49h`, `+2C4Ch`; [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md), [U86_SPIRITUAL_HAMMER_19C3_CPU.md](U86_SPIRITUAL_HAMMER_19C3_CPU.md)). When `C+74h` is nonzero, adds to the upper-limit byte `C+32h` and the byte it limits, `C+11Bh` (`+2C83h`, `+2C8Dh`; [CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)). At `+2D98h` increments the byte indexed from `C+96h` using the saved slot index. When the scan supplied the index, it selects one of the level-display bytes ([DOS_CHARACTER_DISPLAY_FIELDS.md](../formats/DOS_CHARACTER_DISPLAY_FIELDS.md)). The meanings of `C+74h` and `C+75h` are not asserted. |
| `OVL_005E_2908` | Finds the largest qualifying value across the party list. | Reads the party head `DS:5D96/5D98` (`+2912h`, `+2915h`) and follows each record's far link at `C+104h`/`C+106h` (`+2969h`, `+296Eh`; [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). A matching `C+10Eh` byte and nonzero `C+10Dh` select the path that calls near `005E:0123` (`+2935h`, `+293Fh`, `+294Eh`; [RESIDENT_CHARACTER_FIELD_ZERO.md](RESIDENT_CHARACTER_FIELD_ZERO.md), [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). Compares the returned value after halving it as an unsigned value (`+2953h`, `+295Bh`); does not assign a new meaning to either condition byte. |

## Checks

Coverage below means every instruction was visited by at least one case that returned, not just by a refused-call case. Original bytes run in Unicorn and outside calls are stubbed. FLAGS are compared whole at every outside call and on return. The processor leaves AF undefined after a shift; the checker takes the value as Unicorn leaves it (0).

| Routine | Cases, returning-case instruction coverage | Refused calls | Memory sets (whole case / between calls) | Compiler checks | Branch directions not seen |
|---|---|---|---|---|---|
| `OVL_001C_19B0` | 175 cases; 405 instructions | all 27 sites | 31 differing cases / 32 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_001E_0510` | 76 cases; 170 instructions | all 6 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0031_0B3C` | 123 cases; 353 instructions | all 32 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0077_0AB3` | 98 cases; 243 instructions | all 29 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0038_2122` | 80 cases; 238 instructions | all 21 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_002F_09DF` | 107 cases; 310 instructions | all 30 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0020_0ECD` | 81 cases; 297 instructions | all 29 sites | no difference / 1 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0086_2C43` | 71 cases; 158 instructions | all 4 sites | 58 differing cases / 64 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_005E_2908` | 25 cases; 44 instructions | all 2 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |

Fixture number types: `integer-case audit: files=9, cases=836, integers=50222, errors=0`. Keys in a JSON object and the hex byte payloads are text by schema; `null` on `stop` is the no-stop sentinel.

C smoke test: `dos16 handlers: 26093 checks, 0 failed`.

### Read-set differences

The other six rows have no read- or write-set difference. A stretch runs from entry or an outside return to the next outside call or routine return. The differences below change which plain-RAM reads happen, not any register, FLAGS or memory byte at an outside call or return.

- `OVL_001C_19B0`: reads missing from 31 of 43 returning cases per whole case and 32 of 43 per stretch. For `[BP-1]`, original `+1B48h` writes and `+1B4Bh` reads (stretch 9 `0xE7FFD`, stretch 14 `0x36FFD`). For `[BP-63h]`, `+1B6Eh` writes and `+1B71h` reads (stretches 10 and 14 `0xE7F9B`, stretch 15 `0x36F9B`). For `[BP-64h]`, `+1B8Dh` writes and `+1B90h` reads (stretch 11 `0xE7F9A`, stretch 16 `0x36F9A`), or `+1BCAh` writes and `+1BCDh` reads (stretch 12 `0xE7F9A`). For `[BP-62h]`, `+1C65h` writes and `+1C68h` reads (stretch 11 `0xE7F9C`). The C keeps the byte just written. Each original write and read pair has no intervening write or call.
- `OVL_0020_0ECD`: one extra read in case 46, stretch 16, `[BP-2]` at `0xE2102`. C line 168 reads the byte before the combined test; the original tests `[BP-1]` at `+10A9h` and branches around the `[BP-2]` read at `+10AFh` when the first byte is nonzero. The C uses the byte only on the path that reads it in the original, with no write or call between the early load and that decision. In case 46 the original skips the read in this stretch; it read the same byte earlier, so the whole-case sets agree.
- `OVL_0086_2C43`: 58 of 67 returning cases differ per whole case and 64 of 67 per stretch. The missing read is `[BP-7]` (`0x36FF7`, `0xE7FF7`, `0xE20FD`) in stretches 0, 1, 7, 8, 9, 10 and 12: `+2CD3h` writes it, and `+2CD6h` and `+2CDFh` read it on the traced paths with no intervening write or call; the C keeps the value. The extra reads appear in stretches 0–39. The C reads the low table word at `DS:[DI+409Bh]` (line 124) before testing the high word; the original reads it at `+2D0Ch` only on the high-equal path from `+2D03h`. For the low bound `[BP-Bh..BP-Ah]` (e.g. `0x36FF3/4`, `0xE7FF3/4`, `0xE20F9/A`), C lines 130 and 191 read before the signed-high comparison; the original reads at `+2D3Bh` and `+2DB1h` only when the high words compare equal. The earlier loads from plain RAM are used only where the original reads those low words. No write or call occurs between the C loads and the corresponding original reads when taken. The original bound stores at `+2CB2h` and `+2D80h` are not themselves differences; the sets of bytes written agree.

## Single changes to the C

The pinned sweeps have 2,701 single changes: 2,337 reported by their checker, 70 that did not compile, and 294 to account for below. The repaired sweep for `OVL_0086_2C43` includes the three new reloads. Of its 224 mutations, 21 have grounds inherited from unchanged lines of the old sweep; the texts below name the lines of the repaired file. One of them (line 115) had hit its time limit in the repaired sweep; run again alone it ended with no difference. Mutations of the three added lines were detected by the repaired sweep except for removing the reload at C line 90. Added case 71 agrees with the original on unchanged C and detects that removal at the first outside call. In `OVL_002F_09DF`, case 96 detects raising the loop bound at C line 318. This is distinct from increasing the table declaration at line 316. In `OVL_0038_2122`, cases 77–80 show why each corresponding pointer reload matters: the preceding write through the record pointer changes a byte of the saved pointer itself. This is a test input, not a claim about placement in play.

| Ground | Changes |
|---|---:|
| case | 65 |
| claim-read | 120 |
| endless | 13 |
| flags-safe | 23 |
| instruction-read | 1 |
| read | 9 |
| same-code | 62 |
| unused-element | 1 |

`case` means an added case exposed the single change in the packet-local replay. `case-prior` means an earlier recorded run exposed it, but the packet-local replay is not recorded here. `same-code` uses the comparison after GCC's tree optimizations with opaque memory operations (`-O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize`); each number in that class was checked not to modify a table declaration or initializer. `flags-safe` means the original sets the flags again before use. `endless` is a repeated loop state, not a timeout. `read` and `instruction-read` are recorded instruction-level reasons. `claim-read` is a written claim decided by a blind reading with planted false claims, not a proof. `layout` holds only under the stated disjoint placement; artificial overlap is outside that limit and the change is open there. `open` has no settlement. `unused-element` is separate from same-code: the two reads of the direction table are both in the loop with indices 0 through 7, so the ninth element added by the size change is never read.

| Routine | Line of the C file | Settled by | Text |
|---|---|---|---|
| `OVL_001C_19B0` | 220, 225, 226, 231, 234, 236, 237, 241, 242, 246, 248, 256, 258, 260, 261, 265 | same-code |  |
| `OVL_001C_19B0` | 266 | claim-read | reader: line 266: FLAGS rewritten by cmp 9 or cmp 0x0A at 267 (fuzzed) |
| `OVL_001C_19B0` | 376 | flags-safe |  |
| `OVL_001C_19B0` | 185 | claim-read | reader: line 185: AX already equals [bp-67] (0 from line 182, or loaded at 205), no call between (fuzzed) |
| `OVL_001C_19B0` | 280 | claim-read | reader: line 280: AL already = mode stored at 373 and read at 375, no call between (fuzzed) |
| `OVL_001C_19B0` | 302 | claim-read | reader: line 302: AL overwritten by push_al(1) at line 66 or by line 311 before any call (fuzzed) |
| `OVL_001C_19B0` | 316 | claim-read | reader: line 316: AX already = [bp-61], written at 313/333 with no call between (fuzzed) |
| `OVL_001E_0510` | 57, 62, 121, 124, 143, 159, 177, 188, 196, 213, 219, 227 | same-code |  |
| `OVL_001E_0510` | 213 | claim-read | reader: 213 flags are overwritten by xor8 at 216 or cmp8 at 227; the branch tests denom |
| `OVL_001E_0510` | 60 | claim-read | reader: 60 DI/ES are already loaded from [bp-10Dh] at 55, with no write in between |
| `OVL_001E_0510` | 61 | claim-read | reader: 61 the same byte was read at 56, with no write in between |
| `OVL_001E_0510` | 107 | claim-read | reader: 107 flag==0 path returns: cmp8(0,0) gives the same flags as cmp8(59h,59h) at 103; flag!=0 path: xor16 in call_002a sets flags before call |
| `OVL_001E_0510` | 126 | claim-read | reader: 126 AL already equals i (116), and cur_i=[bp-109h]=i |
| `OVL_001E_0510` | 127 | claim-read | reader: 127 AX is already 0002 from 116-117 |
| `OVL_001E_0510` | 131 | claim-read | reader: 131 val>0 (122, same address), so cbw leaves AH=0, and AH was already 0 |
| `OVL_001E_0510` | 135 | claim-read | reader: 135 AH is already 0 (cbw of positive val at 131); sub16 at 136 overwrites flags |
| `OVL_001E_0510` | 144 | claim-read | reader: 144 AL already equals cur_i from 116 |
| `OVL_001E_0510` | 145 | claim-read | reader: 145 AX already cbw(i) from 117 |
| `OVL_001E_0510` | 146 | claim-read | reader: 146 DI/ES same as les at 141, no write in between |
| `OVL_001E_0510` | 150 | claim-read | reader: 150 val>0 and AH already 0 (i<=7), so cbw is a no-op |
| `OVL_001E_0510` | 159 | flags-safe |  |
| `OVL_001E_0510` | 179 | claim-read | reader: 179 DI/ES are the same as the les at 175, with no write in between |
| `OVL_001E_0510` | 186 | claim-read | reader: 186 same as the les at 184, with no write in between |
| `OVL_001E_0510` | 190 | claim-read | reader: 190 same as the les at 186, with no write in between |
| `OVL_001E_0510` | 194 | claim-read | reader: 194 same as the les at 190, with no write in between |
| `OVL_001E_0510` | 204 | claim-read | reader: 204 the pointer bytes [bp-10Dh..-10Ah] are unchanged since the les at 186/194 (only bp-107h/-108h are written) |
| `OVL_001E_0510` | 216 | claim-read | reader: 216 AH is already 0 after the loop (round 7 gives 00xx); flags overwritten by 219 |
| `OVL_001E_0510` | 229 | claim-read | reader: 229 same as the les at 225, with no write in between |
| `OVL_001E_0510` | 237 | claim-read | reader: 237 same as the les at 225/229, with no write in between |
| `OVL_0031_0B3C` | 83 | claim-read | reader: FLAGS: b14=0 -> 394, else 91; both cmp8 before any call |
| `OVL_0031_0B3C` | 91 | claim-read | reader: FLAGS: break -> 394, else 97 |
| `OVL_0031_0B3C` | 97 | claim-read | reader: FLAGS: break -> 394, else 103 |
| `OVL_0031_0B3C` | 124 | claim-read | reader: FLAGS: clear -> xor16 133, else cmp8 129 |
| `OVL_0031_0B3C` | 129 | claim-read | reader: FLAGS: clear -> xor16 133, else or16 139 |
| `OVL_0031_0B3C` | 346 | claim-read | reader: FLAGS: done!=0 -> 382 next round, else 352 |
| `OVL_0031_0B3C` | 352 | claim-read | reader: FLAGS: return -> 382 next round, no call between |
| `OVL_0031_0B3C` | 376 | claim-read | reader: FLAGS: cmp8 382 follows on both branches |
| `OVL_0031_0B3C` | 382 | claim-read | reader: FLAGS: break -> 472, else 385 |
| `OVL_0031_0B3C` | 385 | claim-read | reader: FLAGS: break -> 472, else cmp8 83 |
| `OVL_0031_0B3C` | 394 | claim-read | reader: FLAGS: dead -> 409, else 400 |
| `OVL_0031_0B3C` | 400 | claim-read | reader: FLAGS: cmp8 409 follows; dead uses b3 itself (401) |
| `OVL_0031_0B3C` | 409 | claim-read | reader: FLAGS: break -> 472, else 412 |
| `OVL_0031_0B3C` | 412 | claim-read | reader: FLAGS: break -> 472; else inc8 415 keeps CF, but cmp8 417 sets all six |
| `OVL_0031_0B3C` | 424 | claim-read | reader: inc16 runs only when AL=0, so AX&FF01 = AX&FF00 |
| `OVL_0031_0B3C` | 447 | claim-read | reader: FLAGS: rng=0 falls to cmp8 124, rng!=0 to 449; no call before 124 |
| `OVL_0031_0B3C` | 448 | claim-read | reader: only chooses whether cmp8 449 runs; FLAGS set again at 124, no call between |
| `OVL_0031_0B3C` | 102 | claim-read | reader: b3 already read at 96 from the same address; no write or call between, also with overlap |
| `OVL_0031_0B3C` | 127 | claim-read | reader: ES:DI already loaded at 122 from the same bytes; no write between |
| `OVL_0031_0B3C` | 138 | claim-read | reader: AX already equals the word at bp-11h (written at 119 or 134); the write at bp-0Fh does not touch it |
| `OVL_0031_0B3C` | 175 | claim-read | reader: FLAGS: AL=0 -> cmp8 457, else xor8 180; AL\|AL = AL |
| `OVL_0031_0B3C` | 183 | flags-safe |  |
| `OVL_0031_0B3C` | 224 | claim-read | reader: AL was just stored in that byte at 222 |
| `OVL_0031_0B3C` | 228 | claim-read | reader: AH is 0 since 225 and 227 changes only AL; FLAGS set again by shl16 229 |
| `OVL_0031_0B3C` | 266 | claim-read | reader: FLAGS: return -> cmp8 464, no call between; AL unchanged |
| `OVL_0031_0B3C` | 399 | claim-read | reader: b3 already read at 393 from the same address; no write between, also with overlap |
| `OVL_0031_0B3C` | 408 | claim-read | reader: old done is 0; if a callee set bp-2: not dead -> 406 stores 0, dead -> 404 stores alive=0 and 413 breaks as well; FLAGS 472 |
| `OVL_0031_0B3C` | 423 | claim-read | reader: FLAGS: only CF passes inc16 424; or16 432 sets all, no call between |
| `OVL_0031_0B3C` | 434 | claim-read | reader: ES:DI already loaded at 430 from the same bytes; no write between |
| `OVL_0031_0B3C` | 442 | claim-read | reader: AH is 0 since 437 and 441 changes only AL; CF passes dec16 443, but cmp8 447 sets it |
| `OVL_0031_0B3C` | 478 | claim-read | reader: AL was just stored in that byte at 477 |
| `OVL_0077_0AB3` | 82 | claim-read | reader: FLAGS only; line 85 (0B2D) compares again before any call; line 83 tests v, not FLAGS |
| `OVL_0077_0AB3` | 85, 100, 103, 131, 140 | flags-safe |  |
| `OVL_0077_0AB3` | 136 | claim-read | reader: FLAGS only; next is cmp line 140 (b10d != 0) or cmp line 147 (b10d == 0), no call between |
| `OVL_0077_0AB3` | 147 | claim-read | reader: FLAGS only; next is cmp line 150 (has_b != 0) or cmp line 159 (has_b == 0) |
| `OVL_0077_0AB3` | 257 | claim-read | reader: FLAGS only; flag != 0: cmp line 265; flag == 0: xor8 line 78 sets all six, no call between |
| `OVL_0077_0AB3` | 82 | claim-read | reader: FLAGS only; line 85 (0B2D) compares again before any call |
| `OVL_0077_0AB3` | 95 | claim-read | reader: AH is 0 from line 78 on entry and stays 0: J runs 0..6 (written only by lines 91, 106), 2*J <= 12; CBW never changes AX |
| `OVL_0077_0AB3` | 134 | claim-read | reader: same LES as line 129; only a read and a cmp between, DI, ES and DS:4716 unchanged |
| `OVL_0077_0AB3` | 136 | claim-read | reader: FLAGS only; next is cmp line 140 or cmp line 147 |
| `OVL_0077_0AB3` | 138 | claim-read | reader: same LES as line 129/134; only reads and cmps between |
| `OVL_0077_0AB3` | 147 | claim-read | reader: FLAGS only; next is cmp line 150 or cmp line 159 |
| `OVL_0077_0AB3` | 184 | claim-read | reader: AL is already the key: line 180 stored AL at BP-1, line 181 writes BP-32h/-31h only |
| `OVL_0077_0AB3` | 257 | claim-read | reader: FLAGS only; flag != 0: cmp line 265; flag == 0: xor8 line 78, no call between |
| `OVL_0038_2122` | 136 | claim-read | reader: L136 only visible at return when M37=0: cmp(1,0) and cmp(2,0) give identical flags; otherwise L144 overwrites |
| `OVL_0038_2122` | 144, 162, 199, 205, 213, 221 | same-code |  |
| `OVL_0038_2122` | 205 | claim-read | reader: L205 v32>0: CF=0 either way (dec8 keeps it); then L213 cmp |
| `OVL_0038_2122` | 213 | claim-read | reader: line 214 tests the value itself, not FLAGS. Comparing with 1 instead of 0 leaves another CF when the byte is 0; the decrement of line 217 keeps CF; but the comparison at C line 221 sets all flags again on both paths before any call. |
| `OVL_0038_2122` | 221 | claim-read | reader: L221 CF passes through inc8 L229, but L234 cmp overwrites before any call |
| `OVL_0038_2122` | 133 | read | set_al sets no flags, line 134 stores limit directly rather than AL, and line 135 immediately overwrites AL with 1 before any read or call. |
| `OVL_0038_2122` | 144, 162 | flags-safe |  |
| `OVL_0038_2122` | 146 | read | ES:DI still holds ss:[bp+ARG_P8] from line 142 with no call, memory write, or change to ES:DI in between, and les changes no flags. |
| `OVL_0038_2122` | 171 | claim-read | reader: L171 AH already 0 (cbw of M32=7 at L155); L175 xor redoes the same flags |
| `OVL_0038_2122` | 175 | claim-read | reader: L175 AH already 0 from L171 with identical flags; les/rd8/cwd/idiv keep flags |
| `OVL_0038_2122` | 187 | read | ES:DI still holds ss:[bp+ARG_P8] from line 185 with no call or change to ES:DI (only the stack push in push_al on line 186), and les changes no flags. |
| `OVL_0038_2122` | 189 | read | ES:DI still holds ss:[bp+ARG_P8] from line 187 with no call or change to ES:DI (only the stack push in push_al on line 188), and les changes no flags. |
| `OVL_0038_2122` | 196 | read | set_al sets no flags, line 197 stores inner_lim directly rather than AL, and line 198 immediately overwrites AL with 1 before any read or call. |
| `OVL_0038_2122` | 199 | claim-read | reader: L199 overwritten by L205 or L245 cmp before any call |
| `OVL_0038_2122` | 207 | read | ES:DI still holds ss:[bp+ARG_P8] from line 203 with no call, memory write, or change to ES:DI in between, and les changes no flags. |
| `OVL_0038_2122` | 215 | read | ES:DI still holds ss:[bp+ARG_P8] from line 211 with no call, memory write, or change to ES:DI in between, and les changes no flags. |
| `OVL_0038_2122` | 223 | read | ES:DI still holds ss:[bp+ARG_P8] from line 219 with no call, memory write, or change to ES:DI in between, and les changes no flags. |
| `OVL_0038_2122` | 234 | claim-read | reader: L234 overwritten by L245 cmp (break) or L205 cmp (after inc8) |
| `OVL_0038_2122` | 293 | read | ES:DI still holds ss:[bp+ARG_P8] from line 289 with no call, memory write, or change to ES:DI in between, and les changes no flags. |
| `OVL_002F_09DF` | 134 | claim-read | reader: l134: only runs inc16 when AL==0, so ax&0xFF01 == ax&0xFF00; same value and same flags |
| `OVL_002F_09DF` | 171 | claim-read | reader: l171 flags: if hit>0, xor8 (l175) sets all six before the call; if hit==0, cmp8(tile) l187 sets them; branches use C values |
| `OVL_002F_09DF` | 203, 298 | same-code |  |
| `OVL_002F_09DF` | 302 | claim-read | reader: l302 flags: if break, cmp8(m6,2) l339 sets them; otherwise cmp8(key,0x0D) l304; branch on C value |
| `OVL_002F_09DF` | 316 | unused-element | only reads dir_keys[i] in the loop with 0 <= i < 8; new element [8] is not read |
| `OVL_002F_09DF` | 171 | claim-read | reader: l171 removed: xor8 l175 or cmp8(tile) l187 sets all flags before any call |
| `OVL_002F_09DF` | 187 | claim-read | reader: l187 removed, tile==0 path: the flags left are from cmp8(hit=0,0), the same as cmp8(tile=0,0); if tile!=0, xor8 l213 sets them, with no call before it |
| `OVL_002F_09DF` | 203, 298 | flags-safe |  |
| `OVL_002F_09DF` | 302 | claim-read | reader: l302 removed: cmp8(m6,2) l339 or cmp8(key,0x0D) l304 sets flags first |
| `OVL_002F_09DF` | 310 | instruction-read | At +0AC8h, AL is stored to the frame key byte. There is no intervening call or write to AL or that byte before +0ACBh reloads it, so removing the reload retains the stored value. |
| `OVL_002F_09DF` | 319 | claim-read | reader: l319 removed: cmp8(dir,8) l329 sets flags before any call; dir comes from C compares |
| `OVL_0020_0ECD` | 112, 118, 122, 132, 137, 141, 149, 228 | same-code |  |
| `OVL_0020_0ECD` | 118 | flags-safe |  |
| `OVL_0020_0ECD` | 136 | claim-read | reader: L136 AL=idx from L126 and LOC_IDX is unchanged (no writes/calls) |
| `OVL_0020_0ECD` | 140 | claim-read | reader: L140 same ES:DI (same AX, same 5D92 pointer) as L128-130, so val is equal |
| `OVL_0020_0ECD` | 148 | claim-read | reader: L148 AL already idx; the L147 write is at bp-10Ch, not bp-10Ah |
| `OVL_0020_0ECD` | 213 | claim-read | reader: L213 AL was stored to LOC_KEY at L328 and key reads it back |
| `OVL_0020_0ECD` | 231 | claim-read | reader: L231 f==0: cmp(0,0) equals the flags of key=='P' compare; f!=0: L344 cmp overwrites before any call/return |
| `OVL_0020_0ECD` | 297 | claim-read | reader: L297 found is 0/1; found=1 means the loop ended on cmp(1,0) (L122) or cmp(15h,14h) (L118), same flags; found=0 goes to the L304 cmp |
| `OVL_005E_2908` | 50 | claim-read | reader: 2908 l.50: AX already equals [bp-7] (l.104/106 on the first pass, l.90/92 later) |
| `OVL_005E_2908` | 61, 79 | flags-safe |  |
| `OVL_005E_2908` | 77 | claim-read | reader: 2908 l.77: AL was just stored at bp-3 (l.75) |
| `OVL_005E_2908` | 82 | claim-read | reader: 2908 l.82: AL still holds [bp-3] from l.77 (only CMP in between) |
| `OVL_005E_2908` | 115 | claim-read | reader: 2908 l.115: AL was just stored at bp-1 (l.114) |
| `OVL_0086_2C43` | 118 | claim-read | reader: only FLAGS change, the branch uses val; FLAGS set again by cmp8 line 121 or 156 |
| `OVL_0086_2C43` | 118, 138, 156 | same-code |  |
| `OVL_0086_2C43` | 60 | claim-read | reader: ES:DI still from line 171; only a read and cmp8 between |
| `OVL_0086_2C43` | 65 | claim-read | reader: ES:DI still from line 60, no write between |
| `OVL_0086_2C43` | 67 | claim-read | reader: AH already 0 (62); FLAGS set again by add8 line 76 |
| `OVL_0086_2C43` | 73 | claim-read | reader: AL was just stored to bp-5 and read back as q (70-72) |
| `OVL_0086_2C43` | 74 | claim-read | reader: ES:DI still from line 65; the write at bp-5 is next to the pointer, not in it |
| `OVL_0086_2C43` | 79 | claim-read | AL is not used: line 82 adds the variable q, which line 78 has read again; AL is set again at line 85 before any call. (AL can differ from q when the write before hit [BP-5].) |
| `OVL_0086_2C43` | 85, 91 | claim-read | AL is not used: lines 88 and 94 use the variable q, which lines 84 and 90 have read again; AL is set again at line 91, or at line 110 or 181, before any call. (AL can differ from q when the write before hit [BP-5].) |
| `OVL_0086_2C43` | 115 | claim-read | reader: AX overwritten before any use: table_off 29/31, 110/111 in the next round, or 181/182 after the loop |
| `OVL_0086_2C43` | 121, 156 | flags-safe |  |
| `OVL_0086_2C43` | 127 | claim-read | reader: Both table_off calls use the same saved index bytes with no intervening write. The following word loads replace AX and DX, and the next comparison sets FLAGS. |
| `OVL_0086_2C43` | 196 | claim-read | reader: ES:DI still from line 188; only reads and compares between |

### Blind-claim packs used here

Counts in the last column are claims used here, not total claims in the pack. Plant counts are whole-pack results.

| Pack | Reader | Plants found | Claims used here |
|---|---|---|---|
| `a-c15` | Claude Opus 5.5 | 7/7 | 5 |
| `a-c16` | Claude Opus 5.5 | 7/7 | 20 |
| `a2-c5` | Claude Opus 5.5 | 11/11 | 4 |
| `a2-c8` | Claude Opus 5.5 | 11/11 | 14 |
| `a2-c9` | Claude Opus 5.5 | 10/10 | 7 |
| `b-c17` | Claude Opus 5.6 | 7/7 | 12 |
| `b2-c21` | Claude Opus 5.6 | 10/10 | 46 |
| `b2-c6` | Claude Opus 5.6 | 9/9 | 12 |

None of `cl-fin-a`, `cl-fin-b`, `cl-fin-c` or `cl-find` supplied a claim for this packet.

## Not verified

Prior-proof replays have completed for 9 of 9 rows. One replay each of `OVL_0031_0B3C` and `OVL_0020_0ECD` reached its time limit, which establishes no result; both changes rest on the ground in the table. GitHub runs full CI.


## Limits

- An outside routine must return with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- These are static identity arguments and synthetic checker cases. They do not show that each path is taken in play.
- The memory comparison concerns sets of addresses, not the number of reads. Artificial layout overlaps are outside the pinned layout only where the listed addresses show that restriction.
- Nothing is claimed about an outside routine beyond the documents cited.
