#include "internal.h"

static bool output(PeHost *h, uint8_t value)
{
    PeRef flag;
    return ref(h, PE_OUT, PE_FLAG, false, &flag) && write_byte(h, PE_OUT_VALUE, flag, 0, value);
}

static bool single(PeHost *h, PeRef member)
{
    return put_target(h, 1, member) && set(h, PE_TARGET_COUNT, 1);
}

static bool party_list(PeHost *h)
{
    PeRef item, next;
    uint8_t count;
    if (!ref(h, PE_HEAD, PE_MEMBER, true, &item) || !get(h, PE_TARGET_COUNT, &count) ||
        !put_target(h, count, item)) return false;
    for (;;) {
        if (!advance(h) || !get(h, PE_TARGET_COUNT, &count) || !target_at(h, count, false, &item) ||
            !read_ref(h, PE_NEXT, item, 0, PE_MEMBER, true, &next)) return false;
        if (!next.token) return true;
        /* The insertion index is widened before the byte counter wraps. */
        if (!put_target(h, count + 1, next) || !get(h, PE_TARGET_COUNT, &count) ||
            !set(h, PE_TARGET_COUNT, count + 1)) return false;
    }
}

bool pe_choose(PeHost *h)
{
    PeRef target;
    uint8_t row, selector;
    if (!ref(h, PE_TARGET_REF, PE_MEMBER, true, &target)) return false;
    if (!target.token && (!ref(h, PE_CURRENT, PE_MEMBER, true, &target) ||
                         !write_ref(h, PE_TARGET_REF, target))) return false;
    if (!ref(h, PE_CURRENT, PE_MEMBER, true, &target) || !single(h, target) || !output(h, 1) ||
        !get(h, PE_ROW, &row) || !read_byte(h, PE_SELECTOR, global(), row, &selector)) return false;
    switch (selector) {
    case 1: return true;
    case 2:
        if (!effect(h, PE_SELECT_RESET, (PeRequest){0}) ||
            !effect(h, PE_SELECT_TEXT, (PeRequest){0}) ||
            !effect(h, PE_SELECT_TARGET, (PeRequest){.key=scalar(1)}) ||
            !ref(h, PE_TARGET_REF, PE_MEMBER, true, &target) || !put_target(h, 1, target))
            return false;
        return target.token || (set(h, PE_TARGET_COUNT, 0) && output(h, 0));
    case 4: return party_list(h);
    default: return output(h, 0);
    }
}

static bool filter_one(PeHost *h, uint8_t index)
{
    PeRef member;
    uint8_t kind, wanted, spell, mode, clear;
    if (!target_at(h, index, false, &member) || !read_byte(h, PE_TYPE, member, 0, &kind) ||
        !get(h, PE_WANTED, &wanted)) return false;
    clear = kind != wanted;
    if (!clear) {
        if (!get(h, PE_SPELL, &spell)) return false;
        if (spell == 1) {
            if (!get(h, PE_GAME_MODE, &mode)) return false;
            if (mode == 5 && !service_byte(h, PE_TEST_TARGET,
                    (PeRequest){.object=member, .key=scalar(1)}, &clear)) return false;
        }
    }
    return !clear || (get(h, PE_INDEX, &index) && put_target(h, index, (PeRef){0, PE_MEMBER}));
}

bool pe_filter(PeHost *h)
{
    PeRef caption;
    uint8_t count, index, spell;
    if (!ref(h, PE_CAPTION, PE_TEXT, true, &caption) ||
        !effect(h, PE_COPY_TITLE, (PeRequest){.object=caption, .amount=scalar(40)}) ||
        !set(h, PE_READY, 1) || !get(h, PE_TARGET_COUNT, &count) || !set(h, PE_COUNT, count))
        return false;
    if (count) {
        if (!set(h, PE_INDEX, 1)) return false;
        for (;;) {
            if (!advance(h) || !get(h, PE_INDEX, &index) || !filter_one(h, index) ||
                !get(h, PE_INDEX, &index) || !get(h, PE_COUNT, &count)) return false;
            if (index == count) break;
            if (!set(h, PE_INDEX, index+1)) return false;
        }
    }
    return get(h, PE_SPELL, &spell) &&
           effect(h, PE_FILTER_SHOW, (PeRequest){.key=scalar(spell), .first=scalar(0),
                  .second=scalar(0), .third=scalar(0), .fourth=scalar(0)});
}

static bool table_flags(PeHost *h, uint8_t *flags)
{
    uint8_t row;
    return get(h, PE_ROW, &row) && read_byte(h, PE_TARGET_MODE, global(), row, flags);
}

static bool select_one(PeHost *h, PeService service, uint8_t *found)
{
    uint8_t row, flag;
    return get(h, PE_ROW, &row) && get(h, PE_INPUT_FLAG, &flag) &&
           service_byte(h, service, (PeRequest){.key=scalar(row), .first=scalar(flag),
                        .second=scalar(service == PE_PICK_AREA)}, found);
}

static bool copy_area(PeHost *h, bool linked)
{
    uint8_t x, y, flags, limit, count, key;
    PeRef list, member;
    if (!get(h, PE_X, &x) || !get(h, PE_Y, &y) || !table_flags(h, &flags) ||
        !ref(h, PE_AREA_LIST, PE_LIST, true, &list)) return false;
    /* Linked selection shifts the already masked low nibble. */
    uint8_t radius = linked ? (flags & 15) >> 4 : flags & 7;
    PeRequest request = {.object=list, .key=scalar(radius), .first=scalar(x),
                         .second=scalar(y), .third=scalar(255), .fourth=scalar(1)};
    if (!effect(h, linked ? PE_AREA_LINKED : PE_AREA_RANGE, request) ||
        !get(h, PE_AREA_COUNT, &limit) || !set(h, PE_LIMIT, limit)) return false;
    if (limit) {
        if (!set(h, PE_COUNT, 1)) return false;
        for (;;) {
            if (!advance(h) || !get(h, PE_COUNT, &count) ||
                !read_byte(h, PE_AREA_KEY, global(), count, &key) ||
                !read_ref(h, PE_AREA_MEMBER, global(), key, PE_MEMBER, true, &member) ||
                !put_target(h, count, member) || !get(h, PE_COUNT, &count) ||
                !get(h, PE_LIMIT, &limit)) return false;
            if (count == limit) break;
            if (!set(h, PE_COUNT, count+1)) return false;
        }
    }
    return get(h, PE_AREA_COUNT, &count) && set(h, PE_TARGET_COUNT, count) && set(h, PE_READY, 1);
}

static bool duplicate(PeHost *h, uint8_t *found)
{
    uint8_t count, i, same;
    PeRef candidate, previous;
    if (!set(h, PE_FOUND, 0) || !get(h, PE_COUNT, &count) || !set(h, PE_LIMIT, count)) return false;
    if (count) {
        if (!set(h, PE_SCAN, 1)) return false;
        for (;;) {
            if (!advance(h) || !get(h, PE_SCAN, &i) || !target_at(h, i, true, &previous) ||
                !ref(h, PE_CANDIDATE, PE_MEMBER, true, &candidate) ||
                !same_ref(h, previous, candidate, &same) ||
                (same && !set(h, PE_FOUND, 1)) || !get(h, PE_SCAN, &i) ||
                !get(h, PE_LIMIT, &count)) return false;
            if (i == count) break;
            if (!set(h, PE_SCAN, i + 1)) return false;
        }
    }
    return get(h, PE_FOUND, found);
}

static bool mark(PeHost *h)
{
    uint8_t count;
    uint16_t x, y;
    PeRef member;
    return get(h, PE_COUNT, &count) && target_at(h, count, true, &member) &&
           service_word(h, PE_MARK_X, (PeRequest){.object=member}, &x) &&
           get(h, PE_COUNT, &count) && target_at(h, count, true, &member) &&
           service_word(h, PE_MARK_Y, (PeRequest){.object=member, .first=scalar(x)}, &y) &&
           effect(h, PE_MARK_POSITION, (PeRequest){.second=scalar(y)});
}

static bool consume(PeHost *h)
{
    uint8_t left;
    return get(h, PE_REMAINING, &left) && set(h, PE_REMAINING, left-1);
}

static bool collect_multiple(PeHost *h, uint8_t flags)
{
    uint8_t left, count, picked, found, quiet;
    PeRef member;
    if (!set(h, PE_REMAINING, (flags & 3) + 1) || !set(h, PE_COUNT, 0)) return false;
    for (;;) {
        if (!get(h, PE_REMAINING, &left)) return false;
        if (!left) break;
        if (!advance(h) || !select_one(h, PE_PICK_NEXT, &picked)) return false;
        if (!picked) {
            if (!consume(h)) return false;
            continue;
        }
        if (!duplicate(h, &found)) return false;
        if (!found) {
            if (!get(h, PE_COUNT, &count) || !set(h, PE_COUNT, count+1) ||
                !ref(h, PE_CANDIDATE, PE_MEMBER, true, &member) || !get(h, PE_COUNT, &count) ||
                !put_target(h, count, member) || !consume(h)) return false;
        } else {
            if (!get(h, PE_INPUT_FLAG, &quiet)) return false;
            if (quiet) {
                if (!consume(h)) return false;
            } else if (!effect(h, PE_DUPLICATE_TEXT, (PeRequest){0}) ||
                       !effect(h, PE_DUPLICATE_SHOW, (PeRequest){0})) return false;
        }
        if (!mark(h)) return false;
    }
    return get(h, PE_COUNT, &count) && set(h, PE_TARGET_COUNT, count) && (count || output(h, 0));
}

bool pe_collect(PeHost *h)
{
    uint8_t x, y, flags, found;
    PeRef actor, link, target;
    if (!output(h, 1) || !set(h, PE_TARGET_COUNT, 0) || !set(h, PE_READY, 0) ||
        !ref(h, PE_CURRENT, PE_MEMBER, true, &actor) ||
        !service_byte(h, PE_FIRST_X, (PeRequest){.object=actor}, &x) || !set(h, PE_X, x) ||
        !ref(h, PE_CURRENT, PE_MEMBER, true, &actor) ||
        !service_byte(h, PE_FIRST_Y, (PeRequest){.object=actor}, &y) || !set(h, PE_Y, y) ||
        !table_flags(h, &flags)) return false;
    uint8_t mode = flags & 15;
    if (!mode) return ref(h, PE_CURRENT, PE_MEMBER, true, &actor) && single(h, actor);
    if (mode < 8) return collect_multiple(h, flags);
    if (!select_one(h, mode == 15 ? PE_PICK_LINK : PE_PICK_AREA, &found)) return false;
    if (!found) return output(h, 0);
    if (mode == 15) {
        if (!ref(h, PE_CURRENT, PE_MEMBER, false, &actor) ||
            !read_ref(h, PE_OWNER_LINK, actor, 0, PE_LINK, false, &link) ||
            !read_ref(h, PE_LINK_TARGET, link, 0, PE_MEMBER, true, &target)) return false;
        if (target.token) return single(h, target);
    }
    return copy_area(h, mode == 15);
}
