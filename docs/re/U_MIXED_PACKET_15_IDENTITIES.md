# Packet 15 — four DOS16 routines

Zero credit. Four pinned readable-C bodies, original-byte fixtures and registration. Eight approved never-run starts, proved with the indicated assumptions.

The checker pins `GAME.OVR` and `START.EXE` before checking the body hashes. Original game media and private listings are not included.

## Bodies

| Routine | Media span | File offset | Bytes / starts | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | GAME.OVR unit 005Eh: [0191h,0232h) | 01298Ch | 161 / 61 | `63a9dfb5b8718cf56f2f3d8ffe7be4fc6c08f05a73e772fcfa6b197d82aa3fc2` | [overlay_u5e_handler_0191_dos16.c](../../src/game/combat/roll_scale_and_dispatch_pending_attack_damage.c) / `packet-7b` |
| `OVL_03B0_0D9A` | GAME.OVR unit 03B0h: [0D9Ah,10AAh) | 02D669h | 784 / 313 | `f7da30b1ef0378e05b7543019da9e3b51ef699f8bc88178364750ee6f1de2963` | [overlay_u3b0_handler_0d9a_dos16.c](../../src/recovered/overlay_u3b0_handler_0d9a_dos16.c) / `packet-7d` |
| `OVL_005E_20C3` | GAME.OVR unit 005Eh: [20C3h,23F5h) | 0148BEh | 818 / 307 | `f45f78a706de73d110977e4bcba64a17fcbb3c682ef3bdd06e88925644e3eb1a` | [overlay_u5e_handler_20c3_dos16.c](../../src/game/spells/collect_spell_target_pointers_by_row_mode.c) / `packet-7b` |
| `OVL_0077_1CEE` | GAME.OVR unit 0077h: [1CEEh,1EC8h) | 022D28h | 474 / 179 | `f9f2a6d58f1a039cf2b41f0a13b3fbaba95d65ab5488aa2a2d5f8941e19addc8` | [overlay_u77_handler_1cee_dos16.c](../../src/recovered/overlay_u77_handler_1cee_dos16.c) / `packet-7b` |

## Who wrote and read the C

| Routine | Full static readings | C snapshot and finding |
| --- | --- | --- |
| `OVL_005E_0191` | `a-h4`, `b-g4`: +0191h–+022Fh, 61 starts each | Both PASS; each saved C input differs from the staged source only in the header comment. |
| `OVL_03B0_0D9A` | `a-7d2`, `b-7d2`: +0D9Ah–+10A7h, 313 starts each | Both caught their single plant. A: +0FF2h skips the block on `ext_flag == 0`; C L373 enters it on nonzero. B: +0F59h skips the block on signed `AX <= enabled`; C L329 enters it only on signed greater. |
| `OVL_005E_20C3` | `a-i13`, `b-i13`: +20C3h–+23F2h, 307 starts each | Both caught their single plant. A: +21E0h and +22A0h load the BX word from `DS:[DI+65BBh]`, not `65B9h` (C L102). B: +23E6h skips writing zero to the output byte for a nonzero count; C L242 writes only for count zero. |
| `OVL_0077_1CEE` | `a-i6`, `b-i6`: +1CEEh–+1EC5h, 179 starts each | Both caught their single plant. A: the AX store to the local price is a word, not a byte (C L96). B: the helper that pushes a memory word reads a word, not a byte (C L32), including the `DS:4716` push at +1D59h. |

All four C bodies were written by Gemini Helium. Each planted reader snapshot differs from the staged C only in the stated planted line and the author comment. These are full-body readings of the staged logic with the reported corrections, not repair-range readings or independent PR reviews.

## Identity or name

The applicable decisions are `RULING-7B-IDENTITIES.md` and `PACKET-7B-IDENTITIES-2-5.md`, and `RULING-IDENTITY-72.md` with `identity-72/PROPOSAL.md`. Factor (a) is dependence on documented game state; factor (c) is a change enacted by the body or through a call. The names here do not change the credit ledger.

| Routine | Reading | Pinned grounds |
| --- | --- | --- |
| `OVL_005E_0191` | Computes and dispatches the attack effect value; identity factors (a, c). | The [attack-resolution caller](U_MIXED_7B7_IDENTITIES.md), `OVL_005E_1406` at +1714h, calls +0191h. The routine loads three indexed character bytes at +019Eh, +01AEh and +01C7h; the meanings of `C+114h`, `C+116h` and `C+118h` are **undocumented**. It passes the first two to the roller at +01B4h, adds the signed third byte to the zero-extended result and stores the low byte in `DS:6818` at +01CFh. When +2574h returns nonzero, +01F5h reads documented [level display slot 6](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) `C+9Ch`, sign-extends it, shifts AX right twice, adds two, multiplies by the current effect byte and stores the low byte at +020Ah. +020Dh clears `DS:6819`. See the [effect-scale or clear routine](U38_EFFECT_SCALE_CLEAR_2D88.md) for an independent consumer of `DS:6818`. |
| `OVL_03B0_0D9A` | Interactive list picker; identity factors (a, c). | `OVL_001E_09D7` +0B70h, `OVL_0020_0B14` +0BE1h, and [`OVL_0077_0EF8`](U77_SPLIT_17ED_IDENTITY.md) +128Fh call the `03C5:0034` loader entry for this body. +0DEAh initializes byte `DS:6B2B` to one (highlight index; see [the gameplay path](GAMEPLAY_PATH.md)). +0E97h reads and +0EA8h updates the [list base G](U3B0_CURSOR_STEP_0CC5.md) at `DS:6B29`. The cancel path clears both words of the caller's far-pointer output at +106Dh and +1070h; another path fills both at +108Fh and +1092h. |
| `OVL_005E_20C3` | Chooses targets; identity. | `OVL_002F_007A` at +008Bh/+008Eh stores `0068:0066` in `DS:6B84/6B86`; that [loader entry](OVERLAY_FUNCTION_LEDGER.md) leads to unit 005E +20C3h. In 20C3, +2105h/+2109h read and mask the indexed mode byte at `DS:[DI+3200h]`; the zero mode copies the active-character pointer `DS:5D92/5D94` into `DS:6C95/6C97` at +2116h/+2119h and sets the [target count](U_MIXED_HELIUM_1_IDENTITIES.md) `DS:6C94` to one at +211Dh. The repeated-choice path compares both words of each stored target and only appends an unmatched pointer, at +2371h/+2375h. The hook store is a static linkage, not a live invocation. |
| `OVL_0077_1CEE` | Sells an item; identity. | `OVL_0077_0EF8` +1451h calls +1CEEh. +1D07h/+1D0Bh take half the item record's word at `+3Ah` when it is nonzero. The +1DDAh prompt is followed by the +1DDFh comparison with `59h` (`Y`); +1DE1h branches to the accepting path. That path passes both far pointers at +1E08h, takes quotient and remainder of the price by five at +1E15h/+1E22h, and updates the active character's [coin words](U_MIXED_7B5_IDENTITIES.md) `+90h` and `+8Eh`. One path adds the excess to `DS:6804/6806` at +1E83h/+1E87h. These instructions establish the sale and the stores, without assigning additional field names here. |

## Checks

| Routine | Fixture | Stored cases | Returning cases | Starts reached by returning cases | Refused call sites | Cross-compiler comparisons | Never-run starts proved | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | [OVL_005E_0191.json](../../tests/recovered/dos16_cases/OVL_005E_0191.json) | 46 | 42 | 60 | 4 | GCC -O0 and Clang -O2 PASS | 1 | 01D7 not taken |
| `OVL_03B0_0D9A` | [OVL_03B0_0D9A.json](../../tests/recovered/dos16_cases/OVL_03B0_0D9A.json) | 58 | 30 | 312 | 25 | GCC -O0 and Clang -O2 PASS | 1 | None |
| `OVL_005E_20C3` | [OVL_005E_20C3.json](../../tests/recovered/dos16_cases/OVL_005E_20C3.json) | 70 | 57 | 306 | 12 | GCC -O0 and Clang -O2 PASS | 1 | 221F not taken |
| `OVL_0077_1CEE` | [OVL_0077_1CEE.json](../../tests/recovered/dos16_cases/OVL_0077_1CEE.json) | 71 | 55 | 174 | 16 | GCC -O0 and Clang -O2 PASS | 5 | 1D2C taken |

245 stored cases, 184 returning cases, 852 returning instruction starts and 57 decoded refusal sites, with 13 added refusal fixtures. The checker compares registers, FLAGS and RAM at the stated boundaries and the outside-call sequence. Refusal or another stopped outcome is not returning coverage.

## Never-run starts and missing directions

These are the only excluded starts. Every other decoded start was reached by a returning fixture. All four proofs assume calls return to the next instruction and leave open jumps into the middle of an instruction and calculated targets that appear nowhere in the unit as a word.

- `OVL_005E_0191` +01D9h: **proved under assumption 1**. No code calculates the address of the two displacement bytes of a near jump or call and uses them as a code/data address. `CMP byte ptr [6818h],0` at +01D2h clears CF for every byte. Thus `JAE` at +01D7h always takes the branch to +01DEh, and the zero store on its fall-through cannot execute.
- `OVL_03B0_0D9A` +107Ah: **proved without a numbered assumption**. No decoded edge enters this jump. +1078h is an unconditional jump to +10A1h, not a fall-through; the `JNE` at +1066h goes to +107Ch. Both directions of every decoded conditional were observed in returning cases.
- `OVL_005E_20C3` +2221h: **proved under assumption 2**. No code calculates a way into the exact bytes of a length-prefixed literal passed only once and directly to `0AF8:0B0B` or `0AF8:0B98`. This includes: after 0AF8:0B0B, no called routine hands SI back as a place to jump to. AL is in 8..14 at +221Dh, so the unsigned branch at +221Fh always jumps to +2224h.
- `OVL_0077_1CEE` +1D46h, +1D49h, +1D4Dh, +1D4Fh, +1D52h: **proved under assumptions 2 and 3**. Assumption 2 has the same literal-only scope: after 0AF8:0B0B, no called routine hands SI back as a place to jump to. Assumption 3 holds the record byte `ES:[DI+2Eh]` and the pointer argument `SS:[BP+6]` unchanged between +1D1Dh and +1D27h. The byte has to equal `49h` to reach the second read, so it cannot equal `1Ch` there. Thus +1D2Ch cannot branch to +1D46h.

### Calls after the string copy

In each row the bytes contain no jump or call through SI. These are the call sites reachable after each `0AF8:0B0B` return, stopping at a string helper that reloads SI or the row's return. These are possible sites, not a linear trace.

| Routine | String copy site | Call sites before next SI load or return | Boundary sites |
| --- | --- | --- | --- |
| `OVL_005E_20C3` | +238Eh | +230Bh `near 1E16`, +238Eh `0AF8:0B0B`, +2393h `00BA:1693`, +23B0h `03E0:005C`, +23C9h `03E0:0061`, +23CFh `03E0:0034` | +238Eh (string helper loads SI on entry), +23F2h (row returns) |
| `OVL_0077_1CEE` | +1D91h | +1D9Fh `00BA:1073`, +1DA4h `0AF8:0B98` | +1DA4h (string helper loads SI on entry) |
| `OVL_0077_1CEE` | +1DCCh | +1DDAh `03C5:0039`, +1DF0h `0AF8:0B0B`, +1EBDh `03F1:0137` | +1DF0h (string helper loads SI on entry), +1EC5h (row returns) |
| `OVL_0077_1CEE` | +1DF0h | +1DF5h `00BA:1693`, +1E08h `00BA:1509`, +1E3Ch `008F:0025`, +1E4Fh `0AF8:0B0B`, +1EBDh `03F1:0137` | +1E4Fh (string helper loads SI on entry), +1EC5h (row returns) |
| `OVL_0077_1CEE` | +1E4Fh | +1E54h `00BA:1693`, +1EBDh `03F1:0137` | +1EC5h (row returns) |

The byte scan of 12 direct callees and the #2408 review's resolved call closures (195 routines for 20C3, four for 1CEE) found no counterexample. Neither row uses returned SI as a target. Calls through memory in 20C3's closure were not resolved.

For 1CEE the proof directly needs the text `1C9A–1CB1` (`0AF8:0B98`). Dropping its predecessor `1C8B–1C9A` (`0AF8:0B0B`) before classification drops both and makes the proof refuse. Dropping only the predecessor from the already-classified set still passes: the dependency is the kept-text chain.

The 1CEE interrupt reading identifies these program-installed vectors in the unpacked resident image:

| Vector | Handler | Resident image install offset |
| --- | --- | --- |
| 08h timer | `08AE:13EA` sound driver | `9E7E` |
| 1Bh Ctrl-Break | `0A40:012D` Turbo CRT | `A493` |
| 00h divide | `0AF8:00DF` Turbo System | `AFE5` |
| 23h Ctrl-C | `0AF8:00E6` | `AFED` |
| 24h critical error | `0AF8:00AE` | `AFF5` |
| 3Fh | `0AF8:00D7` | `AFFD` |
| 3Fh overlay manager | `0AA2:02E6` | `AAFB` |

Only 08h and 1Bh can run between the reads. The CRT writes its own state; the sound driver writes its variables and voice records and can chain to the prior BIOS handler. **It has not been shown that none of the interrupt handlers writes to the record.** Driver bounds, aliasing and other resident code were not ruled out.

### Returning coverage for the duplicate-target message

The nine `OVL_005E_20C3` starts previously seen only in stopped cases are +2384h, +2387h, +2388h, +2389h, +238Ch, +238Dh, +238Eh, +2393h and +2398h. Appended case 70 continues stopped case 66: synthetic message reply 13 sets `SS:[BP-1]` to one; targeting reply 17 returns `AL=0`, so +23D6h decrements the remaining count to zero. This case returned with original-byte full-state parity and reached all nine starts. It does not claim these exact replies occur during gameplay.

## Access observations (returning cases only)

| Routine | Returning cases observed | Whole-case access-set differences | Cases with differing intervals | Differing intervals | Kinds of interval difference |
| --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | 42 | 0 | 0 | 0 | None |
| `OVL_03B0_0D9A` | 30 | 0 | 0 | 0 | None |
| `OVL_005E_20C3` | 57 | 0 | 0 | 0 | None |
| `OVL_0077_1CEE` | 55 | 0 | 0 | 0 | None |

An interval ends at an outside call or routine return. Access-set means address membership, not access sequence or hardware timing. A case with equal aggregate sets can differ in one or more intervals. All four rows in [the aperture census](aperture_observability.csv) are flat and not aperture-observable. The comparisons do not establish EGA aperture parity.

## Mutation settlement

Each sweep is counted once per mutation number, excluding the baseline. A `case` ground means unchanged C passed and the exact mutation failed the same stored case under the checker. `endless` means a separate instrumented probe reported repeated state before an outside call; a CPU limit by itself is not a detection. `flags-safe` means changed arithmetic FLAGS are replaced before use. `claim-read` and `read` are checked static reasons, separate from the full C readings.

The `same-code` grounds use the recorded `equiv.py` model: force-inlined helpers, opaque RAM operations that do not alias the CPU struct, and comparison of normalized GCC optimized output and data directives with `-std=gnu11 -w -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -S -DDOS16_SHIFT_AF=0 -fdump-tree-optimized=<dump>`. CPU state, including FLAGS, is exposed at comparison boundaries. This is not plain production assembly equality.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Reached CPU limit | Required grounds |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | 73 | 69 | 2 | 2 | 0 | 2 |
| `OVL_03B0_0D9A` | 301 | 260 | 10 | 13 | 18 | 31 |
| `OVL_005E_20C3` | 332 | 306 | 5 | 19 | 2 | 21 |
| `OVL_0077_1CEE` | 235 | 202 | 6 | 27 | 0 | 27 |

941 mutations; 81 grounds: 16 case, 34 claim-read, 14 endless, 8 flags-safe, 1 read, 8 same-code. No ungrounded mutation in the pinned sweep scope. The ground for `OVL_0077_1CEE` n170 is stack-layout dependent: it requires the two pushes not to overlap the local word, as in the balanced fixture replies. The other static grounds do not require a DS/SS/BP layout restriction. The eight instruction exclusions are a separate proof obligation.

## Exact grounds

C line numbers refer to the pinned bodies. The static grounds concern values at calls and returns in the C model, not identical memory-access traces.

### OVL_005E_0191

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 40/L40 | remove | read | L38 reads the index at BP+6 and the far pointer at BP+12 through BP+15. L39 writes only SS:BP-2 through BP-1, distinct for every BP even across wrap, and sets AL. Thus L40 would recompute the same ES:DI, offset, zero AH and ADD flags; L41 overwrites AL before the call. (`reasons7b/b02/reasons.jsonl`) |
| 52/L59 | remove | case | Stored case 46: unchanged C passed and the exact mutation failed. (`packet-7b2/proofs.log:3; mine case 1`) |

### OVL_03B0_0D9A

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 10/L29 | const+1 | case | Stored case 17: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 11/L30 | const+1 | case | Stored case 1: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 32/L52 | const+1 | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 33/L53 | const+1 | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 39/L60 | const+1 | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 40/L61 | const+1 | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 52/L142 | const+1 | case | Stored case 1: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 60/L229 | const+1 | claim-read | The branch uses node_flag, not FLAGS. Break reaches XOR at L152 via L240; continue reaches OR at L141 via L224. INC at L236 preserves CF until then; neither path tests it or calls out first. (`cl-late1`) |
| 89/L372 | const+1 | claim-read | L373 tests ext_flag, not FLAGS. The nonzero path reaches CMP at L376; the zero path reaches CMP at L418. No intervening flag use or call. (`cl-late1`) |
| 177/L148 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 178/L149 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 182/L157 | remove | case | Stored case 28: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 183/L158 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 184/L159 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 185/L160 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 186/L161 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 202/L201 | remove | claim-read | The null-pointer branch has AX=0 from OR at L141. LES at L200 changes only ES:DI. Zero-result OR and XOR give the same six modeled arithmetic flags and AX. (`cl-late1`) |
| 216/L229 | remove | claim-read | L230 branches on node_flag. Break reaches XOR at L152 via L240; continue reaches OR at L141 via L224. INC at L236 preserves CF, but neither path tests it or calls out first. (`cl-late1`) |
| 217/L234 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 221/L244 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 225/L254 | remove | claim-read | L255 compares the C values AX and sel. Its taken path has loads and stores only; mark_dirty at L185–L188 is LES and a byte store, not an outside call. Both paths replace FLAGS at L266. (`cl-late1`) |
| 226/L256 | remove | claim-read | L251 already loads ES:DI from the same far-pointer slot. Between the loads are a read, CMP and the C test, with no store or call, so L256 reloads identical words for any layout. (`cl-late1`) |
| 230/L263 | remove | case | Stored case 45: unchanged C passed and the exact mutation failed. (`cl-late1/made.jsonl:17; mine case 1`) |
| 271/L372 | remove | claim-read | L373 uses ext_flag directly. The next operation that can affect or use arithmetic flags is CMP at L376 if nonzero, or CMP at L418 if zero; neither route calls out first. (`cl-late1`) |
| 275/L390 | remove | claim-read | The predicate at L391 uses key. Page Up reaches CMP at L393 before its optional call or continue; all other keys reach CMP at L401. (`cl-late1`) |
| 280/L418 | remove | claim-read | On the Previous path, ext_flag was zero, so L372 compared zero with zero; L418 compares equal bytes and gives the identical six arithmetic flags before L420. Every other key reaches CMP at L425 first. (`cl-late1`) |
| 282/L432 | remove | claim-read | For Escape the C tests skip to L456, whose helper XORs AX at L178 before return. Non-Escape reaches CMP at L434. The C predicate uses key, not FLAGS. (`cl-late1`) |
| 283/L434 | remove | claim-read | For Exit the C test skips to L456, whose helper XORs AX at L178 before return. Non-Exit reaches CMP at L436. The C predicate uses key, not FLAGS. (`cl-late1`) |
| 295/L464 | remove | case | Stored case 30: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 296/L465 | remove | case | Stored case 30: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 298/L472 | remove | claim-read | On each true body return the last write of the return byte is from the matching AL: zero via L178/L181 on L203 or L456, or AL from L448 stored at L449. No write, callback or register change intervenes before L472; refused calls bypass it. (`cl-late1`) |

### OVL_005E_20C3

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 57/L184 | const+1 | claim-read | L184 only sets FLAGS; L185 tests found. If zero, INC at L186 may preserve CF but shifts at L191/L192 replace the flags before observation; otherwise CMP at L198 replaces them before any outside call. (`confirmed legacy claim list; pinned C statement`) |
| 129/L307 | const+1 | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 132/L310 | const+1 | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 208/L98 | remove | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 214/L105 | remove | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 219/L112 | remove | claim-read | The DS writes at L108/L109 can change LOC_CNT when DS and SS overlap, so AL need not equal cur. L114–L117 use cur, not AL; L91 reloads AL on the next iteration and L121 reloads AL on exit, before any call or return. (`reasons7b/b16/reasons.jsonl`) |
| 220/L113 | remove | case | Stored case 68: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226e.log:8; mine case 1`) |
| 222/L117 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 227/L130 | remove | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 232/L144 | remove | claim-read | OR at L144 writes AL back unchanged. For zero, DEC at L146 may preserve CF but the next CMP at L137 replaces FLAGS; for nonzero, CMP at L155 replaces them. Neither path uses the changed flags or calls out first. (`confirmed legacy claim list; pinned C statement`) |
| 238/L155 | remove | claim-read | L156 tests AL and lim directly. Entering the loop reaches shifts at L161/L162; skipping it reaches CMP at L184. Neither path uses incoming flags or calls out before replacement. (`confirmed legacy claim list; pinned C statement`) |
| 239/L157 | remove | case | Stored case 69: unchanged C passed and the exact mutation failed. (`search7b/out/OVL_005E_20C3.json n239`) |
| 246/L166 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 247/L169 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 249/L175 | remove | claim-read | L154 loads LOC_LIMIT. The only writes before any L175 reload are to LOC_J and LOC_FOUND in SS, at BP-3 and BP-11 versus BP-12 for LOC_LIMIT; they cannot alias even at wrap. No call or SS/BP change occurs, including on loop back. (`reasons7b/b16/reasons.jsonl`) |
| 250/L176 | remove | claim-read | L177 tests j and lim directly. On equality CMP at L184 replaces FLAGS. Otherwise INC at L179 may preserve CF, but the next iteration's shifts at L161/L162 replace FLAGS before any use or call. (`confirmed legacy claim list; pinned C statement`) |
| 251/L179 | remove | endless | The follow-up probe reported repeated state before an outside call. (`reasons7b/auto.jsonl`) |
| 252/L184 | remove | claim-read | L185 tests found, not FLAGS. If zero, L186 can preserve CF but L191/L192 replace FLAGS before observation. If nonzero, CMP at L198 replaces FLAGS before the call or the decrement path. (`confirmed legacy claim list; pinned C statement`) |
| 300/L269 | remove | claim-read | and8 at L268 returns the masked byte and sets FLAGS, not AL. All mode tests use mode. Mode 0 loads AX at L272; 0Fh and 8 to 0Eh load AL at L55 before calling out; 1 to 7 load AL at L45 via L129. No path observes the earlier AL first. (`reasons7b/b16/reasons.jsonl`) |
| 301/L270 | remove | claim-read | On mode zero AND at L268 and CMP at L270 leave the same six modeled arithmetic flags. Nonzero modes reach CMP at L280 before FLAGS can be observed; L271 uses mode directly. (`confirmed legacy claim list; pinned C statement`) |
| 322/L307 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |

### OVL_0077_1CEE

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 13/L62 | const+1 | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 14/L63 | const+1 | claim-read | Changing >0 to >1 affects only v3a=1. With no intervening write, the reload gets 1, L66 shifts it to zero and L67 writes the zero already at BP-LOC_PRICE from L58. AX remains zero; L72 replaces shift flags before either the quantity return or further work. (`reasons7b/b06/reasons.jsonl`) |
| 20/L77 | const+1 | case | Stored case 66: unchanged C passed and the exact mutation failed. (`search7b/out/OVL_0077_1CEE.json n20`) |
| 21/L78 | const+1 | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 22/L80 | const+1 | claim-read | Changing the predicate from 49h to 4Ah changes which byte enters L81. Within this C routine the pointer slot and record byte are only read, so in either version the reread cannot be 1Ch and direct_mul remains false. L87 loads the same ES:DI and XOR at L89 replaces differing flags before any observation. (`reasons7b/b06/reasons.jsonl`) |
| 23/L82 | const+1 | case | Stored case 67: unchanged C passed and the exact mutation failed. (`search7b/out/OVL_0077_1CEE.json n23`) |
| 24/L83 | const+1 | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 25/L84 | const+1 | claim-read | The branch requires kind=49h. L81/L82 reread the same pointer and byte, with no write or call, so comparing that byte with either 1Ch or 1Dh leaves direct_mul false. The division path is unchanged. (`reasons7b/b06/reasons.jsonl`) |
| 131/L60 | remove | case | Stored case 68: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225d.log:3; mine case 5`) |
| 132/L62 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 133/L64 | remove | claim-read | Between L60 and L64 there is only a read of the item word and a FLAGS-only CMP. The argument bytes and ES:DI do not change; L65 reads the same word without the reload. (`reasons7b/b06/reasons.jsonl`) |
| 137/L70 | remove | claim-read | ES:DI still holds the pointer from L60 or L64. The only possible write is the word at SS:BP-2 at L67, disjoint from the pointer at SS:BP+6 through BP+9 even when offsets wrap. L71 reads the same quantity. (`reasons7b/b06/reasons.jsonl`) |
| 139/L76 | remove | claim-read | L70 loaded ES:DI. The quantity read, CMP and branch at L71–L74 make no memory or ES:DI change. On the continuing path L76 would only reload the same argument. (`reasons7b/b06/reasons.jsonl`) |
| 140/L78 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 141/L81 | remove | claim-read | L76 loaded ES:DI, and L77–L80 perform a read, CMP, and local C assignment/test without writing the argument or ES:DI. L81 would repeat the same load. (`reasons7b/b06/reasons.jsonl`) |
| 142/L82 | remove | claim-read | The L80 predicate establishes kind=49h. The repeated LES reads the same far pointer, with no write or call, so the L82 reload would also yield 49h. L83 and L84 get the same value. (`reasons7b/b06/reasons.jsonl`) |
| 143/L83 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 144/L84 | remove | claim-read | On the L80 branch the unchanged pointer and byte read back 49h, not 1Ch. L84 would only reassign false to direct_mul, already false from L79; the division at L92–L94 still runs. (`reasons7b/b06/reasons.jsonl`) |
| 145/L87 | remove | claim-read | L76, or L81 on the branch, loaded the unchanged argument into ES:DI. L82–L84 do not write the argument or the pointer registers, so L88 reads the same byte with or without L87. (`reasons7b/b06/reasons.jsonl`) |
| 164/L121 | remove | claim-read | L115 sets CX=5; DIV at L116 writes AX/DX, not CX. L117–L120 write memory, AX, DX and flags only, with no call. The second DIV sees 5 even without L121. (`confirmed legacy claim list; pinned C statement`) |
| 170/L129 | remove | claim-read | L126 stores AX at SS:BP-LOC_PART2. The push_far_at at L128 moves SP and writes two words below it, without changing AX. With balanced replies its writes at BP-020Ah and BP-020Ch miss BP-LOC_PART2 for every BP, even at wrap. This ground requires the pushes not to alias that word; a reply with SP=BP-4 can overwrite it, so L129 is not redundant for arbitrary returned SP. (`reasons7b/b06/reasons.jsonl; n170-layout.log (balanced and shifted-SP replies)`) |
| 177/L147 | remove | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 178/L148 | remove | flags-safe | No use before complete replacement of the changed arithmetic FLAGS. (`flagrule/flagsafe.py`) |
| 182/L154 | remove | claim-read | L147 sets AX=out. L148/L149 only compare/test values; no store, callback or AX change occurs before L154. Removing the reread leaves the same AX for the ES:[DI+90h] addition at L156. (`reasons7b/b06/reasons.jsonl`) |
| 189/L161 | remove | case | Stored case 69: unchanged C passed and the exact mutation failed. (`search7b/out/OVL_0077_1CEE.json n189`) |
| 191/L164 | remove | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:23; mine case 8`) |
| 197/L171 | remove | case | Stored case 71: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:24; mine case 9`) |

## Not verified

No live gameplay, hardware timing, unbounded callees or full CI. These are bounded fixture comparisons with synthetic outside replies. The original sweeps were not rerun wholesale; the case-backed grounds were replayed exactly.
