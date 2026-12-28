/* OVL_0086_0729: Use the argument word's low byte to index 16-byte entries.
 * Return in AL the low byte of entry[2] + entry[3] * (class value or six).
 * Replace 0xFF with one, and zero with one only if entry[6] is nonzero. */
/* UNKNOWN: purpose - the code scales and adjusts a table byte using a class-dependent factor. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:31FC - byte at entry +2, added to the product. */
/* DS:31FD - byte at entry +3, scaled by the class value or six. */
/* DS:3200 - byte at entry +6, tested only for a zero sum byte. */

DOS16_CALL_FAR(00BA, 26C2)

enum {
    TABLE_INDEX = 6,
    RESULT = -1,
    COMPUTED_BYTE = -2,
    CLASS_VALUE_OVERRIDE = 0x6DBF,
};

/* Each field access rereads the index, including after the class lookup. */
static uint8_t read_entry_byte(machine *m, cpu *c, uint16_t field_base)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_INDEX));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + field_base));
}

static bool compute_with_class_value(machine *m, cpu *c)
{
    /* RES_00BA_26C2 takes the index in the pushed AL and returns the class value in AL. */
    push_byte_arg(m, c, frame_byte(m, c, TABLE_INDEX));
    if (!call_00BA_26C2(m, c, 0x073F))
        return false;
    clear_ah(c);
    c->dx = c->ax;

    dos16_zero_extend_byte_ax(c, read_entry_byte(m, c, PR_SPELL_RANGE_PER_LEVEL_TILES));
    mul16(c, c->dx);
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, read_entry_byte(m, c, PR_SPELL_BASE_RANGE_TILES));
    c->ax = add16(c, c->ax, c->dx);
    return true;
}

static void compute_with_six(machine *m, cpu *c)
{
    /* The override reads the addend first and forms six times the other byte as 4x + 2x. */
    dos16_zero_extend_byte_ax(c, read_entry_byte(m, c, PR_SPELL_BASE_RANGE_TILES));
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, read_entry_byte(m, c, PR_SPELL_RANGE_PER_LEVEL_TILES));
    c->ax = shl16(c, c->ax, 1);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->ax = add16(c, c->ax, c->dx);
}

static void adjust_result(machine *m, cpu *c)
{
    uint8_t value = frame_byte(m, c, COMPUTED_BYTE);
    cmp8(c, value, 0);
    if (value == 0) {
        uint8_t replace_zero = read_entry_byte(m, c, PR_SPELL_TARGET_MODE);
        cmp8(c, replace_zero, 0);
        if (replace_zero != 0)
            frame_store8(m, c, COMPUTED_BYTE, 1);
    }

    value = frame_byte(m, c, COMPUTED_BYTE);
    cmp8(c, value, 0xFF);
    if (value == 0xFF)
        frame_store8(m, c, COMPUTED_BYTE, 1);
}

static void ovl_0086_0729(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    uint8_t use_six = rd8(m, c->ds, CLASS_VALUE_OVERRIDE);
    cmp8(c, use_six, 0);
    if (use_six != 0)
        compute_with_six(m, c);
    else if (!compute_with_class_value(m, c))
        return;
    frame_store8(m, c, COMPUTED_BYTE, get_al(c));

    adjust_result(m, c);
    set_al(c, frame_byte(m, c, COMPUTED_BYTE));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_compute_scaled_target_row_byte, 0x0729u, ovl_0086_0729)
