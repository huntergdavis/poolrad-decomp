#include "spells_internal.h"

enum { MARKED = 0x80, SPELL_MASK = 0x7f, SPELL_SLOTS = 21, NO_SELECTION = 0xffff };

static uint8_t member_byte(P2Context *c, P2Field field, int32_t index)
{
    P2Ref member = p2_binding(c, P2_CURRENT_MEMBER);
    return p2_byte(c, field, member, index);
}

static uint8_t spell_descriptor(P2Context *c, P2Field field, uint8_t spell)
{
    return p2_byte(c, field, p2_none(), spell);
}

static uint8_t spell_capacity(P2Context *c, uint8_t row, uint8_t column)
{
    int32_t index = 3 * p2_signed_byte(row) + p2_signed_byte(column);
    return member_byte(c, P2_BOOK_CAPACITY, index);
}

static bool descriptor_matches(P2Context *c, P2Field field, uint8_t selector)
{
    uint8_t index = p2_state(c, P2_BOOK_SCAN_INDEX);
    uint8_t entry = member_byte(c, P2_BOOK_SLOT, index);
    return spell_descriptor(c, field, (uint8_t)(entry & SPELL_MASK)) == selector;
}

bool p2_spell_capacity_remaining(P2Context *c, uint8_t row, uint8_t column, uint16_t *result)
{
    p2_set(c, P2_BOOK_COUNT, 0);
    p2_set(c, P2_BOOK_SCAN_INDEX, 0);
    while (p2_walk(c)) {
        uint8_t index = p2_state(c, P2_BOOK_SCAN_INDEX);
        uint8_t entry = member_byte(c, P2_BOOK_SLOT, index);
        if (entry && descriptor_matches(c, P2_SPELL_COLUMN, column) &&
            descriptor_matches(c, P2_SPELL_ROW, row)) {
            uint8_t count = p2_state(c, P2_BOOK_COUNT);
            p2_set(c, P2_BOOK_COUNT, (uint8_t)(count + 1u));
        }
        index = p2_state(c, P2_BOOK_SCAN_INDEX);
        if (index == SPELL_SLOTS - 1) {
            uint8_t count = p2_state(c, P2_BOOK_COUNT);
            uint8_t capacity = spell_capacity(c, row, column);
            uint16_t remaining = (uint16_t)((int)capacity - count);
            if (!p2_set(c, P2_BOOK_RESULT_LOW, (uint8_t)remaining))
                return false;
            *result = remaining;
            return true;
        }
        p2_set(c, P2_BOOK_SCAN_INDEX, (uint8_t)(index + 1u));
    }
    return false;
}

static bool book_pick(P2Context *c, uint8_t category, uint8_t filter)
{
    P2Reply choice;
    return p2_service(c, P2_PICK_BOOK_SLOT,
                      (P2Request){.option_a = category, .option_b = filter}, &choice)
        && p2_set(c, P2_BOOK_SELECTION, choice.byte);
}

static bool confirm_reset(P2Context *c, P2Label label)
{
    P2Reply answer;
    if (!p2_notice(c, label) ||
        !p2_service(c, P2_ASK_BOOK, (P2Request){.label = label}, &answer))
        return false;
    if (answer.byte == 'N')
        return p2_service(c, P2_RESET_BOOK, (P2Request){.label = label}, 0);
    return (label == P2_MEMORIZE_OPEN || label == P2_SCRIBE_OPEN) ?
           p2_set(c, P2_BOOK_DONE, 1) : true;
}

static bool book_begin(P2Context *c, uint8_t category, P2Label label)
{
    if (!p2_set(c, P2_BOOK_DONE, 0) ||
        !p2_set_word(c, P2_BOOK_SAVED_SELECTION, NO_SELECTION) ||
        !book_pick(c, category, 0) || !p2_set(c, P2_BOOK_DIRTY, 1))
        return false;
    if (p2_state(c, P2_BOOK_CONFIRM) != 0) {
        if (!confirm_reset(c, label))
            return false;
    } else if (!p2_set(c, P2_BOOK_DIRTY, 0)) {
        return false;
    }
    return p2_set_word(c, P2_BOOK_SAVED_SELECTION, NO_SELECTION);
}

static bool book_finish(P2Context *c, uint8_t category, P2Label label)
{
    if (p2_word(c, P2_BOOK_SAVED_SELECTION) != NO_SELECTION) {
        if (!p2_set_word(c, P2_BOOK_SAVED_SELECTION, NO_SELECTION) ||
            !book_pick(c, category, 0))
            return false;
        if (p2_state(c, P2_BOOK_CONFIRM) != 0 && !confirm_reset(c, label))
            return false;
    }
    if (p2_state(c, P2_BOOK_DIRTY) != 0)
        return p2_service(c, P2_BOOK_FINISH, (P2Request){0}, 0);
    return p2_ok(c);
}

static bool book_unavailable(P2Context *c, P2Label label)
{
    return p2_notice(c, label) &&
           p2_service(c, P2_SHOW_STANDARD_NOTICE, (P2Request){.label = label}, 0);
}

static bool queue_selection(P2Context *c)
{
    uint8_t selection = p2_state(c, P2_BOOK_SELECTION);
    uint8_t column = spell_descriptor(c, P2_SPELL_COLUMN, selection);
    selection = p2_state(c, P2_BOOK_SELECTION);
    uint8_t row = spell_descriptor(c, P2_SPELL_ROW, selection);
    P2Reply remaining;
    if (!p2_service(c, P2_BOOK_FIND_CAPACITY,
                    (P2Request){.option_a = column, .option_b = row}, &remaining))
        return false;
    if (remaining.byte == 0)
        return true;

    p2_set(c, P2_BOOK_SCAN_INDEX, 0);
    while (p2_walk(c)) {
        uint8_t index = p2_state(c, P2_BOOK_SCAN_INDEX);
        P2Ref member = p2_binding(c, P2_CURRENT_MEMBER);
        if (p2_byte(c, P2_BOOK_SLOT, member, index) == 0) {
            selection = p2_state(c, P2_BOOK_SELECTION);
            index = p2_state(c, P2_BOOK_SCAN_INDEX);
            member = p2_binding(c, P2_CURRENT_MEMBER);
            return p2_put_byte(c, P2_BOOK_SLOT, member, index, (uint8_t)(selection + MARKED)) &&
                   p2_service(c, P2_BOOK_AFTER_MARK, (P2Request){0}, 0);
        }
        p2_set(c, P2_BOOK_SCAN_INDEX, (uint8_t)(index + 1u));
    }
    return false;
}

bool p2_queue_spell(P2Context *c)
{
    P2Reply admission;
    if (!p2_service(c, P2_OPEN_SPELL_BOOK, (P2Request){.key = 2}, &admission))
        return false;
    if (admission.byte == 0)
        return true;
    if (!book_begin(c, 5, P2_MEMORIZE_OPEN))
        return false;

    while (p2_state(c, P2_BOOK_DONE) == 0 && p2_walk(c)) {
        P2Reply readiness;
        if (!p2_service(c, P2_BOOK_CAN_CONTINUE, (P2Request){0}, &readiness) ||
            !p2_set(c, P2_BOOK_DONE, readiness.byte == 0 ? 1 : 0))
            return false;
        if (p2_state(c, P2_BOOK_DONE)) {
            if (!book_unavailable(c, P2_MEMORIZE_UNAVAILABLE))
                return false;
            continue;
        }
        if (!book_pick(c, 1, 2) || !p2_set(c, P2_BOOK_DIRTY, 1))
            return false;
        if (p2_state(c, P2_BOOK_SELECTION) == 0) {
            if (!p2_set(c, P2_BOOK_DONE, 1))
                return false;
            continue;
        }
        if (!queue_selection(c))
            return false;
    }
    return p2_ok(c) && book_finish(c, 5, P2_MEMORIZE_CLOSE);
}

static bool inventory_begin(P2Context *c)
{
    P2Ref member = p2_binding(c, P2_CURRENT_MEMBER);
    P2Ref head = p2_ref(c, P2_BOOK_INVENTORY_HEAD, member);
    return p2_bind(c, P2_BOOK_INVENTORY_CURSOR, head);
}

static bool inventory_advance(P2Context *c)
{
    P2Ref node = p2_binding(c, P2_BOOK_INVENTORY_CURSOR);
    P2Ref next = p2_ref(c, P2_BOOK_INVENTORY_NEXT, node);
    return p2_bind(c, P2_BOOK_INVENTORY_CURSOR, next);
}

static bool show_book_notice(P2Context *c, P2Label label)
{
    return p2_notice(c, label) &&
           p2_service(c, P2_SHOW_BOOK_NOTICE, (P2Request){.label = label}, 0);
}

static bool find_marked_spell(P2Context *c)
{
    if (!inventory_begin(c) || !p2_set(c, P2_BOOK_INVENTORY_FOUND, 0))
        return false;
    while (p2_walk(c)) {
        P2Ref node = p2_binding(c, P2_BOOK_INVENTORY_CURSOR);
        if (p2_nil(node) || p2_state(c, P2_BOOK_INVENTORY_FOUND))
            return p2_ok(c);
        P2Reply match;
        if (!p2_service(c, P2_INVENTORY_CAN_MATCH, (P2Request){.subject = node}, &match))
            return false;
        if (match.byte) {
            p2_set(c, P2_BOOK_INVENTORY_INDEX, 1);
            while (p2_walk(c)) {
                uint8_t index = p2_state(c, P2_BOOK_INVENTORY_INDEX);
                node = p2_binding(c, P2_BOOK_INVENTORY_CURSOR);
                uint8_t entry = p2_byte(c, P2_BOOK_INVENTORY_SLOT, node, index);
                if (entry & MARKED) {
                    uint8_t selected = p2_state(c, P2_BOOK_SELECTION);
                    if ((entry & SPELL_MASK) == selected &&
                        (!show_book_notice(c, P2_SCRIBE_ALREADY_MARKED) ||
                         !p2_set(c, P2_BOOK_INVENTORY_FOUND, 1)))
                        return false;
                }
                index = p2_state(c, P2_BOOK_INVENTORY_INDEX);
                if (index == 3)
                    break;
                p2_set(c, P2_BOOK_INVENTORY_INDEX, (uint8_t)(index + 1u));
            }
        }
        if (!inventory_advance(c))
            return false;
    }
    return false;
}

static bool mark_inventory_spell(P2Context *c)
{
    uint8_t selected = p2_state(c, P2_BOOK_SELECTION);
    uint8_t column = spell_descriptor(c, P2_SPELL_COLUMN, selected);
    selected = p2_state(c, P2_BOOK_SELECTION);
    uint8_t row = spell_descriptor(c, P2_SPELL_ROW, selected);
    if (spell_capacity(c, row, column) == 0)
        return show_book_notice(c, P2_SCRIBE_NO_CAPACITY);

    if (!inventory_begin(c))
        return false;
    while (p2_walk(c)) {
        P2Ref node = p2_binding(c, P2_BOOK_INVENTORY_CURSOR);
        if (p2_nil(node) || p2_state(c, P2_BOOK_INVENTORY_FOUND))
            return p2_ok(c);

        p2_set(c, P2_BOOK_INVENTORY_INDEX, 1);
        while (p2_walk(c)) {
            uint8_t index = p2_state(c, P2_BOOK_INVENTORY_INDEX);
            uint8_t entry = p2_byte(c, P2_BOOK_INVENTORY_SLOT, node, index);
            if (entry == p2_state(c, P2_BOOK_SELECTION)) {
                if (!p2_put_byte(c, P2_BOOK_INVENTORY_SLOT, node, index,
                                 (uint8_t)(entry | MARKED)) ||
                    !p2_set(c, P2_BOOK_INVENTORY_FOUND, 1))
                    return false;
            }
            index = (uint8_t)(p2_state(c, P2_BOOK_INVENTORY_INDEX) + 1u);
            if (!p2_set(c, P2_BOOK_INVENTORY_INDEX, index))
                return false;
            if (index > 3 || p2_state(c, P2_BOOK_INVENTORY_FOUND))
                break;
        }
        if (!inventory_advance(c))
            return false;
    }
    return false;
}

bool p2_mark_spell_for_scribing(P2Context *c)
{
    P2Reply admission;
    if (!p2_service(c, P2_OPEN_SPELL_BOOK, (P2Request){.key = 3}, &admission))
        return false;
    if (admission.byte == 0)
        return true;
    if (!book_begin(c, 6, P2_SCRIBE_OPEN))
        return false;

    while (p2_state(c, P2_BOOK_DONE) == 0 && p2_walk(c)) {
        if (!book_pick(c, 3, 3))
            return false;
        uint8_t selected = p2_state(c, P2_BOOK_SELECTION);
        if (selected == 0) {
            if (!p2_set(c, P2_BOOK_DONE, 1))
                return false;
            if (p2_state(c, P2_BOOK_CONFIRM) == 0) {
                if (!book_unavailable(c, P2_SCRIBE_UNAVAILABLE))
                    return false;
            } else if (!p2_set(c, P2_BOOK_DIRTY, 1)) {
                return false;
            }
        } else {
            if (!p2_set(c, P2_BOOK_DIRTY, 1))
                return false;
            if (member_byte(c, P2_BOOK_SLOT_STATE, selected)) {
                if (!show_book_notice(c, P2_SCRIBE_KNOWN))
                    return false;
            } else if (!find_marked_spell(c)) {
                return false;
            } else if (!p2_state(c, P2_BOOK_INVENTORY_FOUND) && !mark_inventory_spell(c)) {
                return false;
            }
        }
    }
    return p2_ok(c) && book_finish(c, 6, P2_SCRIBE_CLOSE);
}

bool p2_complete_memorization(P2Context *c, P2Ref member, P2Ref flag, uint8_t *result)
{
    p2_set(c, P2_MEMO_FALLBACK, 0);
    p2_set(c, P2_MEMO_SCAN_INDEX, 0);
    while (p2_walk(c)) {
        uint8_t index = p2_state(c, P2_MEMO_SCAN_INDEX);
        if (index >= SPELL_SLOTS || p2_state(c, P2_MEMO_FALLBACK))
            break;

        uint8_t entry = p2_byte(c, P2_BOOK_SLOT, member, index);
        if (entry & MARKED) {
            if (p2_byte(c, P2_MEMO_COMPLETE, flag, 0) != 0) {
                uint8_t fallback = spell_descriptor(c, P2_SPELL_COLUMN,
                                                    (uint8_t)(entry & SPELL_MASK));
                if (!p2_set(c, P2_MEMO_FALLBACK, fallback))
                    return false;
            } else {
                if (!p2_put_byte(c, P2_BOOK_SLOT, member, index, (uint8_t)(entry - MARKED)) ||
                    !p2_service(c, P2_MEMO_ADVANCE, (P2Request){0}, 0))
                    return false;
                member = p2_binding(c, P2_MEMO_MEMBER);
                if (!p2_service(c, P2_LOAD_NOTICE,
                                (P2Request){.subject = member,
                                            .label = P2_MEMORIZATION_COMPLETE_NOTICE}, 0))
                    return false;
                member = p2_binding(c, P2_MEMO_MEMBER);
                index = p2_state(c, P2_MEMO_SCAN_INDEX);
                uint8_t completed = p2_byte(c, P2_BOOK_SLOT, member, index);
                if (!p2_service(c, P2_MEMO_NOTIFY, (P2Request){.key = completed}, 0))
                    return false;
                flag = p2_binding(c, P2_MEMO_FLAG);
                if (!p2_put_byte(c, P2_MEMO_COMPLETE, flag, 0, 1))
                    return false;
                member = p2_binding(c, P2_MEMO_MEMBER);
                flag = p2_binding(c, P2_MEMO_FLAG);
            }
        }
        index = p2_state(c, P2_MEMO_SCAN_INDEX);
        p2_set(c, P2_MEMO_SCAN_INDEX, (uint8_t)(index + 1u));
    }

    uint8_t fallback = p2_state(c, P2_MEMO_FALLBACK);
    if (!p2_set(c, P2_MEMO_RESULT, fallback))
        return false;
    *result = fallback;
    return true;
}
