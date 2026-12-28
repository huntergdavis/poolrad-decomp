#include "internal.h"

static bool spell_notice(PcHost *h, PcLabel notice)
{
    uint8_t spell;
    if (!get(h, PC_SPELL_ID, &spell))
        return false;
    PcRequest q = {.label = notice, .key = scalar(spell), .first = scalar(0),
                   .second = scalar(notice != PC_BLINDNESS), .third = scalar(0),
                   .fourth = scalar(0)};
    return effect(h, PC_NOTICE_LOAD, q) && effect(h, PC_NOTICE_DISPATCH, (PcRequest){.label = notice});
}

static bool hammer(PcHost *h)
{
    PcRef target;
    return spell_notice(h, PC_HAMMER) && ref(h, PC_FIRST_TARGET, PC_TARGET, true, &target) &&
           effect(h, PC_HAMMER_EFFECT, (PcRequest){.object = target, .key = scalar(0x17), .first = scalar(0)});
}

static bool cure_wounds(PcHost *h)
{
    PcRef target;
    PcValue roll;
    uint8_t n;
    if (!get(h, PC_TARGET_COUNT, &n))
        return false;
    if (!n)
        return true;
    if (!ref(h, PC_FIRST_TARGET, PC_TARGET, true, &target) ||
        !invoke(h, PC_HEAL_ROLL, (PcRequest){.object = target, .first = scalar(1), .second = scalar(8)}, &roll) ||
        roll.ref.token || roll.ref.role != PC_SCALAR || !fits(h, roll.scalar, UINT16_MAX))
        return reject(h);
    if (!service_byte(h, PC_HEAL_APPLY, (PcRequest){.amount = roll.scalar, .first = scalar(0)}, &n))
        return false;
    return !n || (ref(h, PC_FIRST_TARGET, PC_TARGET, true, &target) &&
                  effect(h, PC_HEAL_REFRESH, (PcRequest){.object = target}));
}

static bool cure_blindness(PcHost *h)
{
    PcRef target;
    uint8_t removed;
    if (!ref(h, PC_FIRST_TARGET, PC_TARGET, true, &target) ||
        !service_byte(h, PC_BLIND_REMOVE, (PcRequest){.object = target, .key = scalar(0x21)}, &removed))
        return false;
    return !removed || (ref(h, PC_FIRST_TARGET, PC_TARGET, true, &target) &&
                        effect(h, PC_BLIND_TEXT, (PcRequest){.object = target, .first = scalar(1)}) &&
                        effect(h, PC_BLIND_REFRESH, (PcRequest){0}));
}

static bool effect_keys(PcHost *h, PcScalar *result)
{
    PcRef record;
    uint8_t i, key, found;
    if (!set(h, PC_ANY_MATCH, 0) || !set(h, PC_LOOKUP_INDEX, 1))
        return false;
    for (;;) {
        if (!advance(h) || !get(h, PC_LOOKUP_INDEX, &i) ||
            !read_byte(h, PC_LOOKUP_KEY, global(), i, &key) ||
            !ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) ||
            !service_byte(h, PC_LOOKUP_TEST, (PcRequest){.object = record, .key = scalar(key)}, &found))
            return false;
        if (found && !set(h, PC_ANY_MATCH, 1))
            return false;
        if (!get(h, PC_LOOKUP_INDEX, &i))
            return false;
        if (i == 4)
            break;
        if (!set(h, PC_LOOKUP_INDEX, (uint8_t)(i + 1)))
            return false;
    }
    if (!get(h, PC_ANY_MATCH, &found))
        return false;
    *result = scalar(found);
    return true;
}

bool pc_casting(PcHost *h, PcRoutine routine, PcScalar *result)
{
    switch (routine) {
    case PC_7D_09E7: return pc_scribe(h, result);
    case PC_86_008A: return pc_choice(h, result);
    case PC_7D_0000: return pc_countdown(h);
    case PC_6A_04A1: return pc_memorized(h);
    case PC_6A_13F1: return pc_menu(h);
    case PC_86_0C20: return pc_selected(h);
    case PC_86_225D: return spell_notice(h, PC_BLINDNESS);
    case PC_BA_0B73: return effect_keys(h, result);
    case PC_86_106B: return cure_wounds(h);
    case PC_86_234C: return spell_notice(h, PC_DISEASE);
    case PC_BA_2F57: return pc_level_rule(h, result);
    case PC_86_328A: return pc_clear_item_slot(h);
    case PC_86_19C3: return hammer(h);
    case PC_6A_0159: return pc_zero_tags(h);
    case PC_86_2217: return cure_blindness(h);
    default: return reject(h);
    }
}
