/* OVL_0086_044E: Append eligible items from the current object if its gate
 * is clear. The mode word's low byte selects nonzero items (mode zero)
 * or unsigned item codes above 0x80. Record the object pointer for each
 * append. The slot starts at one and stops when the live index equals three. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(028D)

enum {
    MODE = 6,
    SLOT = -1,
    EFFECT_CURSOR = -5,
    EFFECT_KEY = 0x10,
    PR_CHARACTER_CLERIC_LEVEL = 0x96, /* Resolved: PR_CHARACTER_CLERIC_LEVEL - Live character cleric-level byte in signed-positive item-category fallback. */
    CATEGORY_INDEX = 0x2E,
    ITEM_GATE = 0x35,
    ITEM_SLOT_BASE = 0x3B,
    CATEGORY_TABLE = 0x5582,
    CURRENT_OBJECT = 0x6B80,
    ITEM_OBJECTS = 0x477F,
    ITEM_OBJECT_COUNT = 0x4843,
};

static bool category_opens_gate(machine *m, cpu *c)
{
    load_live_member(m, c);
    uint8_t member_byte = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLERIC_LEVEL));
    cmp8(c, member_byte, 0);
    if ((int8_t)member_byte <= 0)
        return false;

    dos16_les_di_read_al(m, c, c->ds, CURRENT_OBJECT, CATEGORY_INDEX);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    uint8_t category = rd8(m, c->ds, (uint16_t)(c->di + CATEGORY_TABLE));
    cmp8(c, category, 0x0C);
    return category == 0x0C;
}

static bool update_item_gate(machine *m, cpu *c)
{
    /* Effect-list lookup: member, key in AL, address of the local cursor.
     * A nonzero AL result opens the gate without testing the category. */
    push_live_member(m, c);
    push_byte_arg(m, c, EFFECT_KEY);
    dos16_push_ss_di_offset(m, c, frame_address(c, EFFECT_CURSOR));
    bool keep_gate = call_00BA_2199(m, c, 0x0469) &&
                     test_al(m, c) == 0 && !category_opens_gate(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!keep_gate) {
        c->di = les(m, c, c->ds, CURRENT_OBJECT);
        wr8(m, c->es, (uint16_t)(c->di + ITEM_GATE), 0);
    }
    return true;
}

static uint8_t read_item_code(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLOT));
    c->di = les(m, c, c->ds, CURRENT_OBJECT);
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + ITEM_SLOT_BASE));
}

static bool slot_eligible(machine *m, cpu *c)
{
    uint8_t mode = frame_byte(m, c, MODE);
    cmp8(c, mode, 0);
    if (mode != 0) {
        uint8_t code = read_item_code(m, c);
        cmp8(c, code, 0x80);
        if (code > 0x80)
            return true;
    }

    /* Both fall-through paths reread the mode before the nonzero-item test. */
    mode = frame_byte(m, c, MODE);
    cmp8(c, mode, 0);
    if (mode != 0)
        return false;
    uint8_t code = read_item_code(m, c);
    cmp8(c, code, 0);
    return code > 0;
}

static bool append_slot(machine *m, cpu *c)
{
    /* Pass the whole item byte, including the prefix bit, to OVL_0086_028D. */
    push_byte_arg(m, c, read_item_code(m, c));
    if (!call_near_028D(m, c, 0x04F1))
        return false;

    /* Record the post-call object. Entry 49 overlaps the live count. */
    c->cx = rd16(m, c->ds, CURRENT_OBJECT);
    c->bx = rd16(m, c->ds, CURRENT_OBJECT + 2);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, ITEM_OBJECT_COUNT));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    wr16(m, c->ds, (uint16_t)(c->di + ITEM_OBJECTS), c->cx);
    wr16(m, c->ds, (uint16_t)(c->di + ITEM_OBJECTS + 2), c->bx);
    wr8(m, c->ds, ITEM_OBJECT_COUNT, inc8(c, rd8(m, c->ds, ITEM_OBJECT_COUNT)));
    return true;
}

static bool scan_item_slots(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, CURRENT_OBJECT);
    uint8_t gate = rd8(m, c->es, (uint16_t)(c->di + ITEM_GATE));
    cmp8(c, gate, 0);
    if (gate != 0)
        return true;

    frame_store8(m, c, SLOT, 1);
    for (;;) {
        if (slot_eligible(m, c) && !append_slot(m, c))
            return false;
        uint8_t slot = frame_byte(m, c, SLOT);
        cmp8(c, slot, 3);
        if (slot == 3)
            return true;
        frame_store8(m, c, SLOT, inc8(c, frame_byte(m, c, SLOT)));
    }
}

static void ovl_0086_044e(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!update_item_gate(m, c) || !scan_item_slots(m, c))
        return;
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_list_eligible_spell_slots_for_current_object, 0x044Eu, ovl_0086_044e)
