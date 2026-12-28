/* OVL_001C_266A: ECL FIND ITEM. No stack arguments.
 * Search each party member's item list for the low byte of operand 1.
 * A match sets DS:6F78 and clears DS:6F79; a miss leaves them at 0 and 1.
 */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6F78 - compare flag byte set on an item match */
/* DS:6F79 - compare flag byte cleared on an item match */

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 16A8)

enum {
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    NEXT_MEMBER_OFF = 0x104,
    NEXT_MEMBER_SEG = 0x106,
    FIRST_ITEM_OFF = 0xC8,
    FIRST_ITEM_SEG = 0xCA,
    NEXT_ITEM_OFF = 0x2A,
    NEXT_ITEM_SEG = 0x2C,
    PR_ITEM_TYPE = 0x2E, /* Resolved: PR_ITEM_TYPE - Item type/table code used as ECL FIND ITEM key. */
    DS_6F78 = 0x6F78,
    SEARCH_KEY = -1,
    MEMBER = -6,
    ITEM = -0xA,
    MATCH_FOUND = -0xB,
};

static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static bool clear_compare_flags(machine *m, cpu *c, uint16_t return_ip)
{
    c->di = DS_6F78;
    push_far_pointer(m, c, c->ds, c->di);
    push_word_arg(m, c, 6);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);
}

static void start_party_scan(machine *m, cpu *c, int member_at)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, member_at, c->ax);
    frame_store16(m, c, member_at + 2, c->dx);
}

static bool frame_has_pointer(machine *m, cpu *c, int pointer_at)
{
    c->ax = frame_word(m, c, pointer_at);
    c->ax = or16(c, c->ax, frame_word(m, c, pointer_at + 2));
    return c->ax != 0;
}

static void next_party_member(machine *m, cpu *c, int member_at)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, member_at),
                            NEXT_MEMBER_OFF, NEXT_MEMBER_SEG);
    frame_store16(m, c, member_at, c->ax);
    frame_store16(m, c, member_at + 2, c->dx);
}

static bool search_continues(machine *m, cpu *c, int cursor_at)
{
    if (!frame_has_pointer(m, c, cursor_at))
        return false;
    uint8_t found = frame_byte(m, c, MATCH_FOUND);
    cmp8(c, found, 0);
    return found == 0;
}

static void load_item_link(machine *m, cpu *c, int record_at,
                           uint16_t offset_field, uint16_t segment_field)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, record_at),
                            offset_field, segment_field);
    frame_store16(m, c, ITEM, c->ax);
    frame_store16(m, c, ITEM + 2, c->dx);
}

static void search_member_items(machine *m, cpu *c)
{
    load_item_link(m, c, MEMBER, FIRST_ITEM_OFF, FIRST_ITEM_SEG);
    while (search_continues(m, c, ITEM)) {
        set_al(c, frame_byte(m, c, SEARCH_KEY));
        c->di = les(m, c, c->ss, frame_address(c, ITEM));
        uint8_t item_byte = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_TYPE));
        cmp8(c, get_al(c), item_byte);
        if (get_al(c) == item_byte) {
            wr8(m, c->ds, PR_IS_COMPARISON_EQUAL, 1);
            wr8(m, c->ds, PR_IS_COMPARISON_UNEQUAL, 0);
            frame_store8(m, c, MATCH_FOUND, 1);
        }
        /* Both lists advance before their next test, even on a match. */
        load_item_link(m, c, ITEM, NEXT_ITEM_OFF, NEXT_ITEM_SEG);
    }
}

static void ovl_001c_266a(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (!load_operands(m, c, 1, 0x2678))
        return;
    frame_store8(m, c, MATCH_FOUND, 0);
    if (!read_slot(m, c, 1, 0x2684))
        return;
    frame_store8(m, c, SEARCH_KEY, get_al(c));

    if (!clear_compare_flags(m, c, 0x2698))
        return;
    wr8(m, c->ds, PR_IS_COMPARISON_UNEQUAL, 1);

    start_party_scan(m, c, MEMBER);
    while (search_continues(m, c, MEMBER)) {
        search_member_items(m, c);
        next_party_member(m, c, MEMBER);
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_find_ecl_item_in_party_and_set_compare_flags, 0x266Au, ovl_001c_266a)
