# Packet 17 — encounter opcode 001C:1EF8

Zero credit. One pinned readable-C body and its fixtures. This packet installs only the twenty VP-authorized, proved never-run entries for this row. It changes no credit or accounting rows.

Initial assembly base: `debdb98450eb8ca7e1e2df380accb43e2e5a83a2`; this packet includes the reviewed proof from `fe44ac9398d3fff838ac6f2b1749b8a191e91f77`, merged in main `8dbd659cc04f4aee7552e16e9cf527ea61921486`. The checker pins START.EXE and GAME.OVR; private media and listings are not included.

## Body

| Routine | Original span | GAME.OVR file offset | Bytes / instructions | Body SHA-256 | Pinned source |
| --- | --- | --- | --- | --- | --- |
| `OVL_001C_1EF8` | unit 001Ch: [1EF8h,25A8h) | 002C3Eh | 1712 / 628 | `60025e0b4f0f53cf3ed94d979275296f247a83ed6958f88cbb98cf5bb41fc4e6` | [overlay_u1c_handler_1ef8_dos16.c](../../src/game/encounters/ecl_run_encounter_choice_loop.c) (`packet-7c/tree`) |

## Authorship and readings

Gemini Helium wrote the pinned C. `a-7c3` (18:29Z) and `b-7c3` (18:30Z), 2026-12-25, each read all 628 instructions and found both blind plants. The A copy differs at +2077h (wrong window-1 offset) and +2191h/+21F8h (wrong branch sense); the B copy differs at +1F43h (wrong destination offset) and +2258h/+225Ah (wrong mode-1 branch sense). The canonical source differs from each copy only at its two documented plants and the author comment. Their HOLDs identify these plants, not remaining defects in the pinned source. They are not PR verdicts.

## Identity (a, c)

`RULING-IDENTITY-72.md` covers the encounter opcode. `OVL_001C_2F2D +30AEh` near-calls `+1EF8h` from the ECL dispatcher. `+1EFFh` writes byte 1 to DS:84E9h. `+1F3Fh` loads the window-1 pointer DS:49D6h and `+1F43h` writes the word at `+580h`; `+1FFCh` reloads the same pointer and `+2000h` writes `+582h` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md) defines the window pointer). `+2009h/+2012h` read/compare those two words. Separately, `+2187h` loads the window-0 pointer DS:49D2h and `+218Bh` compares its `+1CCh` word with zero. The latter is the window-0 access; the `+580h` store is in window 1, not window 0. No identity credit is added here.

## Checks

| Routine | Fixture | Stored cases | Returning instruction starts | Proved exclusions | Refusal sites | Compiler runs | Unobserved conditional directions |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_001C_1EF8` | [OVL_001C_1EF8.json](../../tests/recovered/dos16_cases/OVL_001C_1EF8.json) | 171 | 608 | 20 | 48 | GCC -O0 and Clang -O2 PASS | 22CB taken, 23D6 taken |

121 returning and 50 stopped fixtures. Original-byte parity covers full register, FLAGS, RAM and synthetic outside-call boundaries, not live gameplay or each memory access. `+23D6h JB +2419h` is unobserved: the decoded predecessor branch `+237Ah JNE +23D4h` follows `CMP AL,0` at +2378h and admits only nonzero AL; +23D4h compares that unchanged AL with unsigned 1. This is a branch explanation, not another instruction entry.

The twenty entries are exactly the +22CBh taken-edge block: +22F4h, +22F6h, +22F7h, +22F9h, +22FAh, +22FCh, +22FDh, +22FFh, +2300h, +2302h, +2303h, +2305h, +2306h, +230Ah, +230Bh, +230Ch, +230Fh, +2310h, +2311h, +2316h. Each names the three assumptions in [the separate proof](OVL_001C_1EF8_NEVER_RUN.md): pinned disjoint DS/SS pointer layout, no asynchronous change of the far word or pointer, and no use of the cross-boundary RETF/literal pair at +25A7h as a target word. The two `LCALL` starts +2311h and +2316h are in that proved block, and are not included in the 48 reachable call-site refusal checks. List entries use the raw unit instruction bytes before replay relocations. The pinned proof was run before registration and by production checking.

Starting at +2200h does not need assumption 1: it sets choice to 4 at `SS:[BP-1]`, and the later scratch store at +220Eh writes `SS:[BP-043Ah]`, a distinct byte 0439h away in the same segment. The later choice reload at +225Fh therefore cannot pass the choice-3 test at +22BDh, regardless of the far pointer.

The proof also shares the [general never-run premises](RES_00BA_2B5E_CPU.md): original instructions and return frames remain intact, every call returns to the next instruction, external overlay calls enter through the loader stubs, no target that is calculated or loaded and stands nowhere in the unit as a word supplies an alternate entry (the data segment and other units are not searched for such words), control does not enter the middle of an instruction, and the decoder is right. Assumption 2 also excludes corruption by the CPU's interrupt-entry pushes of FLAGS, CS and IP: the word and its pointer must not lie in the part of the stack those pushes write below SP. As the general walk does for every routine, this proof also assumes nothing asynchronously writes the frame bytes `[BP-1]` and `[BP-43Ah]`.

## Access observations

Width and order are diagnostic, separate from boundary parity.

Among 121 returning fixtures the whole-case width observer reports 0 differing cases. The order observer reports 0 distinct cases with 0 differing intervals. Difference kinds (width/order): none / none. Aperture row: `overlay_u1c_handler_1ef8_dos16.c,flat,no,no`.

## Mutation settlement

| Routine | Mutations | Detected in sweep | Did not compile | Survived | CPU limit | Settled in stated scope |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_001C_1EF8` | 618 | 501 | 11 | 106 | 0 | 106 |

106 reused settlement grounds: 11 case, 73 claim-read, 12 flags-safe, 10 same-code. The blind claim batch `cl-fin2` detected 23/23 plants. The eight cl-fin2 replays use pool cases 1–8. The three late-case replays use pool cases 9, 10 and 9 for n185, n247 and n564, respectively. A `same-code` ground compares normalized optimized code/data in the equivalence model, not plain production assembly. A `flags-safe` ground checks complete replacement before a use. Grounds about dead paths retain the proof’s scope; they are not unconditional equivalence.

## Exact grounds

| Mutation / C line | Change | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 64/L181, 93/L276, 101/L297, 106/L306, 114/L327, 158/L413, 213/L505, 215/L508, 262/L573 | const+1 | same-code | Matching normalized optimized code and data directives. (`equiv/7c-2.jsonl`) |
| 85/L258 | const+1 | claim-read | L258 flags dead: L263 xor8 / L283 cmp16 before any call (`cl-fin2/score.json`) |
| 91/L273 | const+1 | claim-read | L273 flags dead: L276 or L378 cmp before next call (`cl-fin2/score.json`) |
| 95/L283, 108/L313, 193/L474, 245/L548, 285/L623 | const+1 | flags-safe | No use before complete replacement of the changed FLAGS. (`flagrule/flagsafe.py`) |
| 104/L303 | const+1 | claim-read | L303 flags dead: L306 / L378 (`cl-fin2/score.json`) |
| 117/L333 | const+1 | claim-read | L333 flags dead: L336 / L378 (`cl-fin2/score.json`) |
| 119/L336 | const+1 | claim-read | L336 flags dead: L318 xor8 / L378 (`cl-fin2/score.json`) |
| 127/L360 | const+1 | claim-read | L360 flags dead: L365 / L258, no call between (`cl-fin2/score.json`) |
| 130/L365 | const+1 | claim-read | L365 flags dead: L258 (`cl-fin2/score.json`) |
| 183/L458 | const+1 | claim-read | L458 flags dead: L462 / L474 (`cl-fin2/score.json`) |
| 185/L461 | const+1 | case | Stored case 162: unchanged body passes; exact mutation fails. (`reasons7b/proof-20261226j.log:2; pool 9`) |
| 186/L462 | const+1 | claim-read | L462: count!=0 path: dec16 (L124) resets flags, CF=0 in both; count==0 branch (L467) unreachable: L411 needs same word !=0 (else choice 3->4 at L415), only write before L461 is L422 LOC_MODE=1, nonzero. It could matter only if SS:BP-43Ah overlapped the pointer DS:49D6h..49D9h: excluded in the four checker layouts (its last digit is 4 or Ah there, that of the pointer 6 to 9) and in the game by assumption 1 of the never-run proof; open for any other layout. For count!=0 both compares clear CF and DEC keeps it (`cl-fin2/score.json`) |
| 189/L467, 190/L467, 191/L467 | const+1 | claim-read | L467 unreachable (see n 186) (`cl-fin2/score.json`) |
| 192/L470 | const+1 | claim-read | L470 REPEAT 1->2: only tested !=0 (L633), rewritten 0 at L370 before the next call, nothing reads it in between (`cl-fin2/score.json`) |
| 201/L483 | const+1 | claim-read | L483 same as n 192 (`cl-fin2/score.json`) |
| 202/L491 | const+1 | claim-read | L491 flags dead: L495 / L505 (`cl-fin2/score.json`) |
| 216/L509 | const+1 | claim-read | L509: AL=5 impossible in mode 2: MODES[5] is LOC_CHOICE itself (bp-6+5), so choice 5 gives mode 5 (L421-422) (`cl-fin2/score.json`) |
| 228/L526 | const+1 | claim-read | L526 flags dead: L528 / L532 (`cl-fin2/score.json`) |
| 229/L527 | const+1 | claim-read | L527 only decides whether L528 cmp runs; flags reset at L532 / L544 (`cl-fin2/score.json`) |
| 230/L528 | const+1 | claim-read | L528 flags dead: L532 / L544 (`cl-fin2/score.json`) |
| 240/L540 | const+1 | claim-read | L540 same as n 192 (`cl-fin2/score.json`) |
| 247/L551 | const+1 | case | Stored case 163: unchanged body passes; exact mutation fails. (`reasons7b/proof-20261226j.log:3; pool 10`) |
| 253/L557 | const+1 | claim-read | L557 same as n 192 (`cl-fin2/score.json`) |
| 258/L569 | const+1 | claim-read | L569 flags dead: L571 / L578 (`cl-fin2/score.json`) |
| 259/L570 | const+1 | claim-read | L570 only flags; reset at L573/L578/L587 (`cl-fin2/score.json`) |
| 260/L571 | const+1 | claim-read | L571 flags dead: L573/L578/L587 (`cl-fin2/score.json`) |
| 261/L572 | const+1 | claim-read | L572 only flags; reset at L578/L587 (`cl-fin2/score.json`) |
| 272/L583 | const+1 | claim-read | L583 same as n 192 (`cl-fin2/score.json`) |
| 277/L603 | const+1 | claim-read | L603 flags dead: L429 / L608 (`cl-fin2/score.json`) |
| 279/L608 | const+1 | claim-read | L608 flags dead: L444 / L613 (`cl-fin2/score.json`) |
| 281/L613 | const+1 | claim-read | L613 flags dead: L491 / L618 (`cl-fin2/score.json`) |
| 283/L618 | const+1 | claim-read | L618 flags dead: L522 / L623 (`cl-fin2/score.json`) |
| 345/L467 | invert | claim-read | L467 unreachable (see n 186) (`cl-fin2/score.json`) |
| 356/L527 | invert | claim-read | L527 inverted: only flags, reset at L532 / L544 (`cl-fin2/score.json`) |
| 366/L570 | invert | claim-read | L570 inverted: only flags, reset at L578 / L587 (`cl-fin2/score.json`) |
| 367/L572 | invert | claim-read | L572 inverted: only flags, reset at L578 / L587 (`cl-fin2/score.json`) |
| 401/L98 | remove | case | Stored case 164: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:3; pool 1`) |
| 412/L122 | remove | claim-read | L122 les: ES:DI already from les DS:49D6 (L460/476/530/550/576), no write between (`cl-fin2/score.json`) |
| 441/L181, 494/L283, 507/L313, 567/L474, 578/L508, 588/L548, 605/L623 | remove | flags-safe | No use before complete replacement of the changed FLAGS. (`flagrule/flagsafe.py`) |
| 445/L191 | remove | claim-read | L191 AH: shl by 8 (L194) drops AH, L195 add16 resets flags, L200 clears AH (`cl-fin2/score.json`) |
| 452/L199 | remove | claim-read | L199 AL already LOC_IDX from L190; between them only the two pushes at L196 and L197, below the frame, so no write to LOC_IDX or AL (`cl-fin2/score.json`) |
| 453/L200 | remove | claim-read | L200 AH already 0 (L191); flags reset by L203 shl16 on same value (`cl-fin2/score.json`) |
| 455/L202 | remove | claim-read | L202 CL already 8 (L193) (`cl-fin2/score.json`) |
| 474/L239 | remove | case | Stored case 165: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:4; pool 2`) |
| 476/L241 | remove | claim-read | L241 les same as L239, only reads between (`cl-fin2/score.json`) |
| 478/L245 | remove | claim-read | L245 les same as L241, only reads between (`cl-fin2/score.json`) |
| 479/L246 | remove | claim-read | L246 AX already same word (L240, same pointer, no write between) (`cl-fin2/score.json`) |
| 480/L247 | remove | claim-read | L247 les same as L245 (`cl-fin2/score.json`) |
| 484/L258 | remove | claim-read | L258 removed: flags reset at L263 / L283 before any call (`cl-fin2/score.json`) |
| 487/L263 | remove | case | Stored case 166: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:5; pool 3`) |
| 492/L273 | remove | claim-read | L273 removed: L276 / L378 (`cl-fin2/score.json`) |
| 493/L276 | remove | claim-read | L276 removed: L263 / L378 (`cl-fin2/score.json`) |
| 502/L297 | remove | claim-read | L297 removed: L303 (`cl-fin2/score.json`) |
| 505/L303 | remove | claim-read | L303 removed: L306 / L378 (`cl-fin2/score.json`) |
| 506/L306 | remove | claim-read | L306 removed: L288 / L378 (`cl-fin2/score.json`) |
| 510/L318 | remove | case | Stored case 167: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:6; pool 4`) |
| 515/L327 | remove | claim-read | L327 removed: L333 (`cl-fin2/score.json`) |
| 518/L333 | remove | claim-read | L333 removed: L336 / L378 (`cl-fin2/score.json`) |
| 519/L336 | remove | claim-read | L336 removed: L318 / L378 (`cl-fin2/score.json`) |
| 524/L360 | remove | claim-read | L360 removed: L365 / L258 (`cl-fin2/score.json`) |
| 526/L365 | remove | claim-read | L365 removed: L258 (`cl-fin2/score.json`) |
| 549/L413 | remove | claim-read | L413 removed: L419 xor8 (`cl-fin2/score.json`) |
| 559/L444 | remove | claim-read | L444 removed: flags left by L608 cmp8(1,1) equal those of cmp8(0,0); AL!=0 -> L448 (`cl-fin2/score.json`) |
| 563/L458 | remove | claim-read | L458 removed: L462 / L474 (`cl-fin2/score.json`) |
| 564/L460 | remove | case | Stored case 162: unchanged body passes; exact mutation fails. (`reasons7b/proof-20261226j.log:4; pool 9`) |
| 565/L462 | remove | claim-read | L462 removed: L458 cmp8(3,3) gives same flags as cmp16(0,0); count!=0 -> dec16, CF=0 both (`cl-fin2/score.json`) |
| 569/L478 | remove | claim-read | L478 removed: L474 cmp8(4,4) same flags as cmp16(0,0); count!=0 -> dec16 CF=0 (`cl-fin2/score.json`) |
| 572/L491 | remove | claim-read | L491 removed: L495 / L505 (and L613 cmp8(2,2) same flags) (`cl-fin2/score.json`) |
| 575/L500 | remove | case | Stored case 168: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:8; pool 5`) |
| 576/L501 | remove | case | Stored case 169: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:9; pool 6`) |
| 577/L505 | remove | same-code | Matching normalized optimized code and data directives. (`equiv/7c-2.jsonl`) |
| 579/L514 | remove | case | Stored case 170: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:10; pool 7`) |
| 580/L515 | remove | case | Stored case 171: unchanged body passes; exact mutation fails. (`cl-fin2/made.jsonl:11; pool 8`) |
| 582/L522 | remove | claim-read | L522 removed: L618 cmp8(3,3) same flags as cmp8(0,0) (`cl-fin2/score.json`) |
| 583/L526 | remove | claim-read | L526 removed: L528 / L532 (`cl-fin2/score.json`) |
| 585/L532 | remove | claim-read | L532 removed: L526 cmp8(1,1) / L528 cmp8(3,3) same flags as cmp16(0,0); count!=0 -> CF=0 (`cl-fin2/score.json`) |
| 590/L552 | remove | claim-read | L552 removed: L548 cmp8(4,4) same flags (`cl-fin2/score.json`) |
| 593/L565 | remove | claim-read | L565 removed: L623 cmp8(4,4) same flags (`cl-fin2/score.json`) |
| 594/L569 | remove | claim-read | L569 removed: L571 / L578 (`cl-fin2/score.json`) |
| 595/L571 | remove | claim-read | L571 removed: L573 / L578 (`cl-fin2/score.json`) |
| 597/L578 | remove | claim-read | L578 removed: L569/L571/L573 equal-compare flags = cmp16(0,0); count!=0 -> CF=0 (`cl-fin2/score.json`) |
| 600/L602 | remove | claim-read | L602 removed: AL already = LOC_MODE (L421-422) (`cl-fin2/score.json`) |
| 601/L603 | remove | claim-read | L603 removed: L429 / L608 (`cl-fin2/score.json`) |
| 602/L608 | remove | claim-read | L608 removed: L444 / L613 (`cl-fin2/score.json`) |
| 603/L613 | remove | claim-read | L613 removed: L491 / L618 (`cl-fin2/score.json`) |
| 604/L618 | remove | claim-read | L618 removed: L522 / L623 (`cl-fin2/score.json`) |

## Not verified

No live gameplay, hardware timing, unrestricted callee execution, full CI, or independent PR review by the assembler. The sweep and equivalence runs were reused, not rerun wholesale.
