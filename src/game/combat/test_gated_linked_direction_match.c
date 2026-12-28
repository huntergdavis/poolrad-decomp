/* OVL_005E_2574: test two far slot records before searching for a direction.
 * Return AL = 1 only if the gates pass and the direction from +263D
 * equals the byte at +9 in the second slot's linked record. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(263D)

enum {
    ARG_SECOND_SLOT = 6,
    ARG_FIRST_SLOT = 0xA,
    MATCH = -1,
    CC_SEGMENT = -3,
    CC_OFFSET = -5,
    D4_SEGMENT = -7,
    D4_OFFSET = -9,
    SAVED_CC_2E = -0xA,
    CHECK_DIRECTION = -0xB,

    PR_CHARACTER_READIED_WEAPON_OFF = 0xCC,    /* Resolved: PR_CHARACTER_READIED_WEAPON_OFF - First combat character's slot-zero readied weapon far-link offset for eligibility gate. */
    PR_CHARACTER_READIED_SLOT_TWO_OFF = 0xD4,    /* Resolved: PR_CHARACTER_READIED_SLOT_TWO_OFF - Offset of source character readied-equipment slot 2 used by linked-direction eligibility. */
    PR_ITEM_TYPE = 0x2E,    /* Resolved: PR_ITEM_TYPE - Item type codes of two equipment slots in the direction gate. */
    PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 = 0x9C,    /* Resolved: PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 - Character level-display slot 6 used as signed-positive gate in direction predicate. */
    PR_COMBATANT_RUNTIME_LINK = 0x108,  /* Resolved: PR_COMBATANT_RUNTIME_LINK - Other combatant's runtime far pointer for pre/post direction checks. */
    PR_TARGET_COMBAT_LINK_DIRECTION_UPDATE_COUNT = 0xF,      /* Resolved: PR_TARGET_COMBAT_LINK_DIRECTION_UPDATE_COUNT - Target combat-link direction-update counter used as a more-than-one gate. */
    PR_COMBAT_LINK_DIRECTION = 9,        /* Resolved: PR_COMBAT_LINK_DIRECTION - Combat-linked direction comparison byte read after direction search. */
};

static void save_first_slot_links(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_FIRST_SLOT), PR_CHARACTER_READIED_WEAPON_OFF, PR_CHARACTER_READIED_WEAPON_OFF + 2);
    frame_store16(m, c, CC_OFFSET, c->ax);
    frame_store16(m, c, CC_SEGMENT, c->dx);
    c->ax = frame_word(m, c, CC_OFFSET);
    c->ax = or16(c, c->ax, frame_word(m, c, CC_SEGMENT));
    if (c->ax != 0) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, CC_OFFSET), PR_ITEM_TYPE);
        frame_store8(m, c, SAVED_CC_2E, get_al(c));
    }

    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_FIRST_SLOT), PR_CHARACTER_READIED_SLOT_TWO_OFF, PR_CHARACTER_READIED_SLOT_TWO_OFF + 2);
    frame_store16(m, c, D4_OFFSET, c->ax);
    frame_store16(m, c, D4_SEGMENT, c->dx);
}

static bool cc_link_allowed(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, CC_OFFSET);
    c->ax = or16(c, c->ax, frame_word(m, c, CC_SEGMENT));
    if (c->ax == 0)
        return true;

    /* Non-nil: accept 7, 8 or 23h..25h, rereading the saved byte for each test. */
    uint8_t code = frame_byte(m, c, SAVED_CC_2E);
    cmp8(c, code, 7);
    if (code == 7)
        return true;
    code = frame_byte(m, c, SAVED_CC_2E);
    cmp8(c, code, 8);
    if (code == 8)
        return true;
    code = frame_byte(m, c, SAVED_CC_2E);
    cmp8(c, code, 0x22);
    if (code <= 0x22)
        return false;
    code = frame_byte(m, c, SAVED_CC_2E);
    cmp8(c, code, 0x26);
    return code < 0x26;
}

static bool first_slot_allowed(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_FIRST_SLOT));
    uint8_t first_9c = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_LEVEL_DISPLAY_SLOT_6));
    cmp8(c, first_9c, 0);
    if ((int8_t)first_9c <= 0)
        return false;

    c->ax = frame_word(m, c, D4_OFFSET);
    c->ax = or16(c, c->ax, frame_word(m, c, D4_SEGMENT));
    if (c->ax != 0) {
        c->di = les(m, c, c->ss, frame_address(c, D4_OFFSET));
        uint8_t code = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_TYPE));
        cmp8(c, code, 0x32);
        if (code != 0x32)
            return false;
    }
    return cc_link_allowed(m, c);
}

static uint8_t second_link_byte(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_SECOND_SLOT));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_COMBATANT_RUNTIME_LINK));
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static bool direction_matches(machine *m, cpu *c)
{
    uint8_t enabled = frame_byte(m, c, CHECK_DIRECTION);
    cmp8(c, enabled, 0);
    if (!enabled)
        return false;
    uint8_t linked_f = second_link_byte(m, c, PR_TARGET_COMBAT_LINK_DIRECTION_UPDATE_COUNT);
    cmp8(c, linked_f, 1);
    if (linked_f <= 1)
        return false;

    /* +263D searches using both slot pointers. Reload the second link on return. */
    push_frame_far_pointer(m, c, ARG_FIRST_SLOT);
    push_frame_far_pointer(m, c, ARG_SECOND_SLOT);
    if (!call_near_263D(m, c, 0x261C))
        return false;
    uint8_t linked_9 = second_link_byte(m, c, PR_COMBAT_LINK_DIRECTION);
    cmp8(c, get_al(c), linked_9);
    return get_al(c) == linked_9;
}

static void ovl_005e_2574(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    frame_store8(m, c, CHECK_DIRECTION, 0);
    save_first_slot_links(m, c);
    if (first_slot_allowed(m, c))
        frame_store8(m, c, CHECK_DIRECTION, 1);

    bool match = direction_matches(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    frame_store8(m, c, MATCH, match);
    set_al(c, frame_byte(m, c, MATCH));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_test_gated_linked_direction_match, 0x2574u, ovl_005e_2574)
