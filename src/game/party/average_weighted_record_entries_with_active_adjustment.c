/* OVL_006C_408C: weight the positive signed entries of a far record, from
 * index zero through the iteration whose live index equals seven. Adjust
 * the wrapping byte total using +3F31 on the live member. AL returns
 * the low quotient byte or 1 on the negative-adjustment clamp path. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(3F31)

enum {
    RECORD_ARG = 6, SAVED_RECORD = -9,
    INDEX = -5, ADJUSTMENT = -4, TOTAL = -3, COUNT = -2, RESULT = -1,
    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96, /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed argument-character level-slot bytes feeding weighted positive-slot sum. */
};

/* Both the signed byte index and the far pointer are live frame data. */
static uint8_t read_record_entry(machine *m, cpu *c, int record, int index)
{
    set_al(c, frame_byte(m, c, index));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE));
}

static bool advance_record_index(machine *m, cpu *c, int index)
{
    uint8_t current = frame_byte(m, c, index);
    cmp8(c, current, 7);
    if (current == 7)
        return false;
    frame_store8(m, c, index, inc8(c, frame_byte(m, c, index)));
    return true;
}

/* AX holds the sign-extended entry. Indices 4 and 7 add one before scaling. */
static void weight_entry(cpu *c, uint8_t index)
{
    switch (index) {
    case 0:
    case 1:
    case 4:
        if (index == 4)
            c->ax = inc16(c, c->ax);
        set_cl(c, 3);
        c->ax = shl16(c, c->ax, get_cl(c));
        break;
    case 2:
    case 3:
        c->dx = 10;
        mul16(c, c->dx);
        break;
    case 5:
    case 7:
        if (index == 7)
            c->ax = inc16(c, c->ax);
        c->ax = shl16(c, c->ax, 1);
        c->ax = shl16(c, c->ax, 1);
        break;
    case 6:
        /* Six times the entry: preserve twice the value in SI. */
        c->ax = shl16(c, c->ax, 1);
        c->si = c->ax;
        c->ax = shl16(c, c->ax, 1);
        c->ax = add16(c, c->ax, c->si);
        break;
    }
}

static void add_weighted_entry(machine *m, cpu *c)
{
    frame_store8(m, c, COUNT, inc8(c, frame_byte(m, c, COUNT)));
    set_al(c, frame_byte(m, c, INDEX));

    /* The original compares successive indices before rereading the entry. */
    for (uint8_t index = 0; index <= 7; ++index) {
        cmp8(c, get_al(c), index);
        if (get_al(c) != index)
            continue;
        set_al(c, read_record_entry(m, c, SAVED_RECORD, INDEX));
        cbw(c);
        weight_entry(c, index);
        frame_store8(m, c, TOTAL, add8(c, frame_byte(m, c, TOTAL), get_al(c)));
        return;
    }
}

static bool clamp_to_one(machine *m, cpu *c)
{
    uint8_t adjustment = frame_byte(m, c, ADJUSTMENT);
    cmp8(c, adjustment, 0);
    if ((int8_t)adjustment >= 0)
        return false;

    /* For a negative adjustment, compare total with count + abs(adjustment). */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, COUNT));
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, ADJUSTMENT));
    cbw(c);
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TOTAL));
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax <= (int16_t)c->dx;
}

static void store_adjusted_average(machine *m, cpu *c)
{
    frame_store8(m, c, ADJUSTMENT, get_al(c));
    if (clamp_to_one(m, c)) {
        frame_store8(m, c, TOTAL, 1);
        return;
    }

    /* Add the sign-extended adjustment to the zero-extended byte total. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, COUNT));
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, ADJUSTMENT));
    cbw(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TOTAL));
    c->ax = add16(c, c->ax, c->dx);
    cwd(c);
    /* The original stops with a divide error when count is 0; dos16.h does not model that. */
    idiv16(c, c->cx);
    frame_store8(m, c, TOTAL, get_al(c));
}

static void ovl_006c_408c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_ARG));
    frame_store16(m, c, SAVED_RECORD, c->di);
    frame_store16(m, c, SAVED_RECORD + 2, c->es);
    frame_store8(m, c, COUNT, 0);
    frame_store8(m, c, TOTAL, 0);

    frame_store8(m, c, INDEX, 0);
    do {
        uint8_t entry = read_record_entry(m, c, SAVED_RECORD, INDEX);
        cmp8(c, entry, 0);
        if ((int8_t)entry > 0)
            add_weighted_entry(m, c);
    } while (advance_record_index(m, c, INDEX));

    /* +3F31 returns the record/table sum in AL; here that byte is signed. */
    push_live_member(m, c);
    if (!call_near_3F31(m, c, 0x41C4))
        return;
    store_adjusted_average(m, c);
    set_al(c, frame_byte(m, c, TOTAL));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_average_weighted_record_entries_with_active_adjustment, 0x408Cu, ovl_006c_408c)
