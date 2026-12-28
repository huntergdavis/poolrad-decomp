/* OVL_006A_025C: Count nonzero live-member entries matching both descriptor bytes.
 * The low bytes of the words at BP+6 and BP+8 select a row and column.
 * Return the zero-extended capacity byte minus the count in AX; AL is the low
 * byte of that word difference, even when the subtraction borrows. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_ROW = 6, ARG_COLUMN = 8,
    RESULT_LOW = -1, MATCH_COUNT = -2, INDEX = -3,

    PR_CHARACTER_SPELL_SLOTS_BASE = 0x17, /* Resolved: PR_CHARACTER_SPELL_SLOTS_BASE - Active character's 21 spell-slot byte base for occupancy count against capacity. */
    PR_CHARACTER_SPELL_CAPACITY_BASE = 0xB1, /* Resolved: PR_CHARACTER_SPELL_CAPACITY_BASE - Indexed live-character spell-slot capacity byte before selected occupancy subtraction. */
    PR_DESCRIPTOR_ROW = 0x31FA, /* Resolved: PR_DESCRIPTOR_ROW - descriptor byte compared with the row selector */
    PR_DESCRIPTOR_COLUMN = 0x31FB, /* Resolved: PR_DESCRIPTOR_COLUMN - descriptor byte compared with the column selector */
};

/* Each access reloads both the index and the live member's far pointer. */
static uint16_t live_entry_offset(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + PR_CHARACTER_SPELL_SLOTS_BASE);
}

/* AL's low seven bits select a 16-byte descriptor. */
static void load_descriptor_byte(machine *m, cpu *c, uint16_t column)
{
    set_al(c, and8(c, get_al(c), 0x7F));
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + column)));
}

static bool descriptor_matches(machine *m, cpu *c, uint16_t column, int selector_slot)
{
    uint16_t offset = live_entry_offset(m, c, INDEX);
    set_al(c, rd8(m, c->es, offset));
    load_descriptor_byte(m, c, column);

    uint8_t selector = frame_byte(m, c, selector_slot);
    cmp8(c, get_al(c), selector);
    return get_al(c) == selector;
}

static bool entry_matches(machine *m, cpu *c)
{
    /* Test the unmasked byte: 0x80 still selects descriptor zero. */
    uint16_t offset = live_entry_offset(m, c, INDEX);
    uint8_t entry = rd8(m, c->es, offset);
    cmp8(c, entry, 0);
    if (entry == 0)
        return false;
    return descriptor_matches(m, c, PR_DESCRIPTOR_COLUMN, ARG_COLUMN) &&
           descriptor_matches(m, c, PR_DESCRIPTOR_ROW, ARG_ROW);
}

static void count_matches(machine *m, cpu *c)
{
    frame_store8(m, c, MATCH_COUNT, 0);
    frame_store8(m, c, INDEX, 0);
    for (;;) {
        if (entry_matches(m, c))
            frame_store8(m, c, MATCH_COUNT, inc8(c, frame_byte(m, c, MATCH_COUNT)));

        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, 20);
        if (index == 20)
            return;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }
}

static void load_capacity(machine *m, cpu *c)
{
    /* Sign-extend both selectors for address arithmetic, not for matching. */
    set_al(c, frame_byte(m, c, ARG_COLUMN));
    cbw(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, ARG_ROW));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);

    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->dx);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_SPELL_CAPACITY_BASE)));
}

static void ovl_006a_025c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    count_matches(m, c);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, MATCH_COUNT));
    c->cx = c->ax;
    load_capacity(m, c);
    c->ax = sub16(c, c->ax, c->cx);
    frame_store8(m, c, RESULT_LOW, get_al(c));
    set_al(c, frame_byte(m, c, RESULT_LOW));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_subtract_matching_spell_slots_from_capacity, 0x025Cu, ovl_006a_025c)
