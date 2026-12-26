# Packet 13 — character creation

`OVL_006C_056C` only. Zero credit. No independent PR verdict, unreachable entry, or accounting change.

Assembly base `eacafab7289d8ba7b289737260e3f3d6de2e1eee`, finished on main `74d9971ce7def107c028d27115d27431a34260ad`; later merges of main (last `4b98275781ba597d6c838c3af7473bd9b26c54e1`) changed only the registration lists and shared files; source packet `e46a06145` (packet 8, base 7). The assembly was started by a `gpt-6.2-sol` lane and finished by `claude-sonnet-5-6`. The checker validates the original media before checking the body hash. No original game media or listing is included.

## Body

| Routine | Media span | File offset | Bytes / instructions | SHA-256 | Readable C |
| --- | --- | --- | --- | --- | --- |
| `OVL_006C_056C` | GAME.OVR (unit 006Ch): [056Ch,1ED2h) | 019EEBh | 6502 / 2498 | `fc589eb7e79e56ad3f70e015e71b1f68ba4d86e8535031783aaefd0fcdd491b5` | [overlay_u6c_handler_056c_dos16.c](../../src/recovered/overlay_u6c_handler_056c_dos16.c) |

## Who wrote and read the C

| Part | C author | Reader | Receipt | Report time (UTC) | Instruction starts read (inclusive) | Plants found |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Gemini Helium | `Claude Fable 5.2` | `af-e056C-1` | 2026-12-26T02:32:02Z | +0B9Fh–+0DCCh (182 instructions) | 2/2 |
| 1 | Gemini Helium | `gpt-6.2-sol` | `bs-e056C-1` | 2026-12-26T02:24:28Z | +0B9Fh–+0DCCh (182 instructions) | 2/2 |
| 2 | Gemini Helium | `Claude Fable 5.2` | `af-e056C-2` | 2026-12-26T02:42:59Z | +0EDEh–+1233h (321 instructions) | 2/2 |
| 2 | Gemini Helium | `claude-opus-5-6` | `b-h056C-2` | 2026-12-26T12:33:40Z | +0EDEh–+1233h (321 instructions) | 2/2 |
| 3 | Gemini Helium | `Claude Fable 5.2` | `af-e056C-3` | 2026-12-26T02:32:47Z | +120Eh–+1675h (439 instructions) | 2/2 |
| 3 | Gemini Helium | `gpt-6.2-sol` | `bs-e056C-3` | 2026-12-26T02:36:00Z | +120Eh–+1675h (439 instructions) | 2/2 |
| 4 | Gemini Helium | `Claude Fable 5.2` | `af-e056C-4` | 2026-12-26T02:59:16Z | +165Dh–+1A86h (416 instructions) | 2/2 |
| 4 | Gemini Helium | `gpt-6.2-sol` | `bs-e056C-4` | 2026-12-26T02:46:11Z | +165Dh–+1A86h (416 instructions) | 2/2 |
| 5 | Gemini Helium | `Claude Fable 5.2` | `af-e056C-5` | 2026-12-26T03:10:42Z | +1A6Bh–+1ED1h (418 instructions) | 2/2 |
| 5 | Gemini Helium | `gpt-6.2-sol` | `bs-e056C-5` | 2026-12-26T02:44:34Z | +1A6Bh–+1ED1h (418 instructions) | 2/2 |

The table above is the later reading of five stretches that had changed. The whole body had been read before that, on an earlier version of the C (before its repair):

## Earlier reading of the whole body

| Part (of 6) | Reader | Receipt | Report time (UTC) | Instruction starts read (inclusive) | Plants found | Text read |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `Claude Fable 5.2` | `af-k006C056C-1` | 2026-12-26T01:49:07Z | +056Ch–+0980h (424 instructions) | 2/2 | earlier C |
| 1 | `gpt-6.2-sol` | `bs-k006C056C-1` | 2026-12-26T01:23:20Z | +056Ch–+0980h (424 instructions) | 2/2 | earlier C |
| 2 | `Claude Fable 5.2` | `af-k006C056C-2` | 2026-12-26T01:50:19Z | +0966h–+0DEDh (430 instructions) | 2/2 | earlier C |
| 2 | `gpt-6.2-sol` | `bs-k006C056C-2` | 2026-12-26T01:35:24Z | +0966h–+0DEDh (430 instructions) | 2/2 | earlier C |
| 3 | `Claude Fable 5.2` | `af-k006C056C-3` | 2026-12-26T00:59:36Z | +0DCEh–+122Bh (431 instructions) | 2/2 | earlier C |
| 3 | `gpt-6.2-sol` | `bs-k006C056C-3` | 2026-12-26T00:47:20Z | +0DCEh–+122Bh (431 instructions) | 2/2 | earlier C |
| 4 | `Claude Fable 5.2` | `af-k006C056C-4` | 2026-12-26T01:32:25Z | +120Eh–+1675h (439 instructions) | 2/2 | earlier C |
| 4 | `gpt-6.2-sol` | `bs-k006C056C-4` | 2026-12-26T01:22:31Z | +120Eh–+1675h (439 instructions) | 2/2 | earlier C |
| 5 | `Claude Fable 5.2` | `af-k006C056C-5` | 2026-12-26T01:17:32Z | +165Dh–+1A86h (416 instructions) | 2/2 | earlier C |
| 5 | `gpt-6.2-sol` | `bs-k006C056C-5` | 2026-12-26T01:21:22Z | +165Dh–+1A86h (416 instructions) | 2/2 | earlier C |
| 6 | `Claude Fable 5.2` | `af-k006C056C-6` | 2026-12-26T01:00:20Z | +1A6Bh–+1ED1h (418 instructions) | 2/2 | earlier C |
| 6 | `gpt-6.2-sol` | `bs-k006C056C-6` | 2026-12-26T00:46:53Z | +1A6Bh–+1ED1h (418 instructions) | 2/2 | earlier C |

Together these are two readings of every line of the frozen C that stands for an instruction. First, `Claude Fable 5.2` and `gpt-6.2-sol` each read all 2,498 instruction starts, +056Ch to +1ED1h, in the six parts of the second table. What they read is the line-by-line majority of their twelve copies; each copy differs from it in two lines, its planted errors, and `dos16.h` has since only gained lines. Second, the C was changed in places. Against that majority the frozen C differs only in the head comment, in the enum and the two record-pointer helpers (C lines 439–454), in lines 587–682, which lie within +0B9Fh to +0DCCh (part 1 of the first table), and in lines from 811 on, first used at or after +0EDEh, which parts 2 to 5 of the first table cover up to +1ED1h without a gap. Those were read again, on the frozen C apart from its head comment and two planted errors per copy, by both readers of each part, including the record-pointer helpers that the part calls. So an unchanged line has its two readings from the earlier round and a changed line from the later one. The head comment is not counted.

The five later stretches hold 1,737 distinct starts and overlap. All planted errors were found, two in every folder of both tables. No report on a planted copy is a PR verdict. Two further part-2 reports of the later round, `bs-e056C-2` and `bs-f056C-2`, are not counted: one plant in each lay in a helper outside the assigned part, a coordinator tool error and not a reader error. The other reports on earlier C (`a-*`) are not counted either.

## Identity

The VP ruling on `identity-72/PROPOSAL.md` (`RULING-IDENTITY-72.md`, 2026-12-25) places this row in WITH (c), a game-state change enacted by the body. This is evidence, not credit.

| Routine | Ruling | Verified caller edge and body evidence |
| --- | --- | --- |
| `OVL_006C_056C` | With identity (c): create a character | The game caller `OVL_006C_0161` uses a near call at `+0358h` to `056Ch`. The body allocates a new record of 11Dh bytes (`+0573h..+057Fh`, GetMem `0AF8:023F`). The record receives a byte from DL at `+05D6h` (`ES:[DI+C0h]` after adding the index 1 to 6 to DI, so `C+0C1h` to `C+0C6h`), the byte that the C calls race from AL at `+07A4h` (`ES:[DI+2Eh]`), and zero in the STR suffix display input at `+1203h` (`ES:[DI+16h]`). [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) documents the record layout: `C+16h` is a named field; `C+2Eh` and `C+0C1h` to `C+0C6h` lie in spans marked opaque, so no cited document names them. After saving both old pointer words, `+11F4h` and `+11F7h` store AX and DX to `DS:5D92h` and `DS:5D94h`; [ECL_LOAD_HOOK_6B9B_RECORD.md](ECL_LOAD_HOOK_6B9B_RECORD.md) defines the first word's address as that of the active-character far pointer. The finish path calls same-segment targets `33E7h` and `382Dh` at `+1E91h` and `+1E95h`, calls the save-character entry stub `007C:0034` at `+1EADh` ([save routine evidence](U_MIXED_7B7_IDENTITIES.md)), then restores the two old words from AX and DX at `+1EB8h` and `+1EBBh` and frees the record at `+1EBFh..+1EC9h` (FreeMem `0AF8:0254`). An earlier change of the pointer is likewise undone at `+1E38h` and `+1E3Bh`. So on return neither the record nor the pointer keeps this body's writes. What lasts is the character file that the call at `+1EADh` writes from the new record while it is the active character. Factor (c) covers a change enacted by the body or through a call: the body fills the documented field and makes the record active, and the save routine `OVL_006F_069E` (credited, with an identity) writes it. |

## Checks

| Routine | Fixture | Stored cases | Starts reached by returning cases | Refused call sites | Conditional directions not observed | Cross compiler |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_006C_056C` | [OVL_006C_056C.json](../../tests/recovered/dos16_cases/OVL_006C_056C.json) | 256 | 2498 | 84 | None | GCC -O0 and Clang -O2 PASS |

256 stored cases, 2498 reached instruction starts in returning cases, and 84 decoded call sites with refusal cases. The separate branch trace covered all 250 conditional directions. The full fixture took 1:43.91 wall time and 2417084 KiB peak RSS in the local checker (54.55 user CPU seconds, 46.80 system CPU seconds). Wall time is from a shared worker limited to one CPU, not a CI benchmark.

The first plain checker run and a hook-cleanup-only retry hit the local 6 GiB job cap and are not passes. The checker now removes its code hook after emulation and runs cyclic collection after each case so callback snapshots are not carried across cases. The cost above is from the plain checker with both changes, not from a scratch wrapper.

The fixture keeps the 141 frozen cases and adds 77 distinct mutation witnesses, 0 additional returning coverage witnesses, and 38 missing refusal witnesses. The wider prior coverage pool had 216 cases; 107 returning runs in `cov056c.jsonl` covered all 2,498 starts and both directions of every conditional. Its six failures were from the 1.5 GiB process limit, not parity failures; all 216 ran in the follow-up (`bad056.log`). The coverage trace did not substitute for parity: the stored cases were checked against main’s checker.

The fixture was not reduced. The 141 frozen cases are the cases against which the original sweep made its detections, so apart from four exact repeats (75 of 1, 81 of 44, 108 and 118 of 94, which differ at most in their note) none can be dropped without running that sweep again; a smaller witness set was not searched for. The repository's CI workflows have no game media and do not run this parity check. Cyclic collection after each case also applies to every other routine in the checker: one call took 3.9 ms in a freshly imported checker process, about 80 s over the 20,946 stored cases of this tree if that holds (a full run was not timed).

Exact-case replay, the coverage trace, the width and order observers and the evaluation-order scan ran before the merge with main; the C, the fixture and `dos16.h` are the same after it. Full parity, both second compilers, the C smoke test and the order trace by instruction ran on the merged tree.

The checker compares full registers, FLAGS, RAM and outside-call sequence at the call and return boundaries. Calls in these fixtures use synthetic replies; this is not a composed playthrough.

## Memory access checks

| Routine | Returning cases | Width: differing cases | Order: differing cases | Order: differing intervals |
| --- | --- | --- | --- | --- |
| `OVL_006C_056C` | 115 | 0 | 99 | 186 |

Order counts a case once if any interval differs and counts each differing interval separately; intervals are separated by outside calls. These observers compare sets of byte addresses read and written, not how often an address was touched or the order within an interval. The width observer compares across a whole returning case; the order observer partitions that case at outside-call boundaries. They exclude addresses in the checker’s code-segment window. Base 7 of the C added reloads after writes, but two are still absent. All 186 differing intervals are reads that the original makes and the C does not: the original stores a table byte at `BP-1Ch` and loads it again at `+0A4Eh` (99 intervals) and at `+0D90h` (87 intervals), while the C (`count`) uses the value it just stored. In each place the load follows the store with no instruction or outside call between, so it returns the stored byte and the registers, FLAGS and RAM are the same; only the list of memory accesses differs. The frozen C was not changed. The width observer compares whole cases, where other reads of `BP-1Ch` cover these two. The observers see the stored returning cases only, not every possible alias or callback reply.

The evaluation-order scan found 13 candidates in this body. Each nests `inc8`, `inc16`, or `add8` in a store whose other arguments read SS and BP. These arithmetic helpers write FLAGS, not SS or BP; none of the sibling arguments reads FLAGS. This finding is limited to the scanner candidates.

## Mutation settlement

The sweep and equivalence used `src/recovered/dos16.h` blob `8ac3a90ebe48706339a7333c6c032a82a57acc61`; main uses `ba89f21c89bdf01b6d32fb5a577ed58118d01340`. Main adds BL, relocated-segment, indirect-far and true-near call helpers, nonreturning CALL/JMP, port and interrupt events, and near and interrupt returns. The frozen body does not use these forms. Case replays use main’s checker and header.

A sweep count excludes the baseline and counts each mutation ID once. `same-code` means that the comparison tool got the same normalized GCC 15.2.0 output for both versions, with all helpers force-inlined and RAM accesses opaque on a token of their own; it is not a comparison of plain compiler output. The suffix `random hits k/2000` is the claim reader's own random test: k of 2,000 random cases showed a difference; `flags-safe` is the flag-lifetime rule, `claim-read` a matched reader receipt, and `endless` a repeated state before an outside call in a follow-up instrumented run, not equivalence. A case ground is confirmed here only after unchanged-C parity and a replay failure of the exact mutation on that case.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Original CPU limit IDs | Changes left by original sweep |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_006C_056C` | 1985 | 1673 | 16 | 277 | n60, n62, n63, n138, n299, n300, n404, n406, n407, n499, n608, n741, n744, n1121, n1122, n1376, n1459, n1826, n1847 | 296 |

1,985 mutations: 1,673 detected by the original sweep, 16 did not compile, 277 survived and 19 reached a CPU limit. The prior settlement accounts for all 296: 99 logged case proofs, 4 limit-probe case results, 13 endless, 53 same-code, 102 claim-read, and 25 flags-safe; 0 open in that ledger.

`proof-20261226k.log` runs one case per process: its displayed case `[1]` is the ordinal selected by `proof056c.sh`, not the first case in the fixture. The later m and n proof logs are also one-case runs. The blind claim packs are `cl-056x`, `cl-056y`, and `cl-056z`; their conclusions are distinct from the split C readings.

## Exact grounds

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 60/L165, 62/L168, 63/L168, 138/L301, 404/L686, 406/L689, 407/L689, 741/L1430, 744/L1434 | const+1 | endless | The original sweep hit a CPU limit; the follow-up probe reported a repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 260/L497 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:1; mine case 33`) |
| 276/L524 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:2; mine case 34`) |
| 277/L527 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:3; mine case 35`) |
| 278/L529 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:4; mine case 36`) |
| 299/L564, 300/L565 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 306/L574, 308/L576, 314/L586, 320/L590, 328/L595, 334/L599, 340/L603, 346/L607, 352/L611, 358/L615, 366/L620, 371/L624, 473/L827, 491/L862, 493/L864, 496/L867, 499/L870, 502/L873, 505/L876, 508/L879, 511/L882, 514/L885, 571/L1165, 575/L1170, 579/L1177, 583/L1182, 587/L1189, 591/L1194, 598/L1205, 601/L1211, 618/L1275, 623/L1280, 627/L1282, 636/L1291, 642/L1309, 647/L1314, 651/L1316, 658/L1323, 662/L1325, 663/L1326, 702/L1373, 736/L1420, 742/L1431, 745/L1437, 756/L1447 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8.jsonl`) |
| 384/L640 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:2; mine case 83`) |
| 390/L649 | const+1 | claim-read | 649: only FLAGS change; the branch tests (int8)lvl, and MUL at 657 (taken) or CMP at 686 (not taken) overwrites FLAGS before any call \| random hits 0/2000 (`cl-056x`) |
| 429/L738 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:6; mine case 37`) |
| 464/L801 | const+1 | case | Stored case 146: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:7; mine case 38`) |
| 477/L832 | const+1 | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:5; mine case 84`) |
| 548/L1095 | const+1 | claim-read | flags only: 1087 cmp16 (val>0) or the add16 at 947 / shl16 at 992 (val 0) set all six before any call (`cl-056y`) |
| 549/L1096 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:1; mine case 63`) |
| 550/L1103 | const+1 | claim-read | value the same (val - FFh = val + 1); FLAGS overwritten by mul16 1073, add16 947 or shl16 958 before any call (`cl-056y`) |
| 551/L1105 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:2; mine case 64`) |
| 552/L1116 | const+1 | claim-read | value the same (val - FFh = val + 1); FLAGS overwritten by add16 947 (from 1214) (`cl-056y`) |
| 566/L1157, 568/L1161, 584/L1185, 592/L1197, 595/L1201 | const+1 | claim-read | flags only: branch uses the variable; add16 947 (from 1214) overwrites them, no call between (`cl-056y`) |
| 576/L1173, 774/L1478, 775/L1478 | const+1 | flags-safe | Changed arithmetic flags are replaced before any subsequent use. (`flagrule/flagsafe.py`) |
| 603/L1238 | const+1 | claim-read | flags only: next cmp8 of the chain (1275..1328) or add16 947 (from 1240) (`cl-056y`) |
| 607/L1242 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:3; mine case 65`) |
| 608/L1243 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 609/L1244 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:4; mine case 66`) |
| 610/L1245 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:5; mine case 67`) |
| 611/L1246 | const+1 | case | Stored case 151: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:6; mine case 68`) |
| 612/L1247 | const+1 | case | Stored case 151: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:7; mine case 69`) |
| 619/L1276 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:8; mine case 70`) |
| 620/L1277 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:9; mine case 71`) |
| 621/L1278 | const+1 | case | Stored case 153: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:10; mine case 72`) |
| 622/L1279 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:1; mine case 1`) |
| 628/L1283 | const+1 | case | Stored case 155: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:2; mine case 2`) |
| 630/L1285 | const+1 | case | Stored case 156: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:3; mine case 3`) |
| 631/L1286 | const+1 | case | Stored case 157: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:4; mine case 4`) |
| 632/L1287 | const+1 | case | Stored case 158: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:5; mine case 5`) |
| 633/L1288 | const+1 | case | Stored case 157: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:6; mine case 6`) |
| 634/L1289 | const+1 | case | Stored case 159: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:7; mine case 7`) |
| 635/L1290 | const+1 | case | Stored case 157: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:8; mine case 8`) |
| 643/L1310 | const+1 | case | Stored case 160: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:9; mine case 9`) |
| 644/L1311 | const+1 | case | Stored case 161: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:10; mine case 10`) |
| 646/L1313 | const+1 | case | Stored case 161: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:11; mine case 11`) |
| 652/L1317 | const+1 | case | Stored case 162: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:12; mine case 12`) |
| 653/L1318 | const+1 | case | Stored case 163: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:13; mine case 13`) |
| 654/L1319 | const+1 | case | Stored case 164: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:14; mine case 14`) |
| 655/L1320 | const+1 | case | Stored case 163: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:15; mine case 15`) |
| 657/L1322 | const+1 | case | Stored case 163: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:16; mine case 16`) |
| 695/L1365 | const+1 | claim-read | line 1365: branch is on cls_lvl, not FLAGS; FLAGS set again at 1369 (level > 0) or 1447 (else) (`cl-056z`) |
| 698/L1369 | const+1 | claim-read | line 1369: branch is on i; FLAGS set again at 1373 or by SHL 1382, no call before (`cl-056z`) |
| 732/L1416 | const+1 | claim-read | line 1416: branch is on b0; FLAGS set again at 1420/1424/1431, no call before (`cl-056z`) |
| 776/L1479 | const+1 | claim-read | line 1479: word at BP-1Eh was just stored (1477) after CBW (1476), so the high byte is only the sign of the low byte; the word at BP-1Fh has the low byte of BP-1Eh as its high byte: same sign (`cl-056z`) |
| 777/L1479 | const+1 | case | Stored case 165: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:17; mine case 17`) |
| 945/L1105 | invert | case | Stored case 149: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:11; mine case 73`) |
| 975/L1276 | invert | case | Stored case 152: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:12; mine case 74`) |
| 976/L1278 | invert | case | Stored case 154: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:18; mine case 18`) |
| 1104/L145, 1113/L155, 1161/L229, 1186/L263, 1377/L574, 1380/L580, 1439/L663, 1860/L1457 | remove | same-code | Matching optimized code and data directives. (`equiv/8.jsonl`) |
| 1111/L153 | remove | claim-read | 153: DI already equals AX (=BP-13h, AH 0) from line 143, nothing changes DI between them; MOV sets no FLAGS \| random hits 0/2000 (`cl-056x`) |
| 1121/L165, 1122/L168, 1459/L689, 1847/L1434 | remove | endless | The original sweep hit a CPU limit; the follow-up probe reported a repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 1125/L173 | remove | case | Stored case 166: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:9; mine case 39`) |
| 1127/L175 | remove | case | Stored case 167: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:10; mine case 40`) |
| 1129/L177 | remove | case | Stored case 168: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:11; mine case 41`) |
| 1131/L179 | remove | case | Stored case 169: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:12; mine case 42`) |
| 1133/L181 | remove | case | Stored case 170: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:13; mine case 43`) |
| 1135/L183 | remove | case | Stored case 171: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:14; mine case 44`) |
| 1156/L218 | remove | case | Stored case 172: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:15; mine case 45`) |
| 1219/L315 | remove | claim-read | 315: lines 311-313 just stored the same DI/ES at BP-27h/BP-25h; the reload gives the same values (BP-4 and BP-27h do not overlap); LES sets no FLAGS \| random hits 0/2000 (`cl-056x`) |
| 1221/L318 | remove | case | Stored case 173: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:16; mine case 46`) |
| 1222/L319 | remove | case | Stored case 173: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:17; mine case 47`) |
| 1224/L323 | remove | claim-read | 323: DI/ES from line 318, no write between 318 and 323 \| random hits 0/2000 (`cl-056x`) |
| 1227/L329 | remove | claim-read | 329: no write between 318 and 329 \| random hits 0/2000 (`cl-056x`) |
| 1230/L336 | remove | claim-read | 336: no write between 318 and 336 \| random hits 0/2000 (`cl-056x`) |
| 1233/L343 | remove | claim-read | 343: no write between 318 and 343 \| random hits 0/2000 (`cl-056x`) |
| 1236/L349 | remove | claim-read | 349: no write between 318 and 349 \| random hits 0/2000 (`cl-056x`) |
| 1238/L353 | remove | claim-read | 353: no write between 318 and 353 \| random hits 0/2000 (`cl-056x`) |
| 1304/L473 | remove | case | Stored case 174: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:18; mine case 48`) |
| 1311/L483 | remove | case | Stored case 175: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:19; mine case 49`) |
| 1320/L495 | remove | case | Stored case 176: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:20; mine case 50`) |
| 1341/L522 | remove | case | Stored case 177: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:21; mine case 51`) |
| 1342/L523 | remove | case | Stored case 178: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:22; mine case 52`) |
| 1344/L525 | remove | case | Stored case 143: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:23; mine case 53`) |
| 1347/L528 | remove | case | Stored case 179: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:8; mine case 85`) |
| 1348/L529 | remove | case | Stored case 143: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:25; mine case 54`) |
| 1364/L557 | remove | claim-read | 557: lines 553-555 stored the same DI/ES at BP-27h; reload gives the same values \| random hits 0/2000 (`cl-056x`) |
| 1366/L559 | remove | case | Stored case 180: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:26; mine case 55`) |
| 1373/L566 | remove | case | Stored case 181: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:27; mine case 56`) |
| 1375/L569 | remove | case | Stored case 182: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:11; mine case 86`) |
| 1376/L571 | remove | case | Stored case 183: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226n.log:2; mine case 99`) |
| 1378/L576 | remove | claim-read | 576: FLAGS only; every following branch starts with CMP or reaches ADD at 583/LES-CMP at 627-629 before any call \| random hits 0/2000 (`cl-056x`) |
| 1381/L581 | remove | case | Stored case 184: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:14; mine case 87`) |
| 1382/L582 | remove | claim-read | 582: DI/ES from line 569, no write between \| random hits 0/2000 (`cl-056x`) |
| 1383/L583 | remove | case | Stored case 185: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:30; mine case 57`) |
| 1385/L586, 1388/L590, 1392/L595, 1395/L599, 1398/L603, 1404/L611, 1407/L615, 1577/L864, 1579/L867, 1581/L870, 1583/L873, 1587/L879, 1589/L882, 1683/L1087, 1712/L1170, 1714/L1173, 1721/L1189, 1760/L1282, 1771/L1309, 1846/L1431, 1875/L1478, 1888/L1492 | remove | flags-safe | Changed arithmetic flags are replaced before any subsequent use. (`flagrule/flagsafe.py`) |
| 1401/L607 | remove | claim-read | 607: FLAGS only; CMP at 629 overwrites before any call \| random hits 0/2000 (`cl-056x`) |
| 1411/L620 | remove | claim-read | 620: FLAGS only; CMP at 629 overwrites \| random hits 0/2000 (`cl-056x`) |
| 1414/L624 | remove | claim-read | 624: FLAGS only; CMP at 629 overwrites \| random hits 0/2000 (`cl-056x`) |
| 1415/L627 | remove | case | Stored case 186: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:31; mine case 58`) |
| 1421/L639 | remove | case | Stored case 187: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:32; mine case 59`) |
| 1425/L645 | remove | case | Stored case 188: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:17; mine case 88`) |
| 1428/L649 | remove | claim-read | 649: FLAGS only, as 390 \| random hits 0/2000 (`cl-056x`) |
| 1430/L652 | remove | case | Stored case 189: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:34; mine case 60`) |
| 1433/L655 | remove | case | Stored case 189: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:35; mine case 61`) |
| 1437/L660 | remove | claim-read | 660: AL is replaced at 665 or 678 before any call \| random hits 0/2000 (`cl-056x`) |
| 1441/L666 | remove | case | Stored case 190: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:20; mine case 89`) |
| 1442/L667 | remove | claim-read | 667: CX already equals sign-extended lvl from 653; CX is not changed in 654-666 \| random hits 0/2000 (`cl-056x`) |
| 1444/L669 | remove | case | Stored case 191: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:23; mine case 90`) |
| 1453/L679 | remove | case | Stored case 192: unchanged C passed and the exact mutation failed. (`cl-056x/made.jsonl:38; mine case 62`) |
| 1479/L724 | remove | case | Stored case 193: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:26; mine case 91`) |
| 1488/L736 | remove | case | Stored case 194: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:29; mine case 92`) |
| 1531/L797 | remove | case | Stored case 195: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226m.log:2; mine case 93`) |
| 1548/L827 | remove | claim-read | 827: FLAGS only; SHL at 832 or the CMP of each branch at 863-888 overwrites before any call \| random hits 0/2000 (`cl-056x`) |
| 1549/L829 | remove | claim-read | 829: DI/ES from 824, no write between \| random hits 0/2000 (`cl-056x`) |
| 1553/L833 | remove | claim-read | 833: DI/ES from 829, no write between \| random hits 0/2000 (`cl-056x`) |
| 1555/L835 | remove | case | Stored case 196: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:35; mine case 94`) |
| 1563/L843 | remove | claim-read | 843: DI/ES from 841; only a push (below SP, outside the frame) between \| random hits 0/2000 (`cl-056x`) |
| 1570/L855 | remove | claim-read | 855: DI/ES from 824, no write between \| random hits 0/2000 (`cl-056x`) |
| 1571/L856 | remove | case | Stored case 197: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:38; mine case 95`) |
| 1573/L858 | remove | claim-read | 858: 855-857 stored the same DI/ES at BP-27h; reload gives the same values \| random hits 0/2000 (`cl-056x`) |
| 1574/L859 | remove | case | Stored case 198: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:41; mine case 96`) |
| 1575/L860 | remove | claim-read | AL is loaded again at 814 (base set) or AX at 1127 (return at 889) (`cl-056y`) |
| 1576/L861 | remove | case | Stored case 199: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:13; mine case 75`) |
| 1585/L876, 1591/L885 | remove | claim-read | flags only: mul16 817 (from 892) (`cl-056y`) |
| 1595/L894 | remove | case | Stored case 200: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:14; mine case 76`) |
| 1598/L898 | remove | case | Stored case 200: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:15; mine case 77`) |
| 1616/L966 | remove | claim-read | AH is already the sign of BP-1Bh: the last cbw was 945. Only the write at 1022/1060 lies between; it could change the sign only after 1013/1050 made the index negative, and then it goes to another address (`cl-056y`) |
| 1628/L983 | remove | case | Stored case 201: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:16; mine case 78`) |
| 1632/L987 | remove | claim-read | ES:DI unchanged since 983, no write between (`cl-056y`) |
| 1643/L1009 | remove | claim-read | flags only: shl16 992 (from 1011 or 1015) (`cl-056y`) |
| 1644/L1011, 1651/L1020, 1665/L1048, 1672/L1058 | remove | claim-read | same DL (and CL, DH) as the load before the compare, no write between; AX, ES:DI, FLAGS set again by point_stat_from_bp (`cl-056y`) |
| 1647/L1015 | remove | case | Stored case 202: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:17; mine case 79`) |
| 1650/L1018 | remove | claim-read | flags only: shl16 992 (from 1020) or shl16 972 (from 1029) (`cl-056y`) |
| 1658/L1034 | remove | claim-read | DL, DH, SI as from 1029, no write between; AX, ES:DI, FLAGS set again at 1035 (`cl-056y`) |
| 1664/L1046, 1671/L1056 | remove | claim-read | flags only: shl16 958 or 972 of the next load (`cl-056y`) |
| 1676/L1069 | remove | case | Stored case 203: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:18; mine case 80`) |
| 1681/L1079 | remove | claim-read | ES:DI unchanged since 1069 and no write between (the C does not copy AX to DI at +1300h, where the original does) (`cl-056y`) |
| 1684/L1093 | remove | case | Stored case 204: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:19; mine case 81`) |
| 1685/L1095 | remove | claim-read | flags only: 1087 cmp16 (val>0) or the add16 at 947 / shl16 at 992 (val 0) set all six before any call (`cl-056y`) |
| 1706/L1156, 1708/L1160, 1713/L1172, 1718/L1184, 1723/L1196 | remove | claim-read | AL is loaded again at 944 (from 1214), AH not touched (`cl-056y`) |
| 1707/L1157, 1709/L1161, 1711/L1165, 1716/L1177, 1717/L1182, 1719/L1185, 1722/L1194, 1724/L1197, 1726/L1201, 1728/L1205, 1729/L1211 | remove | claim-read | flags only: branch uses the variable; add16 947 (from 1214) overwrites them, no call between (`cl-056y`) |
| 1732/L1217 | remove | claim-read | flags only: cmp8 1225, no call between (`cl-056y`) |
| 1734/L1220 | remove | claim-read | ES:DI as from 1214, no write between; AL replaced at 1150 or 1237, AH the same, FLAGS replaced at 1225 (`cl-056y`) |
| 1741/L1237 | remove | claim-read | AL replaced in every branch (944, 954, 1070) or at 1332; AH not touched (`cl-056y`) |
| 1742/L1238 | remove | claim-read | flags only: next cmp8 of the chain (1275..1328) or add16 947 (from 1240) (`cl-056y`) |
| 1745/L1250 | remove | case | Stored case 205: unchanged C passed and the exact mutation failed. (`cl-056y/made.jsonl:20; mine case 82`) |
| 1747/L1254 | remove | claim-read | ES:DI as from 1250, no write between (`cl-056y`) |
| 1758/L1275 | remove | claim-read | flags only: mul16 1073 (from 1276) (`cl-056y`) |
| 1762/L1292 | remove | case | Stored case 206: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:19; mine case 19`) |
| 1773/L1316 | remove | claim-read | line 1316: MUL in age_thresh (1073) and CMP 1087 set all FLAGS (`cl-056z`) |
| 1775/L1325 | remove | claim-read | line 1325: SHL in load_race_gen_bound (958) sets all FLAGS (`cl-056z`) |
| 1786/L1346 | remove | claim-read | line 1346: ES:DI come from BP-4 (1343) and were stored to BP-27h/-25h (1344-1345): the reload gives the same (`cl-056z`) |
| 1801/L1365 | remove | claim-read | line 1365: as 695: 1369 or 1447 (`cl-056z`) |
| 1802/L1367 | remove | claim-read | line 1367: nothing written since 1359, same byte (`cl-056z`) |
| 1803/L1368 | remove | claim-read | line 1368: AL still holds i from 1360; nothing between changes AX (`cl-056z`) |
| 1804/L1369 | remove | claim-read | line 1369: as 698: 1373 or 1382 (`cl-056z`) |
| 1806/L1373 | remove | claim-read | line 1373: branch is on i; SHL 1382 sets all FLAGS (`cl-056z`) |
| 1807/L1378 | remove | case | Stored case 207: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:20; mine case 20`) |
| 1808/L1379 | remove | case | Stored case 207: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:21; mine case 21`) |
| 1809/L1380 | remove | claim-read | line 1380: AH is the sign of the old i (1361); i can change only at 1371/1375 (overlap), from 0 or 5 to 1: AH is 0 in both (`cl-056z`) |
| 1813/L1384 | remove | claim-read | line 1384: only PUSH 1383 since 1378, below the frame (`cl-056z`) |
| 1815/L1386 | remove | claim-read | line 1386: AH still holds the sign of the same i from 1380; 1383 changes only AL (`cl-056z`) |
| 1821/L1395 | remove | case | Stored case 208: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:22; mine case 22`) |
| 1826/L1403 | remove | case | Stored case 209: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 1836/L1416 | remove | claim-read | line 1416: as 732 (`cl-056z`) |
| 1837/L1418 | remove | claim-read | line 1418: pointer at BP-2Bh loaded at 1414, no write since (`cl-056z`) |
| 1838/L1420 | remove | claim-read | line 1420: branch is on b1; FLAGS set again at 1424 or 1431 (`cl-056z`) |
| 1839/L1422 | remove | claim-read | line 1422: only BP-2Bh..-28h written since 1405, not BP-13h (`cl-056z`) |
| 1840/L1423 | remove | claim-read | line 1423: AL still holds sp from 1406 (`cl-056z`) |
| 1841/L1424 | remove | claim-read | line 1424: AH is 0 from 1407; FLAGS set again by ADD 1426 (`cl-056z`) |
| 1845/L1430 | remove | case | Stored case 209: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:23; mine case 23`) |
| 1848/L1437 | remove | claim-read | line 1437: branch is on i; CMP 1447 sets all FLAGS (`cl-056z`) |
| 1853/L1446 | remove | case | Stored case 210: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:24; mine case 24`) |
| 1854/L1447 | remove | claim-read | line 1447: branch is on i; i = 7: MUL 1456 sets FLAGS; else INC keeps CF only, and ADD 1363 sets all (`cl-056z`) |
| 1879/L1483 | remove | case | Stored case 211: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:25; mine case 25`) |
| 1881/L1485 | remove | case | Stored case 211: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:26; mine case 26`) |
| 1882/L1486 | remove | case | Stored case 212: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:44; mine case 97`) |
| 1887/L1491 | remove | case | Stored case 213: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:28; mine case 27`) |
| 1890/L1495 | remove | claim-read | line 1495: AH is 0 from 1491; FLAGS set again at 1499/1500 (`cl-056z`) |
| 1891/L1496 | remove | claim-read | line 1496: CX is already this value from 1482; no write between (`cl-056z`) |
| 1892/L1497 | remove | claim-read | line 1497: ES:DI loaded at 1489, no write since (`cl-056z`) |
| 1894/L1499 | remove | claim-read | line 1499: AH is 0 from 1495; ADD 1500 sets FLAGS (`cl-056z`) |
| 1901/L1509 | remove | claim-read | line 1509: AX is 0..7Fh on this path (CBW 1476, not negative), AH is 0; FLAGS set again at 1513/1514 (`cl-056z`) |
| 1905/L1513 | remove | claim-read | line 1513: AH is 0 from 1509; ADD 1514 sets FLAGS (`cl-056z`) |
| 1910/L1520 | remove | case | Stored case 214: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226k.log:47; mine case 98`) |
| 1914/L1524 | remove | case | Stored case 215: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:30; mine case 28`) |
| 1915/L1525 | remove | case | Stored case 216: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:31; mine case 29`) |
| 1916/L1526 | remove | case | Stored case 217: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:32; mine case 30`) |
| 1918/L1528 | remove | claim-read | line 1528: AH is 0 from 1524, and XOR 1524 left the same FLAGS; nothing between changes them (`cl-056z`) |
| 1921/L1531 | remove | claim-read | line 1531: ES:DI loaded at 1526, no write since (`cl-056z`) |
| 1958/L1600 | remove | case | Stored case 218: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:33; mine case 31`) |
| 1959/L1601 | remove | case | Stored case 218: unchanged C passed and the exact mutation failed. (`cl-056z/made.jsonl:34; mine case 32`) |

## Not verified

No live gameplay, hardware display timing, unbounded callee execution, or independent PR review. Original sweeps and equivalence receipts were reused, not rerun wholesale. Static reread ranges do not imply whole-body rereview.
