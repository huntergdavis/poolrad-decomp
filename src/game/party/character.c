#include "../common/runtime.h"



#include <stdlib.h>
#include <stdio.h>
#include <string.h>

enum {
    STRENGTH_EXCEPTIONAL_SCORE = 18,
    MAX_STRENGTH_SCORE = 25,
    STRENGTH_SHIFT_OFFSET = 5,
    PALADIN_WISDOM_MIN = 13,
    STAT_STR = 0,
    STAT_INT = 1,
    STAT_WIS = 2,
    STAT_DEX = 3,
    STAT_CON = 4,
    STAT_CHA = 5,
    STAT_COUNT = 6,
    HP_ROW = 6,
    STAT_ROLL_ATTEMPTS = 6,
    TRAINING_COST = 1000,
    NUM_CLASS_SLOTS = 8,
    LEVEL_SLOT_4 = 4,  /* Slot index 4 in class_levels[8]; unnamed in character.h. */
    CLASS_CLERIC_RANGER = 10,  /* Cleric/ranger code not named in character.h. */
    SCHOOL_CLERIC = 0,
    SCHOOL_MAGIC_USER = 1,
    NUM_SPELLS = 56,
    MEMORIZED_SPELL_SLOTS = 21,
    DEFAULT_ARMOR = 50,
    DEFAULT_ATTACK = 40,
    DEFAULT_MOVEMENT = 12,
    GAME_MODE_COMBAT = 5,
    MENU_TEXT_CAP = 41,
    NAME_MAX_LEN = 15,
    NAME_BUF_SIZE = 16,
    ICON_COLOR_SLOT_COUNT = 6,
    ICON_SIZE_SMALL = 1,
    ICON_SIZE_LARGE = 2,
    ICON_PREVIEW_SLOT = 12,
    ICON_HEAD_MAX = 13,
    ICON_WEAPON_MAX = 31,
    ICON_CYCLE_HEAD_MAX = 14,
    ICON_CYCLE_BODY_MAX = 12,
    ICON_NIBBLE_MASK = 15,
    ICON_NIBBLE_SHIFT = 4,
    UI_FG = 13,
    UI_BG = 10,
    UI_BORDER = 15,
    ERROR_COLOR = 14,
    KEY_YES = 'Y'
};

enum icon_editor_state {
    ICON_STATE_MAIN = 1,
    ICON_STATE_PART_SELECT = 2,
    ICON_STATE_COLOR_SELECT = 3,
    ICON_STATE_SIZE = 4,
    ICON_STATE_ADJUST = 5
};

/* Map strength (splitting 18 by exceptional strength and shifting 19..25 by five) to a table index. */
uint8_t map_strength_with_suffix(const struct character *character)
{
    uint8_t strength = character->abilities.strength;

    if (strength <= 17)
        return strength;

    if (strength == STRENGTH_EXCEPTIONAL_SCORE) {
        uint8_t extra = character->abilities.exceptional_strength;
        if (extra == 0) return 18;
        if (extra <= 50) return 19;
        if (extra <= 75) return 20;
        if (extra <= 90) return 21;
        if (extra <= 99) return 22;
        if (extra == 100) return 23;
        /* Out-of-range exceptional strength returns 0; original returned an uninitialized local byte. */
        return 0;
    }

    if (strength <= MAX_STRENGTH_SCORE)
        return (uint8_t)(strength + STRENGTH_SHIFT_OFFSET);
    /* Strength above 25 returns 0; original returned an uninitialized local byte. */
    return 0;
}

/* Return a pointer to one of the six primary ability bytes by index (0=STR..5=CHA). */
static uint8_t *ability_slot(struct character *character, uint8_t index)
{
    switch (index) {
    case 0: return &character->abilities.strength;
    case 1: return &character->abilities.intelligence;
    case 2: return &character->abilities.wisdom;
    case 3: return &character->abilities.dexterity;
    case 4: return &character->abilities.constitution;
    case 5: return &character->abilities.charisma;
    default: return &character->abilities.strength;
    }
}

/* Label the title node and the selectable entries using the original indexed tables. */
static void set_creation_labels(struct menu_node *head, enum text_id title,
                                const enum text_id *labels, size_t labels_count,
                                const uint8_t *order, size_t count)
{
    if (!head)
        return;
    snprintf(head->text, sizeof head->text, "%s", game_text(title));
    head->flags = 1;
    for (size_t i = 0; i < count && head->next; ++i) {
        head = head->next;
        size_t id = order ? order[i] : i;
        if (id < labels_count)
            snprintf(head->text, sizeof head->text, "  %s", game_text(labels[id]));
    }
}

static const enum text_id creation_race_labels[] = {
    TEXT_RACE_MONSTER,
    TEXT_RACE_DWARF,
    TEXT_RACE_ELF,
    TEXT_RACE_GNOME,
    TEXT_RACE_HALF_ELF,
    TEXT_RACE_HALFLING,
    TEXT_RACE_HALF_ORC,
    TEXT_RACE_HUMAN
};

static const enum text_id creation_gender_labels[] = {
    TEXT_GENDER_MALE,
    TEXT_GENDER_FEMALE
};

static const enum text_id creation_class_labels[] = {
    TEXT_CLASS_CLERIC,
    TEXT_CLASS_DRUID,
    TEXT_CLASS_FIGHTER,
    TEXT_CLASS_PALADIN,
    TEXT_CLASS_RANGER,
    TEXT_CLASS_MAGIC_USER,
    TEXT_CLASS_THIEF,
    TEXT_CLASS_MONK,
    TEXT_CLASS_CLERIC_FIGHTER,
    TEXT_CLASS_CLERIC_FIGHTER_MAGIC_USER,
    TEXT_CLASS_CLERIC_RANGER,
    TEXT_CLASS_CLERIC_MAGIC_USER,
    TEXT_CLASS_CLERIC_THIEF,
    TEXT_CLASS_FIGHTER_MAGIC_USER,
    TEXT_CLASS_FIGHTER_THIEF,
    TEXT_CLASS_FIGHTER_MAGIC_USER_THIEF,
    TEXT_CLASS_MAGIC_USER_THIEF,
    TEXT_CLASS_MONSTER
};

static const enum text_id creation_align_labels[] = {
    TEXT_ALIGN_LAWFUL_GOOD,
    TEXT_ALIGN_LAWFUL_NEUTRAL,
    TEXT_ALIGN_LAWFUL_EVIL,
    TEXT_ALIGN_NEUTRAL_GOOD,
    TEXT_ALIGN_TRUE_NEUTRAL,
    TEXT_ALIGN_NEUTRAL_EVIL,
    TEXT_ALIGN_CHAOTIC_GOOD,
    TEXT_ALIGN_CHAOTIC_NEUTRAL,
    TEXT_ALIGN_CHAOTIC_EVIL
};

/* Run a simple linked-list menu returning true on Enter, false on Escape/0. */
static bool run_creation_menu(struct menu_node *head, uint16_t *selected_index)
{
    *selected_index = 1;
    struct menu_node *cursor = head;
    bool dirty = true;

    for (;;) {
        char key = (char)pick_linked_list_entry(game_text(TEXT_CREATE_PICKER_BLANK), game_text(TEXT_CREATE_PICKER_BLANK), UI_FG, UI_BG, UI_BORDER, 1, 2, 38, 22,
                                                head, 1, &dirty, selected_index, &cursor);
        if (key == '\0')
            return false;
        if (key == '\r')
            return true;
    }
}

/* Apply starting racial effects and default icon sizing for the chosen race. */
static void apply_starting_race_effects(struct character *character)
{
    switch (character->race) {
    case 5:
        character->unknown_h[0] = 1;  /* meaning not known yet */
        effect_list_append(character, 90, 0, 255, 0);
        effect_list_append(character, 97, 0, 255, 0);
        break;
    case 1:
        character->unknown_h[0] = 1;
        effect_list_append(character, 90, 0, 255, 0);
        effect_list_append(character, 97, 0, 255, 0);
        effect_list_append(character, 26, 0, 255, 0);
        effect_list_append(character, 47, 0, 255, 0);
        break;
    case 3:
        character->unknown_h[0] = 1;
        effect_list_append(character, 97, 0, 255, 0);
        effect_list_append(character, 18, 0, 255, 0);
        effect_list_append(character, 47, 0, 255, 0);
        effect_list_append(character, 48, 0, 255, 0);
        break;
    case 2:
        character->unknown_h[0] = 2;
        effect_list_append(character, 107, 0, 255, 0);
        break;
    case 4:
        character->unknown_h[0] = 2;
        effect_list_append(character, 124, 0, 255, 0);
        break;
    default:
        character->unknown_h[0] = 2;
        break;
    }
}

/* Populate starting class levels and ready mask from the chosen class code. */
static void apply_starting_class_levels(struct character *character)
{
    int8_t cls = character->class_code;

    if (cls >= 0 && cls <= 7) {
        character->class_levels[cls] = 1;
    } else {
        switch (cls) {
        case CLASS_CLERIC_FIGHTER:
            character->class_levels[LEVEL_CLERIC] = 1;
            character->class_levels[LEVEL_FIGHTER] = 1;
            break;
        case CLASS_CLERIC_FIGHTER_MAGIC_USER:
            character->class_levels[LEVEL_CLERIC] = 1;
            character->class_levels[LEVEL_FIGHTER] = 1;
            character->class_levels[LEVEL_MAGIC_USER] = 1;
            break;
        case CLASS_CLERIC_RANGER:
            character->class_levels[LEVEL_CLERIC] = 1;
            character->class_levels[LEVEL_SLOT_4] = 1;
            break;
        case CLASS_CLERIC_MAGIC_USER:
            character->class_levels[LEVEL_CLERIC] = 1;
            character->class_levels[LEVEL_MAGIC_USER] = 1;
            break;
        case CLASS_CLERIC_THIEF:
            character->class_levels[LEVEL_CLERIC] = 1;
            character->class_levels[LEVEL_THIEF] = 1;
            break;
        case CLASS_FIGHTER_MAGIC_USER:
            character->class_levels[LEVEL_FIGHTER] = 1;
            character->class_levels[LEVEL_MAGIC_USER] = 1;
            break;
        case CLASS_FIGHTER_THIEF:
            character->class_levels[LEVEL_FIGHTER] = 1;
            character->class_levels[LEVEL_THIEF] = 1;
            break;
        case CLASS_FIGHTER_MAGIC_USER_THIEF:
            character->class_levels[LEVEL_FIGHTER] = 1;
            character->class_levels[LEVEL_MAGIC_USER] = 1;
            character->class_levels[LEVEL_THIEF] = 1;
            break;
        case CLASS_MAGIC_USER_THIEF:
            character->class_levels[LEVEL_MAGIC_USER] = 1;
            character->class_levels[LEVEL_THIEF] = 1;
            break;
        default:
            break;
        }
    }

    if (character->class_levels[LEVEL_THIEF] > 0)
        recompute_thief_skills(character);

    character->ready_mask = 0;
    character->base_attack_rating = 0;
    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        int8_t level = character->class_levels[slot];
        if (level <= 0)
            continue;
        if (class_level_attack_ratings[slot][level] > character->base_attack_rating)
            character->base_attack_rating = class_level_attack_ratings[slot][level];
        character->ready_mask = (uint8_t)(character->ready_mask + class_ready_mask[slot]);
    }
    recompute_saving_throws(character);
}

/* Roll the character's starting age based on race and class. */
static void roll_starting_age(struct character *character)
{
    int8_t cls = character->class_code;
    if (cls <= 7) {
        const struct age_range *range = &race_class_age_ranges[character->race][cls];
        character->age = (uint16_t)(range->base + roll_dice(range->dice_count, range->die_sides, &poolrad_random_seed));
        return;
    }

    int slot = -1;
    if (cls == CLASS_CLERIC_FIGHTER || cls == CLASS_CLERIC_FIGHTER_MAGIC_USER ||
        cls == CLASS_CLERIC_MAGIC_USER || cls == CLASS_CLERIC_THIEF)
        slot = LEVEL_CLERIC;
    else if (cls == CLASS_FIGHTER_MAGIC_USER || cls == CLASS_FIGHTER_MAGIC_USER_THIEF ||
             cls == CLASS_MAGIC_USER_THIEF)
        slot = LEVEL_MAGIC_USER;
    else if (cls == CLASS_FIGHTER_THIEF)
        slot = LEVEL_FIGHTER;
    if (slot < 0)
        return;

    /* Original multiplies dice_count * die_sides instead of rolling for multi-class ages. */
    const struct age_range *range = &race_class_age_ranges[character->race][slot];
    character->age = (uint16_t)(range->base + (uint16_t)range->dice_count * range->die_sides);
}

/* Apply age-band adjustments to one rolled ability score. */
static void apply_age_stat_adjustments(const struct character *character, uint8_t stat, uint8_t *score)
{
    const uint16_t *ages = age_modifier_thresholds[character->race];

    if (stat == STAT_STR) {
        if (*score > 0 && character->age > ages[0]) (*score)++;
        if (*score > 0 && character->age > ages[1]) (*score)--;
        if (*score > 0 && character->age > ages[2]) *score = (uint8_t)(*score - 2);
        if (*score > 0 && character->age > ages[3]) (*score)--;
    } else if (stat == STAT_INT) {
        if (character->age > ages[1]) (*score)++;
        if (character->age > ages[3]) (*score)++;
    } else if (stat == STAT_WIS) {
        if (character->age <= ages[0]) (*score)--;
        if (character->age > ages[1]) (*score)++;
        if (character->age > ages[2]) (*score)++;
        if (character->age > ages[3]) (*score)++;
    } else if (stat == STAT_DEX) {
        if (character->age > ages[2]) *score = (uint8_t)(*score - 2);
        if (character->age > ages[3]) (*score)--;
    } else if (stat == STAT_CON) {
        if (character->age > ages[1]) (*score)--;
        if (character->age > ages[2]) (*score)--;
        if (character->age > ages[3]) (*score)--;
    }
}

/* Clamp one rolled ability score to race and class bounds, adjusting for age. */
static void adjust_and_clamp_created_stat(struct character *character, uint8_t stat)
{
    uint8_t *score = ability_slot(character, stat);
    apply_age_stat_adjustments(character, stat, score);

    if (stat == STAT_STR) {
        uint8_t min_v = race_gender_str_min[character->race][character->gender];
        uint8_t max_v = race_gender_str_max[character->race][character->gender];
        if (*score < min_v) *score = min_v;
        if (*score > max_v) *score = max_v;
    } else {
        uint8_t min_v = race_stat_min[character->race][stat * 2];
        uint8_t max_v = race_stat_max[character->race][stat * 2];
        if (*score < min_v) *score = min_v;
        if (*score > max_v) *score = max_v;
    }

    uint8_t class_min = class_stat_min[character->class_code][stat];
    if (*score < class_min)
        *score = class_min;

    if (stat == STAT_STR && *score == STRENGTH_EXCEPTIONAL_SCORE && character->class_levels[LEVEL_FIGHTER] > 0) {
        character->abilities.exceptional_strength = (uint8_t)(random_below(100) + 1);
        uint8_t cap = race_gender_exc_max[character->race][character->gender];
        if (character->abilities.exceptional_strength > cap)
            character->abilities.exceptional_strength = cap;
    } else if (stat == STAT_WIS && *score < PALADIN_WISDOM_MIN && party_set_contains((char)character->class_code, msg_create_paladin_classes)) {
        *score = PALADIN_WISDOM_MIN;
    }
}

/* Seed starting spells and roll initial hit points across all active classes. */
static void init_created_hp_and_spells(struct character *character)
{
    uint8_t hp_total = 0;
    uint8_t class_count = 0;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        if (character->class_levels[slot] <= 0)
            continue;
        if (slot == LEVEL_CLERIC) {
            character->spell_capacity[SCHOOL_CLERIC][0] = 1;
            apply_wisdom_bonus_spells(character);
            for (int spell = 1; spell <= NUM_SPELLS; spell++) {
                if (spell_table[spell].school == SCHOOL_CLERIC && spell_table[spell].level == 1)
                    character->known_spells[spell - 1] = 1;
            }
        } else if (slot == LEVEL_MAGIC_USER) {
            character->spell_capacity[SCHOOL_MAGIC_USER][0] = 1;
            character->known_spells[10] = 1;
            character->known_spells[17] = 1;
            character->known_spells[18] = 1;
        }
        hp_total = (uint8_t)(hp_total + roll_dice(creation_hit_die_count[slot], creation_hit_die_sides[slot], &poolrad_random_seed));
        class_count++;
    }

    if (class_count > 0) {
        /* 006C:1Dxx: the first class rolls buy starting gold (+8E).
           HP comes from a separate roll at 006C:4235, not the gold dice. */
        character->money.gold = (uint16_t)(hp_total * 10u / class_count);
        hp_total = roll_level_up_hp(character, UINT8_MAX);
        character->hp_seed = (uint8_t)(hp_total / class_count);
        int8_t con_bonus = (int8_t)constitution_hp_bonus(character);
        int16_t max_hp = (int16_t)((hp_total + con_bonus) / class_count);
        if (max_hp < 1)
            max_hp = 1;
        character->maximum_hp = (uint8_t)max_hp;
        character->current_hp = character->maximum_hp;
    }
}

/* Roll abilities, starting hit points and spells until the player accepts them. */
static void roll_created_stats_loop(struct game_state *game, struct character *character)
{
    struct character *saved = game->party.active;
    game->party.active = character;
    display_active_character_sheet();

    for (;;) {
        character->abilities.exceptional_strength = 0;

        for (uint8_t stat = 0; stat < STAT_COUNT; stat++) {
            uint8_t *score = ability_slot(character, stat);
            *score = 0;
            for (int try_num = 0; try_num < STAT_ROLL_ATTEMPTS; try_num++) {
                uint8_t rolled = roll_dice(3, 6, &poolrad_random_seed);
                if (rolled > *score)
                    *score = rolled;
            }
            adjust_and_clamp_created_stat(character, stat);
            draw_indexed_member_stat_row(stat, 0);
        }

        character->base_attacks[0].count = 2;
        character->base_attacks[0].dice = 1;
        character->base_attacks[0].sides = 2;
        character->use_strength_adjustment = 1;
        character->base_movement_rate = DEFAULT_MOVEMENT;

        init_created_hp_and_spells(character);
        display_active_character_combat_values();
        display_nonzero_active_character_wealth();
        if (prompt_yes_no(game_text(TEXT_CREATE_KEEP_PROMPT), UI_FG, UI_BG, UI_BORDER) == KEY_YES)
            break;
    }

    /* 006C:1E32 redraws the accepted sheet while the new member is active. */
    display_active_character_sheet();
    game->party.active = saved;
}

/* Run the race, gender, class and alignment selection menus; return false if cancelled. */
static bool pick_creation_choices(struct character *character)
{
    static const uint8_t races[] = {1, 2, 3, 4, 5, 7};
    struct menu_node *menu = NULL;
    uint16_t choice = 1;

    allocate_menu_nodes(&menu, 7);
    set_creation_labels(menu, TEXT_CREATE_RACE_TITLE, creation_race_labels,
                        sizeof creation_race_labels / sizeof *creation_race_labels, races, sizeof races);
    if (!run_creation_menu(menu, &choice)) {
        release_menu_nodes(&menu);
        return false;
    }
    character->race = (int8_t)(choice == 6 ? 7 : choice);
    apply_starting_race_effects(character);

    release_menu_nodes(&menu);
    allocate_menu_nodes(&menu, 3);
    set_creation_labels(menu, TEXT_CREATE_GENDER_TITLE, creation_gender_labels,
                        sizeof creation_gender_labels / sizeof *creation_gender_labels, NULL, 2);
    if (!run_creation_menu(menu, &choice)) {
        release_menu_nodes(&menu);
        return false;
    }
    character->gender = (int8_t)(choice - 1);

    release_menu_nodes(&menu);
    uint8_t class_count = race_class_choices[character->race][0];
    allocate_menu_nodes(&menu, (uint16_t)(class_count + 1));
    set_creation_labels(menu, TEXT_CREATE_CLASS_TITLE, creation_class_labels,
                        sizeof creation_class_labels / sizeof *creation_class_labels,
                        race_class_choices[character->race] + 1, class_count);
    if (!run_creation_menu(menu, &choice)) {
        release_menu_nodes(&menu);
        return false;
    }
    character->class_code = (int8_t)race_class_choices[character->race][choice];
    character->highest_class_level = 1;
    apply_starting_class_levels(character);

    release_menu_nodes(&menu);
    uint8_t align_count = class_alignment_choices[character->class_code][0];
    allocate_menu_nodes(&menu, (uint16_t)(align_count + 1));
    set_creation_labels(menu, TEXT_CREATE_ALIGN_TITLE, creation_align_labels,
                        sizeof creation_align_labels / sizeof *creation_align_labels,
                        class_alignment_choices[character->class_code] + 1, align_count);
    if (!run_creation_menu(menu, &choice)) {
        release_menu_nodes(&menu);
        return false;
    }
    character->alignment = (int8_t)class_alignment_choices[character->class_code][choice];
    release_menu_nodes(&menu);
    return true;
}

/* Prompt until a non-empty name is entered for the newly created character. */
static void prompt_created_name(struct character *character)
{
    char entered[NAME_BUF_SIZE] = {0};

    do {
        edit_bottom_row_text(entered, sizeof entered, game_text(TEXT_CREATE_NAME_PROMPT), UI_FG, NAME_MAX_LEN);
        character->name.length = (uint8_t)strlen(entered);
        memcpy(character->name.text, entered, character->name.length);
    } while (character->name.length == 0);
}

/* Run interactive character creation and save the finished character files. */
void create_character(struct game_state *game)
{
    struct character *character = (struct character *)calloc(1, sizeof(*character));
    if (!character)
        return;

    /* Packed icon color pairs (high nibble bright, low nibble base); unnamed in character.h. */
    for (int i = 0; i < ICON_COLOR_SLOT_COUNT; i++)
        character->unknown_h[i + 1] = (uint8_t)(((icon_default_colors[i + 1] + 8) << ICON_NIBBLE_SHIFT) + icon_default_colors[i + 1]);
    character->base_armor_rating = DEFAULT_ARMOR;
    character->base_attack_rating = DEFAULT_ATTACK;
    character->active_in_combat = 1;
    character->portrait = 1;
    character->class_portrait = 1;
    character->combat_shape_flags = 1;
    character->unknown_d = (uint8_t)random_below(256);

    if (!pick_creation_choices(character)) {
        free_character(character);
        return;
    }

    roll_starting_age(character);
    roll_created_stats_loop(game, character);

    prompt_created_name(character);
    struct character *saved = game->party.active;
    game->party.active = character;

    cycle_character_icon(&game->party);
    run_icon_editor(game);
    write_character_files(character, "");
    game->party.active = saved;
    free_character(character);
}

/* Adjust one edited stat down or up and clamp to race, class and exceptional strength rules. */
static void adjust_edited_stat(struct character *character, uint8_t row, int8_t delta)
{
    if (row >= HP_ROW) {
        character->maximum_hp = (uint8_t)(character->maximum_hp + delta);
        uint8_t bound = (delta < 0) ? min_allowed_max_hp(character) : max_allowed_max_hp(character);
        if ((delta < 0 && character->maximum_hp < bound) || (delta > 0 && character->maximum_hp > bound))
            character->maximum_hp = bound;
        character->current_hp = character->maximum_hp;
        return;
    }

    uint8_t *score = ability_slot(character, row);
    if (row == 0 && delta < 0 && character->abilities.exceptional_strength > 0) {
        character->abilities.exceptional_strength--;
        return;
    }
    *score = (uint8_t)(*score + delta);

    if (row == 0 && delta > 0 && *score > STRENGTH_EXCEPTIONAL_SCORE &&
        character->class_levels[LEVEL_FIGHTER] > 0) {
        uint8_t cap = race_gender_exc_max[character->race][character->gender];
        if (character->abilities.exceptional_strength < cap)
            character->abilities.exceptional_strength++;
    }

    uint8_t min_v = (row == 0)
        ? race_gender_str_min[character->race][character->gender]
        : race_stat_min[character->race][row * 2];
    uint8_t max_v = (row == 0)
        ? race_gender_str_max[character->race][character->gender]
        : race_stat_max[character->race][row * 2];
    uint8_t class_min = class_stat_min[character->class_code][row];

    /* Original clamps to min_v even when class_min is higher. */
    if (*score < min_v || *score < class_min)
        *score = min_v;
    if (*score > max_v)
        *score = max_v;

    if (row == STAT_WIS) {
        if (character->spell_capacity[SCHOOL_CLERIC][0] > 0)
            character->spell_capacity[SCHOOL_CLERIC][0] = 1;
        apply_wisdom_bonus_spells(character);
    } else if (row == STAT_CON) {
        uint8_t limit = (delta < 0) ? max_allowed_max_hp(character) : min_allowed_max_hp(character);
        if ((delta < 0 && character->maximum_hp > limit) || (delta > 0 && character->maximum_hp < limit))
            character->maximum_hp = limit;
        character->current_hp = character->maximum_hp;
    }
}

/* Edit the active character's abilities and hit points if they have no experience yet. */
void run_stat_editor(struct game_state *game)
{
    struct character *character = game->party.active;
    if (character->experience > 0) {
        display_timed_message(game_text(TEXT_STAT_EDIT_HAS_XP), ERROR_COLOR);
        return;
    }

    struct abilities orig_abilities = character->abilities;
    uint8_t orig_max_hp = character->maximum_hp;

    display_active_character_sheet();
    uint8_t row = 0;
    dispatch_stat_editor_row_display(HP_ROW, false);
    dispatch_stat_editor_row_display(row, true);

    for (;;) {
        bool extended = false;
        char key = run_party_prompted_menu(game_text(TEXT_STAT_EDIT_TITLE), game_text(TEXT_STAT_EDIT_PROMPT), UI_FG, UI_BG, UI_BORDER, true, false, &extended);

        if (!extended) {
            if (key == 'E' || key == '\0') {
                character->abilities = orig_abilities;
                character->maximum_hp = orig_max_hp;
                character->current_hp = orig_max_hp;
                rebuild_equipment_and_derived_fields(character);
                return;
            }
            continue;
        }

        if (key == 'P' || key == '\r')
            row = (row >= HP_ROW) ? 0 : (uint8_t)(row + 1);
        else if (key == 'H')
            row = (row == 0) ? HP_ROW : (uint8_t)(row - 1);
        else if (key == 'K')
            adjust_edited_stat(character, row, -1);
        else if (key == 'M')
            adjust_edited_stat(character, row, 1);

        rebuild_equipment_and_derived_fields(character);
        display_active_character_combat_values();
        dispatch_stat_editor_row_display(row, true);
    }
}

/* Return whether a character's class level has reached its racial maximum. */
static bool is_class_level_capped(const struct character *character, int slot, int8_t level)
{
    uint8_t strength = character->abilities.strength;

    if (character->race == 1 && slot == LEVEL_FIGHTER)
        return (level == 8 && strength == 17) || (level == 7 && strength < 17);
    if (character->race == 2 && slot == LEVEL_FIGHTER)
        return level == 7 || (level == 6 && strength == 17) || (level == 5 && strength < 17);
    if (character->race == 3 && slot == LEVEL_FIGHTER)
        return level == 6 || (level == 5 && strength < 18);
    if (character->race == 4 && slot == LEVEL_CLERIC)
        return level == 5;
    if (character->race == 4 && slot == LEVEL_FIGHTER)
        return level == 8 || (level == 7 && strength == 17) || (level == 6 && strength < 17);
    if (character->race == 5 && slot == LEVEL_FIGHTER)
        return level == 6 || (level == 5 && strength == 17) || (level == 4 && strength < 17);
    return false;
}

/* Collect active and training-eligible class masks and compute the highest XP cap. */
static uint8_t collect_training_masks(struct character *character, uint8_t *active_mask, int32_t *xp_cap)
{
    uint8_t eligible_mask = 0;

    *active_mask = 0;
    *xp_cap = 0;
    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        int8_t level = character->class_levels[slot];
        if (level <= 0)
            continue;
        *active_mask = (uint8_t)(*active_mask + class_training_mask[slot]);
        if (is_class_level_capped(character, slot, level))
            continue;

        int32_t next_xp = class_xp_threshold((uint8_t)slot, (uint8_t)(level + 1));
        if (next_xp <= 0 || ((int32_t)character->experience < next_xp && free_training_enabled == 0))
            continue;

        eligible_mask = (uint8_t)(eligible_mask + class_training_mask[slot]);
        int32_t next2_xp = class_xp_threshold((uint8_t)slot, (uint8_t)(level + 2));
        if (next2_xp > 0 && (int32_t)character->experience >= next2_xp && next2_xp > *xp_cap)
            *xp_cap = next2_xp - 1;
    }

    return eligible_mask;
}

/* Let a newly leveled magic-user select and mark a new known spell. */
static void teach_new_mage_spell(struct character *character)
{
    int16_t selection = -1;
    bool keep_going = false;
    uint8_t picked = 0;

    do {
        picked = show_spell_list_and_select(4, 4, &selection, &keep_going);
    } while (picked == 0 && keep_going);
    if (picked > 0 && picked <= NUM_SPELLS)
        character->known_spells[picked - 1] = 1;
}

/* Roll level-up hit points and update hp_seed, maximum_hp, and current_hp. */
static void apply_training_hp_gain(struct character *character, uint8_t train_mask, uint8_t class_count)
{
    uint8_t hp_roll = roll_level_up_hp(character, train_mask);
    uint8_t seed_gain = (uint8_t)(hp_roll / class_count);
    if (seed_gain == 0)
        seed_gain = 1;
    character->hp_seed = (uint8_t)(character->hp_seed + seed_gain);

    int16_t con_bonus = (int8_t)constitution_hp_bonus(character);
    int16_t hp_gain = (int16_t)((hp_roll + con_bonus) / class_count);
    if (hp_gain < 1)
        hp_gain = 1;

    uint8_t missing_hp = (uint8_t)(character->maximum_hp - character->current_hp);
    character->maximum_hp = (uint8_t)(character->maximum_hp + hp_gain);
    character->current_hp = (uint8_t)(character->maximum_hp - missing_hp);
}

/* Check eligibility and train all qualifying classes of the active character. */
void train_eligible_classes(struct game_state *game)
{
    struct character *character = game->party.active;

    if (character->condition != CONDITION_UP && free_training_enabled == 0) {
        display_timed_message(game_text(TEXT_TRAIN_CANT_TRAIN), ERROR_COLOR);
        return;
    }
    if (coins_gold_value(&character->money, NULL, false) < TRAINING_COST && free_training_enabled == 0) {
        display_timed_message(game_text(TEXT_TRAIN_NEED_GOLD), ERROR_COLOR);
        return;
    }

    uint8_t active_mask = 0;
    int32_t xp_cap = 0;
    uint8_t eligible_mask = collect_training_masks(character, &active_mask, &xp_cap);
    if (xp_cap > 0)
        character->experience = (uint32_t)xp_cap;

    /* 006C:29AE shares the menu's ECL guild word, not a device byte. */
    const uint16_t guild_training_class_mask = game->encounter.variables.unknown_a[0x550 / 2];
    uint8_t train_mask = free_training_enabled ? eligible_mask : (uint8_t)(eligible_mask & guild_training_class_mask);
    if (free_training_enabled == 0) {
        if ((active_mask & guild_training_class_mask) == 0) {
            display_timed_message(game_text(TEXT_TRAIN_GUILD_NONE), ERROR_COLOR);
            return;
        }
        if (train_mask == 0) {
            display_timed_message(game_text(TEXT_TRAIN_GUILD_NEED), ERROR_COLOR);
            return;
        }
    }

    clear_display_rectangle(1, 1, 38, 22, CLEAR_LAYER_WINDOW);
    print_character_name(character, 4, 4, 0);
    print_text_at((uint8_t)(character->name.length + 4), 4, UI_BG, game_text(TEXT_TRAIN_HEADER));

    if (prompt_yes_no(game_text(TEXT_TRAIN_PROMPT), UI_FG, UI_BG, UI_BORDER) != KEY_YES)
        return;

    show_timed_status_message(game_text(TEXT_TRAIN_IN_PROGRESS));
    if (free_training_enabled == 0)
        debit_money_and_make_change(&character->money, TRAINING_COST);

    uint8_t class_count = 0;
    int8_t prev_mage_level = character->class_levels[LEVEL_MAGIC_USER];
    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        if (character->class_levels[slot] <= 0)
            continue;
        class_count++;
        if ((class_training_mask[slot] & train_mask) == 0)
            continue;
        character->class_levels[slot]++;
        if (character->level_drains > 0) {
            character->drained_hp = (uint8_t)(character->drained_hp - character->drained_hp / character->level_drains);
            character->level_drains--;
        }
    }

    update_character_from_class_tables(character);
    if (character->class_levels[LEVEL_MAGIC_USER] > prev_mage_level)
        teach_new_mage_spell(character);
    apply_training_hp_gain(character, train_mask, class_count);
}

/* Cycle the active character's icon head and body selections until kept. */
void cycle_character_icon(struct party *party)
{
    struct character *character = party->active;
    uint8_t saved_head = character->portrait;
    uint8_t saved_body = character->class_portrait;
    char key;

    do {
        prepare_member_bitmaps_and_draw();
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_ICON_CYCLE_PROMPT), game_text(TEXT_ICON_CYCLE_KEYS), 0, UI_BORDER, UI_BG, false, false, &extended);
        if (!extended) {
            if (key == 'H')
                character->portrait = (character->portrait < ICON_CYCLE_HEAD_MAX) ? (uint8_t)(character->portrait + 1) : 1;
            else if (key == 'B')
                character->class_portrait = (character->class_portrait < ICON_CYCLE_BODY_MAX) ? (uint8_t)(character->class_portrait + 1) : 1;
            else if (key == 'K') {
                saved_head = character->portrait;
                saved_body = character->class_portrait;
            }
        }
    } while (key != 'K');

    character->portrait = saved_head;
    character->class_portrait = saved_body;
    clear_status_row();
}

/* Adjust one icon head/weapon field with wrap, keep, or cancel. */
static bool adjust_icon_part_field(uint8_t *field, uint8_t *saved, uint8_t max_val, char key)
{
    if (key == 'P') {
        *field = (*field > 0) ? (uint8_t)(*field - 1) : max_val;
        return false;
    }
    if (key == 'N') {
        *field = (*field < max_val) ? (uint8_t)(*field + 1) : 0;
        return false;
    }
    if (key == 'K') {
        *saved = *field;
        return true;
    }
    if (key == 'E' || key == '\0') {
        *field = *saved;
        return true;
    }
    return false;
}

/* Draw the static comparison labels inside the icon editor window. */
static void draw_icon_editor_labels(void)
{
    print_text_at(8, 6, UI_BORDER, game_text(TEXT_ICON_ORIGINAL_LABEL));
    print_text_at(3, 10, UI_BORDER, game_text(TEXT_ICON_READY_ACTION_LABEL));
    print_text_at(8, 12, UI_BORDER, game_text(TEXT_ICON_NEW_LABEL));
    print_text_at(3, 16, UI_BORDER, game_text(TEXT_ICON_READY_ACTION_LABEL));
}

/* Map an icon color-part selection hotkey to its index inside unknown_h. */
static uint8_t icon_color_part_for_key(char key, uint8_t current)
{
    switch (key) {
    case 'W': return 6;
    case 'B': return 1;
    case 'H':
    case 'F': return 4;
    case 'S': return 5;
    case 'A': return 2;
    case 'L': return 3;
    default: return current;
    }
}

/* Adjust one packed color nibble (or keep/cancel color edits) in the icon editor. */
static void adjust_icon_color_nibble(struct character *character,
                                     uint8_t saved_colors[ICON_COLOR_SLOT_COUNT],
                                     uint8_t part_index, bool high_nibble, char key,
                                     enum icon_editor_state *state, enum icon_editor_state prev_state)
{
    uint8_t byte = character->unknown_h[part_index];
    uint8_t lo = (uint8_t)(byte & ICON_NIBBLE_MASK);
    uint8_t hi = (uint8_t)((byte >> ICON_NIBBLE_SHIFT) & ICON_NIBBLE_MASK);
    uint8_t *target = high_nibble ? &hi : &lo;

    if (key == 'N') {
        *target = (uint8_t)((*target + 1) & ICON_NIBBLE_MASK);
        character->unknown_h[part_index] = (uint8_t)((hi << ICON_NIBBLE_SHIFT) | lo);
    } else if (key == 'P') {
        *target = (uint8_t)((*target - 1) & ICON_NIBBLE_MASK);
        character->unknown_h[part_index] = (uint8_t)((hi << ICON_NIBBLE_SHIFT) | lo);
    } else if (key == 'K') {
        memcpy(saved_colors, &character->unknown_h[1], ICON_COLOR_SLOT_COUNT);
        *state = prev_state;
    } else if (key == 'E' || key == '\0') {
        memcpy(&character->unknown_h[1], saved_colors, ICON_COLOR_SLOT_COUNT);
        *state = prev_state;
    }
}

/* Drive the icon editor submenu state machine until the user exits the main submenu. */
static void run_icon_editor_loop(struct character *character, uint8_t *saved_head,
                                 uint8_t *saved_weapon, uint8_t *saved_size,
                                 uint8_t saved_colors[ICON_COLOR_SLOT_COUNT])
{
    enum icon_editor_state state = ICON_STATE_MAIN;
    enum icon_editor_state prev_state = ICON_STATE_MAIN;
    char prev_key = ' ';
    uint8_t part_index = 1;
    bool high_nibble = false;

    for (;;) {
        draw_portrait_patch(1, 4);
        bool extended = false;
        char key = run_party_prompted_menu(game_text(TEXT_ICON_EDITOR_PROMPT), icon_editor_menu_options[state], UI_FG, UI_BG, UI_BORDER, false, false, &extended);
        if (extended)
            continue;

        if (state == ICON_STATE_MAIN) {
            prev_state = ICON_STATE_MAIN;
            if (key == 'P') state = ICON_STATE_PART_SELECT;
            else if (key == '1') { state = ICON_STATE_COLOR_SELECT; high_nibble = false; }
            else if (key == '2') { state = ICON_STATE_COLOR_SELECT; high_nibble = true; }
            else if (key == 'S') state = ICON_STATE_SIZE;
            /* 006C:37F6 contains Escape's translated zero and 'E', not CR. */
            else if (party_set_contains(key, msg_icon_exit_set)) {
                copy_picture_pair_planes(character->party_slot, ICON_PREVIEW_SLOT, 1);
                break;
            }
        } else if (state == ICON_STATE_PART_SELECT) {
            prev_state = ICON_STATE_PART_SELECT;
            if (party_set_contains(key, msg_icon_exit_set)) {
                state = ICON_STATE_MAIN;
            } else {
                prev_key = key;
                state = ICON_STATE_ADJUST;
            }
        } else if (state == ICON_STATE_COLOR_SELECT) {
            prev_state = ICON_STATE_COLOR_SELECT;
            part_index = icon_color_part_for_key(key, part_index);
            state = party_set_contains(key, msg_icon_exit_set) ? ICON_STATE_MAIN : ICON_STATE_ADJUST;
        } else if (state == ICON_STATE_SIZE) {
            if (key == 'L') character->unknown_h[0] = ICON_SIZE_LARGE;
            else if (key == 'S') character->unknown_h[0] = ICON_SIZE_SMALL;
            else if (key == 'K') { *saved_size = character->unknown_h[0]; state = ICON_STATE_MAIN; }
            else if (key == 'E' || key == '\0') { character->unknown_h[0] = *saved_size; state = ICON_STATE_MAIN; }
            build_active_character_picture(0);
        } else if (state == ICON_STATE_ADJUST) {
            if (prev_state == ICON_STATE_PART_SELECT) {
                bool done_part = false;
                if (prev_key == 'H')
                    done_part = adjust_icon_part_field(&character->unknown_g[0], saved_head, ICON_HEAD_MAX, key);
                else if (prev_key == 'W')
                    done_part = adjust_icon_part_field(&character->unknown_g[1], saved_weapon, ICON_WEAPON_MAX, key);
                if (prev_key == 'H' || prev_key == 'W')
                    build_active_character_picture(0);
                if (done_part)
                    state = prev_state;
            } else if (prev_state == ICON_STATE_COLOR_SELECT) {
                adjust_icon_color_nibble(character, saved_colors, part_index, high_nibble, key, &state, prev_state);
            }
        }

        copy_picture_pair_planes(character->party_slot, ICON_PREVIEW_SLOT, 1);
    }
}

/* Run the interactive character icon color, weapon, size and palette editor. */
void run_icon_editor(struct game_state *game)
{
    struct character *character = game->party.active;

    draw_frame_with_caption(1, 1, 38, 22, 0, 0, "");
    apply_mode_one_palette_pairs(true);

    for (;;) {
        /* unknown_g/unknown_h store icon head/weapon/size/color bytes (unnamed in character.h). */
        build_active_character_picture(0);
        uint8_t saved_slot = character->party_slot;
        uint8_t saved_head = character->unknown_g[0];
        uint8_t saved_weapon = character->unknown_g[1];
        uint8_t saved_size = character->unknown_h[0];
        uint8_t saved_colors[ICON_COLOR_SLOT_COUNT];
        memcpy(saved_colors, &character->unknown_h[1], sizeof(saved_colors));

        character->party_slot = ICON_PREVIEW_SLOT;
        build_active_character_picture(0);
        character->party_slot = saved_slot;

        copy_picture_pair_planes(character->party_slot, ICON_PREVIEW_SLOT, 1);
        draw_portrait_patch(1, 2);
        draw_icon_editor_labels();

        run_icon_editor_loop(character, &saved_head, &saved_weapon, &saved_size, saved_colors);

        character->unknown_g[0] = saved_head;
        character->unknown_g[1] = saved_weapon;
        character->unknown_h[0] = saved_size;
        memcpy(&character->unknown_h[1], saved_colors, sizeof(saved_colors));
        copy_picture_pair_planes(character->party_slot, ICON_PREVIEW_SLOT, 1);
        copy_picture_pair_planes(ICON_PREVIEW_SLOT, character->party_slot, 0);
        clear_status_row();
        release_picture_pair(ICON_PREVIEW_SLOT);

        if (current_game.unknown_a > 1) {
            load_picture_pair(game_text(TEXT_ICON_TITLE), 11, 0);
            load_picture_pair(game_text(TEXT_ICON_TITLE), 12, 1);
        }

        if (prompt_yes_no(game_text(TEXT_ICON_CONFIRM), UI_FG, UI_BG, UI_BORDER) == KEY_YES)
            break;
    }

    apply_mode_one_palette_pairs(false);
}

/* Return whether a character has any memorized spells or money for the view menu. */
static void scan_view_menu_flags(const struct character *character, bool *has_spells, bool *has_money)
{
    *has_spells = false;
    *has_money = false;

    for (int i = 0; i < MEMORIZED_SPELL_SLOTS; i++) {
        if (character->memorized_spells[i] > 0)
            *has_spells = true;
    }

    if (character->money.copper || character->money.silver || character->money.electrum ||
        character->money.gold || character->money.platinum || character->money.gems ||
        character->money.jewelry) {
        *has_money = true;
    }
}

/* Append text to a bounded menu buffer. */
static void append_view_option(char *menu, size_t cap, const char *option)
{
    size_t used = strlen(menu);
    if (used + 1 >= cap)
        return;
    strncat(menu, option, cap - used - 1);
}

/* Return whether a character may trade coins from the view menu. */
static bool can_trade_coins_in_view(const struct game_state *game, const struct character *character)
{
    if (game->mode == GAME_MODE_COMBAT)
        return false;
    return character->npc_morale < 128 || character->active_in_combat == 0 || character->condition == 1;
}

/* Build the context-sensitive character View menu options buffer. */
static void build_view_menu(const struct game_state *game, const struct character *character,
                            bool has_spells, bool has_money, char menu[MENU_TEXT_CAP])
{
    menu[0] = '\0';
    if (character->inventory)
        append_view_option(menu, MENU_TEXT_CAP, game_text(TEXT_VIEW_MENU_ITEMS));
    if (has_spells)
        append_view_option(menu, MENU_TEXT_CAP, game_text(TEXT_VIEW_MENU_SPELLS));
    if (has_money && can_trade_coins_in_view(game, character))
        append_view_option(menu, MENU_TEXT_CAP, game_text(TEXT_VIEW_MENU_TRADE));
    if (has_money)
        append_view_option(menu, MENU_TEXT_CAP, game_text(TEXT_VIEW_MENU_DROP));
    append_view_option(menu, MENU_TEXT_CAP, game_text(TEXT_VIEW_MENU_EXIT));
}

/* Run the character View menu for items, spells, trading and dropping wealth. */
void dispatch_character_view_menu(struct game_state *game, bool *done)
{
    if (game->mode == GAME_MODE_COMBAT)
        apply_mode_one_palette_pairs(false);

    *done = false;
    trade_target_character = game->party.active;
    viewed_character = game->party.active;
    display_active_character_sheet();

    char key = ' ';
    char menu[MENU_TEXT_CAP];
    /* Exit when the key belongs to the Pascal stop set. */
    while (!party_set_contains(key, msg_view_exit_keys) && !*done) {
        bool has_spells = false;
        bool has_money = false;
        scan_view_menu_flags(viewed_character, &has_spells, &has_money);
        build_view_menu(game, viewed_character, has_spells, has_money, menu);

        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_VIEW_MENU_TITLE), menu, UI_FG, UI_BG, UI_BORDER, false, false, &extended);

        if (key == 'I') {
            run_item_commands_menu(game, done);
        } else if (key == 'S') {
            int16_t slot = -1;
            show_spell_list_and_select(0, 0, &slot, &has_spells);
        } else if (key == 'T') {
            trade_character_coins(game);
        } else if (key == 'D') {
            drop_character_coins(game, current_vm.treasure_totals);
            display_nonzero_active_character_wealth();
        }

        if (!*done && party_set_contains(key, msg_view_redraw_keys))
            display_active_character_sheet();
    }

    if (game->mode == GAME_MODE_COMBAT)
        apply_mode_one_palette_pairs(true);
    redraw_screen_for_game_mode();
}
