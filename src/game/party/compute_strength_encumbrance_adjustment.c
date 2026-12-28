/* RES_00BA_13AB: pass the far record pointer at BP+6 to 11EA and map its
 * unsigned AL to a word in AX. Unmatched inputs give zero.
 * Resolved: compute_strength_encumbrance_adjustment - the scale has fixed and linearly increasing ranges. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(11EA)

enum {
    RECORD_PTR = 6,
    RESULT_WORD = -2,
    RANGE_INPUT = -3,
};

/* The upper comparison only runs if the unsigned byte reaches the lower bound. */
static bool al_in_range(cpu *c, uint8_t low, uint8_t high)
{
    cmp8(c, get_al(c), low);
    if (get_al(c) < low)
        return false;
    cmp8(c, get_al(c), high);
    return get_al(c) <= high;
}

static bool al_equals(cpu *c, uint8_t value)
{
    cmp8(c, get_al(c), value);
    return get_al(c) == value;
}

static uint16_t scaled_word(machine *m, cpu *c, uint16_t low, uint16_t step, uint16_t base)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RANGE_INPUT));
    c->ax = sub16(c, c->ax, low);
    c->dx = step;
    mul16(c, c->dx);
    c->ax = add16(c, c->ax, base);
    return c->ax;
}

static uint16_t map_word(machine *m, cpu *c, bool first_range)
{
    if (first_range)
        return 0xFEA2;
    if (al_in_range(c, 4, 5))
        return 0xFF06;
    if (al_in_range(c, 6, 7))
        return 0xFF6A;
    if (al_in_range(c, 12, 13))
        return 100;
    if (al_in_range(c, 14, 15))
        return 200;
    if (al_equals(c, 16))
        return 350;
    if (al_in_range(c, 17, 21))
        return scaled_word(m, c, 17, 250, 500);
    if (al_in_range(c, 22, 26))
        return scaled_word(m, c, 22, 1000, 2000);
    if (al_equals(c, 27))
        return 7500;
    if (al_in_range(c, 28, 30))
        return scaled_word(m, c, 28, 3000, 9000);

    c->ax = xor16(c, c->ax, c->ax);
    return c->ax;
}

static void res_00ba_13ab(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);

    /* Resolved: map_strength_with_suffix - takes the far record pointer; AL selects a range */
    push_frame_far_pointer(m, c, RECORD_PTR);
    if (!call_near_11EA(m, c, 0x13BB))
        return;
    frame_store8(m, c, RANGE_INPUT, get_al(c));
    set_al(c, frame_byte(m, c, RANGE_INPUT));
    bool first_range = al_in_range(c, 1, 3);
    if (m->status != PR_DOS16_OK)
        return;

    frame_store16(m, c, RESULT_WORD, map_word(m, c, first_range));
    c->ax = frame_word(m, c, RESULT_WORD);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_compute_strength_encumbrance_adjustment, 0x13ABu, res_00ba_13ab)
