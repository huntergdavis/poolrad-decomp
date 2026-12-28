#include "internal.h"

bool pc_memorized(PcHost *h)
{
    PcRef target;
    uint8_t available, choice, alternate, found;
    if (!set(h, PC_SELECTION_FOUND, 0) || !write_word(h, PC_SELECTION, global(), 0, UINT16_MAX) ||
        !write_ref(h, PC_FIRST_TARGET, (PcRef){0, PC_TARGET}) ||
        !service_byte(h, PC_MEM_AVAILABLE, (PcRequest){.first = scalar(1)}, &available))
        return false;
    if (available) {
        do {
            if (!advance(h) || !service_byte(h, PC_MEM_CHOOSE, (PcRequest){.first = scalar(0), .second = scalar(1)}, &choice) ||
                !set(h, PC_LOCAL_KEY, choice) || !get(h, PC_LOCAL_KEY, &choice))
                return false;
            if (choice) {
                if (!set(h, PC_SELECTION_FOUND, 1) || !effect(h, PC_MEM_OPEN, (PcRequest){0}) ||
                    !effect(h, PC_MEM_CLEAR, (PcRequest){0}) || !get(h, PC_LOCAL_KEY, &choice) ||
                    !effect(h, PC_MEM_SELECT, (PcRequest){.key = scalar(choice)}) ||
                    !write_word(h, PC_SELECTION, global(), 0, UINT16_MAX))
                    return false;
            } else {
                if (!get(h, PC_OTHER_KEY, &alternate))
                    return false;
                if (alternate) {
                    if (!set(h, PC_SELECTION_FOUND, 1))
                        return false;
                } else if (!ref(h, PC_LIVE_MEMBER, PC_MEMBER, true, &target) ||
                           !effect(h, PC_MEM_NOTICE, (PcRequest){.object = target}) ||
                           !effect(h, PC_MEM_SHOW, (PcRequest){.first = scalar(10), .second = scalar(1)})) {
                    return false;
                }
            }
            if (!get(h, PC_LOCAL_KEY, &choice))
                return false;
        } while (choice);
    }
    return get(h, PC_SELECTION_FOUND, &found) && (!found || effect(h, PC_MEM_DISPATCH, (PcRequest){0}));
}

bool pc_menu(PcHost *h)
{
    PcRef flag, member;
    uint8_t done, key, pass, allowed;
    if (!set(h, PC_LOCAL_KEY, 0x20))
        return false;
    for (;;) {
        if (!advance(h) || !ref(h, PC_CALL_RECORD, PC_FLAG, false, &flag) ||
            !read_byte(h, PC_FLAG_VALUE, flag, 0, &done))
            return false;
        if (done)
            return true;
        if (!get(h, PC_LOCAL_KEY, &key) ||
            !service_byte(h, PC_MENU_ALLOWED, (PcRequest){.key = scalar(key)}, &allowed))
            return false;
        if (!allowed)
            return true;
        if (!effect(h, PC_MENU_TEXT, (PcRequest){0}) || !service_byte(h, PC_MENU_KEY, (PcRequest){0}, &key) ||
            !set(h, PC_LOCAL_KEY, key) || !get(h, PC_OTHER_KEY, &pass) || !get(h, PC_LOCAL_KEY, &key))
            return false;
        if (pass) {
            if (!effect(h, PC_MENU_FORWARD, (PcRequest){.key = scalar(key)}) ||
                !ref(h, PC_LIVE_MEMBER, PC_MEMBER, true, &member) ||
                !effect(h, PC_MENU_REFRESH, (PcRequest){.object = member}))
                return false;
        } else if (key == 'R') {
            if (!ref(h, PC_CALL_RECORD, PC_FLAG, true, &flag) ||
                !effect(h, PC_MENU_COMMAND, (PcRequest){.key = scalar(key), .object = flag}))
                return false;
        } else if (key == 'C' || key == 'M' || key == 'S' || key == 'D') {
            if (!effect(h, PC_MENU_COMMAND, (PcRequest){.key = scalar(key)}))
                return false;
        }
    }
}

static bool process_slot(PcHost *h, PcRef item, uint8_t slot)
{
    PcRef flag, record;
    uint8_t spell, scan;
    if (!read_byte(h, PC_ITEM_SPELL_SLOT, item, slot, &spell))
        return false;
    if (spell <= 128)
        return true;
    if (!ref(h, PC_CALL_ACTOR, PC_FLAG, false, &flag) || !read_byte(h, PC_FLAG_VALUE, flag, 0, &scan))
        return false;
    if (scan)
        return read_byte(h, PC_ITEM_TABLE, global(), (uint8_t)(spell & 127), &spell) &&
               set(h, PC_MATCH_FOUND, spell);
    if (!set(h, PC_SCRIBE_CODE, (uint8_t)(spell & 127)) ||
        !get(h, PC_SCRIBE_CODE, &spell) || !ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) ||
        !write_byte(h, PC_SCRIBE_MARK, record, spell, 1) ||
        !ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) || !ref(h, PC_LOCAL_ITEM, PC_ITEM, true, &item) ||
        !get(h, PC_SCRIBE_CODE, &spell) ||
        !effect(h, PC_SCRIBE_APPLY, (PcRequest){.object = record, .other = item, .key = scalar(spell)}) ||
        !effect(h, PC_SCRIBE_RESET, (PcRequest){.first = scalar(0)}) ||
        !ref(h, PC_CALL_RECORD, PC_RECORD, true, &record) ||
        !effect(h, PC_SCRIBE_TEXT, (PcRequest){.object = record}) || !get(h, PC_SCRIBE_CODE, &spell) ||
        !effect(h, PC_SCRIBE_SHOW, (PcRequest){.key = scalar(spell)}))
        return false;
    return ref(h, PC_CALL_ACTOR, PC_FLAG, false, &flag) && write_byte(h, PC_FLAG_VALUE, flag, 0, 1);
}

bool pc_scribe(PcHost *h, PcScalar *result)
{
    PcRef record, item;
    uint8_t found, accepted, slot;
    if (!set(h, PC_MATCH_FOUND, 0) || !ref(h, PC_CALL_RECORD, PC_RECORD, false, &record) ||
        !read_ref(h, PC_FIRST_ITEM, record, 0, PC_ITEM, true, &item) || !write_ref(h, PC_LOCAL_ITEM, item))
        return false;
    for (;;) {
        if (!advance(h) || !ref(h, PC_SCRIBE_CURSOR_TEST, PC_ITEM, true, &item))
            return false;
        if (!item.token)
            break;
        if (!get(h, PC_MATCH_FOUND, &found))
            return false;
        if (found)
            break;
        if (!set(h, PC_TAG_INDEX, 1) || !service_byte(h, PC_SCRIBE_TEST, (PcRequest){.object = item}, &accepted))
            return false;
        if (accepted) {
            for (;;) {
                if (!advance(h) || !get(h, PC_TAG_INDEX, &slot) || !get(h, PC_MATCH_FOUND, &found))
                    return false;
                if (slot > 3 || found)
                    break;
                if (!ref(h, PC_LOCAL_ITEM, PC_ITEM, false, &item) || !process_slot(h, item, slot) ||
                    !get(h, PC_TAG_INDEX, &slot) || !set(h, PC_TAG_INDEX, (uint8_t)(slot + 1)))
                    return false;
            }
        }
        if (!ref(h, PC_LOCAL_ITEM, PC_ITEM, false, &item) ||
            !read_ref(h, PC_NEXT_ITEM, item, 0, PC_ITEM, true, &item) || !write_ref(h, PC_LOCAL_ITEM, item))
            return false;
    }
    if (!get(h, PC_MATCH_FOUND, &found) || !set(h, PC_SCRIBE_RESULT, found) || !get(h, PC_SCRIBE_RESULT, &found))
        return false;
    *result = scalar(found);
    return true;
}
