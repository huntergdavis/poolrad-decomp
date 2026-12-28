/* RES_00BA_1168: map byte +13 of the far record at BP+6 to a result in AL. */
/* Resolved: map_dexterity_to_combat_adjustment - six unsigned ranges select a byte; all other inputs give zero. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_RECORD = 6,
    LOCAL_RESULT = -1,
    LOCAL_INPUT = -2,
    PR_CHARACTER_DEXTERITY = 0x13, /* byte tested against the six input ranges */
};

/* Compare the upper bound only when the unsigned lower-bound test passes. */
static bool al_in_unsigned_range(cpu *c, uint8_t low, uint8_t high)
{
    cmp8(c, get_al(c), low);
    if (get_al(c) < low)
        return false;
    cmp8(c, get_al(c), high);
    return get_al(c) <= high;
}

static uint8_t subtract_from_input(machine *m, cpu *c, uint16_t amount)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_INPUT));
    c->ax = sub16(c, c->ax, amount);
    return get_al(c);
}

static uint8_t map_input_byte(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOCAL_INPUT));
    if (al_in_unsigned_range(c, 0, 2))
        return 0xFC;
    if (al_in_unsigned_range(c, 3, 5))
        return subtract_from_input(m, c, 6);
    if (al_in_unsigned_range(c, 16, 18))
        return subtract_from_input(m, c, 15);
    if (al_in_unsigned_range(c, 19, 20))
        return 3;
    if (al_in_unsigned_range(c, 21, 23))
        return 4;
    if (al_in_unsigned_range(c, 24, 25))
        return 5;
    return 0;
}

static void res_00ba_1168(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_DEXTERITY);
    frame_store8(m, c, LOCAL_INPUT, get_al(c));
    frame_store8(m, c, LOCAL_RESULT, map_input_byte(m, c));
    set_al(c, frame_byte(m, c, LOCAL_RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_map_dexterity_to_combat_adjustment, 0x1168u, res_00ba_1168)
