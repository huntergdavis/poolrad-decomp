#include "../common/runtime.h"


#include <stddef.h>
#include <string.h>

enum {
    AREA_INDEX_SPELL_BLOCKED = 229,
    AREA_INDEX_PICTURE_MODE = 230,
    AREA_INDEX_PARTY_X = 240,
    AREA_INDEX_PARTY_Y = 241,
    AREA_INDEX_MAP_NUMBER = 242,
    AREA_INDEX_UNKNOWN_D = 252,
    AREA_INDEX_UNKNOWN_E = 253,
    AREA_INDEX_UNKNOWN_F = 255,
    AREA_INDEX_UNKNOWN_G = 256,
    AREA_INDEX_UNKNOWN_H = 288,
    AREA_PORTRAIT_A = 253,
    AREA_PORTRAIT_B = 254,

    VARS_INDEX_APPROACH_LIMIT = 704,
    VARS_INDEX_APPROACH_REMAINING = 705,
    VARS_INDEX_UNKNOWN_B = 706,
    VARS_INDEX_UNKNOWN_C = 722,
    VARS_INDEX_UNKNOWN_D = 724,
    VARS_INDEX_PICTURE_SLOT = 737,
    VARS_INDEX_UNKNOWN_E = 738,
    VARS_INDEX_SCRIPT_FILE = 786,
    VARS_INDEX_UNKNOWN_F = 787,
    VARS_INDEX_PARTY_SIZE = 830,
    VARS_INDEX_UNKNOWN_G = 831,
    VARS_INDEX_UNKNOWN_H = 889,
    VARS_INDEX_UNKNOWN_I = 899,

    KEY_REFRESH_PARTY_ZERO = 0,
    KEY_CONSTITUTION = 24,
    KEY_RAW_BYTE_FIRST = 32,
    KEY_RAW_BYTE_LAST = 112,
    KEY_RAW_BYTE_BASE = 31,
    KEY_SAVE_SLOT_ONE = 155,
    KEY_MAX_CLASS_LEVEL = 160,
    KEY_THIEF_SKILL_FIRST = 165,
    KEY_THIEF_SKILL_LAST = 172,
    KEY_NPC_MORALE = 184,
    KEY_COPPER = 187,
    KEY_SILVER = 189,
    KEY_ELECTRUM = 191,
    KEY_GOLD = 193,
    KEY_PLATINUM = 195,
    KEY_ALIGNMENT = 216,
    KEY_UNKNOWN_E = 247,
    KEY_UNKNOWN_F = 249,
    KEY_ACTIVE_IN_COMBAT = 256,
    KEY_COMBAT_SIDE_AUTO = 268,
    KEY_UNASSIGNED_269 = 269,
    KEY_MOVEMENT_RATE = 283,
    KEY_PARTY_INDEX_A = 689,
    KEY_PARTY_INDEX_B = 692,
    KEY_MAPPED_CLASS = 719,
    KEY_RESOURCE_FILE = 786,
    KEY_WALL_SET_1 = 802,
    KEY_WALL_SET_2 = 804,
    KEY_WALL_SET_3 = 806,
    KEY_PARTY_SIZE = 830,

    HIGH_KEY_PARTY_X = 227,
    HIGH_KEY_PARTY_Y = 228,
    HIGH_KEY_PARTY_FACING = 229,
    HIGH_KEY_WALL_TINT_A = 241,
    HIGH_KEY_WALL_TINT_B = 247,

    LOW_KEY_SPECIAL_B = 184,
    LOW_KEY_SPECIAL_C = 185,
    LOW_KEY_SPECIAL_A = 990,
    LOW_KEY_READ_B1 = 177,
    LOW_KEY_READ_FB = 251,
    LOW_KEY_READ_FC = 252,
    LOW_KEY_PARTY_FACING = 829,

    HIGH_LOAD_PARTY_X = 0,
    HIGH_LOAD_PARTY_Y = 1,
    HIGH_LOAD_PARTY_FACING = 2,
    HIGH_LOAD_FACING_WALL = 3,
    HIGH_LOAD_CELL = 4,

    CHAR_FIELD_MEMORIZED_FIRST = 23,
    CHAR_FIELD_MEMORIZED_END = 44,
    CHAR_FIELD_TAGGED_SPELL_TIER = 44,
    CHAR_FIELD_BASE_ATTACK_RATING = 45,
    CHAR_FIELD_RACE = 46,
    CHAR_FIELD_CLASS_CODE = 47,
    CHAR_FIELD_AGE_LOW = 48,
    CHAR_FIELD_AGE_HIGH = 49,
    CHAR_FIELD_MAX_HP = 50,
    CHAR_FIELD_KNOWN_FIRST = 51,
    CHAR_FIELD_KNOWN_END = 107,

    MORALE_ADJUST_THRESHOLD = 178,
    MORALE_ADJUST_DELTA = 50,
    ACTIVE_INACTIVE_CODE = 128,
    ACTIVE_PETRIFY_CODE = 135,
    SIDE_AUTO_CODE = 128,
    SIDE_ENEMY_AUTO_CODE = 129,
    WALL_SET_ENABLE_BIT = 128,
    WALL_SET_ID_MASK = 0x7F,
    BYTE_MASK = 0xFF,
    AGE_LOW_BYTE_MASK = 0x00FF,
    AGE_HIGH_BYTE_MASK = 0xFF00,
    BYTE_BITS = 8,
    CARDINAL_DIRECTIONS = 4,
    FACING_STEP_SCALE = 2,
    SIX_BIT_GROUP_LAST_PHASE = 4,
    SIX_BIT_FIRST_SHIFT = 2,
    SIX_BIT_PHASE_2_PREV_SHIFT = 6,
    SIX_BIT_PHASE_3_SHIFT = 4,
    SIX_BIT_MASK = 0x3F,
    SIX_BIT_CONTROL_MAX = 31,
    SIX_BIT_ASCII_OFFSET = 64,
    PARTY_NAME_CAPACITY = 15
};

/* Classify a virtual ECL address into one of the four memory windows or special range. */
enum ecl_address_class ecl_address_class(uint16_t address)
{
    if (address >= ECL_AREA_BASE && address < ECL_AREA_BASE + ECL_AREA_WORDS)
        return ECL_CLASS_AREA;
    if (address >= ECL_VARS_BASE && address < ECL_VARS_BASE + ECL_VARS_WORDS)
        return ECL_CLASS_VARS;
    if (address >= ECL_SCRATCH_BASE && address < ECL_SCRATCH_BASE + ECL_SCRATCH_WORDS)
        return ECL_CLASS_SCRATCH;
    if (address >= ECL_SCRIPT_BASE && address < ECL_SCRIPT_BASE + ECL_SCRIPT_SIZE)
        return ECL_CLASS_SCRIPT;
    return ECL_CLASS_SPECIAL;
}

/* Remap one six-bit packed ECL text code to its ASCII character. */
char ecl_remap_six_bit_char(uint8_t code)
{
    if (code <= SIX_BIT_CONTROL_MAX)
        return (char)(code + SIX_BIT_ASCII_OFFSET);
    return (char)code;
}

/* Return the zero-based position of member in the party list, or 0 if not found. */
uint8_t ecl_party_member_index(const struct party *party, const struct character *member)
{
    uint8_t index = 0;
    for (const struct character *cur = party->members; cur; cur = cur->next) {
        if (cur == member)
            return index;
        index++;
    }
    return 0;
}

/* Map a character's class code to the numeric scale exposed by the ECL load hook. */
static bool map_class_code_for_ecl(uint8_t class_code, uint16_t *out)
{
    static const struct {
        uint8_t first;
        uint8_t last;
        uint16_t value;
    } table[] = {
        { 3, 3, 0 },
        { 4, 4, 5 },
        { 5, 5, 10 },
        { 6, 6, 15 },
        { 7, 7, 20 },
        { 8, 12, 25 },
        { 13, 13, 30 },
        { 14, 14, 35 },
        { 15, 15, 40 },
        { 16, 16, 50 },
        { 17, 17, 55 },
        { 18, 25, 60 }
    };

    for (size_t i = 0; i < sizeof table / sizeof table[0]; ++i) {
        if (class_code >= table[i].first && class_code <= table[i].last) {
            *out = table[i].value;
            return true;
        }
    }
    return false;
}

/* Write a single byte into the named character field selected by ECL scan index (callers pass 24..104). */
static void write_character_field_byte(struct character *member, uint8_t field_index, uint8_t value)
{
    if (field_index >= CHAR_FIELD_MEMORIZED_FIRST && field_index < CHAR_FIELD_MEMORIZED_END) {
        member->memorized_spells[field_index - CHAR_FIELD_MEMORIZED_FIRST] = value;
    } else if (field_index == CHAR_FIELD_TAGGED_SPELL_TIER) {
        member->tagged_spell_tier = value;
    } else if (field_index == CHAR_FIELD_BASE_ATTACK_RATING) {
        member->base_attack_rating = value;
    } else if (field_index == CHAR_FIELD_RACE) {
        member->race = (int8_t)value;
    } else if (field_index == CHAR_FIELD_CLASS_CODE) {
        member->class_code = (int8_t)value;
    } else if (field_index == CHAR_FIELD_AGE_LOW) {
        member->age = (uint16_t)((member->age & (unsigned)AGE_HIGH_BYTE_MASK) | value);
    } else if (field_index == CHAR_FIELD_AGE_HIGH) {
        member->age = (uint16_t)((member->age & (unsigned)AGE_LOW_BYTE_MASK) | ((uint16_t)value << BYTE_BITS));
    } else if (field_index == CHAR_FIELD_MAX_HP) {
        member->maximum_hp = value;
    } else if (field_index >= CHAR_FIELD_KNOWN_FIRST && field_index < CHAR_FIELD_KNOWN_END) {
        member->known_spells[field_index - CHAR_FIELD_KNOWN_FIRST] = value;
    }
}

/* Resolve special active-character, party, and resource reads inside the encounter variable window. */
uint16_t resolve_ecl_class1_load_hook(struct ecl_vm *vm, uint16_t address, bool *found)
{
    struct character *active = vm->game->party.active;
    uint16_t key = (uint16_t)(address - ECL_VARS_BASE);
    uint16_t mapped = 0;

    *found = true;

    if (key >= KEY_THIEF_SKILL_FIRST && key <= KEY_THIEF_SKILL_LAST)
        return active->thief_skills[key - KEY_THIEF_SKILL_FIRST];

    switch (key) {
    case KEY_CONSTITUTION:
        return active->abilities.constitution;
    case KEY_SAVE_SLOT_ONE:
        return active->saving_throws[1];
    case KEY_MAX_CLASS_LEVEL:
        return (uint16_t)(int16_t)active->highest_class_level;
    case KEY_NPC_MORALE:
        return active->npc_morale;
    case KEY_COPPER:
        return active->money.copper;
    case KEY_SILVER:
        return active->money.silver;
    case KEY_ELECTRUM:
        return active->money.electrum;
    case KEY_GOLD:
        return active->money.gold;
    case KEY_PLATINUM:
        return active->money.platinum;
    case KEY_ALIGNMENT:
        return (uint16_t)(int16_t)active->alignment;
    case KEY_UNKNOWN_E:
        return active->unknown_e;
    case KEY_UNKNOWN_F:
        return active->unknown_f;
    case KEY_ACTIVE_IN_COMBAT:
        return (active->active_in_combat == 0) ? ACTIVE_INACTIVE_CODE : 1;
    case KEY_COMBAT_SIDE_AUTO:
        if (active->combat_side == 0 && active->automatic_turn != 0)
            return SIDE_AUTO_CODE;
        if (active->combat_side == 1)
            return SIDE_ENEMY_AUTO_CODE;
        return 0;
    case KEY_UNASSIGNED_269:
        /* The original sets found=true without assigning a result value. */
        return 0;
    case KEY_MOVEMENT_RATE:
        return active->movement_rate;
    case KEY_PARTY_INDEX_A:
    case KEY_PARTY_INDEX_B:
        return ecl_party_member_index(&vm->game->party, active);
    case KEY_MAPPED_CLASS:
        if (map_class_code_for_ecl((uint8_t)active->class_code, &mapped))
            return mapped;
        return 0;
    case KEY_RESOURCE_FILE:
        return vm->game->resource_file;
    case KEY_PARTY_SIZE:
        return vm->game->party.size;
    default:
        *found = false;
        return 0;
    }
}

/* Apply side effects for special writes inside the encounter variable window. */
void apply_ecl_class1_special_store_hook(struct ecl_vm *vm, uint16_t address, uint16_t value)
{
    struct character *active = vm->game->party.active;
    uint16_t key = (uint16_t)(address - ECL_VARS_BASE);

    if (key >= KEY_RAW_BYTE_FIRST && key <= KEY_RAW_BYTE_LAST) {
        write_character_field_byte(active, (uint8_t)(CHAR_FIELD_MEMORIZED_FIRST + (key - KEY_RAW_BYTE_BASE)), (uint8_t)value);
        return;
    }

    switch (key) {
    case KEY_REFRESH_PARTY_ZERO:
        if (value == 0)
            vm->refresh_party_zero = 1;
        break;
    case KEY_NPC_MORALE:
        if (value > MORALE_ADJUST_THRESHOLD)
            value = (uint16_t)(value - MORALE_ADJUST_DELTA);
        active->npc_morale = (uint8_t)value;
        break;
    case KEY_COPPER:
        active->money.copper = value;
        break;
    case KEY_SILVER:
        active->money.silver = value;
        break;
    case KEY_ELECTRUM:
        active->money.electrum = value;
        break;
    case KEY_GOLD:
        active->money.gold = value;
        break;
    case KEY_PLATINUM:
        active->money.platinum = value;
        break;
    case KEY_UNKNOWN_E:
        active->unknown_e = value;
        break;
    case KEY_UNKNOWN_F:
        active->unknown_f = (uint8_t)value;
        break;
    case KEY_ACTIVE_IN_COMBAT:
        if (value >= ACTIVE_INACTIVE_CODE) {
            active->active_in_combat = 0;
            if (value == ACTIVE_PETRIFY_CODE)
                active->condition = CONDITION_PETRIFIED;
        }
        if (value == 0)
            vm->refresh_char_zero = 1;
        break;
    case KEY_COMBAT_SIDE_AUTO:
        if (value == 0) {
            active->combat_side = 0;
            active->automatic_turn = 0;
        } else if (value == SIDE_AUTO_CODE) {
            active->combat_side = 0;
            active->automatic_turn = 1;
        } else if (value == SIDE_ENEMY_AUTO_CODE) {
            active->combat_side = 1;
            active->automatic_turn = 1;
        }
        break;
    case KEY_RESOURCE_FILE:
        save_and_set_resource_file((uint8_t)value);
        break;
    case KEY_WALL_SET_1:
        if (value > WALL_SET_ENABLE_BIT)
            load_wall_set((uint8_t)(value & WALL_SET_ID_MASK), 1);
        break;
    case KEY_WALL_SET_2:
        if (value > WALL_SET_ENABLE_BIT)
            load_wall_set((uint8_t)(value & WALL_SET_ID_MASK), 2);
        break;
    case KEY_WALL_SET_3:
        if (value > WALL_SET_ENABLE_BIT)
            load_wall_set((uint8_t)(value & WALL_SET_ID_MASK), 3);
        break;
    default:
        break;
    }
}

/* Handle writes to pseudo-variable addresses outside the four ECL memory windows. */
static void store_special_ecl_value(struct ecl_vm *vm, uint16_t address, uint16_t value)
{
    if (address < ECL_HIGH_STORE_BASE) {
        if (address == LOW_KEY_SPECIAL_A)
            vm->special_word_a = value;
        else if (address == LOW_KEY_SPECIAL_B)
            vm->special_word_b = value;
        else if (address == LOW_KEY_SPECIAL_C)
            vm->special_word_c = value;
        return;
    }

    uint16_t key = (uint16_t)(address - ECL_HIGH_STORE_BASE);
    if (key == HIGH_KEY_PARTY_X) {
        vm->game->party.x = (int8_t)value;
        vm->dirty_position = 1;
    } else if (key == HIGH_KEY_PARTY_Y) {
        vm->game->party.y = (int8_t)value;
        vm->dirty_position = 1;
    } else if (key == HIGH_KEY_PARTY_FACING) {
        /* Wrap the cardinal direction into 0..3 and double it for eighth-turn storage. */
        vm->game->party.facing = (uint8_t)((value % (unsigned)CARDINAL_DIRECTIONS) * (unsigned)FACING_STEP_SCALE);
        vm->dirty_position = 1;
    } else if (key == HIGH_KEY_WALL_TINT_A) {
        vm->wall_tint_a = (uint8_t)value;
        vm->dirty_tint = 1;
    } else if (key == HIGH_KEY_WALL_TINT_B) {
        vm->wall_tint_b = (uint8_t)value;
        vm->dirty_tint = 1;
    }
}

/* Store a 16-bit value into the memory window or special target selected by the address class. */
void store_classified_ecl_value(struct ecl_vm *vm, uint16_t address, uint16_t value)
{
    struct game_state *game = vm->game;
    uint16_t *slot = NULL;

    switch (ecl_address_class(address)) {
    case ECL_CLASS_AREA: {
        uint16_t index = (uint16_t)(address - ECL_AREA_BASE);
        slot = ecl_area_word_slot(&game->encounter.area, index);
        if (slot)
            *slot = value;
        if (index == AREA_PORTRAIT_A || index == AREA_PORTRAIT_B)
            vm->dirty_portrait = 1;
        break;
    }
    case ECL_CLASS_VARS: {
        uint16_t index = (uint16_t)(address - ECL_VARS_BASE);
        slot = ecl_vars_word_slot(game, index);
        if (slot)
            *slot = value;
        apply_ecl_class1_special_store_hook(vm, address, value);
        break;
    }
    case ECL_CLASS_SCRATCH: {
        uint16_t index = (uint16_t)(address - ECL_SCRATCH_BASE);
        if (index < ECL_SCRATCH_WORDS)
            game->encounter.unknown_a[index] = value;
        break;
    }
    case ECL_CLASS_SCRIPT: {
        uint16_t index = (uint16_t)(address - ECL_SCRIPT_BASE);
        if (index < ECL_SCRIPT_SIZE)
            game->encounter.script[index] = (uint8_t)value;
        break;
    }
    case ECL_CLASS_SPECIAL:
        store_special_ecl_value(vm, address, value);
        break;
    }
}

/* Read pseudo-variable addresses outside the four ECL memory windows. */
static uint16_t load_special_ecl_word(const struct ecl_vm *vm, uint16_t address)
{
    const struct party *party = &vm->game->party;

    if (address < ECL_HIGH_LOAD_BASE) {
        if (address == LOW_KEY_READ_B1)
            return vm->read_only_word_b1;
        if (address == LOW_KEY_READ_FB)
            return vm->read_only_word_fb;
        if (address == LOW_KEY_READ_FC)
            return vm->read_only_word_fc;
        if (address == LOW_KEY_PARTY_FACING)
            return party->facing;
        return 0;
    }

    switch ((uint16_t)(address - ECL_HIGH_LOAD_BASE)) {
    case HIGH_LOAD_PARTY_X:
        return (uint16_t)(int16_t)party->x;
    case HIGH_LOAD_PARTY_Y:
        return (uint16_t)(int16_t)party->y;
    case HIGH_LOAD_PARTY_FACING:
        return (uint16_t)(party->facing >> 1);
    case HIGH_LOAD_FACING_WALL:
        return party->facing_wall;
    case HIGH_LOAD_CELL:
        return party->cell;
    default:
        return 0;
    }
}

/* Load a 16-bit value from the memory window or special source selected by the address class. */
uint16_t load_ecl_word_by_address_class(struct ecl_vm *vm, uint16_t address)
{
    struct game_state *game = vm->game;
    uint16_t *slot = NULL;

    switch (ecl_address_class(address)) {
    case ECL_CLASS_AREA:
        slot = ecl_area_word_slot(&game->encounter.area, (uint16_t)(address - ECL_AREA_BASE));
        return slot ? *slot : 0;
    case ECL_CLASS_VARS: {
        bool handled = false;
        uint16_t hooked = resolve_ecl_class1_load_hook(vm, address, &handled);
        if (handled)
            return hooked;
        slot = ecl_vars_word_slot(game, (uint16_t)(address - ECL_VARS_BASE));
        return slot ? *slot : 0;
    }
    case ECL_CLASS_SCRATCH: {
        uint16_t index = (uint16_t)(address - ECL_SCRATCH_BASE);
        return (index < ECL_SCRATCH_WORDS) ? game->encounter.unknown_a[index] : 0;
    }
    case ECL_CLASS_SCRIPT: {
        uint16_t index = (uint16_t)(address - ECL_SCRIPT_BASE);
        return (index < ECL_SCRIPT_SIZE) ? game->encounter.script[index] : 0;
    }
    case ECL_CLASS_SPECIAL:
        return load_special_ecl_word(vm, address);
    }
    return 0;
}

/* Write a NUL-terminated C string into a word window, one character per word with a zero terminator. */
static void store_string_in_word_window(struct ecl_vm *vm, enum ecl_address_class kind,
                                        uint16_t start_index, const char *text, size_t length)
{
    struct game_state *game = vm->game;
    uint16_t limit = (kind == ECL_CLASS_SCRATCH) ? ECL_SCRATCH_WORDS : ECL_AREA_WORDS;

    for (size_t i = 0; i <= length; ++i) {
        uint16_t index = (uint16_t)(start_index + i);
        if (index >= limit)
            break;
        uint16_t word = (i < length) ? (uint8_t)text[i] : 0;

        if (kind == ECL_CLASS_AREA) {
            uint16_t *slot = ecl_area_word_slot(&game->encounter.area, index);
            if (slot)
                *slot = word;
        } else if (kind == ECL_CLASS_VARS) {
            uint16_t *slot = ecl_vars_word_slot(game, index);
            if (slot)
                *slot = word;
        } else {
            game->encounter.unknown_a[index] = word;
        }
    }
}

/* Store a string into the memory window selected by the address class (or the active member name). */
void store_ecl_string_by_address_class(struct ecl_vm *vm, uint16_t address, const char *text)
{
    size_t length = strlen(text);
    if (length > ECL_STRING_CAPACITY)
        length = ECL_STRING_CAPACITY;

    enum ecl_address_class kind = ecl_address_class(address);
    if (kind == ECL_CLASS_AREA) {
        store_string_in_word_window(vm, kind, (uint16_t)(address - ECL_AREA_BASE), text, length);
    } else if (kind == ECL_CLASS_VARS) {
        if (address == ECL_VARS_BASE) {
            struct character *active = vm->game->party.active;
            size_t copy_len = (length > PARTY_NAME_CAPACITY) ? PARTY_NAME_CAPACITY : length;
            active->name.length = (uint8_t)copy_len;
            memcpy(active->name.text, text, copy_len);
        } else {
            store_string_in_word_window(vm, kind, (uint16_t)(address - ECL_VARS_BASE), text, length);
        }
    } else if (kind == ECL_CLASS_SCRATCH) {
        store_string_in_word_window(vm, kind, (uint16_t)(address - ECL_SCRATCH_BASE), text, length);
    } else if (kind == ECL_CLASS_SCRIPT) {
        uint16_t start = (uint16_t)(address - ECL_SCRIPT_BASE);
        for (size_t i = 0; i <= length && (size_t)start + i < ECL_SCRIPT_SIZE; ++i)
            vm->game->encounter.script[start + i] = (i < length) ? (uint8_t)text[i] : 0;
    }
}

/* Append one remapped six-bit code to a VM string slot when nonzero and within capacity. */
static void append_unpacked_code(struct ecl_vm *vm, uint8_t buffer_index, uint8_t code, size_t *length)
{
    if (code == 0 || *length >= ECL_STRING_CAPACITY)
        return;
    vm->strings[buffer_index][*length] = ecl_remap_six_bit_char(code);
    (*length)++;
    vm->strings[buffer_index][*length] = '\0';
}

/* Unpack packed_count bytes of six-bit ECL text from the script stream into a string slot. */
void ecl_unpack_text(struct ecl_vm *vm, uint8_t packed_count, uint8_t buffer_index)
{
    if (buffer_index >= ECL_MAX_STRING_SLOTS)
        return;

    struct encounter *encounter = &vm->game->encounter;
    size_t length = 0;
    uint8_t current = 0;
    uint8_t previous = 0;
    uint8_t phase = 1;
    vm->strings[buffer_index][0] = '\0';

    for (uint8_t consumed = 0; consumed < packed_count;) {
        uint8_t code = 0;
        if (phase < SIX_BIT_GROUP_LAST_PHASE) {
            encounter->next_instruction++;
            previous = current;
            current = ecl_script_byte_at(encounter, encounter->next_instruction);
            consumed++;
        }

        if (phase == 1) {
            code = (uint8_t)(current >> SIX_BIT_FIRST_SHIFT);
        } else if (phase == 2) {
            uint8_t joined = (uint8_t)(((previous << SIX_BIT_PHASE_2_PREV_SHIFT) + (current >> SIX_BIT_FIRST_SHIFT)) & BYTE_MASK);
            code = (uint8_t)(joined >> SIX_BIT_FIRST_SHIFT);
        } else if (phase == 3) {
            uint8_t joined = (uint8_t)(((previous << SIX_BIT_PHASE_3_SHIFT) + (current >> SIX_BIT_PHASE_3_SHIFT)) & BYTE_MASK);
            code = (uint8_t)(joined >> SIX_BIT_FIRST_SHIFT);
        } else {
            code = (uint8_t)(current & SIX_BIT_MASK);
        }

        phase = (phase < SIX_BIT_GROUP_LAST_PHASE) ? (uint8_t)(phase + 1) : 1;
        append_unpacked_code(vm, buffer_index, code, &length);
    }

    /* A complete three-byte group leaves a fourth six-bit code in the last byte. */
    if (phase == SIX_BIT_GROUP_LAST_PHASE)
        append_unpacked_code(vm, buffer_index, (uint8_t)(current & SIX_BIT_MASK), &length);
}

/* Load a zero-terminated string from an ECL memory window (or active member name) into a string slot. */
void ecl_load_string_by_address(struct ecl_vm *vm, uint16_t address, uint8_t buffer_index)
{
    if (buffer_index >= ECL_MAX_STRING_SLOTS)
        return;

    struct game_state *game = vm->game;
    char *out = vm->strings[buffer_index];
    size_t length = 0;
    out[0] = '\0';

    enum ecl_address_class kind = ecl_address_class(address);
    if (kind == ECL_CLASS_SPECIAL)
        return;

    if (kind == ECL_CLASS_VARS && address == ECL_VARS_BASE) {
        const struct short_text *name = &game->party.active->name;
        size_t copy_len = name->length;
        if (copy_len > PARTY_NAME_CAPACITY)
            copy_len = PARTY_NAME_CAPACITY;
        memcpy(out, name->text, copy_len);
        out[copy_len] = '\0';
        return;
    }

    uint16_t start = 0;
    uint16_t limit = 0;
    if (kind == ECL_CLASS_AREA) {
        start = (uint16_t)(address - ECL_AREA_BASE);
        limit = ECL_AREA_WORDS;
    } else if (kind == ECL_CLASS_VARS) {
        start = (uint16_t)(address - ECL_VARS_BASE);
        limit = ECL_VARS_WORDS;
    } else if (kind == ECL_CLASS_SCRATCH) {
        start = (uint16_t)(address - ECL_SCRATCH_BASE);
        limit = ECL_SCRATCH_WORDS;
    } else {
        start = (uint16_t)(address - ECL_SCRIPT_BASE);
        limit = ECL_SCRIPT_SIZE;
    }

    for (uint16_t offset = 0; (uint32_t)start + offset < limit; ++offset) {
        uint16_t index = (uint16_t)(start + offset);
        uint16_t word = 0;
        if (kind == ECL_CLASS_AREA) {
            uint16_t *slot = ecl_area_word_slot(&game->encounter.area, index);
            word = slot ? *slot : 0;
        } else if (kind == ECL_CLASS_VARS) {
            uint16_t *slot = ecl_vars_word_slot(game, index);
            word = slot ? *slot : 0;
        } else if (kind == ECL_CLASS_SCRATCH) {
            word = game->encounter.unknown_a[index];
        } else {
            word = game->encounter.script[index];
        }

        if (word == 0)
            break;
        if (length < ECL_STRING_CAPACITY) {
            out[length++] = (char)(word & BYTE_MASK);
            out[length] = '\0';
        }
    }
}
