# Readable C, batch 2

On 2026-12-26, 51 overlay routines from V2-01, V2-03, V2-06 and V2-08 were integrated
as separate DOS16 implementations. The old C, strict-credit records and evidence
documents, identities, and locked denominator do not change. The readable census goes
from 511 to 562 of 771. The generated evidence-kind index follows the new checker
registrations without adding or removing credits.

## Authorship and reading

The converter script produced the initial C; `gpt-6.3-astra` wrote the readable
versions. An independent `gpt-6.2-sol` reader compared each included routine with its
entire instruction listing and checked operand widths, argument order, and what the
comments claim. The reading found the planted discrepancies in all four groups:
byte selection and extension, branch conditions and descriptive comments, call order
and result descriptions, and the V2-08 return IP and selector address. The planted
changes were confined to the reader copies; none were carried into this batch.

On 2026-12-26, the integration took the V2-01 fixes to the `0E5E` guess format
and `13D7` frame-slot names. The V2-06 fixes distinguish ordinary loop counts from
aliased cases, describe where the caller branches on returned ZF, and identify
callee roles only where existing evidence supports them. The
[unknown-name index](unknown_names.csv) preserves the remaining open names and their
observed use. This reading is not a PR approval.

## Original-byte proof

- The [stock checker](../../tests/recovered/check_dos16_handlers.py) passed 641
  cases for 51 rows. Complete cases reached 1591/1591 instruction starts
  and 164/164 conditional directions. The refusal cases stopped at
  each of the 121 original outside-call sites at least once.
- Stored synthetic cases were combined with 12 coverage cases. An additional
  case was kept only if the original reached a new instruction, branch direction,
  or call site or added a refusal. The `16C9` cases were inputs to the coverage search;
  they cover the 11 instructions its standard stored cases missed.
- The batch 1 access harness was run against these same cases. It decodes executed
  original operands and stack effects, checks the decoded writes against Unicorn,
  and instruments the C RAM helpers. All 641 cases matched in access order, physical
  address, and operand width for reads and writes, including stack traffic.
  Instruction fetch, C reads of encoded call/fixup operands, and host stub
  bookkeeping are excluded on both sides. There was no read-order adjustment
  to the staged bodies.
- The synthetic C smoke target passed with 51 added rows. It exercises an
  artificial input and fixed call ABI; it does not establish branch coverage.

The checker validates the per-body SHA-256 in each
[case file](../../tests/recovered/dos16_cases/) and the source media:

- `GAME.OVR`: `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`
- `START.EXE`: `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`

| Row | Group | Bytes | Cases | Instructions | Directions | Call sites refused | Ordered accesses |
|---|---|---:|---:|---:|---:|---:|---|
| [`OVL_001C_00F4`](../../src/game/encounters/ecl_goto.c) | V2-01 | 29 | 6 | 13/13 | 0/0 | 2/2 | match |
| [`OVL_001C_0111`](../../src/game/encounters/ecl_gosub.c) | V2-01 | 21 | 6 | 10/10 | 0/0 | 2/2 | match |
| [`OVL_001C_0292`](../../src/game/encounters/ecl_save_value.c) | V2-01 | 78 | 14 | 30/30 | 2/2 | 5/5 | match |
| [`OVL_001C_0AED`](../../src/game/encounters/ecl_compare_and.c) | V2-01 | 101 | 64 | 40/40 | 6/6 | 3/3 | match |
| [`OVL_001C_0DEF`](../../src/game/encounters/ecl_bitwise_and_or.c) | V2-01 | 111 | 17 | 43/43 | 2/2 | 6/6 | match |
| [`OVL_001C_0E5E`](../../src/game/encounters/ecl_get_table_value.c) | V2-01 | 94 | 10 | 35/35 | 0/0 | 6/6 | match |
| [`OVL_001C_13D7`](../../src/game/encounters/store_party_query_results_in_ecl_variables.c) | V2-01 | 94 | 8 | 32/32 | 0/0 | 4/4 | match |
| [`OVL_001C_16C9`](../../src/game/encounters/ecl_store_surprise_roll_result.c) | V2-01 | 198 | 9 | 84/84 | 8/8 | 5/5 | match |
| [`OVL_001C_18F8`](../../src/game/encounters/ecl_indexed_goto_or_gosub.c) | V2-01 | 149 | 17 | 57/57 | 8/8 | 6/6 | match |
| [`OVL_001C_266A`](../../src/game/encounters/find_ecl_item_in_party_and_set_compare_flags.c) | V2-01 | 181 | 11 | 61/61 | 10/10 | 3/3 | match |
| [`OVL_0038_0400`](../../src/game/spells/charm_person_side_state_callback.c) | V2-03 | 186 | 38 | 59/59 | 8/8 | 1/1 | match |
| [`OVL_0038_05EB`](../../src/game/spells/gated_sidecar_damage_and_out_of_combat_redraw.c) | V2-03 | 92 | 21 | 35/35 | 6/6 | 3/3 | match |
| [`OVL_0038_07E0`](../../src/game/spells/spiritual_hammer_item_list_callback.c) | V2-06 | 312 | 24 | 103/103 | 18/18 | 8/8 | match |
| [`OVL_0038_0918`](../../src/game/spells/set_veto_on_effect_18h_miss_and_reduce_check_byte.c) | V2-03 | 47 | 5 | 18/18 | 2/2 | 1/1 | match |
| [`OVL_0038_0947`](../../src/game/spells/increment_check_byte_for_matches_in_eight_linked_string_rows.c) | V2-06 | 107 | 12 | 37/37 | 8/8 | 1/1 | match |
| [`OVL_0038_11F9`](../../src/game/spells/subtract_four_per_linked_string_match_under_active_member_gate.c) | V2-06 | 111 | 20 | 39/39 | 8/8 | 1/1 | match |
| [`OVL_0038_1276`](../../src/game/spells/subtract_four_on_active_member_match_to_either_literal.c) | V2-06 | 60 | 13 | 24/24 | 6/6 | 2/2 | match |
| [`OVL_0038_1363`](../../src/game/spells/append_fixed_effect_19h_payload.c) | V2-03 | 31 | 5 | 15/15 | 0/0 | 1/1 | match |
| [`OVL_0038_1472`](../../src/game/spells/append_fixed_effect_62h_payload.c) | V2-06 | 30 | 5 | 15/15 | 0/0 | 1/1 | match |
| [`OVL_0038_1490`](../../src/game/spells/flag_gated_wrapped_damage_subtraction_and_save_increment.c) | V2-03 | 91 | 10 | 36/36 | 10/10 | 1/1 | match |
| [`OVL_0038_14EB`](../../src/game/spells/request_gated_healing_and_healed_notice.c) | V2-03 | 68 | 8 | 29/29 | 4/4 | 3/3 | match |
| [`OVL_0038_1730`](../../src/game/spells/append_effect_19h_on_percentile_roll_at_most_95.c) | V2-06 | 46 | 11 | 22/22 | 2/2 | 2/2 | match |
| [`OVL_0038_1935`](../../src/game/unresolved/overlay_u38_handler_1935_dos16.c) | V2-06 | 164 | 18 | 64/64 | 2/2 | 6/6 | match |
| [`OVL_0038_25BC`](../../src/game/spells/halve_pending_damage_on_target_mask_81h.c) | V2-03 | 73 | 13 | 29/29 | 4/4 | 1/1 | match |
| [`OVL_0038_264B`](../../src/game/spells/clear_pending_damage_unless_target_bytes_block.c) | V2-03 | 63 | 18 | 22/22 | 6/6 | 1/1 | match |
| [`OVL_0038_27D9`](../../src/game/spells/roll_3d6_and_request_effect_66h_if_flags_clear.c) | V2-03 | 59 | 14 | 28/28 | 4/4 | 2/2 | match |
| [`OVL_0038_29B6`](../../src/game/spells/clear_pending_on_keys_0bh_or_35h.c) | V2-06 | 21 | 6 | 12/12 | 0/0 | 2/2 | match |
| [`OVL_0038_29D9`](../../src/game/spells/flag_bit_1_unconditional_pending_clear.c) | V2-06 | 23 | 12 | 12/12 | 2/2 | 1/1 | match |
| [`OVL_0038_2A11`](../../src/game/spells/flag_bit_0_unconditional_pending_clear.c) | V2-06 | 23 | 11 | 12/12 | 2/2 | 1/1 | match |
| [`OVL_0038_2AE6`](../../src/game/spells/halve_pending_damage_for_positive_target_byte_32h.c) | V2-06 | 58 | 11 | 22/22 | 4/4 | 1/1 | match |
| [`OVL_0038_2B7D`](../../src/game/spells/clear_pending_damage_for_member_byte_gate.c) | V2-03 | 75 | 24 | 25/25 | 8/8 | 1/1 | match |
| [`OVL_0038_2D38`](../../src/game/spells/roll_pending_damage_on_link_match_then_apply_count_gate.c) | V2-06 | 80 | 21 | 29/29 | 6/6 | 1/1 | match |
| [`OVL_0038_2D88`](../../src/game/spells/halve_or_clear_pending_damage_from_target_bytes.c) | V2-06 | 92 | 18 | 32/32 | 8/8 | 1/1 | match |
| [`OVL_0038_30A5`](../../src/game/spells/clear_item_byte_and_dispatch_actor_update_on_nibble_mismatch.c) | V2-03 | 118 | 26 | 41/41 | 6/6 | 2/2 | match |
| [`OVL_0038_3134`](../../src/game/spells/clear_record_byte_34h_and_show_gated_notice.c) | V2-03 | 70 | 19 | 26/26 | 4/4 | 2/2 | match |
| [`OVL_0086_10E9`](../../src/game/spells/cast_shared_detection_spell.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1123`](../../src/game/spells/dispatch_protection_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1162`](../../src/game/spells/dispatch_cold_resistance_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1499`](../../src/game/spells/shield_spell_wrapper.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_17E9`](../../src/game/spells/dispatch_fire_resistance_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1822`](../../src/game/spells/dispatch_silence_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1A16`](../../src/game/spells/dispatch_invisibility_notice_for_shared_spell_slots.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1A4F`](../../src/game/spells/dispatch_knock_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_1ACC`](../../src/game/spells/dispatch_enfeeblement_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_225D`](../../src/game/spells/dispatch_blindness_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_234C`](../../src/game/spells/dispatch_disease_notice_with_second_option_one.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_2604`](../../src/game/spells/dispatch_bestow_curse_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_263D`](../../src/game/spells/blink_spell_wrapper.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_2F99`](../../src/game/spells/dispatch_paralysis_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_302A`](../../src/game/spells/dispatch_invisibility_notice_with_zero_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |
| [`OVL_0086_30A2`](../../src/game/spells/dispatch_reading_notice_with_ffh_and_one_options.c) | V2-08 | 45 | 6 | 25/25 | 0/0 | 2/2 | match |

## Limits

- Outside calls are stubs, not a test of the callees or their real gameplay
  paths. Direct call binding and a returned frame follow the DOS16 contract;
  the fixture does not exercise arbitrary edits to encoded call targets.
- `0x1C:0x1435` is not in this batch. An empty party can raise a divide error
  at the original `DIV`; `dos16.h` does not model that exception.
- `0x38:0x3134` writes flat RAM. The old C exposes a bus interface; this
  proof does not show equivalent behavior on a video-aperture bus.
- Words at the end of a segment retain the model limitation in
  [#2431](https://github.com/huntergdavis/poolrad-decomp/issues/2431).
