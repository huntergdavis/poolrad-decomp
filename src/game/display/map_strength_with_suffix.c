/* RES_00BA_11EA: map byte +10 of the far record at BP+6 to a byte in AL.
 * Input 18 splits into six values; 19 through 25 shift up by five.
 * Inputs outside the handled ranges return the existing byte at BP-1. */
/* Resolved: map_strength_with_suffix - the caller at 1282 uses this result in another range test. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_RECORD = 6,
    LOCAL_RESULT = -1,
    /* Resolved: PR_CHARACTER_STRENGTH - Character Strength byte mapped with an 18-only suffix.
 */
    PR_CHARACTER_STRENGTH = 0x10,
    /* Byte consulted only for +10 equal to 18. The six cases partition
     * 0 through 100; a legal range is not established. */
    PR_CHARACTER_STRENGTH_SUFFIX = 0x16,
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

static void split_value_18(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_STRENGTH_SUFFIX);
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        frame_store8(m, c, LOCAL_RESULT, 18);
    else if (al_in_unsigned_range(c, 1, 50))
        frame_store8(m, c, LOCAL_RESULT, 19);
    else if (al_in_unsigned_range(c, 51, 75))
        frame_store8(m, c, LOCAL_RESULT, 20);
    else if (al_in_unsigned_range(c, 76, 90))
        frame_store8(m, c, LOCAL_RESULT, 21);
    else if (al_in_unsigned_range(c, 91, 99))
        frame_store8(m, c, LOCAL_RESULT, 22);
    else {
        cmp8(c, get_al(c), 100);
        if (get_al(c) == 100)
            frame_store8(m, c, LOCAL_RESULT, 23);
    }
}

static void map_record_byte(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_STRENGTH);
    if (al_in_unsigned_range(c, 0, 17)) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_STRENGTH);
        frame_store8(m, c, LOCAL_RESULT, get_al(c));
        return;
    }

    cmp8(c, get_al(c), 18);
    if (get_al(c) == 18) {
        split_value_18(m, c);
    } else if (al_in_unsigned_range(c, 19, 25)) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_STRENGTH);
        clear_ah(c);
        c->ax = add16(c, c->ax, 5);
        frame_store8(m, c, LOCAL_RESULT, get_al(c));
    }
}

static void res_00ba_11ea(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    map_record_byte(m, c);
    set_al(c, frame_byte(m, c, LOCAL_RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_map_strength_with_suffix, 0x11EAu, res_00ba_11ea)
