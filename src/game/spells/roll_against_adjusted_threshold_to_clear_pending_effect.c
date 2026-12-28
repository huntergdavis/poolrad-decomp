/* OVL_0038_2915: Adjust the base threshold (low byte of the word at BP+6).
 * If either gate permits a 1d100 roll, compare its AL with the adjusted byte
 * as unsigned. Call +0000 with zero in AL on a roll at or below the threshold.
 * No separate result is produced. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6817 - a nonzero byte enables the roll. */
/* DS:6819 - bit 3 enables the roll if DS:6817 is zero. */
/* DS:681B - byte passed to 00BA:26C2 before either gate. */

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0000)

enum {
    BASE_THRESHOLD = 6,
    ADJUSTMENT_INPUT = -1,
    ROLL_THRESHOLD = -2,
};

static void store_adjusted_threshold(machine *m, cpu *c)
{
    /* Keep the low byte of base - 5 * (11 - result); both input bytes widen with zeros. */
    frame_store8(m, c, ADJUSTMENT_INPUT, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ADJUSTMENT_INPUT));
    c->dx = c->ax;
    c->ax = 11;
    c->ax = sub16(c, c->ax, c->dx);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BASE_THRESHOLD));
    c->ax = sub16(c, c->ax, c->dx);
    frame_store8(m, c, ROLL_THRESHOLD, get_al(c));
}

static bool prepare_roll(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    /* UNKNOWN: call_00BA_26C2 - receives AX with DS_681B in AL; its returned AL adjusts the threshold. */
    if (!call_00BA_26C2(m, c, 0x2924))
        return false;
    store_adjusted_threshold(m, c);

    uint8_t first_gate = rd8(m, c->ds, PR_PENDING_EFFECT_ID);
    cmp8(c, first_gate, 0);
    if (first_gate != 0)
        return true;
    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 8));
    return test_al(m, c) != 0;
}

static bool roll_against_threshold(machine *m, cpu *c)
{
    PUSH_BYTE_ARGS(m, c, 1, 100);
    if (!call_00B0_0048(m, c, 0x2964))
        return false;
    uint8_t threshold = frame_byte(m, c, ROLL_THRESHOLD);
    cmp8(c, get_al(c), threshold);
    if (get_al(c) > threshold)
        return true;

    push_byte_arg(m, c, 0);
    /* UNKNOWN: call_near_0000 - receives AX with AL cleared and AH from the roll; no result tested. */
    return call_near_0000(m, c, 0x2970);
}

static void ovl_0038_2915(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    bool enabled = prepare_roll(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (enabled && !roll_against_threshold(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_roll_against_adjusted_threshold_to_clear_pending_effect, 0x2915u, ovl_0038_2915)
