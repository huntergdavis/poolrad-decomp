#include "internal.h"

static bool charm(PeHost *h)
{
    PeRef member, next;
    uint8_t budget, kind, level, count, spell;
    if (!ref(h, PE_CURRENT, PE_MEMBER, false, &member) ||
        !read_byte(h, PE_LEVEL, member, 0, &budget) || !set(h, PE_BUDGET, budget) ||
        !set(h, PE_TARGET_COUNT, 0) || !ref(h, PE_HEAD, PE_MEMBER, true, &member) ||
        !write_ref(h, PE_CURSOR, member)) return false;
    for (;;) {
        if (!ref(h, PE_CURSOR, PE_MEMBER, true, &member)) return false;
        if (!member.token) break;
        if (!advance(h) || !read_byte(h, PE_TYPE, member, 0, &kind)) return false;
        if (kind == 14) {
            if (!get(h, PE_BUDGET, &budget) || !read_byte(h, PE_LEVEL, member, 0, &level)) return false;
            if (budget >= level) {
                if (!set(h, PE_BUDGET, budget - level) || !get(h, PE_TARGET_COUNT, &count) ||
                    !set(h, PE_TARGET_COUNT, count + 1) || !get(h, PE_TARGET_COUNT, &count) ||
                    !ref(h, PE_CURSOR, PE_MEMBER, true, &member) || !put_target(h, count, member))
                    return false;
            }
        }
        if (!ref(h, PE_CURSOR, PE_MEMBER, false, &member) ||
            !read_ref(h, PE_NEXT, member, 0, PE_MEMBER, true, &next) || !write_ref(h, PE_CURSOR, next))
            return false;
    }
    return get(h, PE_SPELL, &spell) && pe_notice(h, PE_CHARM, spell, 0, 0, 0, 0);
}

static bool curse_notice(PeHost *h, PeLabel label)
{
    PeRef target;
    return ref(h, PE_TARGET, PE_MEMBER, true, &target) &&
           effect(h, PE_CURSE_TEXT, (PeRequest){.label=label, .object=target, .key=scalar(1)}) &&
           effect(h, PE_CURSE_SHOW, (PeRequest){.label=label});
}

static bool remove_curse(PeHost *h)
{
    PeRef target, item, next;
    uint8_t found, marked;
    if (!ref(h, PE_TARGET, PE_MEMBER, true, &target) ||
        !service_byte(h, PE_HAS_KEY, (PeRequest){.object=target, .key=scalar(36)}, &found)) return false;
    if (found) return curse_notice(h, PE_CURSE);
    if (!set(h, PE_FOUND, 0) || !ref(h, PE_TARGET, PE_MEMBER, false, &target) ||
        !read_ref(h, PE_ITEM_HEAD, target, 0, PE_ITEM, true, &item) ||
        !write_ref(h, PE_ITEM_CURSOR, item)) return false;
    for (;;) {
        if (!ref(h, PE_ITEM_CURSOR, PE_ITEM, true, &item) || !get(h, PE_FOUND, &found)) return false;
        if (!item.token || found) break;
        if (!advance(h) || !read_byte(h, PE_CURSED, item, 0, &marked)) return false;
        if (marked && (!set(h, PE_FOUND, 1) || !write_byte(h, PE_CURSED, item, 0, 0))) return false;
        /* Advance even after a hit; the cleared field can alias the link. */
        if (!ref(h, PE_ITEM_CURSOR, PE_ITEM, false, &item) ||
            !read_ref(h, PE_ITEM_NEXT, item, 0, PE_ITEM, true, &next) ||
            !write_ref(h, PE_ITEM_CURSOR, next)) return false;
    }
    return !found || curse_notice(h, PE_ITEM_CURSE);
}

static bool slow_poison(PeHost *h)
{
    PeRef target;
    uint8_t busy, found, level, spell;
    if (!ref(h, PE_TARGET, PE_MEMBER, true, &target) || !write_ref(h, PE_POISON_TARGET, target) ||
        !ref(h, PE_POISON_TARGET, PE_MEMBER, false, &target) ||
        !read_byte(h, PE_BUSY, target, 0, &busy)) return false;
    if (busy == 1) return write_ref(h, PE_TARGET, (PeRef){0, PE_MEMBER});
    if (!service_byte(h, PE_EFFECT_QUERY, (PeRequest){.object=target, .key=scalar(55)}, &found))
        return false;
    if (!found) return true;
    if (!ref(h, PE_POISON_TARGET, PE_MEMBER, false, &target) ||
        !read_byte(h, PE_LEVEL, target, 0, &level) ||
        (!level && !write_byte(h, PE_LEVEL, target, 0, 1)) || !get(h, PE_SPELL, &spell))
        return false;
    return effect(h, PE_SLOW_TEXT, (PeRequest){.key=scalar(spell), .first=scalar(255),
                  .second=scalar(1), .third=scalar(0), .fourth=scalar(0)}) &&
           effect(h, PE_SLOW_SHOW, (PeRequest){0}) &&
           ref(h, PE_POISON_TARGET, PE_MEMBER, true, &target) &&
           effect(h, PE_HEAL_EFFECT, (PeRequest){.object=target, .key=scalar(78), .first=scalar(1)}) &&
           ref(h, PE_POISON_TARGET, PE_MEMBER, true, &target) &&
           effect(h, PE_APPLY_POISON, (PeRequest){.object=target, .key=scalar(15),
                  .first=scalar(10), .second=scalar(255), .third=scalar(1)});
}

static bool next_timer(PeHost *h, PeService service)
{
    PeRef node;
    uint8_t value;
    return ref(h, PE_CURSOR, PE_MEMBER, true, &node) &&
           service_byte(h, service, (PeRequest){.object=node}, &value) &&
           set(h, PE_VALUE, value);
}

static bool expire(PeHost *h)
{
    uint8_t value, index;
    if (!set(h, PE_TIMER_FLAG, 1) || !next_timer(h, PE_ADVANCE_TIME) || !get(h, PE_VALUE, &value))
        return false;
    if (!value && !next_timer(h, PE_ADVANCE_OTHER)) return false;
    return get(h, PE_VALUE, &value) && get(h, PE_INDEX, &index) &&
           write_byte(h, PE_DELAY, global(), index, (uint8_t)(3 * value));
}

static bool countdown(PeHost *h)
{
    PeRef counter, node, next;
    uint8_t count, remaining, index;
    if (!ref(h, PE_COUNTER, PE_FLAG, false, &counter) ||
        !read_byte(h, PE_COUNTER_VALUE, counter, 0, &count) ||
        !write_byte(h, PE_COUNTER_VALUE, counter, 0, count + 1) ||
        !ref(h, PE_COUNTER, PE_FLAG, false, &counter) ||
        !read_byte(h, PE_COUNTER_VALUE, counter, 0, &count)) return false;
    if (count < 12) return true;
    if (!write_byte(h, PE_COUNTER_VALUE, counter, 0, 0) || !set(h, PE_INDEX, 1) ||
        !ref(h, PE_HEAD, PE_MEMBER, true, &node) || !write_ref(h, PE_CURSOR, node)) return false;
    for (;;) {
        if (!ref(h, PE_CURSOR, PE_MEMBER, true, &node)) return false;
        if (!node.token) return true;
        if (!advance(h) || !read_byte(h, PE_TICK, node, 0, &remaining)) return false;
        if (remaining && remaining < 128) {
            if (!write_byte(h, PE_TICK, node, 0, remaining - 1) ||
                !ref(h, PE_CURSOR, PE_MEMBER, false, &node) ||
                !read_byte(h, PE_TICK, node, 0, &remaining)) return false;
            if (!remaining && !expire(h)) return false;
        }
        if (!ref(h, PE_CURSOR, PE_MEMBER, false, &node) ||
            !read_ref(h, PE_NEXT, node, 0, PE_MEMBER, true, &next) ||
            !write_ref(h, PE_CURSOR, next) || !get(h, PE_INDEX, &index) || !set(h, PE_INDEX, index+1))
            return false;
    }
}

static int signed_byte(uint8_t x) { return x < 128 ? x : (int)x - 256; }

static bool add_choice(PeHost *h, uint8_t mode, uint8_t index)
{
    uint8_t value, group, subgroup;
    PeRef member;
    PeService add;
    if (!ref(h, PE_CURRENT, PE_MEMBER, false, &member)) return false;
    if (mode == 0 || mode == 5) {
        if (!read_byte(h, PE_PREPARED, member, index, &value)) return false;
        if (!value || (value >= 128) != (mode == 5)) return true;
        add = mode == 0 ? PE_ADD_PREPARED : PE_ADD_EXPENDED;
    } else {
        if (mode == 4) {
            if (!read_byte(h, PE_GROUP, global(), index, &group) ||
                !read_byte(h, PE_SUBGROUP, global(), index, &subgroup)) return false;
            int offset = 3 * signed_byte(group) + signed_byte(subgroup);
            if (!read_byte(h, PE_PERMISSION, member, (uint16_t)(512 + offset), &value)) return false;
            if (!value) return true;
        }
        if (!read_byte(h, PE_KNOWN, member, index, &value)) return false;
        if ((value != 0) != (mode == 1)) return true;
        value = index;
        add = mode == 1 ? PE_ADD_KNOWN : PE_ADD_AVAILABLE;
    }
    return effect(h, add, (PeRequest){.key=scalar(value)});
}

static bool scan(PeHost *h, uint8_t mode, uint8_t first, uint8_t last)
{
    if (!set(h, PE_INDEX, first)) return false;
    for (;;) {
        uint8_t index;
        if (!advance(h) || !get(h, PE_INDEX, &index)) return false;
        if (mode == 255) {
            if (!write_byte(h, PE_CHOICE_BYTES, global(), index, 0)) return false;
        } else if (!add_choice(h, mode, index)) return false;
        if (!get(h, PE_INDEX, &index)) return false;
        if (index == last) return true;
        if (!set(h, PE_INDEX, index + 1)) return false;
    }
}

static bool choices(PeHost *h, PeScalar *result)
{
    PeRef list;
    uint8_t mode;
    if (!set(h, PE_RESULT, 0) || !write_ref(h, PE_CHOICE_HEAD, (PeRef){0, PE_LIST}) ||
        !scan(h, 255, 0, 20) || !get(h, PE_CHOICE_MODE, &mode)) return false;
    switch (mode) {
    case 0: case 5: if (!scan(h, mode, 0, 20)) return false; break;
    case 1: case 4: if (!scan(h, mode, 1, mode == 1 ? 55 : 56)) return false; break;
    case 2: if (!effect(h, PE_INVENTORY, (PeRequest){.key=scalar(0)})) return false; break;
    case 3: case 6:
        if (!effect(h, PE_SPELLS, (PeRequest){.key=scalar(mode == 6)})) return false;
        break;
    }
    return ref(h, PE_CHOICE_HEAD, PE_LIST, true, &list) &&
           (!list.token || set(h, PE_RESULT, 1)) && result_byte(h, result);
}

/* Ordinals in the spell handler family, not addresses. The adapter owns
 * relocation per destination, including repeated references to a handler. */
static bool install(PeHost *h)
{
    static const uint8_t actions[] = {
        2, 3, 4, 5, 6, 7, 7, 8, 9, 10, 6, 11,
        12, 13, 14, 7, 7, 6, 15, 16, 17, 6, 18, 19,
        20, 21, 22, 23, 6, 24, 25, 26, 27, 28, 29, 30,
        31, 32, 33, 34, 35, 36, 0, 37, 38, 35, 39, 40,
        18, 24, 41, 7, 7, 7, 42, 43, 44, 45, 46, 47,
        48, 49, 50, 39, 51, 52, 53,
    };
    if (!effect(h, PE_INSTALL, (PeRequest){.key=scalar(0)}) ||
        !set(h, PE_REMOVAL, 0) || !set(h, PE_KEY_OVERRIDE, 0) ||
        !write_ref(h, PE_TARGET_REF, (PeRef){0, PE_MEMBER}) || !set(h, PE_REDRAW, 1))
        return false;
    for (unsigned i = 0; i < sizeof actions; ++i) {
        if (!effect(h, PE_INSTALL, (PeRequest){.key=scalar(i+1), .amount=scalar(actions[i])}))
            return false;
    }
    return effect(h, PE_INSTALL, (PeRequest){.key=scalar(sizeof actions + 1)});
}

bool pe_party(PeHost *h, PeRoutine routine, PeScalar *result)
{
    switch (routine) {
    case PE_86_059C: return choices(h, result);
    case PE_7D_0BB2: return countdown(h);
    case PE_86_190F: return charm(h);
    case PE_86_2540: return remove_curse(h);
    case PE_86_185B: return slow_poison(h);
    case PE_86_3413: return install(h);
    default: return reject(h);
    }
}
