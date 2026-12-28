/* OVL_002F_122B: Set byte +10F of the far character argument to one.
 * Clear the child's non-nil target link only if the target and character
 * have equal bytes at +10E. AX is zero on the nil and equal paths;
 * otherwise AL is the target byte and AH comes from the link-word OR. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    CHARACTER = 6,
    CHILD_POINTER = 0x108,
    TARGET_OFF = 0x0A,
    TARGET_SEG = 0x0C,
    PR_COMBATANT_SIDE = 0x10E, /* Resolved: PR_COMBATANT_SIDE - Original and linked combatant side bytes for matching-target unlink. */
    PR_IS_CHARACTER_TURN_AUTOMATIC = 0x10F, /* Resolved: PR_IS_CHARACTER_TURN_AUTOMATIC - Automatic-turn flag set before optional same-side link clear. */
};

static void load_character(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
}

static void load_child(machine *m, cpu *c)
{
    load_character(m, c);
    c->di = les(m, c, c->es, (uint16_t)(c->di + CHILD_POINTER));
}

static void clear_matching_link(machine *m, cpu *c)
{
    /* Reload the argument: the flag store can overlap the caller's pointer. */
    load_child(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + TARGET_OFF));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + TARGET_SEG)));
    if (c->ax == 0)
        return;

    load_child(m, c);
    dos16_les_di_read_al(m, c, c->es, (uint16_t)(c->di + TARGET_OFF), PR_COMBATANT_SIDE);
    load_character(m, c);
    uint8_t character_byte = rd8(m, c->es, (uint16_t)(c->di + PR_COMBATANT_SIDE));
    cmp8(c, get_al(c), character_byte);
    if (get_al(c) != character_byte)
        return;

    load_child(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + TARGET_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + TARGET_SEG), c->ax);
}

static void ovl_002f_122b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    load_character(m, c);
    wr8(m, c->es, (uint16_t)(c->di + PR_IS_CHARACTER_TURN_AUTOMATIC), 1);
    clear_matching_link(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_mark_record_and_clear_link_on_matching_record_byte, 0x122Bu, ovl_002f_122b)
