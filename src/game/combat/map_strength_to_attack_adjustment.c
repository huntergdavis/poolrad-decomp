/* RES_00BA_1282: pass the far record at BP+6 to 11EA, then test byte +AA.
 * Return a byte in AL, initially zero and remapped only for nonzero +AA. */
/* Resolved: map_strength_to_attack_adjustment - eight ranges of the byte from 11EA select nonzero results. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(11EA)

enum {
    ARG_RECORD = 6,
    LOCAL_RESULT = -1,
    LOCAL_MAPPED_BYTE = -2,
    PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED = 0xAA, /* byte that enables the second mapping when nonzero */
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

static void remap_byte(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOCAL_MAPPED_BYTE));
    if (al_in_unsigned_range(c, 1, 3))
        frame_store8(m, c, LOCAL_RESULT, 0xFD);
    else if (al_in_unsigned_range(c, 4, 5))
        frame_store8(m, c, LOCAL_RESULT, 0xFE);
    else if (al_in_unsigned_range(c, 6, 7))
        frame_store8(m, c, LOCAL_RESULT, 0xFF);
    else if (al_in_unsigned_range(c, 17, 19))
        frame_store8(m, c, LOCAL_RESULT, 1);
    else if (al_in_unsigned_range(c, 20, 22))
        frame_store8(m, c, LOCAL_RESULT, 2);
    else if (al_in_unsigned_range(c, 23, 25))
        frame_store8(m, c, LOCAL_RESULT, 3);
    else if (al_in_unsigned_range(c, 26, 27))
        frame_store8(m, c, LOCAL_RESULT, 4);
    else if (al_in_unsigned_range(c, 28, 30)) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_MAPPED_BYTE));
        c->ax = sub16(c, c->ax, 23);
        frame_store8(m, c, LOCAL_RESULT, get_al(c));
    }
}

static void res_00ba_1282(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store8(m, c, LOCAL_RESULT, 0);

    /* 11EA maps the record's +10 byte even when +AA will skip the second mapping. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    if (!call_near_11EA(m, c, 0x1296))
        return;
    frame_store8(m, c, LOCAL_MAPPED_BYTE, get_al(c));

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t enabled = rd8(m, c->es, (uint16_t)(c->di + PR_IS_CHARACTER_STRENGTH_ADJUSTMENT_ENABLED));
    cmp8(c, enabled, 0);
    if (enabled != 0)
        remap_byte(m, c);

    set_al(c, frame_byte(m, c, LOCAL_RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_map_strength_to_attack_adjustment, 0x1282u, res_00ba_1282)
