/* OVL_0086_051C: Rebuild the item-to-object table from the live member's
 * object chain. Pass the mode word's low byte to the item builder for
 * categories 11 through 13. The walk ends on a nil current pointer;
 * the table and its byte count are the results. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(323D)
DOS16_CALL_NEAR(044E)

enum {
    MODE = 6,
    CLEAR_INDEX = -1,
    LAST_INDEX = 48,
    ITEM_OBJECTS = 0x477F,
    ITEM_OBJECT_COUNT = 0x4843,
    CURRENT_OBJECT = 0x6B80,
    MEMBER_OBJECT_OFF = 0xC8,
    MEMBER_OBJECT_SEG = 0xCA,
    NEXT_OBJECT_OFF = 0x2A,
    NEXT_OBJECT_SEG = 0x2C,
};

static void reset_item_objects(machine *m, cpu *c)
{
    frame_store8(m, c, CLEAR_INDEX, 0);
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CLEAR_INDEX));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ds, (uint16_t)(c->di + ITEM_OBJECTS), c->ax);
        wr16(m, c->ds, (uint16_t)(c->di + ITEM_OBJECTS + 2), c->ax);

        /* Normally 49 slots. A store can overlap the byte that controls the loop. */
        uint8_t index = frame_byte(m, c, CLEAR_INDEX);
        cmp8(c, index, LAST_INDEX);
        if (index == LAST_INDEX)
            break;
        frame_store8(m, c, CLEAR_INDEX, inc8(c, frame_byte(m, c, CLEAR_INDEX)));
    }
    wr8(m, c->ds, ITEM_OBJECT_COUNT, 0);
}

static void set_current_object(machine *m, cpu *c)
{
    wr16(m, c->ds, CURRENT_OBJECT, c->ax);
    wr16(m, c->ds, CURRENT_OBJECT + 2, c->dx);
}

static bool collect_current_items(machine *m, cpu *c)
{
    /* +323D tests the category selected by object byte +2E, not the index itself. */
    push_far_pointer_at(m, c, c->ds, CURRENT_OBJECT);
    if (!call_near_323D(m, c, 0x0575))
        return false;
    if (test_al(m, c) == 0)
        return true;

    /* +044E reads the current object from DS and the mode from the pushed AL. */
    push_byte_arg(m, c, frame_byte(m, c, MODE));
    return call_near_044E(m, c, 0x0581);
}

static void ovl_0086_051c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    reset_item_objects(m, c);
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_OBJECT_OFF, MEMBER_OBJECT_SEG);
    set_current_object(m, c);
    for (;;) {
        c->ax = rd16(m, c->ds, CURRENT_OBJECT);
        c->ax = or16(c, c->ax, rd16(m, c->ds, CURRENT_OBJECT + 2));
        if (c->ax == 0)
            break;
        if (!collect_current_items(m, c))
            return;

        /* Follow the link from the post-call object, not a cached pointer. */
        dos16_les_di_read_ax_dx(m, c, c->ds, CURRENT_OBJECT, NEXT_OBJECT_OFF, NEXT_OBJECT_SEG);
        set_current_object(m, c);
    }
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_scan_character_sidecar_objects_for_spell_choices, 0x051Cu, ovl_0086_051c)
