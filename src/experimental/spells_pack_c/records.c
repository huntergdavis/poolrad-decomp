#include "internal.h"

static bool slot_update(PcHost *h, PcLabel path)
{
    PcRef actor, slot;
    return ref(h, PC_CALL_ACTOR, PC_ACTOR, true, &actor) &&
           ref(h, PC_CALL_ITEM, PC_SLOT, true, &slot) &&
           effect(h, PC_SLOT_UPDATE, (PcRequest){.object = actor, .other = slot,
                                                .key = scalar(0x4a), .label = path});
}

static bool write_stage(PcHost *h, PcField field, uint8_t byte)
{
    PcRef actor;
    return ref(h, PC_CALL_ACTOR, PC_ACTOR, false, &actor) && write_byte(h, field, actor, 0, byte);
}

bool pc_slot_dispatch(PcHost *h)
{
    PcRef slot, member, actor;
    uint8_t key, mode, ready = 0;
    if (!ref(h, PC_CALL_ITEM, PC_SLOT, false, &slot) || !read_byte(h, PC_ITEM_KEY, slot, 0, &key) ||
        !read_ref(h, PC_SLOT_BY_KEY, global(), key, PC_SLOT_MEMBER, true, &member) ||
        !write_ref(h, PC_ACTIVE_SLOT_MEMBER, member) || !get(h, PC_MODE, &mode))
        return false;
    if (!mode) {
        if (!ref(h, PC_CALL_ACTOR, PC_ACTOR, false, &actor) ||
            !read_byte(h, PC_READY, actor, 0, &ready))
            return false;
        if (ready && (!ref(h, PC_ACTIVE_SLOT_MEMBER, PC_SLOT_MEMBER, false, &member) ||
                      !read_byte(h, PC_READY, member, 0, &ready)))
            return false;
    }
    if (!ready) {
        if (!ref(h, PC_ACTIVE_SLOT_MEMBER, PC_SLOT_MEMBER, true, &member) ||
            !effect(h, PC_SLOT_CLEANUP, (PcRequest){.object = member, .key = scalar(0x3a)}) ||
            !get(h, PC_MODE, &mode))
            return false;
        return mode || (ref(h, PC_CALL_ITEM, PC_SLOT, false, &slot) &&
                        write_byte(h, PC_SLOT_MARK, slot, 0, 0) && slot_update(h, PC_PRIMARY));
    }
    if (!write_stage(h, PC_STAGE_A, 1) || !write_stage(h, PC_STAGE_B, 0) ||
        !write_stage(h, PC_STAGE_C, 3) || !write_stage(h, PC_STAGE_D, 4) ||
        !ref(h, PC_CALL_ACTOR, PC_ACTOR, true, &actor) ||
        !ref(h, PC_ACTIVE_SLOT_MEMBER, PC_SLOT_MEMBER, true, &member) ||
        !effect(h, PC_SLOT_PREPARE, (PcRequest){.object = actor, .other = member, .first = scalar(1)}) ||
        !ref(h, PC_CALL_ACTOR, PC_ACTOR, true, &actor) ||
        !service_byte(h, PC_SLOT_PROBE, (PcRequest){.object = actor}, &mode) ||
        !set(h, PC_PROBE_RESULT, mode) ||
        !ref(h, PC_ACTIVE_SLOT_MEMBER, PC_SLOT_MEMBER, false, &member) ||
        !read_byte(h, PC_READY, member, 0, &ready))
        return false;
    return ready || slot_update(h, PC_SECONDARY);
}

bool pc_zero_tags(PcHost *h)
{
    PcRef record;
    uint8_t index, tag;
    if (!set(h, PC_TAG_INDEX, 0))
        return false;
    for (;;) {
        if (!advance(h) || !get(h, PC_TAG_INDEX, &index) ||
            !ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) ||
            !read_byte(h, PC_TAG_ENTRY, record, index, &tag))
            return false;
        if (tag > 127 && (!get(h, PC_TAG_INDEX, &index) ||
                          !ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) ||
                          !write_byte(h, PC_TAG_ENTRY, record, index, 0)))
            return false;
        if (!get(h, PC_TAG_INDEX, &index))
            return false;
        if (index == 20)
            break;
        if (!set(h, PC_TAG_INDEX, (uint8_t)(index + 1)))
            return false;
    }
    return ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) &&
           write_byte(h, PC_TIER, record, 0, 0);
}

bool pc_clear_item_slot(PcHost *h)
{
    PcRef item, actor;
    uint8_t wanted, index, code, found, count;
    if (!get(h, PC_MODE, &wanted) || !set(h, PC_MATCH_CODE, (uint8_t)(wanted & 127)) ||
        !set(h, PC_MATCH_FOUND, 0) || !set(h, PC_TAG_INDEX, 1))
        return false;
    for (;;) {
        if (!advance(h) || !get(h, PC_TAG_INDEX, &index) ||
            !ref(h, PC_CALL_ITEM, PC_ITEM, false, &item) ||
            !read_byte(h, PC_ITEM_SPELL_SLOT, item, index, &code) || !get(h, PC_MATCH_CODE, &wanted))
            return false;
        if ((code & 127) == wanted && (!get(h, PC_TAG_INDEX, &index) || !set(h, PC_MATCH_FOUND, index)))
            return false;
        if (!get(h, PC_TAG_INDEX, &index))
            return false;
        if (index == 3)
            break;
        if (!set(h, PC_TAG_INDEX, (uint8_t)(index + 1)))
            return false;
    }
    if (!get(h, PC_MATCH_FOUND, &found))
        return false;
    if (!found)
        return true;
    if (!ref(h, PC_CALL_ITEM, PC_ITEM, false, &item) ||
        !write_byte(h, PC_ITEM_SPELL_SLOT, item, found, 0) ||
        !ref(h, PC_CALL_ITEM, PC_ITEM, false, &item) ||
        !read_byte(h, PC_ITEM_SPELL_COUNT, item, 0, &count) ||
        !write_byte(h, PC_ITEM_SPELL_COUNT, item, 0, (uint8_t)(count - 1)) ||
        !ref(h, PC_CALL_ITEM, PC_ITEM, false, &item) ||
        !read_byte(h, PC_ITEM_SPELL_COUNT, item, 0, &count))
        return false;
    return count >= 0xd2 ||
           (ref(h, PC_CALL_ACTOR, PC_ACTOR, true, &actor) &&
            effect(h, PC_NOTIFY_ITEM_SLOT, (PcRequest){.object = item, .other = actor}));
}

bool pc_level_rule(PcHost *h, PcScalar *result)
{
    PcRef member;
    uint8_t index, level, cls, limit = 0, strength;
    bool eq = false, match = false;
    if (!set(h, PC_ANY_MATCH, 0) || !ref(h, PC_CALL_RECORD, PC_MEMBER, true, &member) ||
        !write_ref(h, PC_SAVED_MEMBER, member) || !get(h, PC_MODE, &index) ||
        !ref(h, PC_SAVED_MEMBER, PC_MEMBER, false, &member) ||
        !read_byte(h, PC_MEMBER_LEVEL, member, index, &level) || !set(h, PC_STAGED_LEVEL, level) ||
        !get(h, PC_STAGED_LEVEL, &level))
        return false;
    if (level > 0 && level < 128) {
        if (!ref(h, PC_SAVED_MEMBER, PC_MEMBER, false, &member) ||
            !read_byte(h, PC_MEMBER_CLASS, member, 0, &cls) || !get(h, PC_MODE, &index))
            return false;
        if (cls == 4 && index == 0 && level == 5)
            match = true;
        if (index == 2) {
            switch (cls) {
            case 1: if (level == 8) eq = true; else if (level == 7) limit = 17; break;
            case 2: if (level == 7) match = true; else if (level == 6) eq = true; else if (level == 5) limit = 17; break;
            case 3: if (level == 6) match = true; else if (level == 5) limit = 18; break;
            case 4: if (level == 8) match = true; else if (level == 7) eq = true; else if (level == 6) limit = 17; break;
            case 5: if (level == 6) match = true; else if (level == 5) eq = true; else if (level == 4) limit = 17; break;
            default: break;
            }
        }
        if (eq || limit) {
            if (!ref(h, PC_SAVED_MEMBER, PC_MEMBER, false, &member) ||
                !read_byte(h, PC_MEMBER_STRENGTH, member, 0, &strength))
                return false;
            match = eq ? strength == 17 : strength < limit;
        }
    }
    if ((match && !set(h, PC_ANY_MATCH, 1)) || !get(h, PC_ANY_MATCH, &level))
        return false;
    *result = scalar(level);
    return true;
}
