/* RES_00BA_148B: clear the first matching byte in the live member's 21 slots.
 * The low byte at BP+6 is the value to match. No match leaves the slots intact;
 * there is no separate result flag. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_MATCH = 6,
    LOCAL_INDEX = -1,
    SLOT_COUNT = 21,
    /* Resolved: PR_CHARACTER_SPELL_SLOTS_BASE - Active character's 21 spell-slot byte base for first exact-match clear.
 */
    PR_CHARACTER_SPELL_SLOTS_BASE = 0x17,
};

static uint16_t load_slot_address(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_INDEX));
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + PR_CHARACTER_SPELL_SLOTS_BASE);
}

static void res_00ba_148b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store8(m, c, LOCAL_INDEX, 0);
    for (;;) {
        uint8_t index = frame_byte(m, c, LOCAL_INDEX);
        cmp8(c, index, SLOT_COUNT - 1);
        if (index > SLOT_COUNT - 1)
            break;

        uint16_t slot = load_slot_address(m, c);
        set_al(c, rd8(m, c->es, slot));
        uint8_t match = frame_byte(m, c, ARG_MATCH);
        cmp8(c, get_al(c), match);
        if (get_al(c) == match) {
            /* Reload the address, then force the next loop test to fail. */
            slot = load_slot_address(m, c);
            wr8(m, c->es, slot, 0);
            frame_store8(m, c, LOCAL_INDEX, SLOT_COUNT);
        }
        frame_store8(m, c, LOCAL_INDEX, inc8(c, frame_byte(m, c, LOCAL_INDEX)));
    }
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_clear_first_matching_active_character_spell_slot, 0x148Bu, res_00ba_148b)
