# Packet 9: DOS16 C and bounded evidence

**Zero credit.** C source and fixture prefixes are pinned to `63f3fea3e`. No accounting, identity ledger, credit records or unreachable list changes. “Identity” below is the approved evidence classification, not an identity-ledger entry. The `driver` and `runtime helper` marks come from [the owner-approved list](owner_countable_driver_helpers.csv); neither class receives a game identity here.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`. No original game files are in this packet.

## Bodies and checks

| Routine | C source | Span | Bytes | Body SHA-256 | Author per pin | Reading lanes (Sol / Claude B) | Fixture | Cases | Instruction starts | Refused CALL sites | Refused device/transfer sites | Conditional sites |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_0016_0042` | [overlay_u16_handler_0042_dos16.c](../../src/recovered/overlay_u16_handler_0042_dos16.c) | [0042h,00ACh) | 106 | `af7dd1cc3545d9c6e1b0cae16887cc5c47d2568912840a1fa7543c288ef38875` | Gemini Helium | s-9g11, s-9g3 / c-9g11, c-9g3 | [OVL_0016_0042.json](../../tests/recovered/dos16_cases/OVL_0016_0042.json) | 24 | 40 | 6 | 0 | 3 |
| `OVL_0016_00AC` | [overlay_u16_handler_00ac_dos16.c](../../src/recovered/overlay_u16_handler_00ac_dos16.c) | [00ACh,00BEh) | 18 | `33c03b49463f1b4404fcad1885e68fe44be456c566425be18ed0823a03cd23b4` | Gemini Helium | s-9g3, s-9g7 / c-9g3, c-9g7 | [OVL_0016_00AC.json](../../tests/recovered/dos16_cases/OVL_0016_00AC.json) | 6 | 8 | 0 | 0 | 0 |
| `OVL_002F_007A` | [overlay_u2f_handler_007a_dos16.c](../../src/recovered/overlay_u2f_handler_007a_dos16.c) | [007Ah,0131h) | 183 | `28831d6846b1c4480cb4fb81969a91c0c0b2d35cd125dd75f28271e08870c583` | Gemini Helium | s-9g8 / c-9g8 | [OVL_002F_007A.json](../../tests/recovered/dos16_cases/OVL_002F_007A.json) | 25 | 66 | 8 | 0 | 5 |
| `OVL_0033_19F5` | [overlay_u33_handler_19f5_dos16.c](../../src/recovered/overlay_u33_handler_19f5_dos16.c) | [19F5h,1E1Eh) | 1065 | `7208bc9445fcbdb24f76efeb08f739c28ae18ff55ae8f4a51cbc5c6e4511f3df` | Gemini Helium | s-9g6 / c-9g6 | [OVL_0033_19F5.json](../../tests/recovered/dos16_cases/OVL_0033_19F5.json) | 38 | 392 | 8 | 0 | 15 |
| `OVL_007D_03D5` | [overlay_u7d_handler_03d5_dos16.c](../../src/recovered/overlay_u7d_handler_03d5_dos16.c) | [03D5h,047Ah) | 165 | `7bd8c6d35073b0d7101c4a3fbe2154e916a1f72424636636fcf0b48718f148a4` | Gemini Helium | s-9g11 / c-9g11 | [OVL_007D_03D5.json](../../tests/recovered/dos16_cases/OVL_007D_03D5.json) | 13 | 67 | 2 | 0 | 4 |
| `OVL_0086_0C20` | [overlay_u86_handler_0c20_dos16.c](../../src/recovered/overlay_u86_handler_0c20_dos16.c) | [0C20h,0F4Fh) | 815 | `f26385383192be3056aa60e3d29f2425a44adacf5e078bfd85f7dfcc58e41bc2` | Gemini Helium | s-9g4 / c-9g4 | [OVL_0086_0C20.json](../../tests/recovered/dos16_cases/OVL_0086_0C20.json) | 92 | 322 | 39 | 0 | 20 |
| `OVL_0086_30D9` | [overlay_u86_handler_30d9_dos16.c](../../src/recovered/overlay_u86_handler_30d9_dos16.c) | [30D9h,323Dh) | 356 | `f220435ee4c53170e5312fba34806fa4a57a8e2d3baeb0217c1d71ee1251a964` | Gemini Helium | s-9g5 / c-9g5 | [OVL_0086_30D9.json](../../tests/recovered/dos16_cases/OVL_0086_30D9.json) | 44 | 151 | 15 | 0 | 5 |
| `OVL_009E_0000` | [overlay_u9e_handler_0000_dos16.c](../../src/recovered/overlay_u9e_handler_0000_dos16.c) | [0000h,0026h) | 38 | `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217` | Gemini Helium | s-9g3 / c-9g10, c-9g3 | [OVL_009E_0000.json](../../tests/recovered/dos16_cases/OVL_009E_0000.json) | 19 | 16 | 1 | 0 | 0 |
| `RES_0000_00F6` | [resident_0000_00f6_dos16.c](../../src/recovered/resident_0000_00f6_dos16.c) | [00F6h,0151h) | 91 | `14af9de4489670a49d7be3e9baf5baaddfd79de5f3d8ec8d0c79fb8eb3843a34` | not recorded in source pin | s-9g3 / c-9g10, c-9g3 | [RES_0000_00F6.json](../../tests/recovered/dos16_cases/RES_0000_00F6.json) | 22 | 33 | 10 | 0 | 1 |
| `RES_0709_0000` | [resident_0709_0000_dos16.c](../../src/recovered/resident_0709_0000_dos16.c) | [0000h,0071h) | 113 | `5a5fd5c3e982c984f5fb659dfc6f1a47e673ddcfebbbeebd4ecb8c40c0380de5` | Gemini Helium | s-9g2 / c-9g2 | [RES_0709_0000.json](../../tests/recovered/dos16_cases/RES_0709_0000.json) | 20 | 58 | 0 | 18 | 0 |

The reading IDs point to independent lane reports on their supplied variants. These are not review verdicts on this assembled head; the assembler uses gpt-6.2-sol, the same model as the Sol lane. Conditional directions and refusal sites use the original decoder and executed paths. Compiler parity was also measured with GCC -O0 and Clang -O2 on the original and delivered proof/diagnostic cases; subsequently added refusal cases were checked by the main checker. None of these are a live DOS session.

## Identity or name

| Routine | Classification | Reachability and reason |
| --- | --- | --- |
| `OVL_0016_0042` | by name: heap-error hook | No decoded direct game call. `OVL_0016_00AC` installs the pointer `0016:0025` at `DS:4414h/4416h` at `+00B5h`–`+00B8h`; the stub resolves to `+0042h`. SYSTEM calls that hook on a heap error at unpacked image `0B337h` and `0B343h`. This is factor 1 by the stored hook and startup chain, not a direct call. The gate `DS:49D0h` at `+0069h` has no documented meaning. See [census](FUNCTION_CEILING_CENSUS.md) and [SYSTEM GetMem](SYSTEM_GETMEM_023F.md). |
| `OVL_0016_00AC` | by name: heap-error hook initialization | The startup sequence at unpacked image `0000:00F1` calls `0016:0020`, the unit-init stub to `+00ACh`. The body stores `0016:0025` at `DS:4414h/4416h` (`+00B5h`, `+00B8h`), a SYSTEM hook rather than game state. Factor 1 is the documented [startup sequence](STARTUP_UNITS.md), a closed exception for this row and the program entry. |
| `OVL_002F_007A` | identity (c): runs a battle | Credited `OVL_001C_179B` calls at `+1827h` through stub `0035:0025`. Writes mode 5 to `DS:49F3h` at `+0080h`; [DOS save layout](../formats/DOS_SAVGAM.md) identifies the mode field. `+009Bh` and `+00A2h` test `DS:6814h/6815h`; no meaning for those two bytes is needed for the identity. |
| `OVL_0033_19F5` | identity (c): places combatants | Credited `OVL_0033_1E31` calls at `+1EF0h`. Writes the slot-zero shape byte at `+1BF1h`, the indexed shape byte at `DS:5F2Ah+4*slot` (`+1C6Ch`), and the combatant pointer words at `DS:65B9h/65BBh+4*slot` (`+1C31h`, `+1C35h`); see [occupancy rebuild](U3C6_REBUILD_03A0.md) and [slot getters](U3C6_SLOT_GETTERS_CPU.md). |
| `OVL_007D_03D5` | existing identity (a, c): advances the time words | No new identity ruling. The same body span and callers as [packet 7b-4](U_MIXED_7B4_IDENTITIES.md) apply (e.g. credited `OVL_001C_2AC1` at `+2AE2h`, through `008C:0025`). Reads the seven window-0 time words through `DS:49D2h` at `+03EDh`–`+03F3h`, increments the chosen word at `+0426h` and copies back at `+045Dh`. This change replaces the C with the repaired version, not the original bytes. |
| `OVL_0086_0C20` | identity (a, c): casts a spell | Credited `OVL_005E_2414` at `+24EBh` and `OVL_0077_1A8A` at `+1BDDh` call through `0096:0039`. Tests [game mode](../formats/DOS_SAVGAM.md) `DS:49F3h` at `+0C37h` and `+0D84h`; dispatches through the [installed spell-handler table](U86_PROCVARS_3413.md) at `+0EBDh`. The mode test and handler dispatch, not a proposed meaning for `DS:6DBFh`, are the grounds. |
| `OVL_0086_30D9` | identity (a, c): breath attack | Credited `OVL_0086_3413` stores `0096:015B` in `DS:6988h` at `+37A1h`; see [procedure variables](U86_PROCVARS_3413.md). The attack writes target coordinates at `+315Dh` and `+317Ah`, calls the square/area routines including `OVL_0086_295B` at `+31FFh`, and calls credited `OVL_009E_0026` at `+3224h` to remove a node. See the [area-spell argument](U_MIXED_7B5_IDENTITIES.md) for the selected square. `DS:6DE3h` is tested at `+30DFh`; no meaning for that byte is asserted here. |
| `OVL_009E_0000` | by name: effect procedure dispatch | Credited `OVL_0038_18B5` calls at `+191Fh`, through `00B0:0025`. The caller supplies the byte index and all arguments. The body only selects the installed `DS:6828h+4*index` pointer and calls it at `+001Eh`; the [installation evidence](U_MIXED_HELIUM_3_IDENTITIES.md) does not give the dispatcher a game identity. |
| `RES_0000_00F6` | by name: main program entry | `0000:00F6` is the main-program entry after the startup-unit far calls ending at `0000:00F1` in the unpacked START.EXE image; the EXE startup sequence starts at `0000:0006`. There is no caller of `00F6`; it is game code and the root of the chains. This is the closed exception for the main entry and `OVL_0016_00AC`, not a general no-caller rule. See [startup order](STARTUP_UNITS.md). |
| `RES_0709_0000` | by name: EGA register reset | `RES_0709_00B7` calls near at `+0100h`. It sends constants to EGA ports; no game-state operand or argument. See [near-only identity review](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md#pass-4-res_0709_00b7-and-the-last-0709-body-par-a-2026-10-21-vp-i20404). |

## What the checker compares

- Unicorn runs the pinned bytes. At each outside boundary and at return it compares all modeled registers, whole FLAGS and RAM. After a shift, AF is undefined on the processor; the comparison takes it as Unicorn leaves it (0). Outside routines are stubbed. Unknown synthetic indirect targets use the argument count in the fixture, not proof of a real target.
- At IN/OUT the event kind, port, order, instruction IP and complete state are compared, including AL sent by OUT. Only IN changes AL; OUT does not supply a register result. At INT the vector number and pre-INT registers are compared, including AX and DS:DX for DOS vector services. The stub does not execute DOS/BIOS, write the hardware IVT, or prove actual port behavior, asynchronous IRQ delivery, timer pacing or sound output. In a handler fixture the IRET branch compares return CS:IP, SP, FLAGS restored from its synthetic frame and RAM; this does not test hardware interrupt entry or chaining through the old handler.
- In the repaired `OVL_007D_03D5`, the C reloads the loop counter after the far write at `+045Dh`, as the original does at `+0462h`. The repair fixture covers an aliased far destination. The old trace diagnostic also finds a missing read before the first outside call: the C uses the just-stored limit for the `+0411h` comparison rather than rereading `SS:[BP-11h]`; no write or call intervenes. This is a read-set difference, not a state delta at the checked boundaries.

## Mutation settlement

The numbered changes below use the sweep of the pinned C, not the preceding main implementation of `OVL_007D_03D5`. The sweep’s compile failures are not detected changes. `same-code` uses the GCC optimized comparison with data directives included and opaque RAM accesses; no selected same-code mutation was of a constant-table declaration or element. `flags-safe` is the separate flag-rule result. An endless witness repeats the loop site, guest CPU, RAM, status and live loop keys without an intervening outside event; a wall or CPU limit alone is not a result.

The `cl-p9` report contains 59 written claims (gpt-6.2-sol, 14/14 planted errors found). The assembler runs the same model and records the reader’s wording; a blind reading is not a proof by execution. C line numbers are for the pinned sources.

The seven `OVL_0033_19F5` layout witnesses require DS to be moved by a call. The `DS:0C7Ch` segment base `0C7C0h` in the pinned example places the cited addresses `DS:444Ah` through `DS:5F32h` below `SS:14F2h` (base `14F20h`), excluding the artificial overlaps in the [pinned-layout sense](U_MIXED_7B5_IDENTITIES.md#mutation-sweep). The checker does not move DS in a call. The C retains the operations; outside the pinned layout these seven points remain open.

| Routine | Sweep n/C line | Ground | Evidence or recorded reasoning |
| --- | --- | --- | --- |
| `OVL_0016_00AC` | 7/L9 | same-code | Optimized code and data directives match in the equivalence run. |
| `OVL_002F_007A` | 24/L75 | claim-read | Reader: L76 and L81 still directly test the bytes; CMP L87 overwrites the flags on both branches before a call (+009B/+00AD). |
| `OVL_002F_007A` | 27/L80 | claim-read | Reader: L81 directly tests the unchanged byte; L87 replaces the flags before branching out to a call (+00A2/+00AD). |
| `OVL_002F_007A` | 71/L75 | claim-read | Reader: The C branch at L76 doesn't use FLAGS; L87 replaces all flags before a call (+009B/+00AD). |
| `OVL_002F_007A` | 73/L80 | claim-read | Reader: Same direct branch at L81 and full flag replacement at L87 (+00A2/+00AD). |
| `OVL_002F_007A` | 84/L110 | claim-read | Reader: Exit from L98's OR test implies AX=0 and the same six flags as XOR AX,AX. LES doesn't change either; even an aliased target receives the same zero (+00C8/+00F1). |
| `OVL_0033_19F5` | 34/L142 | endless | Case 1: loop head C139, same state after 256 iteration(s). |
| `OVL_0033_19F5` | 37/L146, 38/L146, 333/L146 | endless | Case 1: loop head C139, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 67/L191 | endless | Case 1: loop head C178, same state after 139 iteration(s). |
| `OVL_0033_19F5` | 68/L192, 77/L206, 96/L236, 101/L242, 106/L248, 111/L254, 195/L370, 270/L43, 275/L48, 346/L172, 362/L192, 366/L206, 377/L223, 381/L229, 385/L236, 387/L242, 390/L248, 392/L254 | same-code | Optimized code and data directives match in the equivalence run. |
| `OVL_0033_19F5` | 70/L195, 71/L195, 363/L195 | endless | Case 1: loop head C178, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 86/L218, 103/L245, 388/L245 | endless | Case 1: loop head C217, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 95/L235 | endless | Case 1: loop head C219, same state after 256 iteration(s). |
| `OVL_0033_19F5` | 98/L239, 99/L239, 326/L129, 386/L239 | endless | Case 1: loop head C219, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 100/L241 | endless | Case 1: loop head C219, same state after 2816 iteration(s). |
| `OVL_0033_19F5` | 102/L243, 107/L249, 113/L257, 393/L257 | endless | Case 1: loop head C202, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 104/L245 | endless | Case 1: loop head C219, same state after 11 iteration(s). |
| `OVL_0033_19F5` | 105/L247 | endless | Case 1: loop head C217, same state after 1536 iteration(s). |
| `OVL_0033_19F5` | 108/L251, 391/L251 | endless | Case 1: loop head C204, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 109/L251 | endless | Case 1: loop head C217, same state after 6 iteration(s). |
| `OVL_0033_19F5` | 110/L253, 112/L255 | endless | Case 1: loop head C217, same state after 48 iteration(s). |
| `OVL_0033_19F5` | 114/L257 | endless | Case 1: loop head C217, same state after 24 iteration(s). |
| `OVL_0033_19F5` | 199/L376 | case | Case 32 detects the change. |
| `OVL_0033_19F5` | 272/L45 | claim-read | Reader: L45 changes only the upper part of sum/flags; L49 stores the same low byte. L29–39 rebuild before the second arithmetic call, or L165–173 rebuild before later uses (+1A68/+1A99). |
| `OVL_0033_19F5` | 273/L46 | claim-read | Reader: L46 can change DX and ADC flags but not the byte stored at L49; L31 on the next helper entry or L168 on its exit replaces DX before use and the flags are also replaced before a boundary (+1A69/+1A9A). |
| `OVL_0033_19F5` | 282/L61 | claim-read | Reader: B2 is initialized to 0 and bounded by L242–245; aliased cell stores can only write 0 or 1 to it during the loop. Doubling B2 gives AH=0 already; MUL L63 kills XOR's flags (+1B2D/+1B4C). |
| `OVL_0033_19F5` | 291/L77 | claim-read | Reader: B1 is 0..10 and B2 0..5; aliased writes into their counters supply only 0/1 in these loops. Thus AH is zero before the second CBW and AL is nonnegative (+1B68/+1B9D). |
| `OVL_0033_19F5` | 296/L82 | claim-read | Reader: B2*11 is at most 55 (including counter overlap writes of 0/1); AH already zero at L82 and MUL replaces its flags (+1B73/+1BA8). |
| `OVL_0033_19F5` | 301/L87 | layout | Differs under artificial overlap: `DS:4658h` over `SS:BP-0Dh` changes the index used by the first cell store. |
| `OVL_0033_19F5` | 351/L180 | claim-read | Reader: In the two-round initializer (not the later fill loop), L177/L195 establish index 0/1 and prior AH is zero (L173 or L188); CBW L180 leaves AX unchanged (+1AC4). |
| `OVL_0033_19F5` | 354/L183 | claim-read | Reader: AH is zero from L180's sign extension of 0/1. SHR L185 replaces all flags, even CF retained by the intervening INC (+1ACB/+1ACE). |
| `OVL_0033_19F5` | 359/L188 | claim-read | Reader: L185 produces at most 0080h and L187 loads index 0/1, so L188 doesn't change AX (+1AD5). |
| `OVL_0033_19F5` | 360/L189 | claim-read | Reader: DI still contains the same index from L181, as no write/call changed it or DS:4658 between the two index reads (+1AC5/+1AD6). |
| `OVL_0033_19F5` | 369/L211 | layout | Differs under artificial overlap: `DS:4658h` over `SS:BP-0Dh` changes which byte is loaded from the 4656h table. |
| `OVL_0033_19F5` | 378/L226 | claim-read | Reader: L220 and L226 compute identical DI, AX high, CX and DX (no intervening write or call); L227 reloads AL and L229 overwrites flags from the recomputation (+1B41–+1B5B). |
| `OVL_0033_19F5` | 380/L228 | claim-read | Reader: L228 rereads the same B1 as L222: only register/flag operations occur in between, including pair_off (no stack or RAM writes) (+1B3C/+1B5B). |
| `OVL_0033_19F5` | 384/L235 | layout | Differs under artificial overlap: `DS:444Ah` over `SS:BP-01h` lets the cell store replace the innermost index. |
| `OVL_0033_19F5` | 389/L247 | layout | Differs under artificial overlap: `DS:4512h` over `SS:BP-0Ch` lets the cell store replace the outer index. |
| `OVL_0033_19F5` | 400/L269 | layout | Differs under artificial overlap: `DS:5D96h` over `SS:BP-04h` lets the previous-link segment store change the head offset. |
| `OVL_0033_19F5` | 401/L270 | layout | Differs under artificial overlap: `DS:5D98h` over `SS:BP-06h` lets the previous-link offset store change the head segment. |
| `OVL_0033_19F5` | 420/L300 | layout | Differs under artificial overlap: `DS:5F32h` over `SS:BP-0Bh` lets the shape-byte store replace the slot reloaded before the call. |
| `OVL_0033_19F5` | 425/L309 | case | Case 33 detects the change. |
| `OVL_0033_19F5` | 427/L313 | case | Case 34 detects the change. |
| `OVL_0033_19F5` | 430/L318 | case | Case 35 detects the change. |
| `OVL_0033_19F5` | 437/L329 | claim-read | Reader: L329 recomputes the DI already set at L326. The BP-01h write cannot change the BP-0Bh slot byte; L330 replaces AL, and the shifts set the same flags (+1CD7/+1CE2). |
| `OVL_0033_19F5` | 453/L350 | case | Case 36 detects the change. |
| `OVL_0033_19F5` | 456/L354 | claim-read | Reader: L354 recomputes unchanged DI/AX/DX/FLAGS; intervening DS:66DA+7*i cannot equal DS:6715 (offset difference 3Bh is not divisible by 7), even if earlier far write changed i (+1D5D/+1D64). |
| `OVL_0033_19F5` | 465/L370 | flags-safe | The flag-rule check finds no use before a full replacement. |
| `OVL_0033_19F5` | 482/L391 | case | Case 37 detects the change. |
| `OVL_0033_19F5` | 486/L396 | case | Case 38 detects the change. |
| `OVL_0033_19F5` | 495/L410 | claim-read | Reader: L274 exits only with zero OR result, which leaves AX=0 and XOR-equivalent flags. LES doesn't alter either, so even aliased final link writes and return stay identical (+1C13/+1E0E). |
| `OVL_007D_03D5` | 3/L11 | endless | Case 1: loop head C31, same state after 98 iteration(s). |
| `OVL_007D_03D5` | 13/L42, 21/L76 | same-code | Optimized code and data directives match in the equivalence run. |
| `OVL_007D_03D5` | 20/L75 | claim-read | Reader: The comparisons/stores still use literals in C (L76–80); L82 or L54 replaces AL before any use or call (+040F/+041E/+0443). |
| `OVL_007D_03D5` | 42/L30 | endless | Case 1: loop head C31, same state after 84 iteration(s). |
| `OVL_007D_03D5` | 49/L41 | claim-read | Reader: L39 writes BP-0Eh through BP-1 in the only reachable rounds 0–6, never BP-0Fh. The far input pointer is read-only on this pass. The second read of i therefore equals the first (+0400/+0403). |
| `OVL_007D_03D5` | 50/L42 | claim-read | Reader: L43 directly tests i. Continuing rounds pass through L21 ADD; the exit passes through L76 CMP. Either replaces all flags before a call (+0403). |
| `OVL_007D_03D5` | 51/L45 | endless | Case 1: loop head C31, same state after 1 iteration(s). |
| `OVL_007D_03D5` | 61/L66 | endless | Case 1: loop head C52, same state after 1 iteration(s). |
| `OVL_007D_03D5` | 62/L73 | claim-read | Reader: L74 stores limit directly and L75 replaces AL before use (+0409/+040F). |
| `OVL_007D_03D5` | 64/L75 | claim-read | Reader: L76–80 use literal 1 independently of AL; L82 on entry to the loop or L54 on the skip overwrites AL before use (+040F). |
| `OVL_007D_03D5` | 65/L76, 77/L98 | flags-safe | The flag-rule check finds no use before a full replacement. |
| `OVL_007D_03D5` | 76/L97 | claim-read | Reader: L98–101 use step directly, not AL. Continue overwrites AL at L82; exit overwrites it at L54, before any call (+0432). |
| `OVL_0086_0C20` | 54/L134, 70/L158, 184/L314 | same-code | Optimized code and data directives match in the equivalence run. |
| `OVL_0086_0C20` | 69/L158 | claim-read | Reader: L159 uses the original address/predicate; L161 or L173 fully replaces the flags before any call (+0C37/+0C44/+0D30). |
| `OVL_0086_0C20` | 75/L165 | claim-read | Reader: L166 rereads the original address for its predicate; L167 or L173 replaces the flags (+0C4C). |
| `OVL_0086_0C20` | 76/L165 | claim-read | Reader: L166 still tests against zero; flags are replaced at L167 or L173 on all successors before a boundary (+0C4C). |
| `OVL_0086_0C20` | 81/L173 | claim-read | Reader: L174 still reads BP+0Ah; L175 or L188 replaces the flags (+0D30/+0D36/+0D5A). |
| `OVL_0086_0C20` | 82/L173 | claim-read | Reader: L174 directly tests the byte against zero; L175/L188 replace all flags (+0D30). |
| `OVL_0086_0C20` | 105/L202 | claim-read | Reader: L203 rereads the pointer byte directly; L205 or L314 replaces the flags before a call or return (+0D77). |
| `OVL_0086_0C20` | 183/L314 | claim-read | Reader: L315 still uses DS:49F3. The mode-5 path sets flags at L318; the other path sets them at the next L188 loop check before a call (+0ECD). |
| `OVL_0086_0C20` | 306/L80 | claim-read | Reader: AH is already zero from L161 on the only path to L80; L76–79 change only AL/stack. MUL L82 and ADD L83 replace flags before the call (+0C44/+0C69). |
| `OVL_0086_0C20` | 329/L134 | claim-read | Reader: L135 directly tests AL, including on the pointer write path. The following CMP L173 replaces flags; even overlapping pointer/frame writes are identical (+0D1D/+0D30). |
| `OVL_0086_0C20` | 342/L158 | claim-read | Reader: L159 directly reads unchanged memory; flag replacement is L161 or L173 (+0C37). |
| `OVL_0086_0C20` | 348/L165 | claim-read | Reader: L166 directly reads unchanged memory; flag replacement is L167 or L173 (+0C4C). |
| `OVL_0086_0C20` | 350/L173 | claim-read | Reader: L174 directly reads unchanged memory; flag replacement is L175 or L188 (+0D30). |
| `OVL_0086_0C20` | 361/L202 | claim-read | Reader: L203 checks the memory value without flags; L205 or L314 takes over before either path calls out (+0D77). |
| `OVL_0086_0C20` | 403/L302 | claim-read | Reader: It reloads exactly the AL that L301 just stored; there is no intervening write, call or DS change, including when the destination physically aliases another byte name (+0EAF/+0EB2). |
| `OVL_0086_0C20` | 410/L314 | claim-read | Reader: L315 independently checks DS:49F3; the next L188 or L318 replaces flags (+0ECD). |
| `OVL_0086_30D9` | 120/L49 | claim-read | Reader: L49 only sign-extends AH. The low byte stored by L51 is unchanged; the next adjust recomputes AX/DX and flags before its call, or the first bump does so before later calls (+315A/+3177). |
| `OVL_0086_30D9` | 180/L167 | claim-read | Reader: L167 repeats the LES from L164 with unchanged input and no intervening write/call. L165's compare only changed flags (+3202/+320C). |
| `RES_0709_0000` | 1/L10, 2/L14 | event | Case 1 detects the change. |

## Author and reading record for `RES_0000_00F6`

The author model was not recorded. The body was read in full by gpt-6.2-sol and claude-opus-5-6. A reading by a third model follows in the PR review.

## Not verified

No live replay, actual hardware I/O, timing, BIOS/DOS service implementation or game integration is established. Runtime code supplied without an author in the source pin has no inferred author. The earlier reading reports do not replace review of the final assembled change. Full local CI was not run.
