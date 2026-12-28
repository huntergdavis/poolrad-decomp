#include "internal.h"

bool pe_notice(PeHost *h, PeLabel label, uint8_t spell, uint16_t a,
               uint8_t b, uint16_t c, uint8_t d)
{
    PeRequest notice = {.label=label, .key=scalar(spell), .first=scalar(a),
                        .second=scalar(b), .third=scalar(c), .fourth=scalar(d)};
    return effect(h, PE_NOTICE_TEXT, notice) && effect(h, PE_NOTICE_SHOW, (PeRequest){.label=label});
}

static bool cast(PeHost *h, PeLabel label)
{
    uint8_t spell, level = 0;
    uint16_t roll;
    if (!get(h, PE_SPELL, &spell)) return false;
    if (label == PE_MIRROR) {
        PeRequest q = {.key=scalar(spell), .first=scalar(1), .second=scalar(4)};
        return service_word(h, PE_MIRROR_ROLL, q, &roll) &&
               pe_notice(h, label, spell, roll, 0, 0, 0);
    }
    if (label == PE_MISSILE || label == PE_WORKER) {
        if (label == PE_MISSILE) {
            if (!service_byte(h, PE_CLASS_VALUE, (PeRequest){.key=scalar(spell)}, &level) ||
                !set(h, PE_ADJUSTMENT, level) || !get(h, PE_SPELL, &spell) ||
                !get(h, PE_ADJUSTMENT, &level)) return false;
        }
        PeRequest q = {.key=scalar(spell), .label=label,
                       .first=scalar(label == PE_WORKER ? 1 : level / 2),
                       .second=scalar(label == PE_WORKER ? 8 : 4)};
        if (!service_word(h, PE_WORKER_ROLL, q, &roll)) return false;
        if (label == PE_MISSILE) {
            if (!get(h, PE_ADJUSTMENT, &level)) return false;
            roll = (uint8_t)roll + level / 2;
        }
        return pe_notice(h, label, spell, 0, 0, roll, 8);
    }
    bool reading = label == PE_READING;
    return pe_notice(h, label, spell, reading ? 255 : 0, reading, 0, 0);
}

static bool adjusted_save(PeHost *h)
{
    uint8_t spell, adjustment, base, enabled, flags, roll, threshold;
    if (!get(h, PE_SPELL, &spell) ||
        !service_byte(h, PE_CLASS_VALUE, (PeRequest){.key=scalar(spell)}, &adjustment) ||
        !set(h, PE_ADJUSTMENT, adjustment) || !get(h, PE_ADJUSTMENT, &adjustment) ||
        !get(h, PE_BASE, &base) ||
        !set(h, PE_THRESHOLD, (uint8_t)(base - 5 * (11 - adjustment))) ||
        !get(h, PE_PENDING, &enabled)) return false;
    if (!enabled) {
        if (!get(h, PE_DAMAGE_FLAGS, &flags)) return false;
        if (!(flags & 8)) return true;
    }
    PeRequest dice = {.first=scalar(1), .second=scalar(100)};
    if (!service_byte(h, PE_ROLL, dice, &roll) || !get(h, PE_THRESHOLD, &threshold)) return false;
    return roll > threshold || effect(h, PE_CLEAR_PENDING, (PeRequest){.key=scalar(0)});
}

static bool latch(PeHost *h, PeScalar *result)
{
    uint8_t count, sides, roll;
    if (!get(h, PE_COUNT_ARG, &count) || !set(h, PE_DICE_COUNT, count) ||
        !get(h, PE_COUNT_ARG, &count) || !get(h, PE_RANGE_ARG, &sides)) return false;
    PeRequest dice = {.first=scalar(count), .second=scalar(sides)};
    return service_byte(h, PE_LATCH_ROLL, dice, &roll) &&
           set(h, PE_RESULT, roll) && result_byte(h, result);
}

static bool range_value(PeHost *h, PeScalar *result)
{
    uint8_t fixed, row, scale = 6, base, step, mode;
    if (!get(h, PE_KEY_OVERRIDE, &fixed) || !get(h, PE_ROW, &row)) return false;
    if (!fixed && (!service_byte(h, PE_CLASS_VALUE, (PeRequest){.key=scalar(row)}, &scale) ||
                   !get(h, PE_ROW, &row))) return false;
    if (!read_byte(h, PE_RANGE_STEP, global(), row, &step) ||
        !read_byte(h, PE_RANGE_BASE, global(), row, &base)) return false;
    uint8_t value = (uint8_t)(base + step * scale);
    if (!set(h, PE_COMPUTED, value)) return false;
    if (!value) {
        if (!get(h, PE_ROW, &row) || !read_byte(h, PE_TARGET_MODE, global(), row, &mode)) return false;
        if (mode && !set(h, PE_COMPUTED, 1)) return false;
    } else if (value == 255 && !set(h, PE_COMPUTED, 1)) return false;
    return get(h, PE_COMPUTED, &value) && set(h, PE_RESULT, value) && result_byte(h, result);
}

static bool remove_matches(PeHost *h)
{
    for (;;) {
        PeRef member, node;
        uint8_t matched;
        if (!advance(h) || !ref(h, PE_CALL_MEMBER, PE_MEMBER, true, &member) ||
            !service_byte(h, PE_EFFECT_QUERY, (PeRequest){.object=member, .key=scalar(25)}, &matched))
            return false;
        if (!matched) return true;
        if (!ref(h, PE_CALL_MEMBER, PE_MEMBER, true, &member) ||
            !ref(h, PE_MATCHED_NODE, PE_NODE, true, &node) ||
            !effect(h, PE_REMOVE_EFFECT, (PeRequest){.object=member, .key=scalar(25), .other=node}))
            return false;
    }
}

static bool reduction(PeHost *h)
{
    uint8_t count, saved, found;
    PeRef target;
    if (!get(h, PE_TARGET_COUNT, &count)) return false;
    if (!count) return true;
    if (!ref(h, PE_TARGET, PE_MEMBER, true, &target) ||
        !service_byte(h, PE_SAVE, (PeRequest){.object=target, .key=scalar(4), .amount=scalar(0)}, &saved))
        return false;
    if (saved) return true;
    if (!ref(h, PE_TARGET, PE_MEMBER, true, &target) ||
        !service_byte(h, PE_HAS_KEY, (PeRequest){.object=target, .key=scalar(12)}, &found)) return false;
    if (!found) return true;
    return ref(h, PE_TARGET, PE_MEMBER, true, &target) &&
           effect(h, PE_REDUCTION_TEXT, (PeRequest){.object=target}) &&
           effect(h, PE_REDUCTION_SHOW, (PeRequest){.first=scalar(10), .second=scalar(1)});
}

static bool poison(PeHost *h)
{
    PeRef actor, link, record;
    uint8_t modifier, saved;
    if (!ref(h, PE_CALL_MEMBER, PE_MEMBER, false, &actor) ||
        !read_ref(h, PE_OWNER_LINK, actor, 0, PE_LINK, false, &link) ||
        !read_ref(h, PE_LINK_TARGET, link, 0, PE_MEMBER, true, &record) ||
        !write_ref(h, PE_POISON_RECORD, record) ||
        !ref(h, PE_POISON_RECORD, PE_MEMBER, true, &record) ||
        !get(h, PE_SAVE_MODIFIER, &modifier) ||
        !service_byte(h, PE_SAVE, (PeRequest){.object=record, .key=scalar(0), .amount=scalar(modifier)}, &saved))
        return false;
    if (saved) return true;
    return ref(h, PE_POISON_RECORD, PE_MEMBER, true, &record) &&
           effect(h, PE_POISON_TEXT, (PeRequest){.object=record}) &&
           effect(h, PE_POISON_SHOW, (PeRequest){.first=scalar(10), .second=scalar(0)}) &&
           effect(h, PE_PAUSE, (PeRequest){0}) &&
           ref(h, PE_POISON_RECORD, PE_MEMBER, true, &record) &&
           effect(h, PE_APPLY_POISON, (PeRequest){.object=record, .key=scalar(55),
                  .first=scalar(0), .second=scalar(255), .third=scalar(0)}) &&
           ref(h, PE_POISON_RECORD, PE_MEMBER, true, &record) &&
           effect(h, PE_LAST_TEXT, (PeRequest){.object=record, .key=scalar(6)}) &&
           effect(h, PE_LAST_SHOW, (PeRequest){0});
}

bool pe_spell(PeHost *h, PeRoutine routine, PeScalar *result)
{
    switch (routine) {
    case PE_9E_0FD2: return remove_matches(h);
    case PE_86_1A8A: return cast(h, PE_MIRROR);
    case PE_38_2915: return adjusted_save(h);
    case PE_86_136E: return reduction(h);
    case PE_86_30A2: return cast(h, PE_READING);
    case PE_86_10A7: return cast(h, PE_WORKER);
    case PE_86_1822: return cast(h, PE_SILENCE);
    case PE_9E_0E2E: return latch(h, result);
    case PE_86_1439: return cast(h, PE_MISSILE);
    case PE_86_0729: return range_value(h, result);
    case PE_38_1545: return poison(h);
    case PE_86_1A4F: return cast(h, PE_KNOCK);
    default: return reject(h);
    }
}
