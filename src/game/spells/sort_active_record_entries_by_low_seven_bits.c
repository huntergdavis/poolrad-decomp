/* OVL_006A_0824: Sort the live member's list at +17 in place, with no arguments.
 * Compare low seven bits unsigned, swapping whole bytes into ascending order.
 * The inner scan ends at live index 20 and the outer at 19; writes can alias
 * either counter. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    OUTER_INDEX = -1, INNER_INDEX = -2, SAVED_ENTRY = -3,
    FIELD_17 = 0x17, /* UNKNOWN: FIELD_17 - start of the record's tagged byte list */
    LAST_ENTRY = 20,
};

/* Each access reloads both the index and the live member's far pointer. */
static uint16_t live_entry_offset(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + FIELD_17);
}

static void load_sort_key(machine *m, cpu *c, int index_slot)
{
    uint16_t offset = live_entry_offset(m, c, index_slot);
    set_al(c, rd8(m, c->es, offset));
    set_al(c, and8(c, get_al(c), 0x7F));
}

static void swap_entries(machine *m, cpu *c)
{
    uint16_t offset = live_entry_offset(m, c, OUTER_INDEX);
    set_al(c, rd8(m, c->es, offset));
    frame_store8(m, c, SAVED_ENTRY, get_al(c));

    offset = live_entry_offset(m, c, INNER_INDEX);
    set_dl(c, rd8(m, c->es, offset));
    offset = live_entry_offset(m, c, OUTER_INDEX);
    wr8(m, c->es, offset, get_dl(c));

    set_dl(c, frame_byte(m, c, SAVED_ENTRY));
    offset = live_entry_offset(m, c, INNER_INDEX);
    wr8(m, c->es, offset, get_dl(c));
}

static void scan_suffix(machine *m, cpu *c)
{
    /* Include the outer position itself in the comparisons. */
    set_al(c, frame_byte(m, c, OUTER_INDEX));
    cmp8(c, get_al(c), LAST_ENTRY);
    if (get_al(c) > LAST_ENTRY)
        return;

    frame_store8(m, c, INNER_INDEX, get_al(c));
    for (;;) {
        load_sort_key(m, c, INNER_INDEX);
        set_dl(c, get_al(c));
        load_sort_key(m, c, OUTER_INDEX);
        cmp8(c, get_al(c), get_dl(c));
        if (get_al(c) > get_dl(c))
            swap_entries(m, c);

        uint8_t inner = frame_byte(m, c, INNER_INDEX);
        cmp8(c, inner, LAST_ENTRY);
        if (inner == LAST_ENTRY)
            return;
        frame_store8(m, c, INNER_INDEX, inc8(c, frame_byte(m, c, INNER_INDEX)));
    }
}

static void ovl_006a_0824(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, OUTER_INDEX, 0);
    for (;;) {
        scan_suffix(m, c);
        uint8_t outer = frame_byte(m, c, OUTER_INDEX);
        cmp8(c, outer, LAST_ENTRY - 1);
        if (outer == LAST_ENTRY - 1)
            break;
        frame_store8(m, c, OUTER_INDEX, inc8(c, frame_byte(m, c, OUTER_INDEX)));
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_sort_active_record_entries_by_low_seven_bits, 0x0824u, ovl_006a_0824)
