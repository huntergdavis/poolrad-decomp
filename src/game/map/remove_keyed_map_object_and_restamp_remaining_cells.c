/* OVL_0038_0CC3: remove the map node matching the 32-bit key at BP+0Ch
 * and the type in the high nibble of byte +3 of the object at BP+8.
 * BP+6 is unused. On a match, display a message, restore the node's
 * cells, unlink and free it, then mark the remaining objects on the map. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0AF8, 0254)

#define call_str_load call_0AF8_0B0B
#define call_display_1693 call_00BA_1693
#define call_system_free_mem_0254 call_0AF8_0254

enum {
    ARG_OBJECT = 8,
    ARG_KEY_LOW = 0xC,
    ARG_KEY_HIGH = 0xE,
    PR_ARGUMENT_MAP_TYPE_NIBBLE = 3, /* Resolved: PR_ARGUMENT_MAP_TYPE_NIBBLE - Argument payload upper nibble selecting a map-object-list node type. */

    CURSOR = -4,
    MATCHED_NODE = -8,
    FOUND = -9,
    WANTED_TYPE = -0xA,
    ENTRY_INDEX = -0xA, /* The table scan reuses the type byte. */
    CELL_INDEX = -0xB,
    CELL_X = -0xC,
    CELL_Y = -0xD,
    ENTRY_LIMIT = -0xE,
    MESSAGE_BUFFER = -0x28,
    CS_MESSAGE = 0x0CA8,

    NODE_KEY_LOW = 0,
    NODE_KEY_HIGH = 2,
    NEXT_OFF = 4,
    NEXT_SEG = 6,
    SAVED_CELL_BASE = 7, /* Both cell arrays are indexed from 1 through 4. */
    PR_COMBAT_MAP_FOOTPRINT_CELL_MASK_BASE = 0xB, /* Resolved: PR_COMBAT_MAP_FOOTPRINT_CELL_MASK_BASE - Indexed live-cell mask of a combat map object's four-cell footprint. */
    NODE_X = 0x10,
    NODE_Y = 0x11,
    NODE_TYPE = 0x12,
    NODE_SIZE = 0x13,
    LIST_HEAD_OFF = 0x6DBB,
    LIST_HEAD_SEG = 0x6DBD,

    CELL_DELTA_INDEX = 0x290D,
    X_DELTAS = 0x2736,
    Y_DELTAS = 0x273F,
    ENTRY_SIZE = 7,
    DS_66D6 = 0x66D6, /* UNKNOWN: DS_66D6 - first word at 7 * index, ORed with the next word */
    DS_66D8 = 0x66D8, /* UNKNOWN: DS_66D8 - second word; skip the entry if both words are zero */
    ENTRY_X = 0x66DA,
    ENTRY_Y = 0x66DB,
    ENTRY_COUNT = 0x6715,
    MAP_PTR = 0x6716,
    MAP_CELLS = 7,
    MAP_STRIDE = 50,
    NODE_MARK = 0x1E,
    TABLE_MARK = 0x1F,
};

static void start_at_head(machine *m, cpu *c, int slot)
{
    c->ax = rd16(m, c->ds, LIST_HEAD_OFF);
    c->dx = rd16(m, c->ds, LIST_HEAD_SEG);
    frame_store16(m, c, slot, c->ax);
    frame_store16(m, c, slot + 2, c->dx);
}

static bool node_present(machine *m, cpu *c, int slot)
{
    c->ax = frame_word(m, c, slot);
    c->ax = or16(c, c->ax, frame_word(m, c, slot + 2));
    return c->ax != 0;
}

static void read_next_link(machine *m, cpu *c, int slot)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, slot), NEXT_OFF, NEXT_SEG);
}

static void advance_node(machine *m, cpu *c, int slot)
{
    read_next_link(m, c, slot);
    frame_store16(m, c, slot, c->ax);
    frame_store16(m, c, slot + 2, c->dx);
}

static bool key_and_type_match(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MATCHED_NODE),
                            NODE_KEY_LOW, NODE_KEY_HIGH);
    uint16_t high = frame_word(m, c, ARG_KEY_HIGH);
    cmp16(c, c->dx, high);
    if (c->dx != high)
        return false;

    uint16_t low = frame_word(m, c, ARG_KEY_LOW);
    cmp16(c, c->ax, low);
    if (c->ax != low)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MATCHED_NODE), NODE_TYPE);
    uint8_t type = frame_byte(m, c, WANTED_TYPE);
    cmp8(c, get_al(c), type);
    return get_al(c) == type;
}

static bool find_map_object(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_OBJECT), PR_ARGUMENT_MAP_TYPE_NIBBLE);
    clear_ah(c);
    set_cl(c, 4);
    c->ax = shr16(c, c->ax, get_cl(c));
    frame_store8(m, c, WANTED_TYPE, get_al(c));

    frame_store8(m, c, FOUND, 0);
    start_at_head(m, c, MATCHED_NODE);
    while (node_present(m, c, MATCHED_NODE)) {
        /* Even a match goes back through the pointer and flag tests. */
        uint8_t found = frame_byte(m, c, FOUND);
        cmp8(c, found, 0);
        if (found != 0)
            break;

        if (key_and_type_match(m, c))
            frame_store8(m, c, FOUND, 1);
        else
            advance_node(m, c, MATCHED_NODE);
    }

    uint8_t found = frame_byte(m, c, FOUND);
    cmp8(c, found, 0);
    return found != 0;
}

static bool cell_in_use(machine *m, cpu *c, int slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CELL_INDEX));
    c->di = les(m, c, c->ss, frame_address(c, slot));
    c->di = add16(c, c->di, c->ax);
    uint8_t cell_flag = rd8(m, c->es, (uint16_t)(c->di + PR_COMBAT_MAP_FOOTPRINT_CELL_MASK_BASE));
    cmp8(c, cell_flag, 0);
    return cell_flag != 0;
}

static bool advance_cell(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, CELL_INDEX);
    cmp8(c, index, 4);
    if (index == 4)
        return false;
    frame_store8(m, c, CELL_INDEX, inc8(c, frame_byte(m, c, CELL_INDEX)));
    return true;
}

/* AX receives the sum of the sign-extended node coordinate and delta.
 * Both table indices, in contrast, are zero-extended bytes. */
static void cell_coordinate(machine *m, cpu *c, int slot, uint16_t origin, uint16_t deltas)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CELL_INDEX));
    c->di = c->ax;
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + CELL_DELTA_INDEX)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + deltas)));
    cbw(c);
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, slot), origin);
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
}

static void table_entry_offset(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ENTRY_INDEX));
    c->dx = ENTRY_SIZE;
    mul16(c, c->dx);
    c->di = c->ax;
}

static bool coordinate_matches(machine *m, cpu *c, int cell_slot, uint16_t table_field)
{
    /* Compare a zero-extended cell byte against a sign-extended table byte. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, cell_slot));
    c->cx = c->ax;
    table_entry_offset(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table_field)));
    cbw(c);
    cmp16(c, c->ax, c->cx);
    return c->ax == c->cx;
}

static bool entry_on_cell(machine *m, cpu *c)
{
    table_entry_offset(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_66D6));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + DS_66D8)));
    return c->ax != 0 && coordinate_matches(m, c, CELL_X, ENTRY_X)
                      && coordinate_matches(m, c, CELL_Y, ENTRY_Y);
}

static void scan_cell_table(machine *m, cpu *c)
{
    frame_store8(m, c, FOUND, 0);
    set_al(c, rd8(m, c->ds, ENTRY_COUNT));
    frame_store8(m, c, ENTRY_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, ENTRY_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return;

    /* A hit sets the flag but does not end the scan. */
    frame_store8(m, c, ENTRY_INDEX, get_al(c));
    for (;;) {
        if (entry_on_cell(m, c))
            frame_store8(m, c, FOUND, 1);

        set_al(c, frame_byte(m, c, ENTRY_INDEX));
        limit = frame_byte(m, c, ENTRY_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return;
        frame_store8(m, c, ENTRY_INDEX, inc8(c, frame_byte(m, c, ENTRY_INDEX)));
    }
}

/* CX holds the column, AX the row. The cell array starts at map + 7. */
static void address_map_cell(machine *m, cpu *c)
{
    c->dx = MAP_STRIDE;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, MAP_PTR);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
}

static void restore_cell(machine *m, cpu *c)
{
    cell_coordinate(m, c, MATCHED_NODE, NODE_X, X_DELTAS);
    frame_store8(m, c, CELL_X, get_al(c));
    cell_coordinate(m, c, MATCHED_NODE, NODE_Y, Y_DELTAS);
    frame_store8(m, c, CELL_Y, get_al(c));

    scan_cell_table(m, c);
    uint8_t occupied = frame_byte(m, c, FOUND);
    cmp8(c, occupied, 0);
    if (occupied == 0) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CELL_INDEX));
        c->di = les(m, c, c->ss, frame_address(c, MATCHED_NODE));
        c->di = add16(c, c->di, c->ax);
        set_bl(c, rd8(m, c->es, (uint16_t)(c->di + SAVED_CELL_BASE)));
    }

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CELL_X));
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CELL_Y));
    address_map_cell(m, c);
    wr8(m, c->es, (uint16_t)(c->di + MAP_CELLS), occupied ? TABLE_MARK : get_bl(c));
}

static void restore_node_cells(machine *m, cpu *c)
{
    frame_store8(m, c, CELL_INDEX, 1);
    do {
        if (cell_in_use(m, c, MATCHED_NODE))
            restore_cell(m, c);
    } while (advance_cell(m, c));
}

static bool points_to_match(machine *m, cpu *c)
{
    uint16_t segment = frame_word(m, c, MATCHED_NODE + 2);
    cmp16(c, c->dx, segment);
    if (c->dx != segment)
        return false;

    uint16_t offset = frame_word(m, c, MATCHED_NODE);
    cmp16(c, c->ax, offset);
    return c->ax == offset;
}

static void unlink_node(machine *m, cpu *c)
{
    start_at_head(m, c, CURSOR);
    c->ax = frame_word(m, c, CURSOR);
    c->dx = frame_word(m, c, CURSOR + 2);
    if (points_to_match(m, c)) {
        read_next_link(m, c, CURSOR);
        wr16(m, c->ds, LIST_HEAD_OFF, c->ax);
        wr16(m, c->ds, LIST_HEAD_SEG, c->dx);
    } else {
        /* Stop at the predecessor. Reload its link before each advance. */
        for (;;) {
            read_next_link(m, c, CURSOR);
            if (points_to_match(m, c))
                break;
            advance_node(m, c, CURSOR);
        }
    }

    /* The link write also runs for a head removal, with CURSOR still at the old head. */
    read_next_link(m, c, MATCHED_NODE);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, CURSOR), NEXT_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->dx);
}

static void stamp_cell(machine *m, cpu *c)
{
    /* Unlike restoration, this path uses both full word sums. */
    cell_coordinate(m, c, CURSOR, NODE_X, X_DELTAS);
    c->cx = c->ax;
    cell_coordinate(m, c, CURSOR, NODE_Y, Y_DELTAS);
    address_map_cell(m, c);
    wr8(m, c->es, (uint16_t)(c->di + MAP_CELLS), NODE_MARK);
}

static void stamp_remaining_objects(machine *m, cpu *c)
{
    start_at_head(m, c, CURSOR);
    while (node_present(m, c, CURSOR)) {
        frame_store8(m, c, CELL_INDEX, 1);
        do {
            if (cell_in_use(m, c, CURSOR))
                stamp_cell(m, c);
        } while (advance_cell(m, c));
        advance_node(m, c, CURSOR);
    }
}

static void ovl_0038_0cc3(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x28);
    if (find_map_object(m, c)) {
        if (!dos16_call_copy_cs_literal_then_call(
                m, c, frame_address(c, MESSAGE_BUFFER), CS_MESSAGE,
                0x0D49, call_str_load, 0x0D4E, call_display_1693))
            return;

        restore_node_cells(m, c);
        unlink_node(m, c);
        push_far_pointer_at_ss(m, c, frame_address(c, MATCHED_NODE));
        push_word_arg(m, c, NODE_SIZE);
        if (!call_system_free_mem_0254(m, c, 0x0EFC))
            return;

        stamp_remaining_objects(m, c);
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_remove_keyed_map_object_and_restamp_remaining_cells, 0x0CC3u, ovl_0038_0cc3)
