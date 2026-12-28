/* OVL_0077_275B: Check capacity for two far pointers at BP+6 and BP+0A.
 * Return AL = 1 if the second record's +C7 byte exceeds 15 or its +102
 * word plus the first record's contribution (wrapped to a word) exceeds
 * the adjusted limit. Otherwise return AL = 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00BA, 13AB)

enum {
    PR_ARG_ITEM_PTR = 6,     /* Resolved: PR_ARG_ITEM_PTR - far pointer supplying the contribution. Earlier guess: inventory node; because +37 and +39 are paired as in Join (189D) on the Items route. */
    PR_ARG_CHARACTER_PTR = 0xA,   /* Resolved: PR_ARG_CHARACTER_PTR - far pointer passed to both calls and tested for capacity. */
    RESULT = -1,
    OVER_CAPACITY = -2,
    CONTRIBUTION = -4,
    PR_ITEM_UNIT_ENCUMBRANCE = 0x37,   /* Resolved: PR_ITEM_UNIT_ENCUMBRANCE - Source item unit-encumbrance word used as capacity contribution. */
    PR_ITEM_STACK_COUNT = 0x39,   /* Resolved: PR_ITEM_STACK_COUNT - Source item stack-count byte conditionally scales per-unit encumbrance for capacity test. */
    PR_CHARACTER_INVENTORY_NODE_COUNT = 0xC7,   /* Resolved: PR_CHARACTER_INVENTORY_NODE_COUNT - Inventory-node count byte after target character rebuild, used for capacity. */
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Destination character encumbrance word read for item-capacity check. */
    BASE_CAPACITY = 1500,
};

static void compute_contribution(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, PR_ARG_ITEM_PTR), PR_ITEM_UNIT_ENCUMBRANCE);
    frame_store16(m, c, CONTRIBUTION, c->ax);

    c->di = les(m, c, c->ss, frame_address(c, PR_ARG_ITEM_PTR));
    uint8_t multiplier = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_STACK_COUNT));
    cmp8(c, multiplier, 0);
    if (multiplier == 0)
        return;

    /* Reread the byte, zero-extend it and keep the low word of the product. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, PR_ARG_ITEM_PTR), PR_ITEM_STACK_COUNT);
    clear_ah(c);
    mul16(c, frame_word(m, c, CONTRIBUTION));
    frame_store16(m, c, CONTRIBUTION, c->ax);
}

static bool within_adjusted_limit(machine *m, cpu *c)
{
    /* U77_CAPACITY_CHECK_275B_CPU.md: 13AB supplies the signed AX adjustment. */
    push_frame_far_pointer(m, c, PR_ARG_CHARACTER_PTR);
    if (!call_00BA_13AB(m, c, 0x27AD))
        return false;
    c->ax = add16(c, c->ax, BASE_CAPACITY);
    cwd(c);
    c->cx = c->ax;
    c->bx = c->dx;

    /* The limit is sign-extended, but the wrapped sum is zero-extended. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, PR_ARG_CHARACTER_PTR), PR_CHARACTER_ENCUMBRANCE);
    c->ax = add16(c, c->ax, frame_word(m, c, CONTRIBUTION));
    c->dx = xor16(c, c->dx, c->dx);
    cmp16(c, c->dx, c->bx);
    if ((int16_t)c->dx > (int16_t)c->bx)
        return false;
    if ((int16_t)c->dx < (int16_t)c->bx)
        return true;

    cmp16(c, c->ax, c->cx);
    return c->ax <= c->cx;
}

static void ovl_0077_275b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    push_frame_far_pointer(m, c, PR_ARG_CHARACTER_PTR);
    /* Resolved: rebuild_equipment_slots_and_derived_character_fields - takes the second far pointer; no result register is tested. */
    if (!call_00BA_0BB8(m, c, 0x276C))
        return;

    frame_store8(m, c, OVER_CAPACITY, 0);
    c->di = les(m, c, c->ss, frame_address(c, PR_ARG_CHARACTER_PTR));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_INVENTORY_NODE_COUNT));
    cmp8(c, value, 15);
    if (value > 15)
        frame_store8(m, c, OVER_CAPACITY, 1);

    /* The second test still runs when the first has set the flag. */
    compute_contribution(m, c);
    bool within_limit = within_adjusted_limit(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!within_limit)
        frame_store8(m, c, OVER_CAPACITY, 1);

    set_al(c, frame_byte(m, c, OVER_CAPACITY));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_test_item_contribution_against_record_capacity, 0x275Bu, ovl_0077_275b)
