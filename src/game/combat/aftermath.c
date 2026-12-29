#include "../common/runtime.h"
#include <stdlib.h>



#include <stddef.h>

enum {
    MODE_COMBAT = 5,
    COND_UP = 0,
    COND_SLEEP = 1,
    COND_FLED = 3,
    COND_DYING_ALT = 4,
    COND_UNCONSCIOUS = 5,
    NPC_MORALE_FLAG = 0x80,
    VAR_B_UNSCALED_FLAG = 5,
    VAR_B_REMOVED_COUNT = 6,
    VAR_E_AWARD_OVERRIDE = 4
};

/* Scan the initial party prefix for any member in fled condition (3). */
static void scan_party_for_fled(const struct game_state *game)
{
    for (struct character *member = game->party.members;
         member != NULL && member->combat->beyond_party != 1;
         member = member->next) {
        if (member->condition == COND_FLED)
            party_fled_flag = true;
    }
}

/* Evaluate party status flags before applying post-combat recovery or removal. */
static void update_post_combat_flags(const struct game_state *game)
{
    for (struct character *member = game->party.members;
         member != NULL && member->combat->beyond_party != 1;
         member = member->next) {
        bool counts_as_standing = (member->condition == COND_FLED ||
                                   member->condition == COND_SLEEP ||
                                   member->condition == COND_UP ||
                                   game->encounter.variables.unknown_e[VAR_E_AWARD_OVERRIDE] == 1);
        if (counts_as_standing && member->combat_side == 0 && member->npc_morale < NPC_MORALE_FLAG)
            current_game.encounter.interrupted = false;

        if (member->condition == COND_SLEEP || member->condition == COND_UP) {
            post_combat_awards_due = true;
            party_fled_flag = false;
        }

        if (member->active_in_combat == 0 || member->condition == COND_SLEEP)
            post_combat_inactive_count = (uint8_t)(post_combat_inactive_count + 1);
    }
}

/* Handle post-combat recovery and awards when combat ended normally. */
static void finish_normal_post_combat(struct game_state *game)
{
    update_post_combat_flags(game);
    if (post_combat_awards_due)
        {
            battle_outcome_param = collect_post_combat_treasure(game, current_vm.treasure_totals, &current_vm.treasure_items);
            award_experience_to_party(&game->party, (int32_t)battle_outcome_param);
        }

    if (!current_game.encounter.interrupted) {
        for (struct character *member = game->party.members, *next;
             member != NULL && member->combat->beyond_party != 1; member = next) {
            next = member->next;
            if (!party_fled_flag) {
                if (member->condition == COND_FLED) {
                    member->condition = COND_UP;
                    member->active_in_combat = 1;
                } else if (member->condition == COND_UNCONSCIOUS) {
                    member->condition = COND_DYING_ALT;
                } else if (member->condition == COND_DYING_ALT && member->current_hp > 0) {
                    member->condition = COND_UP;
                    member->active_in_combat = 1;
                }
            } else {
                game->encounter.variables.unknown_b[VAR_B_UNSCALED_FLAG] = 0x0081;
                if (member->condition == COND_FLED) {
                    member->condition = COND_UP;
                    member->active_in_combat = 1;
                } else {
                    game->party.active = member;
                    unlink_and_release_active_member(game, false, true);
                }
            }
        }
        return;
    }

    for (struct character *member = game->party.members, *next;
         member != NULL && member->combat->beyond_party != 1; member = next) {
            next = member->next;
        game->party.active = member;
        unlink_and_release_active_member(game, false, true);
    }
    game->party.size = 0;
}

/* Handle post-combat awards and condition normalization on the alternate ending flag. */
static void finish_alternate_post_combat(struct game_state *game)
{
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->active_in_combat == 1 && member->condition == COND_UP &&
            member->combat_side != 1) {
            post_combat_awards_due = true;
            {
            battle_outcome_param = collect_post_combat_treasure(game, current_vm.treasure_totals, &current_vm.treasure_items);
            award_experience_to_party(&game->party, (int32_t)battle_outcome_param);
        }
        }
    }

    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->condition == COND_UP || member->condition == COND_SLEEP)
            member->active_in_combat = 1;
        if (member->condition == COND_UNCONSCIOUS)
            member->condition = COND_DYING_ALT;
    }
}

/* Process post-combat party recovery, fled/defeated unlinking, and conditional awards. */
void process_post_combat_party_state(struct game_state *game)
{
    post_combat_inactive_count = 0;
    current_game.encounter.interrupted = true;
    party_fled_flag = false;

    scan_party_for_fled(game);
    if (current_vm.force_combat_flag)
        current_game.encounter.interrupted = false;

    post_combat_awards_due = false;
    if (!current_vm.force_combat_flag)
        finish_normal_post_combat(game);
    else
        finish_alternate_post_combat(game);
}

/* Remove extra/enemy combatants from the list and free combat state for kept party members. */
void cleanup_combat_party_and_state(struct game_state *game)
{
    game->encounter.variables.unknown_b[VAR_B_REMOVED_COUNT] = 0;
    struct character *member = game->party.members;

    while (member != NULL) {
        struct character *next = member->next;
        bool remove = (member->combat->beyond_party == 1 || member->combat_side == 1);

        if (remove) {
            if (member->active_in_combat != 1) {
                game->encounter.variables.unknown_b[VAR_B_REMOVED_COUNT] =
                    (uint16_t)(game->encounter.variables.unknown_b[VAR_B_REMOVED_COUNT] + 1);
            }
            game->party.active = member;
            unlink_and_release_active_member(game, member->combat->beyond_party == 1, true);
        } else if (member->combat != NULL) {
            free(member->combat);
            member->combat = NULL;
        }
        member = next;
    }

    game->party.active = game->party.members;
}

/* Show either the flee notice or the blocked-flee notice and clear actor's turn state. */
bool try_flee_or_report_blocked(struct game_state *game, struct character *actor)
{
    bool can_flee = false;
    if (filter_candidates_by_side(game->battlefield, actor, 0xFF) == 0) {
        can_flee = true;
    } else {
        uint8_t half_speed = (uint8_t)(double_adjusted_movement_rate(actor) >> 1);
        uint8_t max_enemy_speed = find_max_halved_movement_on_side(&game->party, actor);
        if (max_enemy_speed < half_speed ||
            (max_enemy_speed == half_speed && roll_dice(1, 2, &poolrad_random_seed) == 1)) {
            can_flee = true;
        }
    }

    if (can_flee)
        announce_and_remove_from_combat(game, actor, COND_FLED, game_text(TEXT_FLEES));
    else
        show_timed_status_message(game_text(TEXT_CANNOT_FLEE));

    return reset_combat_turn_state(actor);
}

/* Announce a combatant's exit, update its condition, erase its slot, and reset its turn. */
void announce_and_remove_from_combat(struct game_state *game, struct character *actor,
                                     uint8_t new_condition, const char *message)
{
    if (actor->active_in_combat == 0)
        return;

    uint8_t slot = find_combat_slot_index(game->battlefield, actor);
    redraw_combat_slot_shape(actor, 3, 0);
    show_character_message(actor, message, 10, 1);

    actor->active_in_combat = 0;
    actor->condition = new_condition;
    if (new_condition != COND_FLED)
        actor->current_hp = 0;

    redraw_combat_slot_cells(0, 0, slot);
    flush_dirty_spans();
    combat_slots[slot].shape = 0;
    rebuild_combat_occupancy(game->battlefield);

    if (reset_combat_turn_state(actor))
        remove_effect_key_set(actor, EFFECT_REMOVE_SET_SIXTEEN);
}

/* Stand a downed combatant back up if placement admits its shape at its slot. */
bool try_get_up_from_downed(struct game_state *game, struct character *actor, uint8_t new_hp)
{
    int8_t x = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_X);
    int8_t y = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_Y);
    if (!try_place_combat_slot(game->battlefield, actor, x, y, true))
        return false;

    actor->condition = COND_UP;
    actor->active_in_combat = 1;
    actor->current_hp = new_hp;

    if (game->mode == MODE_COMBAT)
        redraw_combat_slot_shape(actor, 3, 0);

    const char *msg = (actor->combat_side == 1) ? game_text(TEXT_MONSTER_GETS_UP) : game_text(TEXT_PARTY_GETS_UP);
    show_character_message(actor, msg, 10, 1);
    count_active_characters_by_side(&game->party);
    return true;
}
