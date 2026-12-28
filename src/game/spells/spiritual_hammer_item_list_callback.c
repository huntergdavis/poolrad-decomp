/* OVL_0038_07E0 (slot 23): search the character's chain for the 14h/F3h pair.
 * A nonzero selector passes the match to 1509; zero can insert a missing node.
 * Takes a far record pointer and a selector byte; finishes with 0BB8 on the
 * record and drops ten argument bytes. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 1509)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00BA, 15F7)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 0BB8)

#define str_load call_0AF8_0B0B

enum {
    ARG_SELECTOR = 6,
    ARG_RECORD = 0x0C,
    LOC_NODE_SEG = -2,
    LOC_NODE_OFF = -4,
    LOC_FOUND = -5,
    LOC_MESSAGE = -0x13,
    CS_MESSAGE = 0x07D2,
    RECORD_HEAD_OFF = 0xC8,
    RECORD_HEAD_SEG = 0xCA,
    PR_CHARACTER_INVENTORY_NODE_COUNT = 0xC7, /* Resolved: PR_CHARACTER_INVENTORY_NODE_COUNT - Character's cached inventory-node count gating an insertion. */
    NODE_NEXT_OFF = 0x2A,
    NODE_NEXT_SEG = 0x2C,
    PR_ITEM_TYPE = 0x2E, /* Resolved: PR_ITEM_TYPE - Item type/table code 0x14 on this match and initialization path. */
    PR_ITEM_NAME_COMPONENT_TWO = 0x30, /* Resolved: PR_ITEM_NAME_COMPONENT_TWO - Item display-name component seeded to 14h in the hammer-node initializer. */
    PR_ITEM_NAME_COMPONENT_THREE = 0x31, /* Resolved: PR_ITEM_NAME_COMPONENT_THREE - Item-name component byte used in the F3h list signature and initializer. */
    PR_ITEM_MODIFIER = 0x32, /* Resolved: PR_ITEM_MODIFIER - Initial item modifier byte set to 1 on insert path. */
    PR_ITEM_EFFECT_BYTE = 0x3D, /* Resolved: PR_ITEM_EFFECT_BYTE - Item effect byte seeded to 17h in new hammer inventory node. */
    PR_ITEM_READY_EFFECT_SELECTOR = 0x3E, /* Resolved: PR_ITEM_READY_EFFECT_SELECTOR - Item ready/unready effect selector initialized to 89h in new hammer node. */
    NODE_BYTES = 0x3F
};

static void save_node(machine *m, cpu *c)
{
    frame_store16(m, c, LOC_NODE_OFF, c->ax);
    frame_store16(m, c, LOC_NODE_SEG, c->dx);
}

static bool node_present(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_NODE_SEG));
    return c->ax != 0;
}

static bool node_matches(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    uint8_t byte_2e = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_TYPE));
    cmp8(c, byte_2e, 0x14);
    if (byte_2e != 0x14)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    uint8_t byte_31 = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_NAME_COMPONENT_THREE));
    cmp8(c, byte_31, 0xF3);
    return byte_31 == 0xF3;
}

static void find_node(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_RECORD),
                            RECORD_HEAD_OFF, RECORD_HEAD_SEG);
    save_node(m, c);
    frame_store8(m, c, LOC_FOUND, 0);

    /* Even a match returns to the pointer test before checking the flag. */
    while (node_present(m, c)) {
        uint8_t found = frame_byte(m, c, LOC_FOUND);
        cmp8(c, found, 0);
        if (found != 0)
            return;
        if (node_matches(m, c)) {
            frame_store8(m, c, LOC_FOUND, 1);
            continue;
        }
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, LOC_NODE_OFF),
                                NODE_NEXT_OFF, NODE_NEXT_SEG);
        save_node(m, c);
    }
}

static void push_record_and_node(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_far_pointer_at_ss(m, c, frame_address(c, LOC_NODE_OFF));
}

static bool should_insert(machine *m, cpu *c)
{
    /* Reread the selector even if 1509 was just called. */
    uint8_t selector = frame_byte(m, c, ARG_SELECTOR);
    cmp8(c, selector, 0);
    if (selector != 0)
        return false;

    uint8_t found = frame_byte(m, c, LOC_FOUND);
    cmp8(c, found, 0);
    if (found != 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t byte_c7 = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_INVENTORY_NODE_COUNT));
    cmp8(c, byte_c7, 0x10);
    return byte_c7 < 0x10;
}

static void set_node_byte(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static bool insert_node(machine *m, cpu *c)
{
    push_word_arg(m, c, NODE_BYTES);
    /* 0AF8:023F allocates a node of the requested size and returns its
     * far pointer in DX:AX (U38_HANDLER_07E0.md). */
    if (!call_0AF8_023F(m, c, 0x0880))
        return false;
    save_node(m, c);

    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    push_word_arg(m, c, NODE_BYTES);
    push_byte_arg(m, c, 0);
    /* Resolved: SYSTEM.FillChar - receives the node address, size and zero; no result tested. */
    if (!call_0AF8_16A8(m, c, 0x0897))
        return false;

    /* A store may alias the local pointer, so reload it for each field. */
    set_node_byte(m, c, PR_ITEM_TYPE, 0x14);
    set_node_byte(m, c, PR_ITEM_NAME_COMPONENT_TWO, 0x14);
    set_node_byte(m, c, PR_ITEM_NAME_COMPONENT_THREE, 0xF3);
    set_node_byte(m, c, PR_ITEM_MODIFIER, 1);
    set_node_byte(m, c, PR_ITEM_EFFECT_BYTE, 0x17);
    set_node_byte(m, c, PR_ITEM_READY_EFFECT_SELECTOR, 0x89);

    push_record_and_node(m, c);
    /* 00BA:15F7 inserts the new node for this record (U38_HANDLER_07E0.md).
     * This caller tests no result. */
    if (!call_00BA_15F7(m, c, 0x08D8))
        return false;
    push_far_pointer_at_ss(m, c, frame_address(c, LOC_NODE_OFF));
    push_word_arg(m, c, NODE_BYTES);
    /* 0AF8:0254 releases the temporary node (U38_HANDLER_07E0.md).
     * This caller passes its far pointer and size; no result tested. */
    return call_0AF8_0254(m, c, 0x08E7);
}

/* The caller has already pushed the record pointer. */
static bool display_message(machine *m, cpu *c, uint16_t copy_ip, uint16_t display_ip)
{
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, LOC_MESSAGE),
                                              CS_MESSAGE, copy_ip, str_load))
        return false;
    PUSH_BYTE_ARGS(m, c, 0x0A, 1);
    /* 00BA:16EC displays the string (U38_HANDLER_1935.md).
     * This caller passes the record pointer, string address, 0Ah and 1; no result tested. */
    return call_00BA_16EC(m, c, display_ip);
}

static void ovl_0038_07e0(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x14);
    find_node(m, c);

    uint8_t selector = frame_byte(m, c, ARG_SELECTOR);
    cmp8(c, selector, 0);
    if (selector != 0 && node_present(m, c)) {
        push_record_and_node(m, c);
        /* Resolved: unlink_and_release_character_sidecar_node - receives the record and matching node; no result tested. */
        if (!call_00BA_1509(m, c, 0x0857))
            return;
    }
    if (should_insert(m, c)) {
        if (!insert_node(m, c))
            return;
        push_frame_far_pointer(m, c, ARG_RECORD);
        if (!display_message(m, c, 0x08FC, 0x0907))
            return;
    }

    push_frame_far_pointer(m, c, ARG_RECORD);
    /* Resolved: rebuild_equipment_slots_and_derived_character_fields - receives the record on every normal path; no result tested. */
    if (!call_00BA_0BB8(m, c, 0x0912))
        return;
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_spiritual_hammer_item_list_callback, 0x07E0u, ovl_0038_07e0)
