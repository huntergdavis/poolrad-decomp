#include "internal.h"

static bool select_target(PcHost *h, PcRef *target)
{
    PcRef member;
    return ref(h, PC_LIVE_MEMBER, PC_MEMBER, true, &member) &&
           service_ref(h, PC_SELECT_TARGET, (PcRequest){.object = member},
                       PC_TARGET, true, target) &&
           write_ref(h, PC_SELECTED, *target) &&
           ref(h, PC_SELECTED, PC_TARGET, true, target);
}

static bool clear_member_damage(PcHost *h)
{
    PcRef target, member;
    uint8_t v;
    if (!select_target(h, &target))
        return false;
    if (target.token) {
        if (!read_byte(h, PC_TARGET_BLOCK, target, 0, &v))
            return false;
        if (v)
            return true;
    }
    if (!ref(h, PC_LIVE_MEMBER, PC_MEMBER, false, &member) ||
        !read_byte(h, PC_MEMBER_FIRST, member, 0, &v))
        return false;
    if (v && v < 128)
        return set(h, PC_DAMAGE, 0);
    if (!ref(h, PC_LIVE_MEMBER, PC_MEMBER, false, &member) ||
        !read_byte(h, PC_MEMBER_SECOND, member, 0, &v))
        return false;
    return (v >= 4 && v < 128) || set(h, PC_DAMAGE, 0);
}

static bool halve_damage(PcHost *h)
{
    PcRef target;
    uint8_t code, flag, amount;
    if (!select_target(h, &target))
        return false;
    if (!target.token)
        return true;
    if (!read_byte(h, PC_TARGET_CODE, target, 0, &code) ||
        !read_byte(h, PC_HALVE_FLAG, global(), code, &flag))
        return false;
    if (flag) {
        if (!ref(h, PC_SELECTED, PC_TARGET, false, &target) ||
            !read_byte(h, PC_TARGET_CODE, target, 0, &code) ||
            !read_byte(h, PC_HALVE_FLAG, global(), code, &flag))
            return false;
        if (!(flag & 1))
            return true;
    }
    return get(h, PC_DAMAGE, &amount) && set(h, PC_DAMAGE, (uint8_t)(amount / 2));
}

static bool linked_roll(PcHost *h, bool add_count)
{
    PcRef member, link;
    uint8_t tag, amount, count, flags;
    if (!ref(h, PC_LIVE_MEMBER, PC_MEMBER, false, &member) ||
        !read_ref(h, PC_MEMBER_LINK, member, 0, PC_LINK, true, &link) ||
        !write_ref(h, PC_SAVED_LINK, link) ||
        !ref(h, PC_SAVED_LINK, PC_LINK, true, &link))
        return false;
    if (link.token) {
        if (!read_byte(h, PC_LINK_CODE, link, 0, &tag))
            return false;
        if (tag == (add_count ? 0x56 : 0x55)) {
            PcRequest dice = {.first = scalar(add_count ? 3 : 1),
                              .second = scalar(add_count ? 8 : 6)};
            if (!service_byte(h, PC_ROLL_LATCHED, dice, &amount) ||
                !set(h, PC_DAMAGE, (uint8_t)(amount + !add_count)))
                return false;
        }
    }
    if (!add_count)
        return true;
    if (!get(h, PC_DAMAGE_FLAGS, &flags))
        return false;
    if (!(flags & 9))
        return true;
    return get(h, PC_DICE_COUNT, &count) && get(h, PC_DAMAGE, &amount) &&
           set(h, PC_DAMAGE, (uint8_t)(amount + count));
}

static bool clear_key(PcHost *h, uint8_t key, PcLabel path)
{
    return effect(h, PC_CLEAR_KEY, (PcRequest){.key = scalar(key), .label = path});
}

static bool save_override(PcHost *h)
{
    uint8_t category;
    return clear_key(h, 0x37, PC_PRIMARY) && clear_key(h, 0x34, PC_SECONDARY) &&
           get(h, PC_SAVE_CATEGORY, &category) && (category || set(h, PC_SAVE_ROLL, 100));
}

static bool missile_clear(PcHost *h)
{
    uint8_t spell, flags;
    if (!get(h, PC_SPELL_ID, &spell))
        return false;
    if (spell == 0x0f)
        return clear_key(h, 0, PC_PRIMARY) &&
               effect(h, PC_MISSILE_TEXT, (PcRequest){0}) &&
               effect(h, PC_MISSILE_SHOW, (PcRequest){.first = scalar(10), .second = scalar(1)});
    return get(h, PC_DAMAGE_FLAGS, &flags) &&
           (!(flags & 4) || clear_key(h, 0, PC_SECONDARY));
}

static bool poison(PcHost *h, uint8_t mode)
{
    PcRef record;
    return ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) &&
           effect(h, PC_POISON, (PcRequest){.object = record, .first = scalar(mode)});
}

static bool append(PcHost *h, uint8_t key, uint16_t amount, uint8_t first, uint8_t second)
{
    PcRef record;
    return ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) &&
           effect(h, PC_APPEND, (PcRequest){.object = record, .key = scalar(key),
                         .amount = scalar(amount), .first = scalar(first), .second = scalar(second)});
}

static bool percentile_append(PcHost *h)
{
    uint8_t n;
    return service_byte(h, PC_ROLL_DIRECT, (PcRequest){.first = scalar(1), .second = scalar(100)}, &n) &&
           (n > 95 || append(h, 0x19, 1, 0x0c, 0));
}

static bool disease_loss(PcHost *h)
{
    PcRef record, item;
    uint8_t key, n;
    if (!ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) ||
        !ref(h, PC_CALL_ITEM, PC_ITEM, false, &item) ||
        !read_byte(h, PC_ITEM_KEY, item, 0, &key) ||
        !service_byte(h, PC_DISEASE_GATE, (PcRequest){.object = record, .key = scalar(0x2b),
                      .first = scalar(key), .amount = scalar(60)}, &n))
        return false;
    if (!n)
        return true;
    if (!ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) ||
        !read_byte(h, PC_COUNT, record, 0, &n))
        return false;
    if (n <= 3)
        return service_byte(h, PC_DISEASE_LOOKUP, (PcRequest){.object = record, .key = scalar(0x1f)}, &n) &&
               (n || append(h, 0x1f, 0, 0xff, 0));
    return effect(h, PC_DISEASE_NOTICE_LOAD, (PcRequest){.object = record}) &&
           effect(h, PC_DISEASE_NOTICE_SHOW, (PcRequest){.first = scalar(10), .second = scalar(1)}) &&
           ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) &&
           read_byte(h, PC_COUNT, record, 0, &n) &&
           write_byte(h, PC_COUNT, record, 0, (uint8_t)(n - 1));
}

static bool update_item(PcHost *h)
{
    PcRef item, actor;
    uint8_t mode, codes, compare;
    if (!ref(h, PC_CALL_ITEM, PC_ITEM, true, &item) || !write_ref(h, PC_SAVED_ITEM, item) ||
        !get(h, PC_MODE, &mode))
        return false;
    if (mode)
        return true;
    if (!ref(h, PC_SAVED_ITEM, PC_ITEM, false, &item) ||
        !read_byte(h, PC_ITEM_CODES, item, 0, &codes) ||
        !ref(h, PC_CALL_ACTOR, PC_ACTOR, false, &actor) ||
        !read_byte(h, PC_ACTOR_CODE, actor, 0, &compare))
        return false;
    if ((codes & 15) == compare)
        return true;
    if (!write_byte(h, PC_ITEM_MARK, item, 0, 0) ||
        !ref(h, PC_SAVED_ITEM, PC_ITEM, false, &item) ||
        !read_byte(h, PC_ITEM_CODES, item, 0, &codes) ||
        !set(h, PC_SAVED_NIBBLE, (uint8_t)(codes >> 4)) ||
        !set(h, PC_DAMAGE_FLAGS, 8) || !get(h, PC_GAME_MODE, &mode))
        return false;
    if (mode == 5 && !effect(h, PC_ITEM_REFRESH, (PcRequest){0}))
        return false;
    return ref(h, PC_CALL_ACTOR, PC_ACTOR, true, &actor) &&
           get(h, PC_SAVED_NIBBLE, &codes) &&
           effect(h, PC_ACTOR_UPDATE, (PcRequest){.object = actor, .first = scalar(codes),
                  .second = scalar(0), .third = scalar(0)}) && set(h, PC_REDRAW, 1);
}

bool pc_callbacks(PcHost *h, PcRoutine routine)
{
    switch (routine) {
    case PC_38_2B7D: return clear_member_damage(h);
    case PC_38_10DE: return disease_loss(h);
    case PC_38_1685: return poison(h, 2);
    case PC_38_29F0: return save_override(h);
    case PC_38_170B: return poison(h, 0xfe);
    case PC_38_0647: case PC_38_135C: return true;
    case PC_38_30A5: return update_item(h);
    case PC_38_2D38: return linked_roll(h, true);
    case PC_38_2B20: return linked_roll(h, false);
    case PC_38_2A87: return halve_damage(h);
    case PC_38_1730: return percentile_append(h);
    case PC_38_2C1C: return pc_acid(h);
    case PC_5E_3A86: return pc_slot_dispatch(h);
    case PC_38_2556: return missile_clear(h);
    default: return reject(h);
    }
}
