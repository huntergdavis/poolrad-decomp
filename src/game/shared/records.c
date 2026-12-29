/* Generated from fields.csv via human-bench-28/model.py. */
#include "../common/runtime.h"
#include <string.h>
static uint32_t take(const uint8_t *b, int n) { uint32_t v = 0; for (int i = n; i--;) v = v << 8 | b[i]; return v; }
static void give(uint8_t *b, int n, uint32_t v) { for (int i = 0; i < n; ++i, v >>= 8) b[i] = (uint8_t)v; }
_Static_assert(_Generic(((struct character *)0)->name.length, uint8_t: 1, default: 0), "character.name.length type");
_Static_assert(sizeof(((struct character *)0)->name.text) / sizeof(((struct character *)0)->name.text[0]) == 15, "character.name.text shape");
_Static_assert(_Generic(((struct character *)0)->name.text[0], uint8_t: 1, default: 0), "character.name.text type");
_Static_assert(_Generic(((struct character *)0)->abilities.strength, uint8_t: 1, default: 0), "character.abilities.strength type");
_Static_assert(_Generic(((struct character *)0)->abilities.intelligence, uint8_t: 1, default: 0), "character.abilities.intelligence type");
_Static_assert(_Generic(((struct character *)0)->abilities.wisdom, uint8_t: 1, default: 0), "character.abilities.wisdom type");
_Static_assert(_Generic(((struct character *)0)->abilities.dexterity, uint8_t: 1, default: 0), "character.abilities.dexterity type");
_Static_assert(_Generic(((struct character *)0)->abilities.constitution, uint8_t: 1, default: 0), "character.abilities.constitution type");
_Static_assert(_Generic(((struct character *)0)->abilities.charisma, uint8_t: 1, default: 0), "character.abilities.charisma type");
_Static_assert(_Generic(((struct character *)0)->abilities.exceptional_strength, uint8_t: 1, default: 0), "character.abilities.exceptional_strength type");
_Static_assert(sizeof(((struct character *)0)->memorized_spells) / sizeof(((struct character *)0)->memorized_spells[0]) == 21, "character.memorized_spells shape");
_Static_assert(_Generic(((struct character *)0)->memorized_spells[0], uint8_t: 1, default: 0), "character.memorized_spells type");
_Static_assert(_Generic(((struct character *)0)->tagged_spell_tier, uint8_t: 1, default: 0), "character.tagged_spell_tier type");
_Static_assert(_Generic(((struct character *)0)->base_attack_rating, uint8_t: 1, default: 0), "character.base_attack_rating type");
_Static_assert(_Generic(((struct character *)0)->race, int8_t: 1, default: 0), "character.race type");
_Static_assert(_Generic(((struct character *)0)->class_code, int8_t: 1, default: 0), "character.class_code type");
_Static_assert(_Generic(((struct character *)0)->age, uint16_t: 1, default: 0), "character.age type");
_Static_assert(_Generic(((struct character *)0)->maximum_hp, uint8_t: 1, default: 0), "character.maximum_hp type");
_Static_assert(sizeof(((struct character *)0)->known_spells) / sizeof(((struct character *)0)->known_spells[0]) == 56, "character.known_spells shape");
_Static_assert(_Generic(((struct character *)0)->known_spells[0], uint8_t: 1, default: 0), "character.known_spells type");
_Static_assert(_Generic(((struct character *)0)->sweep_target_limit, uint8_t: 1, default: 0), "character.sweep_target_limit type");
_Static_assert(_Generic(((struct character *)0)->combat_shape_flags, uint8_t: 1, default: 0), "character.combat_shape_flags type");
_Static_assert(sizeof(((struct character *)0)->saving_throws) / sizeof(((struct character *)0)->saving_throws[0]) == 5, "character.saving_throws shape");
_Static_assert(_Generic(((struct character *)0)->saving_throws[0], uint8_t: 1, default: 0), "character.saving_throws type");
_Static_assert(_Generic(((struct character *)0)->base_movement_rate, uint8_t: 1, default: 0), "character.base_movement_rate type");
_Static_assert(_Generic(((struct character *)0)->highest_class_level, int8_t: 1, default: 0), "character.highest_class_level type");
_Static_assert(_Generic(((struct character *)0)->level_drains, uint8_t: 1, default: 0), "character.level_drains type");
_Static_assert(_Generic(((struct character *)0)->drained_hp, uint8_t: 1, default: 0), "character.drained_hp type");
_Static_assert(_Generic(((struct character *)0)->unknown_a, uint8_t: 1, default: 0), "character.unknown_a type");
_Static_assert(sizeof(((struct character *)0)->thief_skills) / sizeof(((struct character *)0)->thief_skills[0]) == 8, "character.thief_skills shape");
_Static_assert(_Generic(((struct character *)0)->thief_skills[0], uint8_t: 1, default: 0), "character.thief_skills type");
_Static_assert(_Generic(((struct character *)0)->effects, struct effect *: 1, default: 0), "character.effects type");
_Static_assert(_Generic(((struct character *)0)->unknown_b, uint8_t: 1, default: 0), "character.unknown_b type");
_Static_assert(_Generic(((struct character *)0)->npc_morale, uint8_t: 1, default: 0), "character.npc_morale type");
_Static_assert(sizeof(((struct character *)0)->unknown_c) / sizeof(((struct character *)0)->unknown_c[0]) == 3, "character.unknown_c shape");
_Static_assert(_Generic(((struct character *)0)->unknown_c[0], uint8_t: 1, default: 0), "character.unknown_c type");
_Static_assert(_Generic(((struct character *)0)->money.copper, uint16_t: 1, default: 0), "character.money.copper type");
_Static_assert(_Generic(((struct character *)0)->money.silver, uint16_t: 1, default: 0), "character.money.silver type");
_Static_assert(_Generic(((struct character *)0)->money.electrum, uint16_t: 1, default: 0), "character.money.electrum type");
_Static_assert(_Generic(((struct character *)0)->money.gold, uint16_t: 1, default: 0), "character.money.gold type");
_Static_assert(_Generic(((struct character *)0)->money.platinum, uint16_t: 1, default: 0), "character.money.platinum type");
_Static_assert(_Generic(((struct character *)0)->money.gems, uint16_t: 1, default: 0), "character.money.gems type");
_Static_assert(_Generic(((struct character *)0)->money.jewelry, uint16_t: 1, default: 0), "character.money.jewelry type");
_Static_assert(sizeof(((struct character *)0)->class_levels) / sizeof(((struct character *)0)->class_levels[0]) == 8, "character.class_levels shape");
_Static_assert(_Generic(((struct character *)0)->class_levels[0], int8_t: 1, default: 0), "character.class_levels type");
_Static_assert(_Generic(((struct character *)0)->gender, int8_t: 1, default: 0), "character.gender type");
_Static_assert(_Generic(((struct character *)0)->creature_type, uint8_t: 1, default: 0), "character.creature_type type");
_Static_assert(_Generic(((struct character *)0)->alignment, int8_t: 1, default: 0), "character.alignment type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[0].count, uint8_t: 1, default: 0), "character.base_attacks[0].count type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[1].count, uint8_t: 1, default: 0), "character.base_attacks[1].count type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[0].dice, uint8_t: 1, default: 0), "character.base_attacks[0].dice type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[1].dice, uint8_t: 1, default: 0), "character.base_attacks[1].dice type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[0].sides, uint8_t: 1, default: 0), "character.base_attacks[0].sides type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[1].sides, uint8_t: 1, default: 0), "character.base_attacks[1].sides type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[0].modifier, int8_t: 1, default: 0), "character.base_attacks[0].modifier type");
_Static_assert(_Generic(((struct character *)0)->base_attacks[1].modifier, int8_t: 1, default: 0), "character.base_attacks[1].modifier type");
_Static_assert(_Generic(((struct character *)0)->base_armor_rating, uint8_t: 1, default: 0), "character.base_armor_rating type");
_Static_assert(_Generic(((struct character *)0)->use_strength_adjustment, uint8_t: 1, default: 0), "character.use_strength_adjustment type");
_Static_assert(_Generic(((struct character *)0)->unknown_d, uint8_t: 1, default: 0), "character.unknown_d type");
_Static_assert(_Generic(((struct character *)0)->experience, uint32_t: 1, default: 0), "character.experience type");
_Static_assert(_Generic(((struct character *)0)->ready_mask, uint8_t: 1, default: 0), "character.ready_mask type");
_Static_assert(_Generic(((struct character *)0)->hp_seed, uint8_t: 1, default: 0), "character.hp_seed type");
_Static_assert(sizeof(((struct character *)0)->spell_capacity) / sizeof(((struct character *)0)->spell_capacity[0]) == 2, "character.spell_capacity shape");
_Static_assert(sizeof(((struct character *)0)->spell_capacity[0]) / sizeof(((struct character *)0)->spell_capacity[0][0]) == 3, "character.spell_capacity shape");
_Static_assert(_Generic(((struct character *)0)->spell_capacity[0][0], uint8_t: 1, default: 0), "character.spell_capacity type");
_Static_assert(_Generic(((struct character *)0)->unknown_e, uint16_t: 1, default: 0), "character.unknown_e type");
_Static_assert(_Generic(((struct character *)0)->unknown_f, uint8_t: 1, default: 0), "character.unknown_f type");
_Static_assert(_Generic(((struct character *)0)->portrait, uint8_t: 1, default: 0), "character.portrait type");
_Static_assert(_Generic(((struct character *)0)->class_portrait, uint8_t: 1, default: 0), "character.class_portrait type");
_Static_assert(sizeof(((struct character *)0)->unknown_g) / sizeof(((struct character *)0)->unknown_g[0]) == 2, "character.unknown_g shape");
_Static_assert(_Generic(((struct character *)0)->unknown_g[0], uint8_t: 1, default: 0), "character.unknown_g type");
_Static_assert(_Generic(((struct character *)0)->party_slot, uint8_t: 1, default: 0), "character.party_slot type");
_Static_assert(sizeof(((struct character *)0)->unknown_h) / sizeof(((struct character *)0)->unknown_h[0]) == 7, "character.unknown_h shape");
_Static_assert(_Generic(((struct character *)0)->unknown_h[0], uint8_t: 1, default: 0), "character.unknown_h type");
_Static_assert(_Generic(((struct character *)0)->inventory_count, uint8_t: 1, default: 0), "character.inventory_count type");
_Static_assert(_Generic(((struct character *)0)->inventory, struct item *: 1, default: 0), "character.inventory type");
_Static_assert(sizeof(((struct character *)0)->readied) / sizeof(((struct character *)0)->readied[0]) == 13, "character.readied shape");
_Static_assert(_Generic(((struct character *)0)->readied[0], struct item *: 1, default: 0), "character.readied type");
_Static_assert(_Generic(((struct character *)0)->hands_in_use, uint8_t: 1, default: 0), "character.hands_in_use type");
_Static_assert(_Generic(((struct character *)0)->saving_throw_modifier, int8_t: 1, default: 0), "character.saving_throw_modifier type");
_Static_assert(_Generic(((struct character *)0)->encumbrance, uint16_t: 1, default: 0), "character.encumbrance type");
_Static_assert(_Generic(((struct character *)0)->next, struct character *: 1, default: 0), "character.next type");
_Static_assert(_Generic(((struct character *)0)->combat, struct combat_state *: 1, default: 0), "character.combat type");
_Static_assert(_Generic(((struct character *)0)->condition, uint8_t: 1, default: 0), "character.condition type");
_Static_assert(_Generic(((struct character *)0)->active_in_combat, uint8_t: 1, default: 0), "character.active_in_combat type");
_Static_assert(_Generic(((struct character *)0)->combat_side, int8_t: 1, default: 0), "character.combat_side type");
_Static_assert(_Generic(((struct character *)0)->automatic_turn, uint8_t: 1, default: 0), "character.automatic_turn type");
_Static_assert(_Generic(((struct character *)0)->attack_rating, uint8_t: 1, default: 0), "character.attack_rating type");
_Static_assert(_Generic(((struct character *)0)->armor_rating, uint8_t: 1, default: 0), "character.armor_rating type");
_Static_assert(_Generic(((struct character *)0)->alternate_armor_rating, uint8_t: 1, default: 0), "character.alternate_armor_rating type");
_Static_assert(_Generic(((struct character *)0)->attacks[0].count, uint8_t: 1, default: 0), "character.attacks[0].count type");
_Static_assert(_Generic(((struct character *)0)->attacks[1].count, uint8_t: 1, default: 0), "character.attacks[1].count type");
_Static_assert(_Generic(((struct character *)0)->attacks[0].dice, uint8_t: 1, default: 0), "character.attacks[0].dice type");
_Static_assert(_Generic(((struct character *)0)->attacks[1].dice, uint8_t: 1, default: 0), "character.attacks[1].dice type");
_Static_assert(_Generic(((struct character *)0)->attacks[0].sides, uint8_t: 1, default: 0), "character.attacks[0].sides type");
_Static_assert(_Generic(((struct character *)0)->attacks[1].sides, uint8_t: 1, default: 0), "character.attacks[1].sides type");
_Static_assert(_Generic(((struct character *)0)->attacks[0].modifier, int8_t: 1, default: 0), "character.attacks[0].modifier type");
_Static_assert(_Generic(((struct character *)0)->attacks[1].modifier, int8_t: 1, default: 0), "character.attacks[1].modifier type");
_Static_assert(_Generic(((struct character *)0)->current_hp, uint8_t: 1, default: 0), "character.current_hp type");
_Static_assert(_Generic(((struct character *)0)->movement_rate, uint8_t: 1, default: 0), "character.movement_rate type");

/* Far links are not host addresses. Attach live inventory and effects via sidecars. */
bool decode_character_record(const uint8_t *b, size_t size, struct character *out)
{
    if (!b || !out || size < 285) return false;
    struct character detached = {0};
    struct character *o = &detached;

    o->name.length = (uint8_t)take(b + 0, 1);
    for (int i0 = 0; i0 < 15; ++i0) o->name.text[i0] = (uint8_t)take(b + 1 + 1 * i0, 1);
    o->abilities.strength = (uint8_t)take(b + 16, 1);
    o->abilities.intelligence = (uint8_t)take(b + 17, 1);
    o->abilities.wisdom = (uint8_t)take(b + 18, 1);
    o->abilities.dexterity = (uint8_t)take(b + 19, 1);
    o->abilities.constitution = (uint8_t)take(b + 20, 1);
    o->abilities.charisma = (uint8_t)take(b + 21, 1);
    o->abilities.exceptional_strength = (uint8_t)take(b + 22, 1);
    for (int i0 = 0; i0 < 21; ++i0) o->memorized_spells[i0] = (uint8_t)take(b + 23 + 1 * i0, 1);
    o->tagged_spell_tier = (uint8_t)take(b + 44, 1);
    o->base_attack_rating = (uint8_t)take(b + 45, 1);
    o->race = (take(b + 46, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 46, 1)) - 1) : (int8_t)take(b + 46, 1);
    o->class_code = (take(b + 47, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 47, 1)) - 1) : (int8_t)take(b + 47, 1);
    o->age = (uint16_t)take(b + 48, 2);
    o->maximum_hp = (uint8_t)take(b + 50, 1);
    for (int i0 = 0; i0 < 56; ++i0) o->known_spells[i0] = (uint8_t)take(b + 51 + 1 * i0, 1);
    o->sweep_target_limit = (uint8_t)take(b + 107, 1);
    o->combat_shape_flags = (uint8_t)take(b + 108, 1);
    for (int i0 = 0; i0 < 5; ++i0) o->saving_throws[i0] = (uint8_t)take(b + 109 + 1 * i0, 1);
    o->base_movement_rate = (uint8_t)take(b + 114, 1);
    o->highest_class_level = (take(b + 115, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 115, 1)) - 1) : (int8_t)take(b + 115, 1);
    o->level_drains = (uint8_t)take(b + 116, 1);
    o->drained_hp = (uint8_t)take(b + 117, 1);
    o->unknown_a = (uint8_t)take(b + 118, 1);
    for (int i0 = 0; i0 < 8; ++i0) o->thief_skills[i0] = (uint8_t)take(b + 119 + 1 * i0, 1);
    o->unknown_b = (uint8_t)take(b + 131, 1);
    o->npc_morale = (uint8_t)take(b + 132, 1);
    for (int i0 = 0; i0 < 3; ++i0) o->unknown_c[i0] = (uint8_t)take(b + 133 + 1 * i0, 1);
    o->money.copper = (uint16_t)take(b + 136, 2);
    o->money.silver = (uint16_t)take(b + 138, 2);
    o->money.electrum = (uint16_t)take(b + 140, 2);
    o->money.gold = (uint16_t)take(b + 142, 2);
    o->money.platinum = (uint16_t)take(b + 144, 2);
    o->money.gems = (uint16_t)take(b + 146, 2);
    o->money.jewelry = (uint16_t)take(b + 148, 2);
    for (int i0 = 0; i0 < 8; ++i0) o->class_levels[i0] = (take(b + 150 + 1 * i0, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 150 + 1 * i0, 1)) - 1) : (int8_t)take(b + 150 + 1 * i0, 1);
    o->gender = (take(b + 158, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 158, 1)) - 1) : (int8_t)take(b + 158, 1);
    o->creature_type = (uint8_t)take(b + 159, 1);
    o->alignment = (take(b + 160, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 160, 1)) - 1) : (int8_t)take(b + 160, 1);
    o->base_attacks[0].count = (uint8_t)take(b + 161, 1);
    o->base_attacks[1].count = (uint8_t)take(b + 162, 1);
    o->base_attacks[0].dice = (uint8_t)take(b + 163, 1);
    o->base_attacks[1].dice = (uint8_t)take(b + 164, 1);
    o->base_attacks[0].sides = (uint8_t)take(b + 165, 1);
    o->base_attacks[1].sides = (uint8_t)take(b + 166, 1);
    o->base_attacks[0].modifier = (take(b + 167, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 167, 1)) - 1) : (int8_t)take(b + 167, 1);
    o->base_attacks[1].modifier = (take(b + 168, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 168, 1)) - 1) : (int8_t)take(b + 168, 1);
    o->base_armor_rating = (uint8_t)take(b + 169, 1);
    o->use_strength_adjustment = (uint8_t)take(b + 170, 1);
    o->unknown_d = (uint8_t)take(b + 171, 1);
    o->experience = (uint32_t)take(b + 172, 4);
    o->ready_mask = (uint8_t)take(b + 176, 1);
    o->hp_seed = (uint8_t)take(b + 177, 1);
    for (int i0 = 0; i0 < 2; ++i0) for (int i1 = 0; i1 < 3; ++i1) o->spell_capacity[i0][i1] = (uint8_t)take(b + 178 + 1 * (i0 * 3 + i1), 1);
    o->unknown_e = (uint16_t)take(b + 184, 2);
    o->unknown_f = (uint8_t)take(b + 186, 1);
    o->portrait = (uint8_t)take(b + 187, 1);
    o->class_portrait = (uint8_t)take(b + 188, 1);
    for (int i0 = 0; i0 < 2; ++i0) o->unknown_g[i0] = (uint8_t)take(b + 189 + 1 * i0, 1);
    o->party_slot = (uint8_t)take(b + 191, 1);
    for (int i0 = 0; i0 < 7; ++i0) o->unknown_h[i0] = (uint8_t)take(b + 192 + 1 * i0, 1);
    o->inventory_count = (uint8_t)take(b + 199, 1);
    o->hands_in_use = (uint8_t)take(b + 256, 1);
    o->saving_throw_modifier = (take(b + 257, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 257, 1)) - 1) : (int8_t)take(b + 257, 1);
    o->encumbrance = (uint16_t)take(b + 258, 2);
    o->condition = (uint8_t)take(b + 268, 1);
    o->active_in_combat = (uint8_t)take(b + 269, 1);
    o->combat_side = (take(b + 270, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 270, 1)) - 1) : (int8_t)take(b + 270, 1);
    o->automatic_turn = (uint8_t)take(b + 271, 1);
    o->attack_rating = (uint8_t)take(b + 272, 1);
    o->armor_rating = (uint8_t)take(b + 273, 1);
    o->alternate_armor_rating = (uint8_t)take(b + 274, 1);
    o->attacks[0].count = (uint8_t)take(b + 275, 1);
    o->attacks[1].count = (uint8_t)take(b + 276, 1);
    o->attacks[0].dice = (uint8_t)take(b + 277, 1);
    o->attacks[1].dice = (uint8_t)take(b + 278, 1);
    o->attacks[0].sides = (uint8_t)take(b + 279, 1);
    o->attacks[1].sides = (uint8_t)take(b + 280, 1);
    o->attacks[0].modifier = (take(b + 281, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 281, 1)) - 1) : (int8_t)take(b + 281, 1);
    o->attacks[1].modifier = (take(b + 282, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 282, 1)) - 1) : (int8_t)take(b + 282, 1);
    o->current_hp = (uint8_t)take(b + 283, 1);
    o->movement_rate = (uint8_t)take(b + 284, 1);
    *out = detached;
    return true;
}

bool encode_character_record(const struct character *o, uint8_t *b, size_t size)
{
    if (!o || !b || size < 285) return false;
    memset(b, 0, 285);

    give(b + 0, 1, (uint32_t)o->name.length);
    for (int i0 = 0; i0 < 15; ++i0) give(b + 1 + 1 * i0, 1, (uint32_t)o->name.text[i0]);
    give(b + 16, 1, (uint32_t)o->abilities.strength);
    give(b + 17, 1, (uint32_t)o->abilities.intelligence);
    give(b + 18, 1, (uint32_t)o->abilities.wisdom);
    give(b + 19, 1, (uint32_t)o->abilities.dexterity);
    give(b + 20, 1, (uint32_t)o->abilities.constitution);
    give(b + 21, 1, (uint32_t)o->abilities.charisma);
    give(b + 22, 1, (uint32_t)o->abilities.exceptional_strength);
    for (int i0 = 0; i0 < 21; ++i0) give(b + 23 + 1 * i0, 1, (uint32_t)o->memorized_spells[i0]);
    give(b + 44, 1, (uint32_t)o->tagged_spell_tier);
    give(b + 45, 1, (uint32_t)o->base_attack_rating);
    give(b + 46, 1, (uint32_t)o->race);
    give(b + 47, 1, (uint32_t)o->class_code);
    give(b + 48, 2, (uint32_t)o->age);
    give(b + 50, 1, (uint32_t)o->maximum_hp);
    for (int i0 = 0; i0 < 56; ++i0) give(b + 51 + 1 * i0, 1, (uint32_t)o->known_spells[i0]);
    give(b + 107, 1, (uint32_t)o->sweep_target_limit);
    give(b + 108, 1, (uint32_t)o->combat_shape_flags);
    for (int i0 = 0; i0 < 5; ++i0) give(b + 109 + 1 * i0, 1, (uint32_t)o->saving_throws[i0]);
    give(b + 114, 1, (uint32_t)o->base_movement_rate);
    give(b + 115, 1, (uint32_t)o->highest_class_level);
    give(b + 116, 1, (uint32_t)o->level_drains);
    give(b + 117, 1, (uint32_t)o->drained_hp);
    give(b + 118, 1, (uint32_t)o->unknown_a);
    for (int i0 = 0; i0 < 8; ++i0) give(b + 119 + 1 * i0, 1, (uint32_t)o->thief_skills[i0]);
    give(b + 131, 1, (uint32_t)o->unknown_b);
    give(b + 132, 1, (uint32_t)o->npc_morale);
    for (int i0 = 0; i0 < 3; ++i0) give(b + 133 + 1 * i0, 1, (uint32_t)o->unknown_c[i0]);
    give(b + 136, 2, (uint32_t)o->money.copper);
    give(b + 138, 2, (uint32_t)o->money.silver);
    give(b + 140, 2, (uint32_t)o->money.electrum);
    give(b + 142, 2, (uint32_t)o->money.gold);
    give(b + 144, 2, (uint32_t)o->money.platinum);
    give(b + 146, 2, (uint32_t)o->money.gems);
    give(b + 148, 2, (uint32_t)o->money.jewelry);
    for (int i0 = 0; i0 < 8; ++i0) give(b + 150 + 1 * i0, 1, (uint32_t)o->class_levels[i0]);
    give(b + 158, 1, (uint32_t)o->gender);
    give(b + 159, 1, (uint32_t)o->creature_type);
    give(b + 160, 1, (uint32_t)o->alignment);
    give(b + 161, 1, (uint32_t)o->base_attacks[0].count);
    give(b + 162, 1, (uint32_t)o->base_attacks[1].count);
    give(b + 163, 1, (uint32_t)o->base_attacks[0].dice);
    give(b + 164, 1, (uint32_t)o->base_attacks[1].dice);
    give(b + 165, 1, (uint32_t)o->base_attacks[0].sides);
    give(b + 166, 1, (uint32_t)o->base_attacks[1].sides);
    give(b + 167, 1, (uint32_t)o->base_attacks[0].modifier);
    give(b + 168, 1, (uint32_t)o->base_attacks[1].modifier);
    give(b + 169, 1, (uint32_t)o->base_armor_rating);
    give(b + 170, 1, (uint32_t)o->use_strength_adjustment);
    give(b + 171, 1, (uint32_t)o->unknown_d);
    give(b + 172, 4, (uint32_t)o->experience);
    give(b + 176, 1, (uint32_t)o->ready_mask);
    give(b + 177, 1, (uint32_t)o->hp_seed);
    for (int i0 = 0; i0 < 2; ++i0) for (int i1 = 0; i1 < 3; ++i1) give(b + 178 + 1 * (i0 * 3 + i1), 1, (uint32_t)o->spell_capacity[i0][i1]);
    give(b + 184, 2, (uint32_t)o->unknown_e);
    give(b + 186, 1, (uint32_t)o->unknown_f);
    give(b + 187, 1, (uint32_t)o->portrait);
    give(b + 188, 1, (uint32_t)o->class_portrait);
    for (int i0 = 0; i0 < 2; ++i0) give(b + 189 + 1 * i0, 1, (uint32_t)o->unknown_g[i0]);
    give(b + 191, 1, (uint32_t)o->party_slot);
    for (int i0 = 0; i0 < 7; ++i0) give(b + 192 + 1 * i0, 1, (uint32_t)o->unknown_h[i0]);
    give(b + 199, 1, (uint32_t)o->inventory_count);
    give(b + 256, 1, (uint32_t)o->hands_in_use);
    give(b + 257, 1, (uint32_t)o->saving_throw_modifier);
    give(b + 258, 2, (uint32_t)o->encumbrance);
    give(b + 268, 1, (uint32_t)o->condition);
    give(b + 269, 1, (uint32_t)o->active_in_combat);
    give(b + 270, 1, (uint32_t)o->combat_side);
    give(b + 271, 1, (uint32_t)o->automatic_turn);
    give(b + 272, 1, (uint32_t)o->attack_rating);
    give(b + 273, 1, (uint32_t)o->armor_rating);
    give(b + 274, 1, (uint32_t)o->alternate_armor_rating);
    give(b + 275, 1, (uint32_t)o->attacks[0].count);
    give(b + 276, 1, (uint32_t)o->attacks[1].count);
    give(b + 277, 1, (uint32_t)o->attacks[0].dice);
    give(b + 278, 1, (uint32_t)o->attacks[1].dice);
    give(b + 279, 1, (uint32_t)o->attacks[0].sides);
    give(b + 280, 1, (uint32_t)o->attacks[1].sides);
    give(b + 281, 1, (uint32_t)o->attacks[0].modifier);
    give(b + 282, 1, (uint32_t)o->attacks[1].modifier);
    give(b + 283, 1, (uint32_t)o->current_hp);
    give(b + 284, 1, (uint32_t)o->movement_rate);
    return true;
}

void file_read_character(struct binary_file *file, struct character *out, uint16_t *bytes_read)
{
    uint8_t record[285];
    *bytes_read = 0;
    if (file_block_read(file, record, sizeof record, bytes_read))
        decode_character_record(record, *bytes_read, out);
}

void file_write_character(struct binary_file *file, const struct character *in)
{
    uint8_t record[285];
    if (encode_character_record(in, record, sizeof record))
        file_block_write(file, record, sizeof record);
}
_Static_assert(_Generic(((struct item *)0)->display_text.length, uint8_t: 1, default: 0), "item.display_text.length type");
_Static_assert(sizeof(((struct item *)0)->display_text.text) / sizeof(((struct item *)0)->display_text.text[0]) == 40, "item.display_text.text shape");
_Static_assert(_Generic(((struct item *)0)->display_text.text[0], uint8_t: 1, default: 0), "item.display_text.text type");
_Static_assert(_Generic(((struct item *)0)->unknown_a, uint8_t: 1, default: 0), "item.unknown_a type");
_Static_assert(_Generic(((struct item *)0)->next, struct item *: 1, default: 0), "item.next type");
_Static_assert(_Generic(((struct item *)0)->type, uint8_t: 1, default: 0), "item.type type");
_Static_assert(sizeof(((struct item *)0)->name_parts) / sizeof(((struct item *)0)->name_parts[0]) == 3, "item.name_parts shape");
_Static_assert(_Generic(((struct item *)0)->name_parts[0], uint8_t: 1, default: 0), "item.name_parts type");
_Static_assert(_Generic(((struct item *)0)->modifier, int8_t: 1, default: 0), "item.modifier type");
_Static_assert(_Generic(((struct item *)0)->saving_throw_modifier, int8_t: 1, default: 0), "item.saving_throw_modifier type");
_Static_assert(_Generic(((struct item *)0)->readied, uint8_t: 1, default: 0), "item.readied type");
_Static_assert(_Generic(((struct item *)0)->name_suppression_mask, uint8_t: 1, default: 0), "item.name_suppression_mask type");
_Static_assert(_Generic(((struct item *)0)->curse_marker, uint8_t: 1, default: 0), "item.curse_marker type");
_Static_assert(_Generic(((struct item *)0)->unit_encumbrance, uint16_t: 1, default: 0), "item.unit_encumbrance type");
_Static_assert(_Generic(((struct item *)0)->stack_count, uint8_t: 1, default: 0), "item.stack_count type");
_Static_assert(_Generic(((struct item *)0)->base_value, uint16_t: 1, default: 0), "item.base_value type");
_Static_assert(sizeof(((struct item *)0)->effects) / sizeof(((struct item *)0)->effects[0]) == 3, "item.effects shape");
_Static_assert(_Generic(((struct item *)0)->effects[0], uint8_t: 1, default: 0), "item.effects type");

/* Far links are not host addresses. Attach live inventory and effects via sidecars. */
bool decode_item_record(const uint8_t *b, size_t size, struct item *out)
{
    if (!b || !out || size < 63) return false;
    struct item detached = {0};
    struct item *o = &detached;

    o->display_text.length = (uint8_t)take(b + 0, 1);
    for (int i0 = 0; i0 < 40; ++i0) o->display_text.text[i0] = (uint8_t)take(b + 1 + 1 * i0, 1);
    o->unknown_a = (uint8_t)take(b + 41, 1);
    o->type = (uint8_t)take(b + 46, 1);
    for (int i0 = 0; i0 < 3; ++i0) o->name_parts[i0] = (uint8_t)take(b + 47 + 1 * i0, 1);
    o->modifier = (take(b + 50, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 50, 1)) - 1) : (int8_t)take(b + 50, 1);
    o->saving_throw_modifier = (take(b + 51, 1) >> 7) ? (int8_t)(-(int64_t)(uint8_t)(~(uint8_t)take(b + 51, 1)) - 1) : (int8_t)take(b + 51, 1);
    o->readied = (uint8_t)take(b + 52, 1);
    o->name_suppression_mask = (uint8_t)take(b + 53, 1);
    o->curse_marker = (uint8_t)take(b + 54, 1);
    o->unit_encumbrance = (uint16_t)take(b + 55, 2);
    o->stack_count = (uint8_t)take(b + 57, 1);
    o->base_value = (uint16_t)take(b + 58, 2);
    for (int i0 = 0; i0 < 3; ++i0) o->effects[i0] = (uint8_t)take(b + 60 + 1 * i0, 1);
    *out = detached;
    return true;
}

bool encode_item_record(const struct item *o, uint8_t *b, size_t size)
{
    if (!o || !b || size < 63) return false;
    memset(b, 0, 63);

    give(b + 0, 1, (uint32_t)o->display_text.length);
    for (int i0 = 0; i0 < 40; ++i0) give(b + 1 + 1 * i0, 1, (uint32_t)o->display_text.text[i0]);
    give(b + 41, 1, (uint32_t)o->unknown_a);
    give(b + 46, 1, (uint32_t)o->type);
    for (int i0 = 0; i0 < 3; ++i0) give(b + 47 + 1 * i0, 1, (uint32_t)o->name_parts[i0]);
    give(b + 50, 1, (uint32_t)o->modifier);
    give(b + 51, 1, (uint32_t)o->saving_throw_modifier);
    give(b + 52, 1, (uint32_t)o->readied);
    give(b + 53, 1, (uint32_t)o->name_suppression_mask);
    give(b + 54, 1, (uint32_t)o->curse_marker);
    give(b + 55, 2, (uint32_t)o->unit_encumbrance);
    give(b + 57, 1, (uint32_t)o->stack_count);
    give(b + 58, 2, (uint32_t)o->base_value);
    for (int i0 = 0; i0 < 3; ++i0) give(b + 60 + 1 * i0, 1, (uint32_t)o->effects[i0]);
    return true;
}

void file_read_item(struct binary_file *file, struct item *out, uint16_t *bytes_read)
{
    uint8_t record[63];
    *bytes_read = 0;
    if (file_block_read(file, record, sizeof record, bytes_read))
        decode_item_record(record, *bytes_read, out);
}

void file_write_item(struct binary_file *file, const struct item *in)
{
    uint8_t record[63];
    if (encode_item_record(in, record, sizeof record))
        file_block_write(file, record, sizeof record);
}
_Static_assert(_Generic(((struct effect *)0)->number, uint8_t: 1, default: 0), "effect.number type");
_Static_assert(_Generic(((struct effect *)0)->time_left, uint16_t: 1, default: 0), "effect.time_left type");
_Static_assert(_Generic(((struct effect *)0)->parameter, uint8_t: 1, default: 0), "effect.parameter type");
_Static_assert(_Generic(((struct effect *)0)->trigger_on_removal, uint8_t: 1, default: 0), "effect.trigger_on_removal type");
_Static_assert(_Generic(((struct effect *)0)->next, struct effect *: 1, default: 0), "effect.next type");

/* Far links are not host addresses. Attach live inventory and effects via sidecars. */
bool decode_effect_record(const uint8_t *b, size_t size, struct effect *out)
{
    if (!b || !out || size < 9) return false;
    struct effect detached = {0};
    struct effect *o = &detached;

    o->number = (uint8_t)take(b + 0, 1);
    o->time_left = (uint16_t)take(b + 1, 2);
    o->parameter = (uint8_t)take(b + 3, 1);
    o->trigger_on_removal = (uint8_t)take(b + 4, 1);
    *out = detached;
    return true;
}

bool encode_effect_record(const struct effect *o, uint8_t *b, size_t size)
{
    if (!o || !b || size < 9) return false;
    memset(b, 0, 9);

    give(b + 0, 1, (uint32_t)o->number);
    give(b + 1, 2, (uint32_t)o->time_left);
    give(b + 3, 1, (uint32_t)o->parameter);
    give(b + 4, 1, (uint32_t)o->trigger_on_removal);
    return true;
}

void file_read_effect(struct binary_file *file, struct effect *out, uint16_t *bytes_read)
{
    uint8_t record[9];
    *bytes_read = 0;
    if (file_block_read(file, record, sizeof record, bytes_read))
        decode_effect_record(record, *bytes_read, out);
}

void file_write_effect(struct binary_file *file, const struct effect *in)
{
    uint8_t record[9];
    if (encode_effect_record(in, record, sizeof record))
        file_block_write(file, record, sizeof record);
}
