/* OVL_006C_0000: release the optional block and both lists of a far record,
 * then free the record itself. No value result: the final nil is written
 * to the argument on this stack, not through the caller's pointer. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0254)

enum {
    RECORD_ARG = 6,
    SAVED_RECORD = -0x14,
    LIST_CURSOR = -8, LIST_NODE = -4,
    EFFECT_CURSOR = -0x10, EFFECT_NODE = -0xC,

    PR_CHARACTER_RUNTIME_LINK = 0x108, /* Resolved: PR_CHARACTER_RUNTIME_LINK - Optional character runtime sidecar pointer freed with size 0x16. */
    PR_CHARACTER_INVENTORY_HEAD_OFF = 0xC8,   /* Resolved: PR_CHARACTER_INVENTORY_HEAD_OFF - Saved member's inventory head offset initiating 3Fh-node release. */
    CHAR_EFFECT_LIST_HEAD = 0x7F,
    LIST_NEXT = 0x2A,
    EFFECT_NEXT = 5
};

static bool free_optional_block(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, SAVED_RECORD), PR_CHARACTER_RUNTIME_LINK);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RUNTIME_LINK + 2)));
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, SAVED_RECORD));
    push_far_pointer_at(m, c, c->es, (uint16_t)(c->di + PR_CHARACTER_RUNTIME_LINK));
    push_word_arg(m, c, 0x16);
    return call_0AF8_0254(m, c, 0x0034); /* FreeMem */
}

static bool free_stack_pointer(machine *m, cpu *c, int slot, uint16_t size, uint16_t return_ip)
{
    push_frame_far_pointer(m, c, slot);
    push_word_arg(m, c, size);
    return call_0AF8_0254(m, c, return_ip); /* FreeMem */
}

static void load_link(machine *m, cpu *c, int source, int link, int cursor)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, source), link, link + 2);
    frame_store16(m, c, cursor, c->ax);
    frame_store16(m, c, cursor + 2, c->dx);
}

static bool free_list(machine *m, cpu *c, int head, int cursor, int node,
                      int next, uint16_t size, uint16_t return_ip)
{
    load_link(m, c, SAVED_RECORD, head, cursor);
    for (;;) {
        c->ax = frame_word(m, c, cursor);
        c->ax = or16(c, c->ax, frame_word(m, c, cursor + 2));
        if (c->ax == 0)
            return true;

        /* Save this node and follow its link before FreeMem can overwrite it. */
        c->ax = frame_word(m, c, cursor);
        c->dx = frame_word(m, c, cursor + 2);
        frame_store16(m, c, node, c->ax);
        frame_store16(m, c, node + 2, c->dx);
        load_link(m, c, cursor, next, cursor);
        if (!free_stack_pointer(m, c, node, size, return_ip))
            return false;
    }
}

static void ovl_006c_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x14);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_ARG));
    frame_store16(m, c, SAVED_RECORD, c->di);
    frame_store16(m, c, SAVED_RECORD + 2, c->es);

    if (!free_optional_block(m, c))
        return;
    if (!free_list(m, c, PR_CHARACTER_INVENTORY_HEAD_OFF, LIST_CURSOR, LIST_NODE, LIST_NEXT, 0x3F, 0x007B))
        return;
    if (!free_list(m, c, CHAR_EFFECT_LIST_HEAD, EFFECT_CURSOR, EFFECT_NODE, EFFECT_NEXT, 9, 0x00C3))
        return;

    /* The last free rereads the argument, not the saved copy. */
    if (!free_stack_pointer(m, c, RECORD_ARG, 0x11D, 0x00D4))
        return;
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, RECORD_ARG, c->ax);
    frame_store16(m, c, RECORD_ARG + 2, c->ax);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_free_record_sidecar_lists_and_record, 0x0000u, ovl_006c_0000)
