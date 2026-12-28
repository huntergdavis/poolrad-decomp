#include "internal.h"

static bool load_nodes(PcHost *h, PcField owner, PcRole kind, PcField field, PcRef *out)
{
    PcRef r;
    return ref(h, owner, kind, false, &r) && read_ref(h, field, r, 0, PC_NODE, true, out);
}

static bool head(PcHost *h, PcRef *out)
{
    return load_nodes(h, PC_PARTY_CURSOR, PC_MEMBER, PC_EFFECT_HEAD, out);
}

static bool next(PcHost *h, PcField owner, PcRef *out)
{
    return load_nodes(h, owner, PC_NODE, PC_EFFECT_NEXT, out);
}

static bool scan_flags(PcHost *h, uint8_t *found)
{
    PcRef config;
    uint8_t i, flag;
    uint16_t max;
    if (!get(h, PC_GAME_MODE, &flag))
        return false;
    if (flag != 2) {
        *found = 1;
        return effect(h, PC_DURATION_FILL, (PcRequest){.amount = scalar(72), .first = scalar(1)});
    }
    if (!set(h, PC_ANY_MATCH, 0) || !set(h, PC_TAG_INDEX, 1))
        return false;
    do {
        if (!advance(h) || !get(h, PC_TAG_INDEX, &i) || !read_byte(h, PC_PARTY_FLAG, global(), i, &flag) ||
            (flag && !set(h, PC_ANY_MATCH, 1)) || !get(h, PC_TAG_INDEX, &i) ||
            !set(h, PC_TAG_INDEX, (uint8_t)(i + 1)) || !get(h, PC_ANY_MATCH, found))
            return false;
        if (*found)
            break;
        if (!get(h, PC_TAG_INDEX, &i) || !ref(h, PC_CONFIG_PTR, PC_CONFIG, false, &config) ||
            !read_word(h, PC_CONFIG_LIMIT, config, 0, &max))
            return false;
    } while (i <= max);
    return get(h, PC_ANY_MATCH, found);
}

static bool prepare_amount(PcHost *h)
{
    uint8_t base, step;
    uint16_t amount, factor;
    if (!get(h, PC_BASE_AMOUNT, &base) || !write_word(h, PC_AMOUNT, global(), 0, base) ||
        !get(h, PC_STEP_COUNT, &step) || !set(h, PC_EFFECT_INDEX, step))
        return false;
    for (;;) {
        if (!advance(h) || !get(h, PC_EFFECT_INDEX, &step))
            return false;
        if (step <= 1 || step >= 128)
            return true;
        if (!read_word(h, PC_SCALE, global(), (uint8_t)(step - 1), &factor) ||
            !read_word(h, PC_AMOUNT, global(), 0, &amount) ||
            !write_word(h, PC_AMOUNT, global(), 0, (uint16_t)((uint32_t)factor * amount)) ||
            !get(h, PC_EFFECT_INDEX, &step) || !set(h, PC_EFFECT_INDEX, (uint8_t)(step - 1)))
            return false;
    }
}

static bool update_previous(PcHost *h)
{
    PcRef prev, cur, after;
    uint8_t equal;
    if (!head(h, &prev) || !write_ref(h, PC_EFFECT_PREVIOUS, prev))
        return false;
    for (;;) {
        if (!advance(h) || !ref(h, PC_EFFECT_PREVIOUS, PC_NODE, true, &prev))
            return false;
        if (!prev.token)
            return true;
        if (!ref(h, PC_EFFECT_CURSOR, PC_NODE, true, &cur) || !same_ref(h, prev, cur, &equal))
            return false;
        if (equal)
            return true;
        if (!next(h, PC_EFFECT_PREVIOUS, &after) || !same_ref(h, after, cur, &equal))
            return false;
        if (equal)
            return true;
        if (!next(h, PC_EFFECT_PREVIOUS, &after) || !write_ref(h, PC_EFFECT_PREVIOUS, after))
            return false;
    }
}

static bool initialize_nodes(PcHost *h)
{
    PcRef node, after;
    if (!head(h, &node) || !write_ref(h, PC_EFFECT_CURSOR, node) || !head(h, &node) ||
        !write_ref(h, PC_EFFECT_TAIL, node) || !head(h, &node) || !write_ref(h, PC_EFFECT_PREVIOUS, node))
        return false;
    // The legacy frame exchanges a word pair even when the initial head is absent.
    // That transport-only cell is projected by the test host, not dereferenced by C.
    if (!(node.token ? next(h, PC_EFFECT_PREVIOUS, &after) :
          ref(h, PC_EMPTY_HEAD_NEXT, PC_NODE, true, &after)) || !write_ref(h, PC_EFFECT_SAVED_NEXT, after) ||
        !head(h, &node))
        return false;
    if (node.token) {
        for (;;) {
            if (!advance(h) || !next(h, PC_EFFECT_TAIL, &after))
                return false;
            if (!after.token)
                break;
            if (!next(h, PC_EFFECT_TAIL, &after) || !write_ref(h, PC_EFFECT_TAIL, after))
                return false;
        }
    }
    return set(h, PC_AT_TAIL, 0);
}

static bool expire(PcHost *h)
{
    PcRef node, member, after, prev;
    uint8_t key, same;
    if (!next(h, PC_EFFECT_CURSOR, &after) || !write_ref(h, PC_EFFECT_SAVED_NEXT, after) ||
        !ref(h, PC_PARTY_CURSOR, PC_MEMBER, false, &member) ||
        !ref(h, PC_EFFECT_CURSOR, PC_NODE, false, &node) || !read_byte(h, PC_EFFECT_KEY, node, 0, &key) ||
        !effect(h, PC_EXPIRE_EFFECT, (PcRequest){.object = member, .other = node, .key = scalar(key)}) ||
        !ref(h, PC_EFFECT_PREVIOUS, PC_NODE, true, &prev) || !head(h, &after) || !same_ref(h, prev, after, &same))
        return false;
    return (same ? head(h, &after) : ref(h, PC_EFFECT_SAVED_NEXT, PC_NODE, true, &after)) &&
           write_ref(h, PC_EFFECT_CURSOR, after);
}

static bool countdown_member(PcHost *h)
{
    PcRef node, tail, after;
    uint8_t index, enabled, chunk, equal;
    uint16_t left;
    if (!get(h, PC_TAG_INDEX, &index) || !read_byte(h, PC_PARTY_FLAG, global(), index, &enabled))
        return false;
    if (!enabled)
        return true;
    if (!write_byte(h, PC_PARTY_FLAG, global(), index, 0) || !initialize_nodes(h))
        return false;
    for (;;) {
        if (!advance(h) || !ref(h, PC_EFFECT_CURSOR, PC_NODE, true, &node) || !get(h, PC_AT_TAIL, &enabled))
            return false;
        if (!node.token || enabled)
            break;
        if (!ref(h, PC_EFFECT_TAIL, PC_NODE, true, &tail) || !same_ref(h, node, tail, &equal) ||
            (equal && !set(h, PC_AT_TAIL, 1)) || !read_word(h, PC_DURATION, node, 0, &left))
            return false;
        if (left) {
            if (!get(h, PC_CHUNK, &chunk))
                return false;
            if (left <= chunk) {
                if (!expire(h) || !update_previous(h))
                    return false;
                continue;
            }
            if (!write_word(h, PC_DURATION, node, 0, (uint16_t)(left - chunk)) ||
                !get(h, PC_TAG_INDEX, &index) || !write_byte(h, PC_PARTY_FLAG, global(), index, 1))
                return false;
        }
        if (!next(h, PC_EFFECT_CURSOR, &after) || !write_ref(h, PC_EFFECT_CURSOR, after) || !update_previous(h))
            return false;
    }
    for (;;) {
        if (!advance(h) || !ref(h, PC_EFFECT_CURSOR, PC_NODE, true, &node))
            return false;
        if (!node.token)
            return true;
        if (!read_word(h, PC_DURATION, node, 0, &left) ||
            (left && (!get(h, PC_TAG_INDEX, &index) || !write_byte(h, PC_PARTY_FLAG, global(), index, 1))) ||
            !next(h, PC_EFFECT_CURSOR, &after) || !write_ref(h, PC_EFFECT_CURSOR, after))
            return false;
    }
}

bool pc_countdown(PcHost *h)
{
    PcRef member;
    uint8_t has_flags, index;
    uint16_t amount;
    if (!scan_flags(h, &has_flags))
        return false;
    if (!has_flags)
        return true;
    if (!prepare_amount(h))
        return false;
    for (;;) {
        if (!advance(h) || !read_word(h, PC_AMOUNT, global(), 0, &amount))
            return false;
        if (!amount)
            return true;
        if (!set(h, PC_CHUNK, amount > 10 ? 10 : (uint8_t)amount) || !set(h, PC_TAG_INDEX, 1) ||
            !ref(h, PC_PARTY_LIST, PC_MEMBER, true, &member) || !write_ref(h, PC_PARTY_CURSOR, member))
            return false;
        for (;;) {
            if (!advance(h) || !ref(h, PC_PARTY_CURSOR, PC_MEMBER, true, &member))
                return false;
            if (!member.token)
                break;
            if (!countdown_member(h) || !get(h, PC_TAG_INDEX, &index) || !set(h, PC_TAG_INDEX, (uint8_t)(index + 1)) ||
                !ref(h, PC_PARTY_CURSOR, PC_MEMBER, false, &member) ||
                !read_ref(h, PC_PARTY_NEXT, member, 0, PC_MEMBER, true, &member) || !write_ref(h, PC_PARTY_CURSOR, member))
                return false;
        }
        if (!read_word(h, PC_AMOUNT, global(), 0, &amount) ||
            !write_word(h, PC_AMOUNT, global(), 0, amount > 10 ? (uint16_t)(amount - 10) : 0))
            return false;
    }
}
