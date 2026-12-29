#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    DEFAULT_MONSTER_SLOT = 8,
    APPEARANCE_MARKER = 196
};

/* Read monster setup operands, clamp remaining approach distance to the limit, and show the picture. */
void ecl_clamp_and_dispatch_monster_setup(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct encounter_variables *vars = &game->encounter.variables;

    load_tagged_ecl_operands(vm, 3);
    vm->approach_pic_a = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    vars->approach_limit = read_tagged_ecl_operand_value(vm, 2);
    vm->approach_pic_b = (uint8_t)read_tagged_ecl_operand_value(vm, 3);

    uint8_t distance = probe_clear_steps(vm->game, 
        (uint8_t)game->party.x, (uint8_t)game->party.y, game->party.facing);
    vars->approach_remaining = distance;
    if (vars->approach_limit < vars->approach_remaining)
        vars->approach_remaining = vars->approach_limit;

    load_ecl_picture_with_state_gates(
        vm, vm->pic_state, (uint8_t)vars->approach_remaining,
        vm->approach_pic_b, vm->approach_pic_a);
}

/* Clone an item linked list in reverse order, matching the original monster spawner. */
static struct item *clone_item_list(const struct item *source)
{
    struct item *head = NULL;
    for (const struct item *cur = source; cur; cur = cur->next) {
        struct item *copy = malloc(sizeof *copy);
        if (!copy)
            break;
        *copy = *cur;
        copy->next = head;
        head = copy;
    }
    return head;
}

/* Clone an effect linked list in reverse order, matching the original monster spawner. */
static struct effect *clone_effect_list(const struct effect *source)
{
    struct effect *head = NULL;
    for (const struct effect *cur = source; cur; cur = cur->next) {
        struct effect *copy = malloc(sizeof *copy);
        if (!copy)
            break;
        *copy = *cur;
        copy->next = head;
        head = copy;
    }
    return head;
}

/* Load a monster template, load its sprite pair, and append count copies to the party list. */
void ecl_load_monsters_and_append_party_records(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct character *saved_active = game->party.active;

    load_tagged_ecl_operands(vm, 3);
    if (vm->loaded_monster_count >= ECL_MAX_MONSTERS)
        return;

    uint8_t block_id = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    struct character *first = NULL;
    struct item *template_items = NULL;
    struct effect *template_effects = NULL;
    allocate_monster_record_and_export_chain_pointers(
        vm, block_id, &first, &template_items, &template_effects);
    if (!first)
        return;

    struct character template_copy = *first;
    uint8_t count = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    if (count == 0)
        count = 1;
    uint8_t sprite_id = (uint8_t)read_tagged_ecl_operand_value(vm, 3);

    load_picture_pair(game_text(TEXT_ECL_MONSTER_PICTURE_ARCHIVE), vm->monster_picture_slot, sprite_id);

    struct character *tail = game->party.members;
    while (tail && tail->next)
        tail = tail->next;

    if (tail)
        tail->next = first;
    else
        game->party.members = first;
    tail = first;
    tail->party_slot = vm->monster_picture_slot;
    tail->next = NULL;
    vm->loaded_monster_count++;

    for (uint8_t idx = 2; idx <= count && vm->loaded_monster_count < ECL_MAX_MONSTERS; ++idx) {
        struct character *copy = malloc(sizeof *copy);
        if (!copy)
            break;
        *copy = template_copy;
        copy->party_slot = vm->monster_picture_slot;
        copy->next = NULL;
        copy->inventory = clone_item_list(template_items);
        copy->effects = clone_effect_list(template_effects);
        tail->next = copy;
        tail = copy;
        vm->loaded_monster_count++;
    }

    vm->monster_picture_slot++;
    vm->monster_load_since_reset = 1;
    game->party.active = saved_active;
}

/* Advance the script PC, reset monster counters and treasure totals, and free the treasure item list. */
void ecl_clear_monster_list_and_reset_state(struct ecl_vm *vm)
{
    vm->game->encounter.next_instruction++;
    vm->loaded_monster_count = 0;
    vm->monster_load_since_reset = 0;
    vm->monster_picture_slot = DEFAULT_MONSTER_SLOT;
    memset(vm->treasure_totals, 0, sizeof vm->treasure_totals);

    while (vm->treasure_items) {
        struct item *next = vm->treasure_items->next;
        free(vm->treasure_items);
        vm->treasure_items = next;
    }
}

/* Allocate a monster character record, load its template and chains, and export the pointers. */
void allocate_monster_record_and_export_chain_pointers(struct ecl_vm *vm, uint8_t block_id,
                                                       struct character **record_out,
                                                       struct item **items_out,
                                                       struct effect **effects_out)
{
    *record_out = NULL;
    struct character *record = malloc(sizeof *record);
    if (!record)
        return;

    *record_out = record;
    load_monster_record_and_linked_data(vm, block_id, record);
    *items_out = record->inventory;
    *effects_out = record->effects;
}

/* Load a numbered monster resource archive block, exiting if the archive returns empty data. */
static void load_monster_archive_block(uint8_t resource_file, const char *suffix,
                                       uint8_t block_id, uint8_t **data_out, uint16_t *size_out)
{
    char archive[256];
    snprintf(archive, sizeof archive, "%s%u%s%s",
             game_text(TEXT_MONSTER_ARCHIVE_PREFIX), (unsigned)resource_file, suffix, game_text(TEXT_MONSTER_ARCHIVE_EXT));
    load_numbered_dax_block(archive, "", block_id, size_out, data_out);
}

/* Roll each appearance byte; only the high nibble gets the extra eight. */
static void roll_monster_appearance_range(struct character *monster, int first, int last)
{
    for (int index = first; index <= last; ++index) {
        uint8_t roll = roll_dice(1, 6, &poolrad_random_seed);
        monster->unknown_h[index] = (uint8_t)((roll + 8u) * 16u + roll);
    }
}

/* Build a linked list of effect nodes from a packed raw effect buffer. */
static struct effect *load_monster_effects(const uint8_t *data, uint16_t size)
{
    struct effect *head = NULL;
    struct effect *tail = NULL;
    const uint16_t node_size = 9;

    for (uint16_t offset = 0; (uint32_t)offset + node_size <= size; offset = (uint16_t)(offset + node_size)) {
        struct effect *node = malloc(sizeof *node);
        if (!node)
            break;
        decode_effect_record(data + offset, node_size, node);
        node->next = NULL;

        if (!head)
            head = node;
        else
            tail->next = node;
        tail = node;
    }
    return head;
}

/* Field positions within a packed 63-byte item record inside archive files. */
enum packed_item_layout {
    PACKED_ITEM_BYTES = 63,
    PACKED_ITEM_NAME_LEN = 0,
    PACKED_ITEM_NAME_TEXT = 1,
    PACKED_ITEM_NAME_MAX = 40,
    PACKED_ITEM_TYPE = 46,
    PACKED_ITEM_NAME_PARTS = 47,
    PACKED_ITEM_MODIFIER = 50,
    PACKED_ITEM_SAVE_MOD = 51,
    PACKED_ITEM_READIED = 52,
    PACKED_ITEM_SUPPRESSION = 53,
    PACKED_ITEM_CURSE = 54,
    PACKED_ITEM_WEIGHT_LO = 55,
    PACKED_ITEM_WEIGHT_HI = 56,
    PACKED_ITEM_STACK = 57,
    PACKED_ITEM_VALUE_LO = 58,
    PACKED_ITEM_VALUE_HI = 59,
    PACKED_ITEM_EFFECTS = 60
};

/* Build a linked list of item nodes from a packed raw inventory buffer. */
static struct item *load_monster_inventory(const uint8_t *data, uint16_t size)
{
    struct item *head = NULL;
    struct item *tail = NULL;

    for (uint16_t offset = 0; (uint32_t)offset + PACKED_ITEM_BYTES <= size;
         offset = (uint16_t)(offset + PACKED_ITEM_BYTES)) {
        const uint8_t *raw = data + offset;
        struct item *node = calloc(1, sizeof *node);
        if (!node)
            break;
        decode_item_record(raw, PACKED_ITEM_BYTES, node);
        if (node->display_text.length > PACKED_ITEM_NAME_MAX)
            node->display_text.length = PACKED_ITEM_NAME_MAX;
        if (!head)
            head = node;
        else
            tail->next = node;
        tail = node;
    }
    return head;
}

/* Load a monster template, its initial appearance rolls, effects list, and inventory from archive data. */
void load_monster_record_and_linked_data(struct ecl_vm *vm, uint8_t block_id,
                                         struct character *monster)
{
    uint8_t resource_file = vm->game->resource_file;
    uint8_t *data = NULL;
    uint16_t size = 0;

    load_monster_archive_block(resource_file, game_text(TEXT_MONSTER_CHARACTER_KIND), block_id, &data, &size);
    if (!data || !decode_character_record(data, size, monster)) {
        free(data);
        prompt_on_status_line(15, game_text(TEXT_MONSTER_LOAD_FAILED));
        restore_sound_and_video_then_quit();
        return;
    }

    free(data);

    monster->inventory = NULL;
    monster->effects = NULL;
    monster->next = NULL;
    monster->combat = NULL;

    /* Assign unknown_h[0] from race groups (meaning not known yet). */
    int8_t race = monster->race;
    if (race == 1 || race == 3 || race == 5)
        monster->unknown_h[0] = 1;
    else if (race == 2 || race == 4 || race == 6 || race == 7)
        monster->unknown_h[0] = 2;

    roll_monster_appearance_range(monster, 1, 3);
    monster->unknown_h[4] = APPEARANCE_MARKER;
    roll_monster_appearance_range(monster, 5, 6);

    disk_prompt_mode = 1;

    data = NULL;
    size = 0;
    load_monster_archive_block(resource_file, game_text(TEXT_MONSTER_SPECIAL_KIND), block_id, &data, &size);
    if (size > 0 && data) {
        monster->effects = load_monster_effects(data, size);
        free(data);
    }

    data = NULL;
    size = 0;
    load_monster_archive_block(resource_file, game_text(TEXT_MONSTER_ITEM_KIND), block_id, &data, &size);
    if (size > 0 && data) {
        monster->inventory = load_monster_inventory(data, size);
        free(data);
    }

    disk_prompt_mode = 0;
    return_without_key_poll();
}
