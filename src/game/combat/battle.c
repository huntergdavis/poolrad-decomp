#include "../common/runtime.h"
#include <stdlib.h>



#include <stddef.h>
#include <stdlib.h>
#include <string.h>

enum {
    MODE_COMBAT = 5,
    TURN_RANK_DELAY_THRESHOLD = 20,
    TURN_RANK_ADJUSTED = 19,
    TURN_RANK_MAX = 20,
    MIN_INITIATIVE = 1,
    INITIATIVE_TIE_FLAG = 6,
    MAX_MONSTER_INIT_CAP = 100,
    NPC_MORALE_MASK = 0x7F,
    NPC_MORALE_FLAG = 0x80,
    NPC_DEFAULT_MORALE = 0xB2,
    VAR_B_INIT_ROLL = 9,
    VAR_B_MORALE_BASE = 4,
    VAR_E_AWARD_OVERRIDE = 4,
    VAR_F_HOSTILE_FLAG = 32,
    EVENT_COMBAT_START = 8
};

/* Free temporary combat nodes, battlefield grid, and bitmap, then restore callback. */
void release_battle_resources(struct game_state *game)
{
    while (map_object_list != NULL) {
        struct map_object *next = map_object_list->next;
        free(map_object_list);
        map_object_list = next;
    }

    free(game->battlefield);
    game->battlefield = NULL;

    release_bitmap(&combat_bitmap_handle);
    apply_mode_one_palette_pairs(false);
    rebind_default_combat_callback();
}

/* Advance a round and decide whether to leave combat, including the victory prompt. */
bool try_flee_or_report_blocked_batch(struct game_state *game)
{
    enum { ROUND_END = 19, DYING = 5, DEAD = 6, DYING_ROUNDS = 10 };
    advance_calendar_time_column_in_steps(1, 1);
    half_attack_round_flag++;
    publish_party_hp_percentage(&game->party);

    for (struct character *member = game->party.members; member; member = member->next) {
        dispatch_effect_sequence(member, ROUND_END);
        apply_cough_or_nausea_effect_after_save(member);
        if (member->condition == DYING && ++member->combat->condition_progress >= DYING_ROUNDS)
            member->condition = DEAD;
    }

    if (combat_bandage_action(game, false))
        show_timed_status_message(game_text(TEXT_COMBAT_BANDAGE_NOTICE));
    count_active_characters_by_side(&game->party);
    const struct grid *grid = game->battlefield;
    redraw_combat_viewport((int8_t)(grid->view_x + 3), (int8_t)(grid->view_y + 3), 0xFF, 8);

    if (side_active_character_count[0] == 0)
        return true;
    if (side_active_character_count[1] != 0)
        return false;
    return skip_combat_continue_prompt ||
           prompt_yes_no(game_text(TEXT_COMBAT_CONTINUE_PROMPT), 13, 10, 15) != 'Y';
}

/* Run the main combat turn loop until one side is defeated, then release resources. */
void run_battle_turn_loop(struct game_state *game)
{
    game->mode = MODE_COMBAT;
    bind_active_combat_callback();
    initialize_battle_state(game);

    bool finished = (side_active_character_count[0] == 0 || side_active_character_count[1] == 0);
    while (!finished) {
        count_active_characters_by_side(&game->party);
        for (struct character *member = game->party.members; member != NULL; member = member->next)
            initialize_combat_runtime_fields(member);

        game->encounter.variables.unknown_b[VAR_B_INIT_ROLL] = 0;

        struct character *actor = NULL;
        actor = pick_member_by_turn_rank_and_roll(&game->party);
        while (actor != NULL) {
            prepare_and_dispatch_turn(game, actor);
            actor = pick_member_by_turn_rank_and_roll(&game->party);
        }

        finished = try_flee_or_report_blocked_batch(game);
    }

    release_battle_resources(game);
}

/* Reset turn flags, adjust initiative, refresh stats, and run actor's turn. */
void prepare_and_dispatch_turn(struct game_state *game, struct character *actor)
{
    struct combat_state *state = actor->combat;
    state->direction_updates = 0;
    state->folded_direction_total = 0;
    state->guarding = 0;

    dispatch_effect_sequence(actor, 7);
    if (state->turn_rank <= 0)
        return;

    if (state->turn_rank == TURN_RANK_DELAY_THRESHOLD)
        state->turn_rank = TURN_RANK_ADJUSTED;

    game->party.active = actor;
    redraw_combat_slot_shape(actor, 2, 1);
    rebuild_equipment_and_derived_fields(actor);
    draw_combatant_status_box(actor);
    dispatch_effect_sequence(actor, 15);

    if (state->turn_rank > 0) {
        if (actor->automatic_turn != 0)
            run_combatant_turn_actions(game, actor);
        else
            dispatch_combat_commands(game, actor);
    }

    int8_t ax = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_X);
    int8_t ay = (int8_t)read_combat_slot_field(game->battlefield, actor, SLOT_FIELD_Y);
    redraw_combat_cell(ax, ay);
}

/* Allocate the battlefield grid and run either dungeon wall stamping or terrain generation. */
void allocate_battlefield_and_build(struct game_state *game)
{
    if (current_game.unknown_a == 1)
        load_tile_set_block(game_text(TEXT_BUILD_DUNGEON), 0);
    else
        load_tile_set_block(game_text(TEXT_BUILD_OUTDOOR), 0);
    load_tile_set_block(game_text(TEXT_BUILD_PROGRESS), 0x22);

    struct grid *grid = (struct grid *)calloc(1, sizeof(*grid));
    game->battlefield = grid;
    grid->show_marker = 0;
    grid->draw_shape = 1;
    grid->selecting_target = 0;

    if (current_game.unknown_a == 1)
        stamp_party_neighbourhood(game);
    else
        fill_battlefield_terrain(game);
}

/* Allocate and initialize a combat_state record for every character on the party list. */
void allocate_combat_states_for_party(struct game_state *game)
{
    uint8_t count = 0;
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        rebuild_equipment_and_derived_fields(member);
        count = (uint8_t)(count + 1);

        struct combat_state *state = (struct combat_state *)calloc(1, sizeof(*state));
        member->combat = state;

        if (count > game->party.size)
            state->beyond_party = 1;

        state->direction = placement_quadrant_facings[game->party.facing >> 1];
        if (member->combat_side == 1)
            state->direction = (uint8_t)((state->direction + 4) % 8);

        uint8_t morale_low = (uint8_t)(member->npc_morale & NPC_MORALE_MASK);
        if (member->combat_side == 0 && state->beyond_party == 1 &&
            (morale_low == 0 || morale_low > 0x66)) {
            member->npc_morale = (uint8_t)(game->encounter.variables.unknown_b[VAR_B_MORALE_BASE] +
                                           NPC_MORALE_FLAG);
        }
    }
}

/* Initialize the battle screen, globals, grid, combat states, placement, and starting events. */
void initialize_battle_state(struct game_state *game)
{
    release_bitmap_set_and_reset_state(&picture_scratch);
    release_bitmap(&cached_portrait_head_bmp);
    release_bitmap(&cached_portrait_class_bmp);
    cached_portrait_head_id = 0xFF;
    cached_portrait_class_id = 0xFF;

    clear_status_row();
    delay_by_calibration();
    print_text_at(0, 24, 10, game_text(TEXT_LOADING_BATTLE));

    combat_toggle_flag = false;
    half_attack_round_flag = 0;
    modified_check_roll = 0;
    combat_marker_count = 0;
    loot_stop_marker = NULL;
    map_object_list = NULL;
    last_dropped_ammo = NULL;
    memset(&combat_markers[1], 0, 8 * sizeof combat_markers[0]);

    game->encounter.variables.unknown_f[VAR_F_HOSTILE_FLAG] = 0;
    if (game->encounter.variables.unknown_b[VAR_B_MORALE_BASE] > MAX_MONSTER_INIT_CAP)
        game->encounter.variables.unknown_b[VAR_B_MORALE_BASE] = MAX_MONSTER_INIT_CAP;

    allocate_battlefield_and_build(game);
    consume_pending_key();
    allocate_combat_states_for_party(game);
    consume_pending_key();
    populate_combatant_slots(game);
    consume_pending_key();

    create_bitmap(&combat_bitmap_handle, 0x18, 3, 4, 1);
    game->battlefield->view_x = (int8_t)(read_combat_slot_field(game->battlefield,
                                                                game->party.members,
                                                                SLOT_FIELD_X) - 3);
    game->battlefield->view_y = (int8_t)(read_combat_slot_field(game->battlefield,
                                                                game->party.members,
                                                                SLOT_FIELD_Y) - 3);
    draw_combat_view_layout();

    for (struct character *member = game->party.members; member != NULL; member = member->next)
        dispatch_effect_sequence(member, EVENT_COMBAT_START);

    publish_party_hp_percentage(&game->party);
    game->mode = MODE_COMBAT;
}

/* Initialize a combatant's per-round runtime attack counts, turn rank, and movement left. */
void initialize_combat_runtime_fields(struct character *actor)
{
    struct combat_state *state = actor->combat;
    state->pending_spell_index = 0;
    state->count_spells = 1;
    state->item_commands = 1;
    state->attack_started = 0;
    state->attack_selector = 2;

    update_combat_attack_count(actor);

    attack_count_input = actor->base_attacks[1].count;
    attack_count_effect_flag = 0;
    dispatch_effect_sequence(actor, 18);
    actor->attacks[1].count = halve_half_attack_count(attack_count_input);
    state->sweep_target_limit = actor->sweep_target_limit;

    if (actor->active_in_combat != 0) {
        int rank = (int)map_dexterity_modifier(actor, DEX_MOD_COMBAT) + (int)roll_dice(1, 6, &poolrad_random_seed);
        if (rank < MIN_INITIATIVE)
            rank = MIN_INITIATIVE;
        if (((actor->combat_side + 1) & game_state_current->encounter.variables.unknown_b[VAR_B_INIT_ROLL]) != 0)
            rank -= INITIATIVE_TIE_FLAG;
        if (rank < 0 || rank > TURN_RANK_MAX)
            rank = 0;
        state->turn_rank = (int8_t)rank;
    } else {
        state->turn_rank = 0;
    }

    state->movement_left = double_adjusted_movement_rate(actor);
}

/* Duplicate a character's inventory list onto a newly cloned combatant. */
static void clone_inventory_list(struct character *dst, const struct character *src)
{
    dst->inventory = NULL;
    struct item *tail = NULL;
    for (const struct item *item = src->inventory; item != NULL; item = item->next) {
        struct item *copy = malloc(sizeof *copy);
        if (!copy) abort();
        *copy = *item;
        copy->next = NULL;
        if (tail == NULL) {
            dst->inventory = copy;
        } else {
            copy->next = dst->inventory;
            dst->inventory = copy;
        }
        tail = copy;
    }
}

/* Prepare party combat flags and optionally append a monster clone when the override is set. */
void prepare_party_flags_and_clone(struct game_state *game, uint8_t mode)
{
    current_vm.force_combat_flag = true;
    game->encounter.variables.unknown_e[VAR_E_AWARD_OVERRIDE] = (uint16_t)(int8_t)mode;
    struct character *head = game->party.active;
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->name.length != head->name.length ||
            memcmp(member->name.text, head->name.text, head->name.length) != 0)
            member->active_in_combat = 0;
    }
    if (mode == 0)
        return;

    load_picture_pair(game_text(TEXT_CLONE_PICTURE), current_vm.monster_picture_slot, 11);
    struct character *tail = game->party.members;
    while (tail->next != NULL)
        tail = tail->next;

    struct character *clone = (struct character *)calloc(1, sizeof(*clone));
    *clone = *head;
    clone->active_in_combat = 1;
    clone->next = NULL;
    size_t length = strlen(game_text(TEXT_CLONE_NAME));
    if (length > sizeof(clone->name.text))
        length = sizeof(clone->name.text);
    clone->name.length = (uint8_t)length;
    memcpy(clone->name.text, game_text(TEXT_CLONE_NAME), length);
    clone->automatic_turn = 1;
    clone->combat_side = 1;
    clone->npc_morale = NPC_DEFAULT_MORALE;
    clone->party_slot = current_vm.monster_picture_slot;
    clone->effects = NULL;
    clone_inventory_list(clone, head);
    tail->next = clone;
}
