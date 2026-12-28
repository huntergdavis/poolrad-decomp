/* OVL_001C_125D: ECL CLEARMONSTERS, no arguments. Advance the script PC,
 * reset three bytes and zero the 28 bytes before the monster list head.
 * Free successive nodes until both words of the live head are zero. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:4435 - byte cleared after advancing the script PC */
/* DS:6F83 - byte set to 8 before clearing the block */
/* DS:84E7 - byte cleared after DS:4435 */

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0254)

enum {
    SAVED_LINK_SEG = -2,
    SAVED_LINK_OFF = -4,
    NEXT_NODE_OFF = 0x2A,
    NEXT_NODE_SEG = 0x2C,
    MONSTER_NODE_SIZE = 0x3F,
    ECL_PC = 0x49ED,
    /* UNKNOWN: DS_67F4 - start of the 28-byte block cleared by FillChar */
    DS_67F4 = 0x67F4,
    MONSTER_HEAD_OFF = 0x6810,
    MONSTER_HEAD_SEG = 0x6812,
};

static void push_ds_address(machine *m, cpu *c, uint16_t offset)
{
    c->di = offset;
    push_far_pointer(m, c, c->ds, c->di);
}

static bool clear_ds_bytes(machine *m, cpu *c, uint16_t offset, uint16_t count,
                           uint16_t return_ip)
{
    push_ds_address(m, c, offset);
    push_word_arg(m, c, count);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);
}

static bool free_head_node(machine *m, cpu *c, uint16_t head_offset,
                           uint16_t size, uint16_t return_ip)
{
    push_far_pointer_at(m, c, c->ds, head_offset);
    push_word_arg(m, c, size);
    return call_0AF8_0254(m, c, return_ip);
}

static bool have_monster_head(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, MONSTER_HEAD_OFF);
    c->ax = or16(c, c->ax, rd16(m, c->ds, MONSTER_HEAD_SEG));
    return c->ax != 0;
}

static bool remove_monster_head(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ds, MONSTER_HEAD_OFF, NEXT_NODE_OFF, NEXT_NODE_SEG);
    frame_store16(m, c, SAVED_LINK_OFF, c->ax);
    frame_store16(m, c, SAVED_LINK_SEG, c->dx);
    if (!free_head_node(m, c, MONSTER_HEAD_OFF, MONSTER_NODE_SIZE, 0x12B3))
        return false;

    /* FreeMem can modify the saved link through a stack alias. */
    c->ax = frame_word(m, c, SAVED_LINK_OFF);
    c->dx = frame_word(m, c, SAVED_LINK_SEG);
    wr16(m, c->ds, MONSTER_HEAD_OFF, c->ax);
    wr16(m, c->ds, MONSTER_HEAD_SEG, c->dx);
    return true;
}

static void ovl_001c_125d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    wr16(m, c->ds, ECL_PC, inc16(c, rd16(m, c->ds, ECL_PC)));
    wr8(m, c->ds, PR_LOADED_MONSTER_COUNT, 0);
    wr8(m, c->ds, PR_HAS_MONSTER_LOAD_SINCE_RESET, 0);
    wr8(m, c->ds, PR_MONSTER_PICTURE_SLOT, 8);
    if (!clear_ds_bytes(m, c, DS_67F4, 28, 0x1287))
        return;

    while (have_monster_head(m, c)) {
        if (!remove_monster_head(m, c))
            return;
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_clear_monster_list_and_reset_state, 0x125Du, ovl_001c_125d)
