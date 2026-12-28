/* OVL_006C_3FB3: sum the positive signed entries of a far record, from
 * index zero through the iteration whose live index equals seven. Adjust
 * the wrapping byte total using +3F31 on the argument record. AL returns
 * the low quotient byte or 1 on the negative-adjustment clamp path. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(3F31)

enum {
    RECORD_ARG = 6, SAVED_RECORD = -9,
    INDEX = -5, TOTAL = -4, ADJUSTMENT = -3, COUNT = -2, RESULT = -1,
    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96, /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed character level-slot bytes feeding the positive-slot count and byte sum. */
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

static void add_tier_entry(machine *m, cpu *c)
{
    set_al(c, read_record_entry(m, c, SAVED_RECORD, INDEX));
    frame_store8(m, c, TOTAL, add8(c, frame_byte(m, c, TOTAL), get_al(c)));
    frame_store8(m, c, COUNT, inc8(c, frame_byte(m, c, COUNT)));

    /* Positive entries at indices 4 and 7 each contribute one extra unit. */
    set_al(c, frame_byte(m, c, INDEX));
    cmp8(c, get_al(c), 4);
    if (get_al(c) != 4) {
        cmp8(c, get_al(c), 7);
        if (get_al(c) != 7)
            return;
    }
    frame_store8(m, c, TOTAL, inc8(c, frame_byte(m, c, TOTAL)));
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

static void ovl_006c_3fb3(machine *m, cpu *c)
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
            add_tier_entry(m, c);
    } while (advance_record_index(m, c, INDEX));

    /* +3F31 returns the record/table sum in AL; here that byte is signed. */
    push_frame_far_pointer(m, c, RECORD_ARG);
    if (!call_near_3F31(m, c, 0x401B))
        return;
    store_adjusted_average(m, c);
    set_al(c, frame_byte(m, c, TOTAL));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_average_positive_record_entries_with_input_adjustment, 0x3FB3u, ovl_006c_3fb3)
