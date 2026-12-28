/* OVL_0025_1DF0: Walk a member's inventory until the current far pointer is nil.
 * Arguments: a far member pointer and the initial loss chance in the low byte
 * of a word. Reduce the chance cumulatively and remove each item whose
 * unsigned 1d100 roll in AL is at most the remaining chance. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 1509)

enum {
    ARG_MEMBER_PTR = 6,
    ARG_LOSS_CHANCE = 0xA,
    ROLL = -1,
    ITEM_PTR = -5,
    NEXT_PTR = -9,

    INVENTORY_HEAD = 0xC8,
    ITEM_NEXT = 0x2A,
    /* UNKNOWN: FIELD_37 - unsigned word selecting the reduction. GUESS: item cost;
     * because U25_ITEM_LOSS_1DF0_CPU describes the no-reduction fixtures as cost-zero items. */
    FIELD_37 = 0x37
};

static void reduce_chance(machine *m, cpu *c, uint8_t reduction)
{
    uint8_t chance = frame_byte(m, c, ARG_LOSS_CHANCE);
    cmp8(c, chance, reduction);
    if (chance <= reduction) {
        frame_store8(m, c, ARG_LOSS_CHANCE, 0);
        return;
    }

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_LOSS_CHANCE));
    c->ax = sub16(c, c->ax, reduction);
    frame_store8(m, c, ARG_LOSS_CHANCE, get_al(c));
}

static bool item_word_above(machine *m, cpu *c, uint16_t threshold)
{
    c->di = les(m, c, c->ss, frame_address(c, ITEM_PTR));
    uint16_t value = rd16(m, c->es, (uint16_t)(c->di + FIELD_37));
    cmp16(c, value, threshold);
    return value > threshold;
}

static bool check_item_loss(machine *m, cpu *c)
{
    /* Both threshold tests fetch the word through the current item pointer. */
    if (item_word_above(m, c, 255))
        reduce_chance(m, c, 90);
    else if (item_word_above(m, c, 24))
        reduce_chance(m, c, 50);

    PUSH_BYTE_ARGS(m, c, 1, 100);
    if (!call_00B0_0048(m, c, 0x1E64))
        return false;
    frame_store8(m, c, ROLL, get_al(c));

    /* Save the successor after rolling but before +1509 can unlink and free the item. */
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ITEM_PTR), ITEM_NEXT, ITEM_NEXT + 2);
    frame_store16(m, c, NEXT_PTR, c->ax);
    frame_store16(m, c, NEXT_PTR + 2, c->dx);

    set_al(c, frame_byte(m, c, ROLL));
    uint8_t chance = frame_byte(m, c, ARG_LOSS_CHANCE);
    cmp8(c, get_al(c), chance);
    if (get_al(c) > chance)
        return true;

    push_frame_far_pointer(m, c, ARG_MEMBER_PTR);
    push_far_pointer_at_ss(m, c, frame_address(c, ITEM_PTR));
    return call_00BA_1509(m, c, 0x1E91);
}

static void ovl_0025_1df0(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_MEMBER_PTR),
                            INVENTORY_HEAD, INVENTORY_HEAD + 2);
    frame_store16(m, c, ITEM_PTR, c->ax);
    frame_store16(m, c, ITEM_PTR + 2, c->dx);

    for (;;) {
        c->ax = frame_word(m, c, ITEM_PTR);
        c->ax = or16(c, c->ax, frame_word(m, c, ITEM_PTR + 2));
        if (c->ax == 0)
            break;
        if (!check_item_loss(m, c))
            return;

        c->ax = frame_word(m, c, NEXT_PTR);
        c->dx = frame_word(m, c, NEXT_PTR + 2);
        frame_store16(m, c, ITEM_PTR, c->ax);
        frame_store16(m, c, ITEM_PTR + 2, c->dx);
    }
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_roll_inventory_loss_with_cumulative_chance_reductions, 0x1DF0u, ovl_0025_1df0)
