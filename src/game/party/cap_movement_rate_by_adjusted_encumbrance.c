/* RES_00BA_03A0: cap byte +11C of the far record at BP+6.
 * Use the low word of (+102 minus the result of 13AB), clamped at zero.
 * Only a smaller unsigned candidate is written back; AL holds the candidate. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(13AB)

enum {
    ARG_RECORD = 6,
    LOCAL_DIFFERENCE = -2,
    LOCAL_CANDIDATE = -3,
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* word, zero-extended before subtraction */
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* Resolved: PR_CHARACTER_MOVEMENT_RATE - Working movement-rate byte after adjusted-encumbrance cap. */
};

static bool ax_in_signed_range(cpu *c, int16_t low, int16_t high)
{
    cmp16(c, c->ax, (uint16_t)low);
    if ((int16_t)c->ax < low)
        return false;
    cmp16(c, c->ax, (uint16_t)high);
    return (int16_t)c->ax <= high;
}

static void store_clamped_difference(machine *m, cpu *c)
{
    /* Subtract the sign-extended AX from the zero-extended record word. */
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    frame_store16(m, c, LOCAL_DIFFERENCE, c->ax);

    uint16_t low_word = frame_word(m, c, LOCAL_DIFFERENCE);
    cmp16(c, low_word, 0);
    if ((int16_t)low_word < 0) {
        c->ax = xor16(c, c->ax, c->ax);
        frame_store16(m, c, LOCAL_DIFFERENCE, c->ax);
    }
}

static uint8_t candidate_byte(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOCAL_DIFFERENCE);
    if (ax_in_signed_range(c, 0, 512)) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_MOVEMENT_RATE);
        return get_al(c);
    }
    if (ax_in_signed_range(c, 513, 768))
        return 9;
    if (ax_in_signed_range(c, 769, 1024))
        return 6;
    return 3;
}

static void res_00ba_03a0(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    push_frame_far_pointer(m, c, ARG_RECORD);
    /* Resolved: compute_strength_encumbrance_adjustment - takes the record pointer; AX is the signed subtrahend */
    if (!call_near_13AB(m, c, 0x03B0))
        return;

    store_clamped_difference(m, c);
    frame_store8(m, c, LOCAL_CANDIDATE, candidate_byte(m, c));

    /* Compare against a fresh byte even when the candidate came from +11C. */
    set_al(c, frame_byte(m, c, LOCAL_CANDIDATE));
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t current = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MOVEMENT_RATE));
    cmp8(c, get_al(c), current);
    if (get_al(c) < current) {
        set_al(c, frame_byte(m, c, LOCAL_CANDIDATE));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_MOVEMENT_RATE);
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_cap_movement_rate_by_adjusted_encumbrance, 0x03A0u, res_00ba_03a0)
