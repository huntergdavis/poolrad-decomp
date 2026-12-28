/* OVL_006C_4235: sum dice rolls selected by a far record and the low byte
 * of a mask word. Start at zero and stop after the live index equals seven.
 * A post-roll entry of one imposes a minimum. AL returns the byte sum. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)

enum {
    MASK_ARG = 6, RECORD_ARG = 8,
    INDEX = -4, TOTAL = -3, ROLL = -2, RESULT = -1,
    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96, /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed character level-slot bytes admitting masked rolls and level-one floor. */
    SELECTION_BITS = 0x05DE,
    DICE_COUNTS = 0x08B6,
    DIE_RANGES = 0x08BE
};

/* Both the signed byte index and the far pointer are live frame data. */
static uint8_t read_record_entry(machine *m, cpu *c, int record, int index)
{
    set_al(c, frame_byte(m, c, index));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE));
}

static bool advance_record_index(machine *m, cpu *c, int index)
{
    uint8_t current = frame_byte(m, c, index);
    cmp8(c, current, 7);
    if (current == 7)
        return false;
    frame_store8(m, c, index, inc8(c, frame_byte(m, c, index)));
    return true;
}

static uint8_t indexed_table_byte(machine *m, cpu *c, uint16_t table)
{
    set_al(c, frame_byte(m, c, INDEX));
    cbw(c);
    c->di = c->ax;
    return rd8(m, c->ds, (uint16_t)(c->di + table));
}

static bool roll_selected(machine *m, cpu *c)
{
    uint8_t entry = read_record_entry(m, c, RECORD_ARG, INDEX);
    cmp8(c, entry, 0);
    if ((int8_t)entry <= 0)
        return false;

    set_al(c, indexed_table_byte(m, c, SELECTION_BITS));
    set_al(c, and8(c, get_al(c), frame_byte(m, c, MASK_ARG)));
    return test_al(m, c) != 0;
}

/* Unsigned floor(2 * range / 3), with the range byte zero-extended first. */
static void minimum_roll_ax(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, indexed_table_byte(m, c, DIE_RANGES));
    c->ax = shl16(c, c->ax, 1);
    cwd(c);
    c->cx = 3;
    div16(c, c->cx);
}

static bool roll_meets_minimum(machine *m, cpu *c)
{
    /* roll_dice takes count then range in the low bytes of the pushed words. */
    push_byte_arg(m, c, indexed_table_byte(m, c, DICE_COUNTS));
    push_byte_arg(m, c, indexed_table_byte(m, c, DIE_RANGES));
    if (!call_00B0_0048(m, c, 0x4285))
        return false;
    frame_store8(m, c, ROLL, get_al(c));

    uint8_t entry = read_record_entry(m, c, RECORD_ARG, INDEX);
    cmp8(c, entry, 1);
    if (entry != 1)
        return true;

    minimum_roll_ax(m, c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax >= (int16_t)c->dx;
}

static bool accumulate_roll(machine *m, cpu *c)
{
    bool sufficient = roll_meets_minimum(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!sufficient) {
        /* A low roll triggers a second range lookup, not a second roll. */
        minimum_roll_ax(m, c);
        frame_store8(m, c, ROLL, get_al(c));
    }
    set_al(c, frame_byte(m, c, ROLL));
    frame_store8(m, c, TOTAL, add8(c, frame_byte(m, c, TOTAL), get_al(c)));
    return true;
}

static void ovl_006c_4235(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, TOTAL, 0);
    frame_store8(m, c, INDEX, 0);
    do {
        if (roll_selected(m, c) && !accumulate_roll(m, c))
            return;
    } while (advance_record_index(m, c, INDEX));

    set_al(c, frame_byte(m, c, TOTAL));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_sum_record_selected_dice_rolls_with_minimum, 0x4235u, ovl_006c_4235)
