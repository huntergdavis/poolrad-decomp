/* OVL_001C_0AED: ECL COMPARE AND. No stack arguments.
 * Compare operand words 1 and 2, then 3 and 4 if the first pair matched.
 * Set one of the six cleared comparison flags according to the result.
 */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6F78 - compare flag byte set when both word pairs match */
/* DS:6F79 - compare flag byte set when either pair differs */

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)

enum {
    SLOT_INDEX = -9,
    WORD_1 = -8,
    WORD_2 = -6,
    WORD_3 = -4,
    WORD_4 = -2,
    DS_6F78 = 0x6F78,
};

static bool clear_compare_flags(machine *m, cpu *c, uint16_t return_ip)
{
    c->di = DS_6F78;
    push_far_pointer(m, c, c->ds, c->di);
    push_word_arg(m, c, 6);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);
}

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

static bool read_four_words(machine *m, cpu *c)
{
    frame_store8(m, c, SLOT_INDEX, 1);
    for (;;) {
        if (!read_slot(m, c, frame_byte(m, c, SLOT_INDEX), 0x0B1E))
            return false;

        /* Slot numbers start at one; the first word is at BP-8. */
        c->dx = c->ax;
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLOT_INDEX));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        frame_store16(m, c, WORD_1 + c->di - 2, c->dx);

        uint8_t slot = frame_byte(m, c, SLOT_INDEX);
        cmp8(c, slot, 4);
        if (slot == 4)
            return true;
        frame_store8(m, c, SLOT_INDEX, inc8(c, frame_byte(m, c, SLOT_INDEX)));
    }
}

static bool words_equal(machine *m, cpu *c, int left_at, int right_at)
{
    c->ax = frame_word(m, c, left_at);
    uint16_t right = frame_word(m, c, right_at);
    cmp16(c, c->ax, right);
    return c->ax == right;
}

static void ovl_001c_0aed(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!clear_compare_flags(m, c, 0x0B04))
        return;
    if (!load_operands(m, c, 4, 0x0B0C))
        return;
    if (!read_four_words(m, c))
        return;

    if (words_equal(m, c, WORD_1, WORD_2) && words_equal(m, c, WORD_3, WORD_4))
        wr8(m, c->ds, PR_IS_COMPARISON_EQUAL, 1);
    else
        wr8(m, c->ds, PR_IS_COMPARISON_UNEQUAL, 1);

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_compare_and, 0x0AEDu, ovl_001c_0aed)
