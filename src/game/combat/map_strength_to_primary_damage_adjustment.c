/* RES_00BA_1325: map the byte returned by 11EA for a far character pointer
 * (BP+6) to an adjustment. Both 0000 and 0BB8 sign-extend the returned AL
 * and add it to character byte +119h. A zero +AAh leaves the adjustment zero. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(11EA)

enum {
    CHARACTER = 6,
    ADJUSTMENT = -1,
    RANGE_INPUT = -2,
    PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED = 0xAA, /* byte enabling the adjustment when nonzero */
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

static void map_adjustment(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, RANGE_INPUT));
    if (al_in_range(c, 1, 2)) {
        frame_store8(m, c, ADJUSTMENT, 0xFE); /* -2 */
    } else if (al_in_range(c, 3, 5)) {
        frame_store8(m, c, ADJUSTMENT, 0xFF); /* -1 */
    } else if (al_equals(c, 16)) {
        frame_store8(m, c, ADJUSTMENT, 1);
    } else if (al_in_range(c, 17, 19)) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RANGE_INPUT));
        c->ax = sub16(c, c->ax, 16);
        frame_store8(m, c, ADJUSTMENT, get_al(c));
    } else if (al_in_range(c, 20, 29)) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RANGE_INPUT));
        c->ax = sub16(c, c->ax, 17);
        frame_store8(m, c, ADJUSTMENT, get_al(c));
    } else if (al_equals(c, 30)) {
        frame_store8(m, c, ADJUSTMENT, 14);
    }
}

static void res_00ba_1325(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store8(m, c, ADJUSTMENT, 0);

    /* Resolved: map_strength_with_suffix - takes the far character pointer; AL selects a range */
    push_frame_far_pointer(m, c, CHARACTER);
    if (!call_near_11EA(m, c, 0x1339))
        return;
    frame_store8(m, c, RANGE_INPUT, get_al(c));

    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint8_t enabled = rd8(m, c->es, (uint16_t)(c->di + PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED));
    cmp8(c, enabled, 0);
    if (enabled != 0)
        map_adjustment(m, c);

    set_al(c, frame_byte(m, c, ADJUSTMENT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_map_strength_to_primary_damage_adjustment, 0x1325u, res_00ba_1325)
