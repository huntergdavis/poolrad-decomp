/* OVL_0025_0411: Allocate a 0x11D-byte monster record and pass it with the
 * low byte of the block ID to OVL_006F_0EC4. Three far output addresses
 * receive the record pointer and the chain pointers at +C8h and +7Fh. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(007C, 003E)

enum {
    ARG_CHAIN_7F_OUT = 6,
    ARG_CHAIN_C8_OUT = 0xA,
    ARG_RECORD_OUT = 0xE,
    ARG_BLOCK_ID = 0x12,
    MONSTER_RECORD_SIZE = 0x11D,

    /* Resolved: PR_MONSTER_INVENTORY_HEAD_OFF - Offset word of the loaded monster record's inventory head, exported to caller. */
    PR_MONSTER_INVENTORY_HEAD_OFF = 0xC8,
    /* Resolved: PR_MONSTER_EFFECT_LIST_HEAD_OFF - Loaded monster's effect-list head offset, exported as half of the +7Fh/+81h far pointer. */
    PR_MONSTER_EFFECT_LIST_HEAD_OFF = 0x7F
};

static void store_output_pointer(machine *m, cpu *c, int output)
{
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, output), 0);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
}

static void copy_chain_pointer(machine *m, cpu *c, uint16_t field, int output)
{
    /* The preceding output may have changed the record pointer. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD_OUT));
    dos16_les_di_read_ax_dx(m, c, c->es, c->di, field, field + 2);
    store_output_pointer(m, c, output);
}

static void ovl_0025_0411(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);

    /* Clear the caller's pointer before GetMem returns the allocation in DX:AX. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD_OUT));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->ax);
    push_word_arg(m, c, MONSTER_RECORD_SIZE);
    if (!call_0AF8_023F(m, c, 0x042C))
        return;
    store_output_pointer(m, c, ARG_RECORD_OUT);

    push_byte_arg(m, c, frame_byte(m, c, ARG_BLOCK_ID));
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD_OUT));
    push_far_pointer_at(m, c, c->es, c->di);
    /* Resolved: load_monster_record_and_linked_data - OVL_006F_0EC4 takes the block ID in AL of a word
     * and the record pointer. Earlier guess: fills the record from the block; because
     * this is the only call between allocation and reading the two chains. */
    if (!call_007C_003E(m, c, 0x0449))
        return;

    copy_chain_pointer(m, c, PR_MONSTER_INVENTORY_HEAD_OFF, ARG_CHAIN_C8_OUT);
    copy_chain_pointer(m, c, PR_MONSTER_EFFECT_LIST_HEAD_OFF, ARG_CHAIN_7F_OUT);
    LEAVE_FRAME(m, c, 0xE);
}

DOS16_HANDLER(pr_allocate_monster_record_and_export_chain_pointers, 0x0411u, ovl_0025_0411)
