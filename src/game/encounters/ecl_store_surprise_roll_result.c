/* OVL_001C_16C9: ECL SURPRISE. No stack arguments.
 * Compare two 1d6 rolls with signed byte thresholds from four operands.
 * Store the result as a word at ECL address 6DCBh: second success takes
 * precedence (2), otherwise first success gives 1 and neither gives 0.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(002B, 0052)

enum {
    RESULT_ADDRESS = 0x6DCB,
    FIRST_ROLL = -1,
    SECOND_ROLL = -2,
    SLOT_INDEX = -3,
    RESULT_BYTE = -4,
    PR_FIRST_THRESHOLD_BASE = -5, /* Resolved: PR_FIRST_THRESHOLD_BASE - slot 4 byte, base of the first threshold */
    PR_SECOND_THRESHOLD_SUBTRAHEND = -6, /* Resolved: PR_SECOND_THRESHOLD_SUBTRAHEND - slot 3 byte, subtracted in the second threshold */
    PR_SECOND_THRESHOLD_BASE = -7, /* Resolved: PR_SECOND_THRESHOLD_BASE - slot 2 byte, base of the second threshold */
    PR_FIRST_THRESHOLD_SUBTRAHEND = -8, /* Resolved: PR_FIRST_THRESHOLD_SUBTRAHEND - slot 1 byte, subtracted in the first threshold */
    FIRST_THRESHOLD = -9,
    SECOND_THRESHOLD = -0xA,
};

static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static bool read_four_bytes(machine *m, cpu *c)
{
    frame_store8(m, c, SLOT_INDEX, 1);
    for (;;) {
        if (!read_slot(m, c, frame_byte(m, c, SLOT_INDEX), 0x16ED))
            return false;
        set_dl(c, get_al(c));
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLOT_INDEX));
        c->di = c->ax;
        frame_store8(m, c, PR_FIRST_THRESHOLD_SUBTRAHEND + c->di - 1, get_dl(c));

        uint8_t slot = frame_byte(m, c, SLOT_INDEX);
        cmp8(c, slot, 4);
        if (slot == 4)
            return true;
        frame_store8(m, c, SLOT_INDEX, inc8(c, frame_byte(m, c, SLOT_INDEX)));
    }
}

/* Keep just the low byte of base + 2 - deduction. */
static void set_threshold(machine *m, cpu *c, int base_at, int deduction_at, int threshold_at)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, deduction_at));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, base_at));
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    c->ax = sub16(c, c->ax, c->dx);
    frame_store8(m, c, threshold_at, get_al(c));
}

static bool roll_d6(machine *m, cpu *c, int roll_at, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, 1, 6);
    if (!call_00B0_0048(m, c, return_ip))
        return false;
    frame_store8(m, c, roll_at, get_al(c));
    return true;
}

static bool roll_succeeds(machine *m, cpu *c, int roll_at, int threshold_at)
{
    /* Sign-extend the threshold, but zero-extend the roll. */
    set_al(c, frame_byte(m, c, threshold_at));
    cbw(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, roll_at));
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax <= (int16_t)c->dx;
}

static void score_rolls(machine *m, cpu *c)
{
    if (roll_succeeds(m, c, FIRST_ROLL, FIRST_THRESHOLD)) {
        bool both = roll_succeeds(m, c, SECOND_ROLL, SECOND_THRESHOLD);
        frame_store8(m, c, RESULT_BYTE, both ? 3 : 1);
    }

    /* The second roll is tested again, even after the intermediate 3. */
    if (roll_succeeds(m, c, SECOND_ROLL, SECOND_THRESHOLD))
        frame_store8(m, c, RESULT_BYTE, 2);
}

static void ovl_001c_16c9(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!load_operands(m, c, 4, 0x16D7))
        return;
    frame_store8(m, c, RESULT_BYTE, 0);
    if (!read_four_bytes(m, c))
        return;

    set_threshold(m, c, PR_FIRST_THRESHOLD_BASE, PR_FIRST_THRESHOLD_SUBTRAHEND, FIRST_THRESHOLD);
    set_threshold(m, c, PR_SECOND_THRESHOLD_BASE, PR_SECOND_THRESHOLD_SUBTRAHEND, SECOND_THRESHOLD);
    if (!roll_d6(m, c, FIRST_ROLL, 0x1730))
        return;
    if (!roll_d6(m, c, SECOND_ROLL, 0x173E))
        return;
    score_rolls(m, c);

    push_word_arg(m, c, RESULT_ADDRESS);
    push_zero_extended_byte(m, c, frame_byte(m, c, RESULT_BYTE));
    if (!call_002B_0052(m, c, 0x178B))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_surprise_roll_result, 0x16C9u, ovl_001c_16c9)
