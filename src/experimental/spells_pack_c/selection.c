#include "internal.h"

static bool choice_member(PcHost *h, PcLabel phase, uint8_t key, uint8_t *found)
{
    return service_byte(h, PC_CHOICE_MEMBER, (PcRequest){.label = phase, .key = scalar(key)}, found);
}

static bool choice_layout(PcHost *h)
{
    PcRef position;
    uint8_t mode, found, height;
    uint16_t value;
    if (!get(h, PC_MODE, &mode))
        return false;
    if (mode >= 1 && mode <= 4) {
        if (!effect(h, PC_CHOICE_COPY, (PcRequest){.label = PC_PRIMARY, .key = scalar(mode)}))
            return false;
    } else if (!set(h, PC_PRIMARY_TEXT, 0)) {
        return false;
    }
    if (!get(h, PC_MODE, &mode) || !choice_member(h, PC_PRIMARY, mode, &found))
        return false;
    if (found) {
        if (!set(h, PC_SECONDARY_TEXT, 0))
            return false;
    } else if (!effect(h, PC_CHOICE_COPY, (PcRequest){.label = PC_SECONDARY})) {
        return false;
    }
    if (!get(h, PC_MODE, &mode) || !set(h, PC_BOX_HEIGHT, mode == 2 ? 15 : 22) ||
        !set(h, PC_BOX_SELECT, (uint8_t)(mode != 4)) || !set(h, PC_BOX_ACTIVE, 0) ||
        !ref(h, PC_CALL_RECORD, PC_POSITION, false, &position) ||
        !read_word(h, PC_POSITION_VALUE, position, 0, &value))
        return false;
    if (value & 0x8000u) {
        if (!get(h, PC_BOX_HEIGHT, &height) ||
            !effect(h, PC_CHOICE_BOX_TEXT, (PcRequest){.first = scalar(height)}) ||
            !effect(h, PC_CHOICE_BOX, (PcRequest){0}) || !set(h, PC_BOX_ACTIVE, 1) ||
            !ref(h, PC_CALL_RECORD, PC_POSITION, false, &position) ||
            !write_word(h, PC_POSITION_VALUE, position, 0, 0))
            return false;
    }
    return get(h, PC_MODE, &mode) && ((mode != 4 && mode != 1) || set(h, PC_BOX_ACTIVE, 1));
}

static bool count_choices(PcHost *h)
{
    PcRef cursor, picked;
    uint8_t match, hidden, count;
    if (!ref(h, PC_ENTRY_LIST, PC_ITEM, true, &cursor) || !write_ref(h, PC_ENTRY_CURSOR, cursor) ||
        !set(h, PC_CHOICE_COUNT, 0))
        return false;
    for (;;) {
        if (!advance(h) || !ref(h, PC_ENTRY_CURSOR, PC_ITEM, true, &cursor) ||
            !ref(h, PC_PICKED, PC_ITEM, true, &picked) || !same_ref(h, cursor, picked, &match))
            return false;
        if (match)
            return true;
        if (!role(h, cursor, PC_ITEM, false) || !read_byte(h, PC_ENTRY_HIDE, cursor, 0, &hidden))
            return false;
        if (!hidden && (!get(h, PC_CHOICE_COUNT, &count) || !set(h, PC_CHOICE_COUNT, (uint8_t)(count + 1))))
            return false;
        if (!ref(h, PC_ENTRY_CURSOR, PC_ITEM, false, &cursor) ||
            !read_ref(h, PC_NEXT_ITEM, cursor, 0, PC_ITEM, true, &cursor) || !write_ref(h, PC_ENTRY_CURSOR, cursor))
            return false;
    }
}

bool pc_choice(PcHost *h, PcScalar *result)
{
    PcRef position, picked;
    uint8_t key, again, height, mode, selection, count, found;
    if (!choice_layout(h) || !write_ref(h, PC_PICKED, (PcRef){0, PC_ITEM}))
        return false;
    do {
        if (!advance(h) || !ref(h, PC_CALL_RECORD, PC_POSITION, true, &position) ||
            !get(h, PC_BOX_HEIGHT, &height) || !get(h, PC_BOX_SELECT, &selection) ||
            !service_byte(h, PC_CHOICE_PICK, (PcRequest){.object = position, .first = scalar(height), .second = scalar(selection)}, &key) ||
            !set(h, PC_LOCAL_KEY, key) || !get(h, PC_LOCAL_KEY, &key) || !choice_member(h, PC_SECONDARY, key, &again))
            return false;
    } while (again);
    if (!count_choices(h) || !get(h, PC_LOCAL_KEY, &key) || !choice_member(h, PC_TERTIARY, key, &found))
        return false;
    key = 0;
    if (found && (!get(h, PC_CHOICE_COUNT, &count) || !read_byte(h, PC_CHOICE_TABLE, global(), count, &key)))
        return false;
    if (!set(h, PC_CHOICE_BYTE, key) || !get(h, PC_MODE, &mode))
        return false;
    if (mode == 3 && (!get(h, PC_CHOICE_COUNT, &count) ||
                      !read_ref(h, PC_POINTER_TABLE, global(), count, PC_ITEM, true, &picked) ||
                      !write_ref(h, PC_CHOICE_POINTER, picked)))
        return false;
    if (!effect(h, PC_CHOICE_RELEASE, (PcRequest){0}) || !get(h, PC_CHOICE_BYTE, &key))
        return false;
    *result = scalar(key);
    return true;
}
