/* OVL_0086_028D: Append a prefixed item name to the string list, inserting
 * a heading when the group changes. The word argument's low byte holds
 * the prefix bit and seven-bit item index. Records the index in DS history
 * at the sign-extended byte count; no separate result is returned. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)

enum {
    ITEM_CODE = 6,
    NODE_OFF = -4,
    NODE_SEG = -2,
    ITEM_COUNT = -5,
    PREVIOUS_GROUP = -6,
    TEMP_STRING = -0x106,

    TEXT_LIMIT = 40,
    STRING_BYTES = 41,
    IS_HEADING = 0x29,
    NEXT_OFF = 0x2A,
    NEXT_SEG = 0x2C,
    NODE_BYTES = 46,

    STRING_HEAD = 0x4766,
    ITEM_HISTORY = 0x476A,
    ITEM_GROUP = 0x31FB,
    GROUP_NAMES = 0x0A79,
    ITEM_NAMES = 0x28E9,
    PREFIX_BIT_SET = 0x0287,
    PREFIX_BIT_CLEAR = 0x028A,
    INDEX_MASK = 0x7F,
};

static void save_node(machine *m, cpu *c)
{
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);
}

static void follow_link(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, NODE_OFF), NEXT_OFF, NEXT_SEG);
    save_node(m, c);
}

static void clear_link(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->ax);
}

/* SYSTEM GetMem returns the new node in DX:AX. */
static bool allocate_node(machine *m, cpu *c, uint16_t return_ip)
{
    push_word_arg(m, c, NODE_BYTES);
    return call_0AF8_023F(m, c, return_ip);
}

static bool append_after_tail(machine *m, cpu *c, uint16_t return_ip)
{
    if (!allocate_node(m, c, return_ip))
        return false;
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, NODE_OFF), NEXT_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->dx);

    /* Follow the stored link rather than reusing the allocation result. */
    follow_link(m, c);
    clear_link(m, c);
    return true;
}

static void load_item_index(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ITEM_CODE));
    set_al(c, and8(c, get_al(c), INDEX_MASK));
}

/* AX indexes 16-byte entries. The group byte replaces AL. */
static void load_group(machine *m, cpu *c)
{
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + ITEM_GROUP)));
}

static void load_selected_group(machine *m, cpu *c)
{
    load_item_index(m, c);
    clear_ah(c);
    load_group(m, c);
}

static void find_tail_and_previous_group(machine *m, cpu *c)
{
    /* Count the tail once, plus every non-heading before it. The byte can wrap. */
    frame_store8(m, c, ITEM_COUNT, 1);
    for (;;) {
        dos16_les_di_read_ax(m, c, c->ss, frame_address(c, NODE_OFF), NEXT_OFF);
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + NEXT_SEG)));
        if (c->ax == 0)
            break;

        c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
        uint8_t heading = rd8(m, c->es, (uint16_t)(c->di + IS_HEADING));
        cmp8(c, heading, 0);
        if (heading == 0)
            frame_store8(m, c, ITEM_COUNT, inc8(c, frame_byte(m, c, ITEM_COUNT)));
        follow_link(m, c);
    }

    /* Sign-extend the count before subtracting one; zero-extend the history byte. */
    set_al(c, frame_byte(m, c, ITEM_COUNT));
    cbw(c);
    c->ax = dec16(c, c->ax);
    c->di = c->ax;
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + ITEM_HISTORY)));
    load_group(m, c);
    frame_store8(m, c, PREVIOUS_GROUP, get_al(c));
}

static bool start_new_node(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, STRING_HEAD);
    c->dx = rd16(m, c->ds, STRING_HEAD + 2);
    save_node(m, c);

    c->ax = rd16(m, c->ds, STRING_HEAD);
    c->ax = or16(c, c->ax, rd16(m, c->ds, STRING_HEAD + 2));
    if (c->ax != 0) {
        find_tail_and_previous_group(m, c);
        return append_after_tail(m, c, 0x0324);
    }

    /* Publish the first node through the frame before clearing its link. */
    if (!allocate_node(m, c, 0x02B3))
        return false;
    save_node(m, c);
    c->ax = frame_word(m, c, NODE_OFF);
    c->dx = frame_word(m, c, NODE_SEG);
    wr16(m, c->ds, STRING_HEAD, c->ax);
    wr16(m, c->ds, STRING_HEAD + 2, c->dx);
    frame_store8(m, c, PREVIOUS_GROUP, 0);
    frame_store8(m, c, ITEM_COUNT, 0);
    clear_link(m, c);
    return true;
}

/* AX already holds the widened index; only the low product word enters DI. */
static void push_table_string(machine *m, cpu *c, uint16_t table)
{
    c->dx = STRING_BYTES;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, table);
    push_far_pointer(m, c, c->ds, c->di);
}

/* StrStore: source already on the stack, then destination node and character limit. */
static bool store_node_text(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NODE_OFF));
    push_word_arg(m, c, TEXT_LIMIT);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool insert_heading_if_needed(machine *m, cpu *c)
{
    load_selected_group(m, c);
    uint8_t previous = frame_byte(m, c, PREVIOUS_GROUP);
    cmp8(c, get_al(c), previous);
    if (get_al(c) == previous)
        return true;

    /* The group name uses a signed byte index, unlike the item name. */
    load_selected_group(m, c);
    cbw(c);
    push_table_string(m, c, GROUP_NAMES);
    if (!store_node_text(m, c, 0x0390))
        return false;
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    wr8(m, c->es, (uint16_t)(c->di + IS_HEADING), 1);
    return append_after_tail(m, c, 0x03A1);
}

static bool store_prefix(machine *m, cpu *c)
{
    uint8_t code = frame_byte(m, c, ITEM_CODE);
    cmp8(c, code, INDEX_MASK);
    if (code > INDEX_MASK) {
        push_cs_pointer(m, c, PREFIX_BIT_SET);
        return store_node_text(m, c, 0x03E3);
    }
    push_cs_pointer(m, c, PREFIX_BIT_CLEAR);
    return store_node_text(m, c, 0x03F8);
}

static bool append_item_name(machine *m, cpu *c)
{
    /* StrLoad copies the prefix to the temporary; StrCat appends the item name. */
    dos16_push_ss_di_offset(m, c, frame_address(c, TEMP_STRING));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NODE_OFF));
    if (!call_0AF8_0B0B(m, c, 0x0408))
        return false;
    load_item_index(m, c);
    clear_ah(c);
    push_table_string(m, c, ITEM_NAMES);
    if (!call_0AF8_0B98(m, c, 0x0421))
        return false;
    return store_node_text(m, c, 0x042F);
}

static void ovl_0086_028d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x106);
    if (!start_new_node(m, c) || !insert_heading_if_needed(m, c))
        return;
    if (!store_prefix(m, c) || !append_item_name(m, c))
        return;

    /* History stores the index without its prefix bit, not the full argument. */
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    wr8(m, c->es, (uint16_t)(c->di + IS_HEADING), 0);
    load_item_index(m, c);
    set_dl(c, get_al(c));
    set_al(c, frame_byte(m, c, ITEM_COUNT));
    cbw(c);
    c->di = c->ax;
    wr8(m, c->ds, (uint16_t)(c->di + ITEM_HISTORY), get_dl(c));
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_append_spell_choice_string_with_optional_group_heading, 0x028Du, ovl_0086_028d)
