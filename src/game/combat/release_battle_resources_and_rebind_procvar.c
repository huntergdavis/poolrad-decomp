/* OVL_002F_0000: Free the linked nodes and map grid, then release the bitmap.
 * No arguments. Leaves the grid pointer nil and reinstalls the U86 procedure
 * at DS:6B84. DX:AX holds that procedure's relocated far address. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0464, 2595)
DOS16_CALL_FAR(03E0, 002F)

enum {
    NEXT_OFF = -4,
    NEXT_SEG = -2,
    NODE_LINK_OFF = 4,
    NODE_LINK_SEG = 6,
    NODE_BYTES = 0x13,
    GRID_BYTES = 0x4E9,
    MAP_GRID = 0x6716,
    U86_PROC_0034 = 0x6B84,
    LIST_HEAD = 0x6DBB,
    BITMAP_POINTER = 0x6E36,
};

/* U2F_HANDLER_0000 identifies 0AF8:0254 as SYSTEM FreeMem. */
static bool free_block(machine *m, cpu *c, uint16_t pointer_slot,
                       uint16_t bytes, uint16_t return_ip)
{
    push_far_pointer_at(m, c, c->ds, pointer_slot);
    push_word_arg(m, c, bytes);
    return call_0AF8_0254(m, c, return_ip);
}

static bool free_list(machine *m, cpu *c)
{
    for (;;) {
        c->ax = rd16(m, c->ds, LIST_HEAD);
        c->ax = or16(c, c->ax, rd16(m, c->ds, LIST_HEAD + 2));
        if (c->ax == 0)
            return true;

        /* Save the link before freeing the node; reload it from the frame afterward. */
        dos16_les_di_read_ax_dx(m, c, c->ds, LIST_HEAD, NODE_LINK_OFF, NODE_LINK_SEG);
        frame_store16(m, c, NEXT_OFF, c->ax);
        frame_store16(m, c, NEXT_SEG, c->dx);
        if (!free_block(m, c, LIST_HEAD, NODE_BYTES, 0x0032))
            return false;
        c->ax = frame_word(m, c, NEXT_OFF);
        c->dx = frame_word(m, c, NEXT_SEG);
        wr16(m, c->ds, LIST_HEAD, c->ax);
        wr16(m, c->ds, LIST_HEAD + 2, c->dx);
    }
}

static void ovl_002f_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!free_list(m, c))
        return;

    if (!free_block(m, c, MAP_GRID, GRID_BYTES, 0x0052))
        return;
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, MAP_GRID, c->ax);
    wr16(m, c->ds, MAP_GRID + 2, c->ax);

    /* The bitmap release takes the address of the pointer, not its contents. */
    c->di = BITMAP_POINTER;
    push_far_pointer(m, c, c->ds, c->di);
    if (!call_0464_2595(m, c, 0x0064))
        return;
    /* Resolved: apply_mode_one_matching_palette_pairs - no stack arguments; no result tested before installing the procedure. */
    if (!call_03E0_002F(m, c, 0x0069))
        return;

    /* Same procedure slot and entry offset as OVL_0086_3413. */
    c->ax = 0x34;
    c->dx = dos16_seg(m, c, 0x006D);
    wr16(m, c->ds, U86_PROC_0034, c->ax);
    wr16(m, c->ds, U86_PROC_0034 + 2, c->dx);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_release_battle_resources_and_rebind_procvar, 0x0000u, ovl_002f_0000)
