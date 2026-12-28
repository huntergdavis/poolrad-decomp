# Packet 9: DOS16 C and bounded evidence

**Zero credit.** C source and fixture prefixes are pinned to `63f3fea3e` except for the separately pinned timer reader described below when included. No accounting, identity ledger, credit records or unreachable list changes. “Identity” below is the approved evidence classification, not an identity-ledger entry. The `driver` and `runtime helper` marks come from [the owner-approved list](owner_countable_driver_helpers.csv); neither class receives a game identity here.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`. No original game files are in this packet.

`RES_08AE_0000` uses the separate 7b sweep-tree pin: C SHA-256 `06f3fc7470ac84a2dbf9460ed7e326915add23b05456630309832185cbc7f36c`, input fixture SHA-256 `c44ec6564e75ecd36098464eae7e6fe773d962cd3917221f133d04089bff43ba`. Both retained read grounds are from its earlier sweep.

## Bodies and checks

| Routine | C source | Span | Bytes | Body SHA-256 | Author per pin | Reading lanes (Sol / Claude B) | Fixture | Cases | Instruction starts | Refused CALL sites | Refused device/transfer sites | Conditional sites |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_0016_0042` | [overlay_u16_handler_0042_dos16.c](../../src/game/platform/heap_error_hook.c) | [0042h,00ACh) | 106 | `af7dd1cc3545d9c6e1b0cae16887cc5c47d2568912840a1fa7543c288ef38875` | Gemini Helium | s-9g11, s-9g3 / c-9g11, c-9g3 | [OVL_0016_0042.json](../../tests/recovered/dos16_cases/OVL_0016_0042.json) | 24 | 40 | 6 | 0 | 3 |
| `OVL_0016_00AC` | [overlay_u16_handler_00ac_dos16.c](../../src/game/platform/install_heap_error_hook.c) | [00ACh,00BEh) | 18 | `33c03b49463f1b4404fcad1885e68fe44be456c566425be18ed0823a03cd23b4` | Gemini Helium | s-9g3, s-9g7 / c-9g3, c-9g7 | [OVL_0016_00AC.json](../../tests/recovered/dos16_cases/OVL_0016_00AC.json) | 6 | 8 | 0 | 0 | 0 |
| `OVL_002F_007A` | [overlay_u2f_handler_007a_dos16.c](../../src/game/combat/run_battle_turn_loop_and_cleanup.c) | [007Ah,0131h) | 183 | `28831d6846b1c4480cb4fb81969a91c0c0b2d35cd125dd75f28271e08870c583` | Gemini Helium | s-9g8 / c-9g8 | [OVL_002F_007A.json](../../tests/recovered/dos16_cases/OVL_002F_007A.json) | 25 | 66 | 8 | 0 | 5 |
| `OVL_0033_19F5` | [overlay_u33_handler_19f5_dos16.c](../../src/game/combat/populate_combatant_slots_for_battle_placement.c) | [19F5h,1E1Eh) | 1065 | `7208bc9445fcbdb24f76efeb08f739c28ae18ff55ae8f4a51cbc5c6e4511f3df` | Gemini Helium | s-9g6 / c-9g6 | [OVL_0033_19F5.json](../../tests/recovered/dos16_cases/OVL_0033_19F5.json) | 38 | 392 | 8 | 0 | 15 |
| `OVL_007D_03D5` | [overlay_u7d_handler_03d5_dos16.c](../../src/game/party/advance_calendar_time_column_in_steps.c) | [03D5h,047Ah) | 165 | `7bd8c6d35073b0d7101c4a3fbe2154e916a1f72424636636fcf0b48718f148a4` | Gemini Helium | s-9g11 / c-9g11 | [OVL_007D_03D5.json](../../tests/recovered/dos16_cases/OVL_007D_03D5.json) | 13 | 67 | 2 | 0 | 4 |
| `OVL_0086_0C20` | [overlay_u86_handler_0c20_dos16.c](../../src/game/spells/dispatch_selected_spell.c) | [0C20h,0F4Fh) | 815 | `f26385383192be3056aa60e3d29f2425a44adacf5e078bfd85f7dfcc58e41bc2` | Gemini Helium | s-9g4 / c-9g4 | [OVL_0086_0C20.json](../../tests/recovered/dos16_cases/OVL_0086_0C20.json) | 92 | 322 | 39 | 0 | 20 |
| `OVL_0086_30D9` | [overlay_u86_handler_30d9_dos16.c](../../src/game/combat/prepare_and_dispatch_breath_area_attack.c) | [30D9h,323Dh) | 356 | `f220435ee4c53170e5312fba34806fa4a57a8e2d3baeb0217c1d71ee1251a964` | Gemini Helium | s-9g5 / c-9g5 | [OVL_0086_30D9.json](../../tests/recovered/dos16_cases/OVL_0086_30D9.json) | 44 | 151 | 15 | 0 | 5 |
| `OVL_009E_0000` | [overlay_u9e_handler_0000_dos16.c](../../src/game/spells/effect_dispatch.c) | [0000h,0026h) | 38 | `1572342d9be429f7a7b7f6b015b2a609726b4d5580e34235fda31eb2a43b9217` | Gemini Helium | s-9g3 / c-9g10, c-9g3 | [OVL_009E_0000.json](../../tests/recovered/dos16_cases/OVL_009E_0000.json) | 19 | 16 | 1 | 0 | 0 |
| `RES_0000_00F6` | [resident_0000_00f6_dos16.c](../../src/game/platform/enter_main_program.c) | [00F6h,0151h) | 91 | `14af9de4489670a49d7be3e9baf5baaddfd79de5f3d8ec8d0c79fb8eb3843a34` | not recorded in source pin | s-9g3 / c-9g10, c-9g3 | [RES_0000_00F6.json](../../tests/recovered/dos16_cases/RES_0000_00F6.json) | 22 | 33 | 10 | 0 | 1 |
| `RES_0709_0000` | [resident_0709_0000_dos16.c](../../src/game/display/reset_ega_registers.c) | [0000h,0071h) | 113 | `5a5fd5c3e982c984f5fb659dfc6f1a47e673ddcfebbbeebd4ecb8c40c0380de5` | Gemini Helium | s-9g2 / c-9g2 | [RES_0709_0000.json](../../tests/recovered/dos16_cases/RES_0709_0000.json) | 20 | 58 | 0 | 18 | 0 |
| `RES_0802_0000` | [resident_0802_0000_dos16.c](../../src/game/platform/free_runtime_block_with_size_rounded_to_8_bytes.c) | [0000h,0020h) | 32 | `a88fd0caa6f04a9c644a895914c4fe187d2880def44d34c07ba28cd0300b3458` | not recorded in source pin | s-9g1 / c-9g1 | [RES_0802_0000.json](../../tests/recovered/dos16_cases/RES_0802_0000.json) | 7 | 12 | 1 | 0 | 0 |
| `RES_0802_0020` | [resident_0802_0020_dos16.c](../../src/game/platform/allocate_runtime_block_with_size_rounded_to_8_bytes.c) | [0020h,0040h) | 32 | `94e1c421c6061c2277d0c0d58dee18c4d9079c222bfab4a4e57d2736cb1f57a7` | not recorded in source pin | s-9g1 / c-9g1 | [RES_0802_0020.json](../../tests/recovered/dos16_cases/RES_0802_0020.json) | 7 | 12 | 1 | 0 | 0 |
| `RES_0802_0175` | [resident_0802_0175_dos16.c](../../src/game/display/fill_text_prompt_block.c) | [0175h,0193h) | 30 | `8f590b56a4323310803fe56a823e839504857c6d583789cbf0f69ec34e0b0228` | not recorded in source pin | s-9g1 / c-9g1 | [RES_0802_0175.json](../../tests/recovered/dos16_cases/RES_0802_0175.json) | 2 | 16 | 1 | 0 | 0 |
| `RES_08AE_0000` | [resident_08ae_0000_dos16.c](../../src/game/platform/read_driver_time_of_day.c) | [0000h,006Ch) | 108 | `a8e33767ba204b74a7c909cb85a7580ddbbaa36d60dfafb5fb3425d8c16412ed` | Gemini Helium | not located / a-h3 (Opus 5.5), b-g3 (Opus 5.6) | [RES_08AE_0000.json](../../tests/recovered/dos16_cases/RES_08AE_0000.json) | 42 | 48 | 2 | 0 | 0 |
| `RES_08AE_006C` | [resident_08ae_006c_dos16.c](../../src/game/platform/wait_driver_clock_interval.c) | [006Ch,00DCh) | 112 | `f03f1ed3f490c274e18fa550c29af9b1bb41112ad6cb741781582721fed52446` | Gemini Helium | s-9g2 / c-9g2 | [RES_08AE_006C.json](../../tests/recovered/dos16_cases/RES_08AE_006C.json) | 21 | 46 | 2 | 0 | 6 |
| `RES_08AE_00DC` | [resident_08ae_00dc_dos16.c](../../src/game/platform/dispatch_device_command.c) | [00DCh,017Bh) | 159 | `aae1673000ebd85e67c66df978d2b986de8e4d52cdd7994ade46f1ac5d50bb2a` | Gemini Helium | s-9g2 / c-9g2 | [RES_08AE_00DC.json](../../tests/recovered/dos16_cases/RES_08AE_00DC.json) | 33 | 77 | 13 | 0 | 8 |
| `RES_08AE_017B` | [resident_08ae_017b_dos16.c](../../src/game/platform/save_driver_mode_and_maybe_silence.c) | [017Bh,01A5h) | 42 | `2cf68891044056f55a1559fb007ce30089c3bf070f44e915cb5e571cd7fa613f` | not recorded in source pin | s-9g1 / c-9g1 | [RES_08AE_017B.json](../../tests/recovered/dos16_cases/RES_08AE_017B.json) | 12 | 21 | 4 | 0 | 1 |
| `RES_08AE_01A5` | [resident_08ae_01a5_dos16.c](../../src/game/platform/set_driver_active_state.c) | [01A5h,01D2h) | 45 | `7307263a3cf75d350b4ac4c02226dc74790e437194fb31922620ef24074e0c2f` | not recorded in source pin | s-9g1 / c-9g1 | [RES_08AE_01A5.json](../../tests/recovered/dos16_cases/RES_08AE_01A5.json) | 11 | 18 | 2 | 0 | 3 |
| `RES_08AE_137C` | [resident_08ae_137c_dos16.c](../../src/game/platform/install_driver_timer_vector.c) | [137Ch,13B1h) | 53 | `2dbbe197d8c276b5cb7dc04dc19e0156b06d1772f880396de147fc244470696d` | Gemini Helium | s-9g3, s-9g7 / c-9g3, c-9g7 | [RES_08AE_137C.json](../../tests/recovered/dos16_cases/RES_08AE_137C.json) | 7 | 24 | 0 | 5 | 0 |
| `RES_08AE_13B1` | [resident_08ae_13b1_dos16.c](../../src/game/platform/restore_driver_timer_vector_and_silence.c) | [13B1h,13EAh) | 57 | `0fa5df2cbe185bdb43d4ff225e14b5b23a6893e85721aac20a99f86b34a0b019` | Gemini Helium | s-9g3, s-9g7 / c-9g3, c-9g7 | [RES_08AE_13B1.json](../../tests/recovered/dos16_cases/RES_08AE_13B1.json) | 24 | 27 | 0 | 9 | 0 |
| `RES_08AE_13EA` | [resident_08ae_13ea_dos16.c](../../src/game/platform/service_timer_interrupt_and_chain_saved_vector.c) | [13EAh,1477h) | 141 | `2064b15e12a4a2a8f7ce28324787ee86abf1b145c69bb584fa09b9ccce8c09f6` | Gemini Helium | s-9g8 / c-9g8 | [RES_08AE_13EA.json](../../tests/recovered/dos16_cases/RES_08AE_13EA.json) | 21 | 63 | 2 | 6 | 5 |
| `RES_08AE_1477` | [resident_08ae_1477_dos16.c](../../src/game/platform/update_speaker_channels_and_gate_bits.c) | [1477h,14ECh) | 117 | `5171af0597fad6d818670bfb457699d6b4d923bdbc233d98fa49f67f5668e35d` | Gemini Helium | s-9g7 / c-9g7 | [RES_08AE_1477.json](../../tests/recovered/dos16_cases/RES_08AE_1477.json) | 21 | 40 | 1 | 4 | 8 |
| `RES_08AE_14EC` | [resident_08ae_14ec_dos16.c](../../src/game/platform/update_driver_channels_and_write_port_c0.c) | [14ECh,157Ah) | 142 | `bd47954e6057690ce184b1375961503007501926b1289c2bfa377824830e02d7` | Gemini Helium | s-9g7 / c-9g7 | [RES_08AE_14EC.json](../../tests/recovered/dos16_cases/RES_08AE_14EC.json) | 17 | 57 | 1 | 7 | 6 |
| `RES_08AE_157A` | [resident_08ae_157a_dos16.c](../../src/game/platform/tick_driver_stream_record_and_timed_entries.c) | [157Ah,160Bh) | 145 | `9771d96e147b4a52026eb6f89bc0a79f364eaabeb1bafe3fb79736fe2a57eaef` | Gemini Helium | s-9g8 / c-9g8 | [RES_08AE_157A.json](../../tests/recovered/dos16_cases/RES_08AE_157A.json) | 15 | 55 | 1 | 0 | 9 |
| `RES_08AE_1742` | [resident_08ae_1742_dos16.c](../../src/game/platform/load_driver_stream_records_from_table_055f.c) | [1742h,17AEh) | 108 | `6128c5126be22f692937ccbb5e5eb2b07c85081a04f086e9bb84579486258484` | Gemini Helium | s-9g1 / c-9g1 | [RES_08AE_1742.json](../../tests/recovered/dos16_cases/RES_08AE_1742.json) | 8 | 43 | 0 | 0 | 3 |
| `RES_08AE_17AE` | [resident_08ae_17ae_dos16.c](../../src/game/platform/load_driver_stream_records_from_table_0607.c) | [17AEh,181Ah) | 108 | `8bb73768c1c77c46b1695935e45b9ab162b9c7863c94529cbbffa248001c52a8` | Gemini Helium | s-9g2 / c-9g2 | [RES_08AE_17AE.json](../../tests/recovered/dos16_cases/RES_08AE_17AE.json) | 11 | 43 | 0 | 0 | 3 |
| `RES_08AE_181A` | [resident_08ae_181a_dos16.c](../../src/game/platform/update_driver_gate_byte.c) | [181Ah,1830h) | 22 | `4b13f9458c5b74c2a0dde8cd81bfd304d197c7712bf282efcf6cf4e38b88b79a` | Gemini Helium | s-9g1 / c-9g1 | [RES_08AE_181A.json](../../tests/recovered/dos16_cases/RES_08AE_181A.json) | 5 | 12 | 0 | 0 | 0 |

The reading IDs point to independent lane reports on their supplied variants. These are not review verdicts on this assembled head; the assembler uses gpt-6.2-sol, the same model as the Sol lane. Conditional directions and refusal sites use the original decoder and executed paths. Compiler parity was also measured with GCC -O0 and Clang -O2 on the original and delivered proof/diagnostic cases; subsequently added refusal cases were checked by the main checker. None of these are a live DOS session.

## Identity or name

| Routine | Classification | Reachability and reason |
| --- | --- | --- |
| `OVL_0016_0042` | by name: heap-error hook | No decoded direct game call. `OVL_0016_00AC` installs the pointer `0016:0025` at `DS:4414h/4416h` at `+00B5h`–`+00B8h`; the stub resolves to `+0042h`. SYSTEM calls that hook on a heap error at unpacked image `0B337h` and `0B343h`. This is factor 1 by the stored hook and startup chain, not a direct call. The gate `DS:49D0h` at `+0069h` has no documented meaning. See [census](FUNCTION_CEILING_CENSUS.md) and [SYSTEM GetMem](SYSTEM_GETMEM_023F.md). |
| `OVL_0016_00AC` | by name: heap-error hook initialization | The startup sequence at unpacked image `0000:00F1` calls `0016:0020`, the unit-init stub to `+00ACh`. The body stores `0016:0025` at `DS:4414h/4416h` (`+00B5h`, `+00B8h`), a SYSTEM hook rather than game state. Factor 1 is the documented [startup sequence](STARTUP_UNITS.md), a closed exception for this row and the program entry. |
| `OVL_002F_007A` | identity (c): runs a battle | Credited `OVL_001C_179B` calls at `+1827h` through stub `0035:0025`. Writes mode 5 to `DS:49F3h` at `+0080h`; [DOS save layout](../formats/DOS_SAVGAM.md) identifies the mode field. `+009Bh` and `+00A2h` test `DS:6814h/6815h`; no meaning for those two bytes is needed for the identity. |
| `OVL_0033_19F5` | identity (c): places combatants | Credited `OVL_0033_1E31` calls at `+1EF0h`. Sets the slot count `DS:5F2Ah` to 1 at `+1BF1h`, writes the indexed shape byte at `DS:5F2Ah+4*slot` (`+1C6Ch`), and the combatant pointer words at `DS:65B9h/65BBh+4*slot` (`+1C31h`, `+1C35h`); see [occupancy rebuild](U3C6_REBUILD_03A0.md) and [slot getters](U3C6_SLOT_GETTERS_CPU.md). |
| `OVL_007D_03D5` | existing identity (a, c): advances the time words | No new identity ruling. The same body span and callers as [packet 7b-4](U_MIXED_7B4_IDENTITIES.md) apply (e.g. credited `OVL_001C_2AC1` at `+2AE2h`, through `008C:0025`). Reads the seven window-0 time words through `DS:49D2h` at `+03EDh`–`+03F3h`, increments the chosen word at `+0426h` and copies back at `+045Dh`. This change replaces the C with the repaired version, not the original bytes. |
| `OVL_0086_0C20` | identity (a, c): casts a spell | Credited `OVL_005E_2414` at `+24EBh` and `OVL_0077_1A8A` at `+1BDDh` call through `0096:0039`. Tests [game mode](../formats/DOS_SAVGAM.md) `DS:49F3h` at `+0C37h` and `+0D84h`; dispatches through the [installed spell-handler table](U86_PROCVARS_3413.md) at `+0EBDh`. The mode test and handler dispatch, not a proposed meaning for `DS:6DBFh`, are the grounds. |
| `OVL_0086_30D9` | identity (a, c): breath attack | Credited `OVL_0086_3413` stores the offset and relocated segment of stub `0096:015B` in `DS:6988h/698Ah` at `+37A7h` and `+37AAh`; see [procedure variables](U86_PROCVARS_3413.md). The attack writes `DS:6DB9h/6DBAh` at `+315Dh` and `+317Ah`, calls the square/area routines including `OVL_0086_295B` at `+31FFh`, and calls credited `OVL_009E_0026` at `+3224h` to remove a node. See the [area-spell argument](U_MIXED_7B5_IDENTITIES.md) for the selected square. `DS:6DE3h` is tested at `+30DFh`. No documented meaning is claimed for `DS:6DB9h`, `DS:6DBAh`, or `DS:6DE3h`. |
| `OVL_009E_0000` | by name: effect procedure dispatch | Credited `OVL_0038_18B5` calls at `+191Fh`, through `00B0:0025`. The caller supplies the byte index and all arguments. The body only selects the installed `DS:6828h+4*index` pointer and calls it at `+001Eh`; the [installation evidence](U_MIXED_HELIUM_3_IDENTITIES.md) does not give the dispatcher a game identity. |
| `RES_0000_00F6` | by name: main program entry | `0000:00F6` is the main-program entry after the startup-unit far calls ending at `0000:00F1` in the unpacked START.EXE image; the EXE startup sequence starts at `0000:0006`. There is no caller of `00F6`; it is game code and the root of the chains. This is the closed exception for the main entry and `OVL_0016_00AC`, not a general no-caller rule. See [startup order](STARTUP_UNITS.md). |
| `RES_0709_0000` | by name: EGA register reset | `RES_0709_00B7` calls near at `+0100h`. It sends constants to EGA ports; no game-state operand or argument. See [near-only identity review](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md#pass-4-res_0709_00b7-and-the-last-0709-body-par-a-2026-10-21-vp-i20404). |
| `RES_0802_0000` | runtime helper: aligned FreeMem wrapper | `RES_0802_0716` calls near at `+0941h`; the wrapper rounds the requested size up to an 8-byte boundary and calls SYSTEM FreeMem. See [0000](RES_0802_0000_CPU.md). |
| `RES_0802_0020` | runtime helper: aligned GetMem wrapper | `RES_0802_0716` calls near at `+08BCh`; the wrapper rounds the requested size up to an 8-byte boundary, calls SYSTEM GetMem and returns the pointer through the caller-provided location. See [0020](RES_0802_0020_CPU.md). |
| `RES_0802_0175` | runtime helper: character output wrapper | `RES_0802_0193` calls near at `+01B9h` and `+01E4h`. It passes the four caller bytes and constant `DBh` to `RES_0802_0040`. See [0175](RES_0802_0175_CPU.md). |
| `RES_08AE_0000` | driver: time-of-day reader | `RES_08AE_006C` calls near in its polling path. It obtains the four time fields through `0A32:00A2`, then combines them into the returned `DX:AX`. See [0000](RES_08AE_TIME_0000_CPU.md). |
| `RES_08AE_006C` | driver: clock wait | `RES_08AE_00DC` calls at `+0162h`; polls the timer reader at `+0000h` until the elapsed interval meets its argument. See [006C](RES_08AE_DELAY_006C_CPU.md). |
| `RES_08AE_00DC` | driver: command dispatcher | Game callers include `OVL_001C_2CCF` at `+2D8Ch` and `OVL_0068_073B` at `+0742h`. Uses `DS:5372h` and `DS:5374h` to select driver paths. See [dispatch and callers](RES_08AE_DISPATCH_00DC_CPU.md). |
| `RES_08AE_017B` | driver: save mode and silence | `RES_0899_0059` calls at `+00A1h`; copies `DS:5372h` to `DS:5373h`, and mode 2 skips the driver calls. See [017B](RES_08AE_ENTRY_017B_CPU.md). |
| `RES_08AE_01A5` | driver: change active state | `OVL_0036_002D` calls at `+0464h`; checks mode and can install or remove the timer hook before storing the argument in `DS:5374h`. See [01A5](RES_08AE_STATE_01A5_CPU.md). |
| `RES_08AE_137C` | driver: timer-vector installation | `RES_08AE_00DC` calls near at `+00F1h`. Saves the old INT 08h vector, installs the handler and programs the PIT. See [137C](RES_08AE_VECTOR_137C_CPU.md). |
| `RES_08AE_13B1` | driver: restore timer vector and silence | `RES_08AE_00DC` calls near at `+0174h`. Loads the saved vector, restores it and writes the timer and sound ports. See [13B1](RES_08AE_VECTOR_13B1_CPU.md). |
| `RES_08AE_13EA` | driver: INT 08h handler | Installed by `RES_08AE_137C` at `+139Eh`; see the interrupt chain below. |
| `RES_08AE_1477` | driver: channel update and speaker gate | Near call from `08AE:13EA` at `08AE:144D`; reaches `08AE:157A` at `08AE:149E`. |
| `RES_08AE_14EC` | driver: channel update for port C0h | Near call from `08AE:13EA` at `08AE:1450`; reaches `08AE:157A` at `08AE:150D`. |
| `RES_08AE_157A` | driver: advance one stream record | Near calls from `08AE:1477` at `08AE:149E` and `08AE:14EC` at `08AE:150D`; its `08AE:15CC` calls `08AE:160B`. |
| `RES_08AE_1742` | driver: load stream records from the 055Fh table | Near callers include `RES_08AE_00DC` at `+0107h` and `RES_08AE_017B` at `+0195h`. See [1742](RES_08AE_TABLE_1742_CPU.md). |
| `RES_08AE_17AE` | driver: load stream records from the 0607h table | Near callers include `RES_08AE_00DC` at `+0100h` and `RES_08AE_017B` at `+019Ch`. See [17AE](RES_08AE_TABLE_17AE_CPU.md). |
| `RES_08AE_181A` | driver: update the driver gate byte | `RES_08AE_00DC` calls near from `+010Eh` and `+011Dh`; the routine stores its argument byte at driver `DS:020Dh`. See [181A](RES_08AE_BYTE_181A_CPU.md). |

## Interrupt reachability (closed five-row ruling)

- Game caller `OVL_001C_2CCF` calls `08AE:00DC` at `+2D8Ch`; the enabled path reaches `08AE:137C` by `PUSH CS; CALL` at `08AE:00F1` ([decoded callers and calls](RES_08AE_DISPATCH_00DC_CPU.md)). Installer `08AE:1398` loads `DX=13EAh`, and `08AE:139E` executes `INT 21h` with `AX=2508h` and `DS:DX=08AE:13EA` (segment relocated). That DOS service writes INT **08h**, not INT 21h, to `08AE:13EA`. The old pointer comes from `INT 21h` at `08AE:1386` (`AX=3508h`) and is saved at `08AE:1378/137A` ([installer evidence](RES_08AE_VECTOR_137C_CPU.md)).
- The dispatch path at `08AE:0174` calls `08AE:13B1`. The restore body loads the saved offset at `08AE:13B8` and segment at `08AE:13BD`. `INT 21h` at `08AE:13C6` with `AX=2508h` restores the saved INT 08h vector ([restore evidence](RES_08AE_VECTOR_13B1_CPU.md)). The installed handler can also chain to the saved vector via `JMP FAR CS:[1378h]` at `08AE:1468`; this jump is not itself a restore.
- `08AE:13EA` calls `08AE:1477` at `08AE:144D` and `08AE:14EC` at `08AE:1450`. Both reach `08AE:157A`: the calls are at `08AE:149E` and `08AE:150D`, respectively. `08AE:157A` reaches `08AE:160B` at `08AE:15CC`. These are decoded links in the pinned bytes, not a claim that this packet runs an IRQ through those bodies on hardware. Only rows listed in the body table are included. The five-row exception is not a general rule for interrupt handlers.

## What the checker compares

- Unicorn runs the pinned bytes. At each outside boundary and at return it compares all modeled registers, whole FLAGS and RAM. After a shift, AF is undefined on the processor; the comparison takes it as Unicorn leaves it (0). Outside routines are stubbed. Unknown synthetic indirect targets use the argument count in the fixture, not proof of a real target.
- At IN/OUT the event kind, port, order, event instruction IP and complete state are compared, including AL sent by OUT. On a returning device callback the main header also requires the next instruction IP (and the caller's CS and BP). Only IN changes AL; OUT does not supply a register result. At INT the vector number and pre-INT registers are compared, including AX and DS:DX for DOS vector services. The stub does not execute DOS/BIOS, write the hardware IVT, or prove actual port behavior, asynchronous IRQ delivery, timer pacing or sound output. In a handler fixture the IRET branch compares return CS:IP, SP, FLAGS restored from its synthetic frame and RAM; this does not test hardware interrupt entry or chaining through the old handler.
- In the repaired `OVL_007D_03D5`, the C reloads the loop counter after the far write at `+045Dh`, as the original does at `+0462h`. The repair fixture covers an aliased far destination. The old trace diagnostic also finds a missing read before the first outside call: the C uses the just-stored limit for the `+0411h` comparison rather than rereading `SS:[BP-11h]`; no write or call intervenes. This is a read-set difference, not a state delta at the checked boundaries.

## Mutation settlement

The numbered changes use the pinned C, not the preceding main implementation of `OVL_007D_03D5`. The eight rows with the rerun are listed below. Their sweeps use the header on main and the exact assembled C and fixtures; same-code grounds use equivalence on that header. The sweep’s compile failures are not detected changes. `same-code` uses the GCC optimized comparison with data directives included and opaque RAM accesses; no selected same-code mutation was of a constant-table declaration or element. `flags-safe` is the separate flag-rule result. An endless witness repeats the loop site, guest CPU, RAM, status and live loop keys without an intervening outside event; a wall or CPU limit alone is not a result.

The `cl-p9` report contains 59 written claims (gpt-6.2-sol, 14/14 planted errors found). The assembler runs the same model and records the reader’s wording; a blind reading is not a proof by execution. C line numbers are for the pinned sources.

The seven `OVL_0033_19F5` layout witnesses require DS to be moved by a call. The `DS:0C7Ch` segment base `0C7C0h` in the pinned example places the cited addresses `DS:444Ah` through `DS:5F32h` below `SS:14F2h` (base `14F20h`), excluding the artificial overlaps in the [pinned-layout sense](U_MIXED_7B5_IDENTITIES.md#checks). The checker does not move DS in a call. The C retains the operations; outside the pinned layout these seven points remain open.

The eight sweeps produced 634 records: eight unchanged baselines and 626 mutations, of which 573 were detected and 20 did not compile. They detect 37 changes that the earlier sweep did not detect. The five `RES_08AE_14EC` changes below are detected, not same-code.

| Rerun row | Changes | Detected | Did not compile | Newly detected by stored cases |
| --- | ---: | ---: | ---: | --- |
| `RES_0000_00F6` | 53 | 53 | 0 | none |
| `RES_0709_0000` | 67 | 64 | 3 | n1, n2 |
| `RES_08AE_137C` | 49 | 48 | 0 | n5, n13, n17, n21, n24 |
| `RES_08AE_13B1` | 65 | 62 | 2 | n7, n11, n14, n17, n21, n25, n29, n33, n37 |
| `RES_08AE_13EA` | 109 | 100 | 1 | n9, n13, n18, n26, n31, n50 |
| `RES_08AE_1477` | 85 | 78 | 1 | n27, n29, n39, n42, n80 |
| `RES_08AE_14EC` | 94 | 91 | 3 | n12, n15, n18, n21, n33, n37, n43, n92 |
| `RES_08AE_157A` | 104 | 77 | 10 | n44, n59 |

Across all 27 rows: 2493 changes; 2255 detected, 61 did not compile, 177 with the grounds below.

| Routine | Sweep n/C line | Ground | Evidence or recorded reasoning |
| --- | --- | --- | --- |
| `OVL_0016_00AC` | 7/L9 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `OVL_002F_007A` | 24/L75 | claim-read | Reader: L76 and L81 still directly test the bytes; CMP L87 overwrites the flags on both branches before a call (+009B/+00AD). |
| `OVL_002F_007A` | 27/L80 | claim-read | Reader: L81 directly tests the unchanged byte; L87 replaces the flags before branching out to a call (+00A2/+00AD). |
| `OVL_002F_007A` | 71/L75 | claim-read | Reader: The C branch at L76 doesn't use FLAGS; L87 replaces all flags before a call (+009B/+00AD). |
| `OVL_002F_007A` | 73/L80 | claim-read | Reader: Same direct branch at L81 and full flag replacement at L87 (+00A2/+00AD). |
| `OVL_002F_007A` | 84/L110 | claim-read | Reader: Exit from L98's OR test implies AX=0 and the same six flags as XOR AX,AX. LES doesn't change either; even an aliased target receives the same zero (+00C8/+00F1). |
| `OVL_0033_19F5` | 34/L142 | endless | Case 1: loop head C139, same state after 256 iteration(s). |
| `OVL_0033_19F5` | 37/L146, 38/L146, 333/L146 | endless | Case 1: loop head C139, same state after 1 iteration(s). |
| `OVL_0033_19F5` | 67/L191 | endless | Case 1: loop head C178, same state after 139 iteration(s). |
| `OVL_0033_19F5` | 68/L192, 77/L206, 96/L236, 101/L242, 106/L248, 111/L254, 195/L370, 270/L43, 275/L48, 346/L172, 362/L192, 366/L206, 377/L223, 381/L229, 385/L236, 387/L242, 390/L248, 392/L254 | same-code | Optimized code and data directives match with the main `dos16.h`. |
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
| `OVL_007D_03D5` | 13/L42, 21/L76 | same-code | Optimized code and data directives match with the main `dos16.h`. |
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
| `OVL_0086_0C20` | 54/L134, 70/L158, 184/L314 | same-code | Optimized code and data directives match with the main `dos16.h`. |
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
| `RES_08AE_0000` | 51/L69 | read | AX still holds the value written to ss:[bp - LOC_04] on line 67; line 68 writes the non-overlapping word at ss:[bp - LOC_02], and the load changes no FLAGS. |
| `RES_08AE_0000` | 52/L70 | read | DX still holds the value written to ss:[bp - LOC_02] on line 68; line 69 only assigns AX from ss:[bp - LOC_04], and the load changes no FLAGS. |
| `RES_08AE_006C` | 42/L47 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_006C` | 44/L52 | claim-read | Reader: L53 directly compares the unchanged values. Whether L56–63 runs or not, CMP L69 replaces all flags before a loop call or return (+00AE/+00CA). |
| `RES_08AE_00DC` | 9/L54, 18/L70, 66/L54 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_00DC` | 70/L65 | claim-read | Reader: L52 loaded AX=1 on this branch, and intervening compares don't alter AX (+00F4/+0118). |
| `RES_08AE_00DC` | 72/L70 | claim-read | Reader: The C test at L71 is unchanged, and XOR in stop_pair or CMP L78 replaces all flags before a boundary (+0122). |
| `RES_08AE_00DC` | 83/L100 | case | Case 33 detects the change. |
| `RES_08AE_137C` | 40/L23 | coordinator-read | `+1381h` sets DS from relocated word `+137Fh`; `+1396h` sets it again from relocated word `+1394h`, both the same loaded 08AEh segment. No intervening instruction writes DS. INT 21h/AH=35h returns the vector in ES:BX, not DS. A callback that changed DS or rewrote the code could distinguish the omission; neither is admitted here. The C retains the assignment. |
| `RES_08AE_13B1` | 58/L26 | event contract | The proposed distinguishing input returns AX from `OUT`. `OUT` does not change AX; the byte transfer at `+13CEh` and the second `OUT` cannot observe that input. |
| `RES_08AE_13EA` | 14/L35 | claim-read | Reader: L38 replaces all of BX before it is read or another interrupt is issued (+140A/+1411). |
| `RES_08AE_13EA` | 17/L46, 79/L46 | endless | Case 4: loop head C41, same state after 65536 iteration(s). |
| `RES_08AE_13EA` | 32/L68 | claim-read | Reader: STI with the changed constant also sets CF, but CMP L80 fully replaces the arithmetic flags before any interrupt, call, I/O or return; earlier pushes save registers only (+13EA/+13F5). |
| `RES_08AE_13EA` | 34/L80 | claim-read | Reader: With a nonzero word both comparisons give CF=0 and DEC L82 replaces the other flags; with zero the DEC and interrupts are skipped and CMP L92 replaces the flags (+13F5/+13FC/+1441). |
| `RES_08AE_13EA` | 70/L35 | claim-read | Reader: L38 replaces all of BX before any use (+140A/+1411). |
| `RES_08AE_13EA` | 76/L43 | claim-read | Reader: L44 stores masked directly; the loop never reads old AL, and L51 sets AL=1 before the third interrupt (+141C/+1428). |
| `RES_08AE_13EA` | 87/L56 | coordinator-read | `+1414h` sets ES from relocated word `+1412h`; `+1434h` sets it again from relocated word `+1432h`, both the same loaded 08AEh segment. In between, the loop writes only `ES:01DDh`–`01FDh` and there is no call. A prior INT 10h that rewrote a code word could distinguish the omission; that case is not admitted. The C retains the assignment. |
| `RES_08AE_1477` | 12/L32, 15/L37, 17/L43, 60/L32, 61/L37, 62/L43 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_157A` | 10/L24, 11/L26, 12/L27, 13/L27, 14/L27, 15/L28, 16/L28, 18/L31, 20/L33 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_157A` | 19/L33 | claim-read | Reader: SAR L33 changes SF only; ADD L87 replaces all six flags without consuming them (+159F/+15A1). |
| `RES_08AE_157A` | 21/L33 | claim-read | Reader: SAR L33 changes CF only; ADD L87 doesn't take carry and replaces it (+15A1). |
| `RES_08AE_157A` | 23/L44 | claim-read | Reader: IMUL's AX and DX don't change; L94 ADD replaces all its flags before a call or return (+15AA/+15AD). |
| `RES_08AE_157A` | 43/L125 | claim-read | Reader: The C branch still tests AX directly at L126; ADD L129 replaces the CMP flags before either the loop back or exit (+15EB/+15F3). |
| `RES_08AE_157A` | 76/L81, 92/L120, 95/L125 | flags-safe | The flag-rule check finds no use before a full replacement. |
| `RES_08AE_157A` | 96/L128 | endless | Case 2: loop head C115, same state after 1 iteration(s). |
| `RES_08AE_1742` | 9/L36, 45/L36 | case | Case 8 detects the change. |
| `RES_08AE_1742` | 11/L44, 19/L56, 20/L56, 50/L44 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_1742` | 16/L51 | claim-read | Reader: L51 skips only the last zero store at record +0. L60 writes 0001 there before any later input read, and BX/FLAGS are replaced at L54–57; fixed COUNT/PARAM addresses don't alias that word (+1775/+1790). |
| `RES_08AE_1742` | 53/L50 | endless | Case 1: loop head C48, same state after 1 iteration(s). |
| `RES_08AE_1742` | 63/L66 | endless | Case 1: loop head C48, same state after 74640 iteration(s). |
| `RES_08AE_17AE` | 9/L36, 45/L36 | case | Case 11 detects the change. |
| `RES_08AE_17AE` | 11/L44, 19/L56, 20/L56, 50/L44 | same-code | Optimized code and data directives match with the main `dos16.h`. |
| `RES_08AE_17AE` | 16/L51 | claim-read | Reader: Skipped zero store is only record +0, overwritten by 0001 at L60 before the next iteration. Index and flags are replaced at L54–57; the intervening COUNT/PARAM reads don't alias (+17E1/+17FC). |
| `RES_08AE_17AE` | 53/L50 | endless | Case 1: loop head C48, same state after 1 iteration(s). |
| `RES_08AE_17AE` | 63/L66 | endless | Case 1: loop head C48, same state after 94728 iteration(s). |

## Author and reading record for `RES_0000_00F6`

The author model was not recorded. The body was read in full by gpt-6.2-sol and claude-opus-5-6. A third model, gpt-6.3-astra, read all 33 instructions on 2026-12-26T07:54Z, found the planted error, and reported no other finding.

## Not verified

No live replay, actual hardware I/O, timing, BIOS/DOS service implementation or game integration is established. Runtime code supplied without an author in the source pin has no inferred author. The earlier reading reports do not replace review of the final assembled change. Full local CI was not run.
