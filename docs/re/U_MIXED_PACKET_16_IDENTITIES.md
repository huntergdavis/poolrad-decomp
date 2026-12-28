# Packet 16 — post-combat treasure and picture-block drawing

Zero credit. Two pinned readable-C bodies, synthetic fixtures and registration; no independent packet review or accounting change.

Initial assembly used #2415 head `d7a9d393c85fa9b85e0b0a926bddc3419f8d7c24`. Local integration base: main `8dbd659cc04f4aee7552e16e9cf527ea61921486`, which includes #2415. The checker pins `GAME.OVR` (`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`) and `START.EXE` (`d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`). Original media and private listings are not included.

## Bodies

| Routine | Media span | Origin | Bytes / instruction starts | Body SHA-256 | Readable C |
| --- | --- | --- | --- | --- | --- |
| `OVL_0020_0000` | unit 0020h [0000h,0355h) | GAME.OVR file 00557Eh | 853 / 289 | `36a2a8c4387fa79da4fbee901f4097a4a221ed9a180a487512145a9515977090` | [overlay_u20_handler_0000_dos16.c](../../src/game/economy/collect_treasure_and_compute_post_combat_value.c) |
| `RES_0464_2632` | segment 0464h [2632h,2A0Dh) | START expanded image 06C72h (not a packed-file offset) | 987 / 392 | `ee35f98f513d5144e92e55e2afafbe176bba9ab65acc905ea151c19c5a9d713a` | [resident_0464_2632_dos16.c](../../src/game/display/draw_clipped_pattern_block_into_picture.c) |

## Who wrote and read the C

| Routine | Author | Reading receipts (UTC; inclusive instruction starts) |
| --- | --- | --- |
| `OVL_0020_0000` | Gemini Helium | `claude-opus-5-5` / `a-i14`, 2026-12-24T23:42:56Z, +0000h–+0352h (289 instructions), 1/1 plants, pinned C; `claude-opus-5-6` / `b-i14`, 2026-12-25T00:05:48Z, +0000h–+0352h (289 instructions), 2/2 plants, pinned C |
| `RES_0464_2632` | Gemini Helium | `claude-opus-5-5` / `a-i16`, 2026-12-25T00:29:46Z, +2632h–+2A0Ah (392 instructions), 1/1 plants, pinned C; `claude-opus-5-6` / `b-i16`, 2026-12-25T00:34:27Z, +2632h–+2A0Ah (392 instructions), 2/2 plants, pinned C |

Both overlay readers completed full readings of the pinned C. The a-i14 copy contained one deliberate error in this body: at +01FAh (copy line 121), `rd8` replaced `rd16`, truncating the segment written at +0205h. The reader found the plant and reported no other finding on this body. The pinned C always used `rd16`. The b-i14 and both resident reading copies differ from the pin only in the author comment. These readings are not independent PR verdicts.

## Identity

The packet-7b VP identity ruling (`PACKET-7B-IDENTITIES-2-5.md` and `RULING-7B-IDENTITIES.md`) is the source of the identity labels. This records evidence, not a credit decision.

| Routine | Identity ground | Caller and observed effect |
| --- | --- | --- |
| `OVL_0020_0000` | Treasure after combat (VP packet-7b ruling). | The [post-combat routine `OVL_0020_04C9`](U_MIXED_7B7_IDENTITIES.md) calls this entry at `+0611h` and `+07B7h`. This body walks the [party list](RESIDENT_PARTY_COUNT.md) from `DS:5D96h`/`DS:5D98h` at `+003Dh`/`+0040h`, accumulates money and item value, and stores the low and high words of the result through the caller's pointer at `+0348h`/`+034Bh` on the full path. |
| `RES_0464_2632` | Draw a picture block; factor (a), documented game display state. | Reads the [display mode byte `DS:4A1Eh`](RESIDENT_VIDEO_INIT_4426.md) at `+2784h`. The comparisons at `+2787h`/`+278Bh` route 0 and 2 to one arm, and `+28D9h`/`+28DBh` admit only EGA mode 1 to the other drawing arm. Six audited far sites enter the routine head: unit `006Ch` at `+3518h`/`+354Eh`, and unit `03BDh` at `+0198h`/`+01BEh`/`+01E4h`/`+020Ah`. The [first-call record](RESIDENT_464_2632_FIRST_CALL.md) is prior bounded evidence for one of those sites, not a claim of native coverage of the whole function. |

## Checks

| Routine | Fixture | Stored cases (original + added) | Returning instruction starts | Proved never-run starts | Refused call sites | Cross-compiler | Conditional directions not seen |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_0020_0000` | [OVL_0020_0000.json](../../tests/recovered/dos16_cases/OVL_0020_0000.json) | 100 (74 + 26) | 289 | 0 | 14 | GCC -O0 / Clang -O2 PASS | None |
| `RES_0464_2632` | [RES_0464_2632.json](../../tests/recovered/dos16_cases/RES_0464_2632.json) | 80 (65 + 15) | 390 | 2 | 6 | GCC -O0 / Clang -O2 PASS | 275D taken, 2808 not taken, 2958 not taken |

180 stored cases, 679 instruction starts reached by returning cases, 2 proved never-run starts, and 20 decoded call sites with refusal cases. Full-state comparison covers registers, whole FLAGS, RAM and outside-call sequence at the declared boundaries, not a gameplay run.

### Resident branches and ingress

* `+2699h` **taken**: returning case 80 takes `+26A1h`. With signed Y = 1 and unsigned H = FFFFh, the sum has high word 1 in BX; DX is cleared at `+2695h`, so the signed JL takes. Synthetic mode 3 is rejected by the drawing-mode dispatch and the case returns normally. This is not a claim that gameplay uses that mode.
* `+275Dh` **taken**: impossible along this body's decoded path. The taken JGE at `+26FBh` admits only nonnegative signed X to the block at `+2722h`. The sign-extended X plus zero-extended width is in [0, 17FFEh], so the high word BX assigned at `+274Fh` is 0 or 1. The XOR at `+2757h` clears DX, leaving signed DX never greater than BX after `+2759h`. No new never-run instruction is claimed for this direction.
* `+2808h` and `+2958h` **not taken**: those fallthroughs are precisely the two excluded JMPs `+280Ah`/`+295Ah`. Under **no calculated jump target**, the only path into each cut comes through XOR AX,AX (`+2803h`/`+2953h`), then CMP AX,[BP−23h] (`+2805h`/`+2955h`). Unsigned zero cannot be above that word, so JBE always takes. The two entries are in [the checked list](../../tests/recovered/dos16_unreachable.json).

The [pinned resident proof](../../tests/recovered/dos16_resident_unreachable.py) from #2415 checks the original file and body hashes, 35 overlay units, 4,228 fixups, 561 expanded relocations and 406 stubs. It audits direct far and near transfers (including byte-position candidate transfers), vector installs/restores, and stored words matching the cuts; no resident near transfer enters the body. The six far callers hit the head only. Both packed and expanded START contain no raw matching 0464 far pair. The offset-shaped overlay alias at OVR file 19B67h is made of two decoded MOVs, not a transfer. The timer and CRT handlers save/restore AX; IRET restores flags. Under the stated assumption and intact normal call/interrupt frames, there is no alternate ingress into either cut.

Three words match an excluded JMP:

| Origin | Bytes | Decoded use |
| --- | --- | --- |
| Expanded START 1578h | `0A 28` | At `00BA:09D8h`, a string length and first character; the code at expanded 16FEh and 1703h passes its address to StrLoad. |
| Expanded START 9A58h | `0A 28` | `08AE:0F78h`, driver stream data; the preceding stream starts at `08AE:0F73h` via slot 0697h and returns at `08AE:0F77h`. The next stream is at 0F8Fh and the x86 dispatch table is at 0221h, not in this data. |
| Unit 006C at 2D6Dh | `5A 29` | The immediate in `MOV DI,295Ah` at 2D6Ch. The next two instructions push CS:DI as StrLoad's string source. StrLoad loads the source into SI, replaces DI with SS:BP−2Fh, and returns with RETF 4; the overlay reloads DI at 2D88h before its next read. The value is not sent to a transfer or stored as a code pointer. |

The three additional `05 28` matches for the first CMP are expanded START 2015h (inside ADD AX,2328h), overlay 0077:0000h (literal length and first character passed to StrLoad), and overlay 0086:082Ch (inside ADD AX,28h); the ADD results go to numeric BP-relative locals. No other matching word in either cut was left unexplained. The proof's [negative tests](../../tests/recovered/test_dos16_resident_unreachable.py) exercise changed media/body, added middle ingress, and a changed stored-word interpretation.

## Memory access observations

| Routine | Returning cases | Differing whole-case sets | Cases with a differing interval | Differing intervals |
| --- | --- | --- | --- | --- |
| `OVL_0020_0000` | 76 | 0 | 0 | 0 |
| `RES_0464_2632` | 60 | 0 | 0 | 0 |

The width observer compares sets of accessed bytes over a case; the order observer compares sets within intervals between outside boundaries. Neither counts repeated reads nor establishes an identical access trace. Evaluation-order scan matches are inspection sites, not failed comparisons. Both registered implementations are flat-memory models: the [aperture census](aperture_observability.csv) marks EGA aperture behavior unobservable in these audits.

## Mutation sweep

| Routine | Original sweep mutations | Detected | Did not compile | Survived | Original CPU-limit IDs | Follow-up grounds |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_0020_0000` | 357 | 266 | 6 | 49 | n4, n23, n24, n32, n41, n42, n43, n67, n125, n126, n127, n134, n135, n136, n148, n193, n194, n195, n196, n217, n218, n219, n220, n222, n223, n227, n229, n259, n314, n315, n316, n317, n335, n336, n337, n338 | 85 |
| `RES_0464_2632` | 415 | 340 | 3 | 71 | n384 | 72 |

772 mutations: 606 detected by the original sweeps, 9 did not compile, 120 survived and 37 reached a CPU limit. Follow-up grounds: 66 case, 31 claim-read, 5 endless, 23 flags-safe, 32 same-code. 0 open mutation grounds.

The original sweeps used `dos16.h` SHA-256 `d205325299e985d67af6c1cd2fb6536eacfb7624acfff89504b0c283d1fb87e9`. The current header is `a1c6eda790340980dbc34ad89400dc5ffb46e2f1c0e6e79313f796cfec338117` and adds relocated segments, indirect/true-near calls, nonreturning transfers, device/interrupt events, and near/interrupt returns. Neither pinned routine uses those forms. The same-code grounds were rerun with the current header under GCC 15.2.0, `-std=gnu11 -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -DDOS16_SHIFT_AF=0`. That comparison force-inlines helpers, uses opaque RAM accesses on a separate token, and compares normalized optimized SSA and emitted data directives; it is not a comparison of plain production assembly.

Overlay mutations 41–43 used the earlier zero-based case 82 (pool 9, stored case 83). The whole-run mutation attempts timed out; the exact call-prefix comparisons detect the recorded divergence first. Mutation 338 was not shown by `proof-20261226q.log`; `proof-20261226r.log` PASS shows pool case 23 (local group case [1]). Stored case 100 is a finite stale-segment variant and separately detects n338 at call 7. The short overlay proof receipts run only the mapped case(s) per mutation, in separate processes.

## Exact grounds

C line numbers refer to the pinned sources. `claim-read` is a matched C-reader argument, not a replay. The claim sources are `a2-c10` and `b2-c22` (all planted errors rejected). `case` is an exact mutation with a positive stored-case signal. `endless` is not a parity detection.

### OVL_0020_0000

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 4/L17 | const+1 | endless | Earlier instrumented limit probe reported endless; not a boundary-parity detection. (`reasons7b/auto.jsonl:644`) |
| 23/L40 | const+1 | case | Stored case 95: unchanged C passed; exact mutation differed in full state at call 7 before completion. (`verify/OVL_0020_0000-seek-prefix.json; reasons7b/auto.jsonl:678`) |
| 24/L41 | const+1 | case | Stored case 95: unchanged C passed; exact mutation differed in full state at call 7 before completion. (`verify/OVL_0020_0000-seek-prefix.json; reasons7b/auto.jsonl:679`) |
| 32/L97 | const+1 | case | Stored case 99: unchanged C passed; exact mutation differed in full state at call 2 before completion. (`verify/OVL_0020_0000-seek-prefix.json; reasons7b/auto.jsonl:680`) |
| 41/L122 | const+1 | case | Stored case 83: unchanged C passed; exact mutation differed in full state at call 7 before completion. (`verify/OVL_0020_0000-prefix.json; last/00fd/worker-0.log: zero-based case 82 (pool 9)`) |
| 42/L128 | const+1 | case | Stored case 83: unchanged C passed; exact mutation differed in full state at call 4 before completion. (`verify/OVL_0020_0000-prefix.json; last/00fd/worker-1.log: zero-based case 82 (pool 9)`) |
| 43/L129 | const+1 | case | Stored case 83: unchanged C passed; exact mutation differed in full state at call 4 before completion. (`verify/OVL_0020_0000-prefix.json; last/00fd/worker-0.log: zero-based case 82 (pool 9)`) |
| 53/L158 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 56/L162 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 66/L185 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 67/L186 | const+1 | case | Stored case 99: unchanged C passed; exact mutation differed in full state at call 1 before completion. (`verify/OVL_0020_0000-seek-prefix.json; reasons7b/auto.jsonl:810`) |
| 73/L212 | const+1 | flags-safe | Only the first read (the CMP operand) moves from +5C6h to +5C7h; the second read still decides the branch. The item path replaces the arithmetic flags with the pointer OR at +010Dh. The skip path reaches the party-pointer OR at +0051h before any boundary. The proposed stored witness did not detect this change. (`pinned C and decoded flag lifetime`) |
| 74/L212 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 75/L213 | const+1 | case | Stored case 75: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n75`) |
| 76/L213 | const+1 | case | Stored case 75: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n76`) |
| 79/L221 | const+1 | flags-safe | Only the CMP operand moves from +3Ah to +3Bh; the unsigned comparison against zero gives CF=0 for either read. The unchanged value check still selects the path. The taken path's INC at +013Ah replaces the other arithmetic flags; the other path's CMP at +011Fh replaces all six. The proposed stored witness did not detect this change. (`pinned C and decoded flag lifetime`) |
| 80/L221 | const+1 | flags-safe | Only the CMP immediate changes from zero to one. CF can change only for a zero original word, which takes the unchanged false arm and executes the CMP at +011Fh. For a positive word both carries are zero and the INC at +013Ah replaces the other arithmetic flags. The proposed stored witness did not detect this change. (`pinned C and decoded flag lifetime`) |
| 83/L225 | const+1 | case | Stored case 99: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n83`) |
| 84/L226 | const+1 | case | Stored case 82: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n84`) |
| 88/L229 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 97/L247 | const+1 | case | Stored case 82: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n97`) |
| 103/L267 | const+1 | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 105/L270 | const+1 | flags-safe | The first CMP read moves from +5CCh to +5CDh, but the second read still decides the path. The continue path reaches the party-pointer OR at +0051h; the early return replaces all six arithmetic flags in this checker convention with the MUL at +0025h (the undefined x86 MUL flags are not a hardware claim). The proposed stored witness did not detect this change. (`pinned C and decoded flag lifetime`) |
| 106/L270 | const+1 | flags-safe | The CMP immediate changes from zero to one, not the second read's branch predicate. The continue path reaches the party-pointer OR at +0051h and the early return replaces the arithmetic flags with the modeled MUL at +0025h. The proposed stored witness did not detect this change. (`pinned C and decoded flag lifetime`) |
| 107/L271 | const+1 | case | Stored case 84: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n107`) |
| 125/L299 | const+1 | case | Stored case 95: unchanged C passed; exact mutation differed in full state at call 7 before completion. (`verify/OVL_0020_0000-seek-prefix.json; reasons7b/auto.jsonl:830`) |
| 126/L303 | const+1 | case | Stored case 94: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:2; pool 20`) |
| 127/L304 | const+1 | case | Stored case 95: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:5; pool 21`) |
| 130/L320 | const+1 | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 134/L332 | const+1 | case | Stored case 92: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:8; pool 18`) |
| 135/L333 | const+1 | case | Stored case 92: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:9; pool 18`) |
| 136/L335 | const+1 | case | Stored case 92: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:10; pool 18`) |
| 148/L120 | invert | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:13; pool 16`) |
| 193/L94 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:14; pool 16`) |
| 194/L95 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:15; pool 16`) |
| 195/L96 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:16; pool 16`) |
| 196/L97 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:17; pool 16`) |
| 217/L121 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:18; pool 16`) |
| 218/L122 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:19; pool 16`) |
| 219/L124 | remove | case | Stored case 91: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:24; pool 17`) |
| 220/L125 | remove | case | Stored case 91: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:25; pool 17`) |
| 221/L127 | remove | case | Stored case 88: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261225d.log:7; pool 14`) |
| 222/L128 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:20; pool 16`) |
| 223/L129 | remove | case | Stored case 90: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:21; pool 16`) |
| 227/L138 | remove | endless | Earlier instrumented limit probe reported endless; not a boundary-parity detection. (`reasons7b/auto.jsonl:587`) |
| 229/L140 | remove | endless | Earlier instrumented limit probe reported endless; not a boundary-parity detection. (`reasons7b/auto.jsonl:588`) |
| 232/L145 | remove | claim-read | AX already = LOC_PTR lo (line 138/140 first round, 256/258 later rounds) (`a2-c10/score.json`) |
| 239/L156 | remove | claim-read | ES:DI from line 150; only frame writes (LOC_ITEM bp-11h..bp-0Eh) between (`a2-c10/score.json`) |
| 240/L160 | remove | claim-read | ES:DI from line 156; only reads/CMP between (`a2-c10/score.json`) |
| 241/L162 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 246/L171 | remove | case | Stored case 75: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n246`) |
| 253/L178 | remove | claim-read | No RAM write lies between the two reads of the index byte i (L170, L177), so AL is i again. L171 sign-extended it and L172 doubled AX; the high byte of 2*i is still the sign of i for every byte (00h or FFh), ADD changes DI only, and CBW changes no FLAGS. True in every layout. Reason corrected after the PR review (`a2-c10/score.json`) |
| 258/L185 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 259/L187 | remove | endless | Stored case 98: unchanged C passed; mutation repeated CPU, RAM and status at the same loop checkpoint (period 1) with no intervening call. (`verify/OVL_0020_0000-cycle.json`) |
| 262/L192 | remove | claim-read | AH=0 at every loop exit, in every layout. AH is the sign of the index byte i read at L177. The two writes of a round (L182, L183) cover only DS:67F4h+4*i to +3, so for a fixed frame they can hit the index byte for one value k of i only; the loop starts at 0, steps by 1 and leaves at 6, so without a hit i stays 0 to 6, and the first hit needs k in 0 to 6. An exit reads 6 at L184: either unchanged (i=6) or just written (i=k), never with a negative i. Checked for all placements and all written values by a small program. FLAGS overwritten by L196 XOR / L197 MUL. Found by the PR reviews (`a2-c10/score.json`) |
| 264/L194 | remove | claim-read | ES:DI from line 190, nothing written between (`a2-c10/score.json`) |
| 266/L196 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 268/L198 | remove | case | Stored case 79: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n268`) |
| 270/L200 | remove | case | Stored case 79: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n270`) |
| 271/L201 | remove | claim-read | ES:DI from 194; MUL/CWD do not touch ES/DI (`a2-c10/score.json`) |
| 273/L203 | remove | case | Stored case 79: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n273`) |
| 274/L204 | remove | case | Stored case 89: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261225d.log:8; pool 15`) |
| 275/L205 | remove | case | Stored case 89: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261225d.log:9; pool 15`) |
| 277/L207 | remove | case | Stored case 78: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n277`) |
| 279/L209 | remove | case | Stored case 78: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n279`) |
| 280/L211 | remove | case | Stored case 75: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n280`) |
| 287/L229 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 295/L249 | remove | case | Stored case 78: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; search7b/out/OVL_0020_0000.json n295`) |
| 302/L267 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 314/L296 | remove | case | Stored case 93: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:28; pool 19`) |
| 315/L297 | remove | case | Stored case 93: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:29; pool 19`) |
| 316/L298 | remove | case | Stored case 93: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:30; pool 19`) |
| 317/L299 | remove | case | Stored case 93: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:31; pool 19`) |
| 318/L302 | remove | claim-read | AX already = LOC_SAVED lo (296/298, 332/334) (`a2-c10/score.json`) |
| 321/L308 | remove | claim-read | DX already = LOC_SAVED hi (297/299, 333/335); 325-328 only inside, re-set by 333 (`a2-c10/score.json`) |
| 322/L310 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 323/L312 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 326/L320 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 327/L322 | remove | claim-read | ES:DI from 318, no write between (`a2-c10/score.json`) |
| 334/L331 | remove | claim-read | ES:DI from 318/322; add_total writes LOC_TOTAL bp-9..bp-6, not LOC_SAVED (`a2-c10/score.json`) |
| 335/L332 | remove | case | Stored case 96: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:34; pool 22`) |
| 336/L333 | remove | case | Stored case 97: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:38; pool 23`) |
| 337/L334 | remove | case | Stored case 96: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261226q.log:35; pool 22`) |
| 338/L335 | remove | case | Stored case 100: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; packet-16 finite stale-segment witness; old case timed out`) |
| 340/L339 | remove | case | Stored case 87: unchanged C passed; exact mutation failed the boundary comparison. (`verify/OVL_0020_0000.json; reasons7b/proof-20261225g.log:3; pool 13`) |

### RES_0464_2632

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 45/L165 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 46/L166 | const+1 | claim-read | ARG_Y=0: both branches store LOC_0A=0 and LOC_0E=0; AX, DX, FLAGS renewed at 182-183 (`b2-c22/score.json`) |
| 50/L249 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 53/L322 | const+1 | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 55/L323 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 57/L324 | const+1 | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 69/L362 | const+1 | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 76/L417 | const+1 | case | Stored case 66: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:82; pool 1`) |
| 78/L419 | const+1 | case | Stored case 66: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:83; pool 1`) |
| 85/L448 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 87/L467 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 88/L469 | const+1 | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 89/L470 | const+1 | case | Stored case 67: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:84; pool 3`) |
| 142/L105 | remove | case | Stored case 79: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261226e.log:14; pool 18`) |
| 145/L109 | remove | claim-read | FLAGS only; the branch uses the values; renewed at 113 or at 362/469 (`b2-c22/score.json`) |
| 158/L130 | remove | claim-read | FLAGS only; the branch uses the values; renewed at 135 and 139 (`b2-c22/score.json`) |
| 177/L165 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 202/L196 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 204/L200 | remove | claim-read | FLAGS only; renewed at 208 or 227 (`b2-c22/score.json`) |
| 205/L206 | remove | claim-read | ES:DI still from 192, no write in between (`b2-c22/score.json`) |
| 206/L207 | remove | claim-read | AX still es:[di+2] from 193, no write in between (`b2-c22/score.json`) |
| 207/L208 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 211/L212 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 213/L214 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 215/L216 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 217/L218 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 221/L222 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 228/L230 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 230/L232 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 232/L234 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 234/L236 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 236/L238 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 237/L239 | remove | claim-read | ES:DI still from 192; the store at 228 (LOC_0C) does not reach ARG_PTR (`b2-c22/score.json`) |
| 239/L241 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 241/L243 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 243/L249 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 246/L253 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 256/L263 | remove | case | Stored case 68: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:85; pool 4`) |
| 262/L270 | remove | claim-read | AX was stored to LOC_1E one line above (`b2-c22/score.json`) |
| 263/L271 | remove | claim-read | ES:DI still from 192/206/239; ARG_PTR not written (`b2-c22/score.json`) |
| 266/L274 | remove | case | Stored case 69: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:86; pool 5`) |
| 267/L275 | remove | case | Stored case 69: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:87; pool 5`) |
| 268/L276 | remove | case | Stored case 69: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:88; pool 5`) |
| 272/L281 | remove | case | Stored case 70: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:89; pool 8`) |
| 274/L283 | remove | claim-read | On the nonnegative X arm, CWD at this site sets DX to zero; the width zero-extension before it already set DX to zero. The intervening two moves and argument load do not change DX. (`b2-c22/score.json`) |
| 279/L288 | remove | claim-read | ES:DI still from 271; stores LOC_16, LOC_14 do not reach ARG_PTR (`b2-c22/score.json`) |
| 282/L292 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 284/L296 | remove | claim-read | Only FLAGS change: the host branch compares the values directly, and the later XOR/SUB path or the mode CMP replaces the relevant flags before an outside boundary. (`b2-c22/score.json`) |
| 286/L302 | remove | claim-read | On the clipping branch, the reloaded X is still nonnegative. The width comparison started with DX zero, and neither CMP nor the branch touches DX, so CWD leaves DX unchanged here. (`b2-c22/score.json`) |
| 289/L305 | remove | claim-read | ES:DI still from 288; no write in between (`b2-c22/score.json`) |
| 292/L308 | remove | claim-read | DX is 0 since 302; FLAGS renewed at 309 (`b2-c22/score.json`) |
| 298/L315 | remove | claim-read | LOC_14 holds ARG_W-1 since 276; no write in between (`b2-c22/score.json`) |
| 300/L322 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 301/L324 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 314/L339 | remove | case | Stored case 71: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:90; pool 9`) |
| 315/L340 | remove | case | Stored case 72: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:91; pool 10`) |
| 327/L355 | remove | claim-read | The comparison cannot cause an early exit because AX is zero and the bound is unsigned. The row body starts with update_row_start, whose ADD replaces the arithmetic flags before an outside boundary. (`b2-c22/score.json`) |
| 330/L362 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 359/L414 | remove | case | Stored case 70: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:92; pool 8`) |
| 360/L415 | remove | case | Stored case 74: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:93; pool 12`) |
| 362/L417 | remove | case | Stored case 66: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; reasons7b/proof-20261225g.log:94; pool 1`) |
| 374/L436 | remove | case | Stored case 68: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; search7b/out/RES_0464_2632.json n374`) |
| 377/L439 | remove | case | Stored case 66: unchanged C passed; exact mutation failed the boundary comparison. (`verify/RES_0464_2632.json; search7b/out/RES_0464_2632.json n377`) |
| 378/L440 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 380/L443 | remove | same-code | Matching normalized optimized output and data directives with the current header. (`equiv-current.jsonl`) |
| 381/L444 | remove | claim-read | DI is already LOC_21 from 437; no write in between (`b2-c22/score.json`) |
| 383/L448 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 384/L451 | remove | endless | Earlier instrumented limit probe reported endless; not a boundary-parity detection. (`reasons7b/auto.jsonl:444`) |
| 388/L458 | remove | claim-read | The comparison cannot cause an early exit because AX is zero and the bound is unsigned. The row body starts with update_row_start, whose ADD replaces the arithmetic flags before an outside boundary. (`b2-c22/score.json`) |
| 393/L467 | remove | claim-read | AL not read; AX renewed at 90/478 or at 125, before a call or return (`b2-c22/score.json`) |
| 394/L469 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |
| 404/L485 | remove | flags-safe | Flag-lifetime check: changed arithmetic flags are replaced before a use or boundary. (`flagrule/flagsafe.py`) |

## Open points and limits

No live gameplay, hardware timing, EGA aperture behavior, unbounded callee integration, or independent PR review was verified. The resident exclusion continues to depend on the pinned media and the no-calculated-jump-target assumption. The original sweeps were not rerun wholesale.
