/* OVL_0038_2A87: Use the live member's selected target; all five argument
 * words are unused. For a nonnull target, halve the unsigned byte at DS:6818
 * if the table byte indexed by target +2Eh is zero or its reread is odd.
 * Otherwise leave DS:6818 unchanged. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:5589 - base of the byte test at 16-byte intervals. */
/* DS:6818 - byte halved here and written by +2B20. */

DOS16_CALL_NEAR(101D)

enum {
    TARGET_OFF = -4, TARGET_SEG = -2,
    TARGET_INDEX = 0x2E,
};

static uint8_t read_target_table_byte(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, TARGET_OFF), TARGET_INDEX);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + PR_ITEM_EFFECT_HALVING_FLAGS));
}

static bool should_halve(machine *m, cpu *c)
{
    push_live_member(m, c);
    /* 2A87 doc.md (Identity and complete closure): +101D selects the live
     * character's target and returns its far pointer in DX:AX, with a null fallback. */
    if (!call_near_101D(m, c, 0x2A99))
        return false;
    frame_store16(m, c, TARGET_OFF, c->ax);
    frame_store16(m, c, TARGET_SEG, c->dx);
    c->ax = frame_word(m, c, TARGET_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, TARGET_SEG));
    if (c->ax == 0)
        return false;

    uint8_t entry = read_target_table_byte(m, c);
    cmp8(c, entry, 0);
    if (entry == 0)
        return true;

    /* The bit test reloads the target, index and table byte. */
    set_al(c, read_target_table_byte(m, c));
    set_al(c, and8(c, get_al(c), 1));
    return test_al(m, c) != 0;
}

static void ovl_0038_2a87(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    bool halve = should_halve(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (halve) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
        c->ax = shr16(c, c->ax, 1);
        wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_halve_pending_damage_on_zero_or_bit0_target_entry, 0x2A87u, ovl_0038_2a87)
