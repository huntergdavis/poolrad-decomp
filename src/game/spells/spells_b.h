#ifndef POOLRAD_SPELLS_B_H
#define POOLRAD_SPELLS_B_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "poolrad/model/character.h"
#include "poolrad/model/effect.h"
#include "poolrad/model/game_state.h"
#include "poolrad/model/item.h"

/* Which entry from the notice-spell table to cast. */
enum notice_spell_kind {
    NOTICE_DETECTION = 0,
    NOTICE_PROTECTION,
    NOTICE_RESIST_COLD,
    NOTICE_SHIELD,
    NOTICE_RESIST_FIRE,
    NOTICE_SILENCE,
    NOTICE_INVISIBILITY,
    NOTICE_KNOCK,
    NOTICE_RAY_OF_ENFEEBLEMENT,
    NOTICE_CAUSE_BLINDNESS,
    NOTICE_BESTOW_CURSE,
    NOTICE_BLINK,
    NOTICE_PARALYSIS,
    NOTICE_INVISIBILITY_ALT,
    NOTICE_READING
};

/* Which paralysis duration profile to apply. */
enum paralysis_roll_kind {
    PARALYSIS_ROLL_2D8 = 0,
    PARALYSIS_ROLL_1D9_PLUS_10
};

/* Which resistance threshold base to roll against. */
enum resistance_threshold_kind {
    RESISTANCE_THRESHOLD_50 = 0,
    RESISTANCE_THRESHOLD_15
};

/* Which percentage roll clears matching pending keys. */
enum resistance_percent_kind {
    RESISTANCE_PERCENT_90 = 0,
    RESISTANCE_PERCENT_30
};

/* Which key list clears pending damage and effect. */
enum resistance_clear_keys_kind {
    RESISTANCE_CLEAR_0B_35 = 0,
    RESISTANCE_CLEAR_34
};

/* Which damage flag bit unconditionally clears pending damage and effect. */
enum resistance_flag_bit_kind {
    RESISTANCE_FLAG_BIT_1 = 0,
    RESISTANCE_FLAG_BIT_0
};

/* Which key list runs before forcing the category-zero save roll to 100. */
enum resistance_save_keys_kind {
    RESISTANCE_SAVE_KEYS_TWO = 0,
    RESISTANCE_SAVE_KEYS_FOUR
};

/* Which fixed effect trigger payload to append. */
enum fixed_effect_kind {
    FIXED_EFFECT_KEY_19 = 0,
    FIXED_EFFECT_KEY_62
};

/* --- evasion.c --- */

/* Veto the target if effect key 0x18 is absent and subtract 4 from the modified check roll. */
void check_evasion_effect_and_penalize_roll(const struct character *member);

/* Roll to intercept an attack with Mirror Image and remove one image on success. */
void handle_mirror_image_hit(struct game_state *game, struct character *member,
                             struct effect *effect);

/* Veto the target and set the modified check roll to 0xFF when turn rank is positive. */
void apply_blink_target_veto(const struct character *member);

/* Veto the target and subtract 4 from the modified check roll. */
void veto_target_and_penalize_roll(void);

/* Scan the target's readied inventory for items that veto targeting. */
void scan_readied_items_for_target_veto(const struct character *member);

/* Cast Mirror Image with 1d4 images on the current spell targets. */
void spell_mirror_image(const struct game_state *game);

/* --- healing.c --- */

/* Report whether a character is fully or partially healed and refresh the party list outside combat. */
void report_healing_status(const struct game_state *game, const struct character *member);

/* Attempt a periodic healing tick for either the regeneration or disease-recovery effect. */
void apply_heal_tick(const struct game_state *game, struct character *member,
                     const struct effect *effect, bool short_duration);

/* Add 3 hit points with 8-bit wraparound and cap at maximum HP. */
void add_three_hp_capped(struct character *member);

/* Cast Cure Light Wounds on the selected spell target. */
void spell_cure_light_wounds(const struct game_state *game);

/* Cast Cure Blindness on the selected spell target. */
void spell_cure_blindness(void);

/* Remove disease-related effects from the selected spell target and report whether any existed. */
bool remove_disease(void);

/* Cast Cure Disease on the selected spell target. */
void spell_cure_disease(void);

/* Attempt to dispel each eligible active effect on every current spell target. */
void spell_dispel_magic(const struct game_state *game);

/* Remove a curse effect or uncurse the first cursed item on the selected spell target. */
void spell_remove_curse(void);

/* Neutralize poison, else cure disease, else restore 1d4+8 hit points on the selected target. */
void spell_healing(const struct game_state *game);

/* Restore 2d4+2 hit points on the selected spell target. */
void spell_cure_serious_wounds(const struct game_state *game);

/* Restore hit points to a character when eligible and update incapacitated status if needed. */
bool apply_healing(const struct game_state *game, struct character *member,
                   uint8_t amount, bool ignore_effect_flag);

/* --- items.c --- */

/* Remove an existing Spiritual Hammer item or add one to the character's inventory. */
void handle_spiritual_hammer_item(struct character *member, bool removing);

/* Remove or apply and dispatch the effect referenced by an item's spell byte. */
void toggle_item_linked_effect(struct character *member, const struct item *item,
                               bool removing);

/* Clear an item's readied state and deal alignment-mismatch damage when appropriate. */
void check_item_alignment_mismatch(struct game_state *game, struct character *member,
                                   struct item *item, uint8_t mode);

/* Clear an item's readied state and display a warning when Strength is below 19. */
void check_item_strength_requirement(const struct character *member, struct item *item,
                                     uint8_t mode);

/* Remove the Spiritual Hammer effect when the removal flag is nonzero. */
void remove_spiritual_hammer_effect(struct character *member, bool removing);

/* Dispatch an item's spell effect and consume a charge or stack when it succeeds. */
void dispatch_item_spell_and_consume(struct game_state *game, struct item *item,
                                     bool *ended_turn);

/* Cast Spiritual Hammer and immediately dispatch its creation effect. */
void spell_spiritual_hammer(const struct game_state *game);

/* --- notices.c --- */

/* Cast a notice-only spell using its table entry for text and options. */
void cast_notice_spell(const struct game_state *game, enum notice_spell_kind kind);

/* --- paralysis.c --- */

/* Roll a saving throw for the actor's combat target and apply paralysis on failure. */
void announce_paralysis_and_request_effect(const struct character *member, uint16_t duration);

/* Roll a paralysis duration from the selected profile and apply paralysis to the combat target. */
void apply_rolled_paralysis(const struct character *member, enum paralysis_roll_kind kind);

/* Paralyze the actor's combat target for 63 rounds unless its race code is 2. */
void apply_race_gated_paralysis(const struct character *member);

/* Apply class-level hold effects to active opposing party members. */
void apply_hold_effect_to_party_by_class(const struct game_state *game,
                                         const struct character *source);

/* Remove effect 0x52 from party members and stage paralysis against active opposing members. */
void remove_key_and_stage_effect_on_party(const struct game_state *game,
                                          const struct character *source);

/* Return true if the character has any of the four helpless condition effects. */
bool is_character_helpless(const struct character *member);

/* --- poison.c --- */

/* Announce Slow Poison cleanup if poisoned and remove the poison effect. */
void slow_poison_gated_cleanup(struct game_state *game, struct character *member);

/* Roll a poison saving throw for the actor's combat target and apply lethal poison on failure. */
void apply_poison_save_failure_effect(struct game_state *game, const struct character *member,
                                      uint8_t save_modifier);

/* Apply poison with the specified save modifier. */
void apply_poison_with_modifier(struct game_state *game, const struct character *member,
                              uint8_t save_modifier);

/* Cast Slow Poison on the selected spell target if poisoned and still up. */
void spell_slow_poison(struct game_state *game);

/* --- recovery.c --- */

/* Announce incapacitation, update status if permitted, remove from combat, and refresh display. */
void set_incapacitation_status(struct game_state *game, struct character *member,
                               uint8_t new_condition, const char *message);

/* Reset the runtime combat target bytes for the character. */
bool reset_character_combat_target(struct character *member);

/* Attempt to get up and request the specified recovery effect if still unable to stand. */
void request_recovery_effect_if_down(struct character *member, const struct effect *effect,
                                     bool use_effect_66);

/* Clear an effect's removal trigger and incapacitate an active character with a fall notice. */
void announce_fall_and_incapacitate(struct game_state *game, struct character *member,
                                    struct effect *effect);

/* Attempt to recover a character from condition 4 or 5 and replace effect 0x63 with 0x5F. */
void try_recover_and_swap_effect(struct character *member, struct effect *effect);

/* Append effect 0x66 with a 3d6 parameter when damage flag bits 0 and 4 are both clear. */
void append_recovery_effect_if_flags_clear(const struct game_state *game,
                                           struct character *member);

/* Clear an effect's removal trigger, redraw the combat slot, and remove the character. */
void clear_guard_and_remove_from_combat(struct character *member, struct effect *effect);

/* --- resistance.c --- */

/* Clear pending damage and pending effect when key is zero or matches pending effect. */
void clear_pending_damage_and_effect(struct game_state *game, uint8_t key);

/* Adjust a base resistance threshold by caster level and clear pending effect on a successful roll. */
void roll_adjusted_resistance_threshold(struct game_state *game, uint8_t base_threshold);

/* Run the adjusted resistance roll using one of the standard base thresholds. */
void apply_standard_resistance_threshold(struct game_state *game,
                                         enum resistance_threshold_kind kind);

/* Roll 1d100 and try clearing the matching pending keys when the roll is within the threshold. */
void roll_percent_clear_pending_keys(struct game_state *game, enum resistance_percent_kind kind);

/* Clear pending damage and effect for the selected fixed key set. */
void clear_pending_for_keys(struct game_state *game, enum resistance_clear_keys_kind kind);

/* Clear pending damage and effect unconditionally when the selected damage flag bit is set. */
void clear_pending_if_damage_flag_set(struct game_state *game, enum resistance_flag_bit_kind kind);

/* Clear the selected keys and set saving throw roll to 100 when saving throw category is zero. */
void clear_keys_and_force_save_roll(struct game_state *game, enum resistance_save_keys_kind kind);

/* --- speed.c --- */

/* Age a character by one year on first Haste application and double the rate byte. */
void apply_haste_age_and_double_rate(struct character *member, struct effect *effect);

/* Halve the shared effect rate byte. */
void halve_effect_rate(void);

/* Clear the target's remaining movement and zero the effect rate byte when override is active. */
void clear_movement_and_maybe_zero_rate(struct character *member);

/* Clamp and double a character's adjusted movement rate after dispatching effect 0x12. */
uint8_t double_adjusted_movement_rate(struct character *member);

/* Filter spell targets by combat side and quota, then dispatch effect 0x12 to survivors. */
void filter_targets_and_dispatch_speed(const struct game_state *game, uint8_t required_side,
                                       uint8_t removal_effect_key, const char *text);

/* Cast Haste on the active character's side. */
void spell_haste(const struct game_state *game);

/* Cast Slow on the side opposing the active character. */
void spell_slow(const struct game_state *game);

/* Remove effect 0x2A or fall back to applying the notice spell wrapper. */
void request_key_2a_removal_or_cast(const struct game_state *game);

/* --- spellbook.c --- */

/* Return the index of the first matching memorized spell slot, or 0xFF if absent. */
uint8_t find_memorized_spell_index(const struct character *member, uint8_t spell_id);

/* Return the first party member with a matching memorized spell slot, or NULL if absent. */
struct character *find_party_member_with_spell(const struct game_state *game, uint8_t spell_id);

/* Return remaining spell slots for the active character at the given school and level. */
uint8_t remaining_spell_capacity(const struct game_state *game, uint8_t school, uint8_t level);

/* Sort the active character's memorized spell list in ascending order of spell ID. */
void sort_active_memorized_spells(const struct game_state *game);

/* Run the interactive menu to select and queue spells for memorization. */
void select_and_queue_spells_for_memorization(const struct game_state *game);

/* Run the interactive menu to select and mark scroll spells for scribing. */
void select_and_mark_scroll_spells_for_scribing(const struct game_state *game);

/* Run the camp magic command menu loop until exited or *done becomes nonzero. */
void run_camp_magic_command_menu(const struct game_state *game, bool *done);

/* Clear the last matching spell slot on an item and remove the item when its count drops below 0xD2. */
void clear_last_matching_item_spell_slot(struct character *owner, struct item *item,
                                         uint8_t spell_id);

/* Clear the first exact-matching memorized spell slot on the active character. */
void clear_first_matching_memorized_spell(const struct game_state *game, uint8_t spell_id);

/* Check whether a character meets the class, index, and Strength rule for spell selection. */
bool matches_spell_level_rule(const struct character *member, int8_t level_index);

/* --- strength.c --- */

/* Decode an effect node's Strength pair and exchange it with a lower stored Strength pair if found. */
void exchange_strength_pair_from_effect(struct character *member, struct effect *source);

/* Remove a displaced Strength effect or raise the character's Strength to 18/00 and append effect 0x26. */
void apply_strength_pair_or_remove(struct game_state *game, struct character *member,
                                   bool removing);

/* Apply a spell-leveled 18/xx Strength pair to the selected target and append effect 0x26. */
void apply_spell_strength_pair(const struct game_state *game);

/* Show a Strength reduction notice when the target is held and not protected by a save. */
void show_reduction_notice_if_held(void);

/* Roll and apply the Strength spell bonus to the selected target and append effect 0x26. */
void spell_strength(const struct game_state *game);

/* Apply a fixed Strength of 21/00 to the selected target and append effect 0x26. */
void spell_fixed_strength_pair(const struct game_state *game);

/* Encode a Strength and exceptional Strength pair into a single compact byte. */
uint8_t encode_strength_pair(uint8_t strength, uint8_t exceptional);

/* Decode an effect node's compact Strength byte into Strength and exceptional Strength values. */
void decode_strength_pair(const struct effect *effect, uint8_t *strength, uint8_t *exceptional);

/* Update a character's Strength pair while preserving any displaced value in an effect node. */
bool update_strength_pair(struct character *member, uint8_t new_strength,
                          uint8_t new_exceptional, uint8_t *displaced_out);

/* --- study.c --- */

/* Score pending memorized spells and scroll spells, store the tier, and return study time in minutes. */
uint16_t compute_pending_study_time(struct character *member);

/* Clear all pending memorized spell slots and reset the character's tagged spell tier. */
void clear_pending_memorized_spells(struct character *member);

/* Clear pending scribing high bits on all eligible inventory items for a character. */
void clear_pending_scribing_flags(struct character *member);

/* Clear pending memorization and scribing state across every member of the party. */
void clear_party_pending_study_state(const struct game_state *game);

/* Complete the next pending memorization slot or return the level of the next one waiting. */
uint8_t complete_or_scan_memorization(struct character *member, bool *scan_only);

/* Scribe the next pending scroll spell or return the level of the next one waiting. */
uint8_t scribe_or_scan_scribing(struct character *member, bool *scan_only);

/* Advance per-member study delays and trigger pending scribing or memorization when due. */
void tick_party_study_delays(const struct game_state *game);

/* Increment the study tick counter and step party spell countdowns every 12 ticks. */
void step_party_spell_countdowns(const struct game_state *game, uint8_t *counter);

/* --- triggers.c --- */

/* Append one of the predefined fixed effect trigger payloads to the character. */
void append_fixed_effect(struct character *member, enum fixed_effect_kind kind);

/* Roll 1d100 and append effect 0x19 when the roll is at most 95. */
void append_effect_19_on_roll(struct character *member);

/* Attach paired effects linking the character and its combat target. */
void attach_linked_pair_effects(struct character *member);

/* Append effect 0x3B if neither effect 0x62 nor effect 0x3B is already present. */
void append_effect_3b_if_absent(struct character *member);

/* Clean up or advance a slot-linked effect and its paired combatant state. */
void update_slot_linked_effect(struct character *member, struct effect *effect, bool removing);

/* Link and announce paired effects between a character and its target when Strength is below 19. */
void trigger_linked_pair_if_strength_below_19(struct character *member);

/* --- wards.c --- */

/* Raise armor rating floor to 0x39, boost saving throw by 1, and negate Magic Missile damage. */
void apply_shield_ward(struct game_state *game, struct character *member);

/* Halve pending damage and add 3 to the saving throw roll when damage flag bit 0 is set. */
void apply_resist_fire_ward(struct game_state *game);

/* Subtract 2 per step with wrapped floor, add 4 to saving throw roll, and maybe clear pending effect. */
void apply_wrapped_damage_reduction_ward(struct game_state *game);

/* Clear pending damage on Magic Missile with a message, or on damage flag bit 2 without one. */
void clear_pending_on_missile_or_flag(struct game_state *game, const struct character *member);

/* Halve pending damage when the specified damage flag bit mask matches. */
void halve_pending_damage_if_flag(struct game_state *game, uint8_t flag_mask);

/* Subtract 1 per step with wrapped floor when damage flag bit 0 is set. */
void decrement_pending_damage_with_floor(struct game_state *game);

#endif
