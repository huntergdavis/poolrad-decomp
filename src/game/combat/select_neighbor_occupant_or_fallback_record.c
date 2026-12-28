/* OVL_005E_1BF8: select a neighbor for the subject far pointer. Scan
 * displacement pairs starting at index 0 until the live index equals 8.
 * Write the selected far pointer through the output address and return
 * AL = 1 if the reloaded pointer is nonnull, otherwise 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 003E)
DOS16_CALL_FAR(0AF8, 0DC0)

enum {
    ARG_OUTPUT = 6,
    ARG_SUBJECT = 0xA,
    FOUND = -1,
    BEST_SEGMENT = -3,
    BEST_OFFSET = -5,
    CELL_X = -6,
    CELL_Y = -7,
    FALLBACK_INDEX = -8,
    BEST_11B = -9,
    DISPLACEMENT_INDEX = -0xA,
    RECORD_INDEX = -0xB,
    OCCUPANT_INDEX = -0xC,
    MAP_BYTE = -0xD,
    RECORD_LIMIT = -0xE,

    POINTER_OFFSET = 0,
    POINTER_SEGMENT = 2,
    PR_CHARACTER_MAXIMUM_HP = 0x32,    /* Resolved: PR_CHARACTER_MAXIMUM_HP - Character/combatant +0x32 upper-bound byte for +0x11B on intact character-slot links. */
    PR_FALLBACK_CHARACTER_CONDITION = 0x10C,  /* Resolved: PR_FALLBACK_CHARACTER_CONDITION - Fallback marker character condition byte tested against exclusion set. */
    PR_COMBATANT_SIDE = 0x10E,  /* Resolved: PR_COMBATANT_SIDE - Occupied-cell character side byte matched against the subject character's side. */
    PR_COMBATANT_CURRENT_HP = 0x11B,  /* Resolved: PR_COMBATANT_CURRENT_HP - Occupant current-HP byte used for neighbor candidate selection on intact character slot links. */

    DELTA_X = 0x2736,
    DELTA_Y = 0x273F,
    SLOT_POINTERS = 0x65B9,
    RECORD_POINTER = 0x66D6,
    RECORD_X = 0x66DA,
    RECORD_Y = 0x66DB,
    RECORD_COUNT = 0x6715,
    RECORD_SIZE = 7,
    EXCLUSION_SET = 0x1BD8,
};

static void add_displacement(machine *m, cpu *c, uint16_t deltas, int coordinate)
{
    /* Sign-extend the slot coordinate and displacement separately, then keep AL. */
    cbw(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, DISPLACEMENT_INDEX));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + deltas)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, coordinate, get_al(c));
}

static bool read_neighbor_cell(machine *m, cpu *c)
{
    /* Look up the subject's slot separately for X and Y. */
    push_frame_far_pointer(m, c, ARG_SUBJECT);
    if (!call_03E0_005C(m, c, 0x1C22))
        return false;
    add_displacement(m, c, DELTA_X, CELL_X);
    push_frame_far_pointer(m, c, ARG_SUBJECT);
    if (!call_03E0_0061(m, c, 0x1C41))
        return false;
    add_displacement(m, c, DELTA_Y, CELL_Y);

    push_byte_arg(m, c, frame_byte(m, c, CELL_X));
    push_byte_arg(m, c, frame_byte(m, c, CELL_Y));
    dos16_push_ss_di_offset(m, c, frame_address(c, OCCUPANT_INDEX));
    dos16_push_ss_di_offset(m, c, frame_address(c, MAP_BYTE));
    return call_03E0_003E(m, c, 0x1C6C);
}

static void write_output_pointer(machine *m, cpu *c)
{
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_OUTPUT), POINTER_OFFSET);
    wr16(m, c->es, (uint16_t)(c->di + POINTER_SEGMENT), c->dx);
}

static void read_output_field(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_OUTPUT));
    dos16_les_di_read_al(m, c, c->es, c->di, field);
}

static bool subject_below_half(machine *m, cpu *c)
{
    /* Compare the actual segment and offset words, not physical addresses. */
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_OUTPUT),
                            POINTER_OFFSET, POINTER_SEGMENT);
    uint16_t segment = frame_word(m, c, ARG_SUBJECT + 2);
    cmp16(c, c->dx, segment);
    if (c->dx != segment)
        return false;
    uint16_t offset = frame_word(m, c, ARG_SUBJECT);
    cmp16(c, c->ax, offset);
    if (c->ax != offset)
        return false;

    read_output_field(m, c, PR_CHARACTER_MAXIMUM_HP);
    clear_ah(c);
    c->ax = shr16(c, c->ax, 1);
    c->dx = c->ax;
    read_output_field(m, c, PR_COMBATANT_CURRENT_HP);
    clear_ah(c);
    cmp16(c, c->ax, c->dx);
    return (int16_t)c->ax < (int16_t)c->dx;
}

static bool prefer_occupant(machine *m, cpu *c)
{
    /* Publish the current occupant even if a later test rejects it. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, OCCUPANT_INDEX));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + SLOT_POINTERS));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + SLOT_POINTERS + 2));
    write_output_pointer(m, c);

    read_output_field(m, c, PR_COMBATANT_SIDE);
    c->di = les(m, c, c->ss, frame_address(c, ARG_SUBJECT));
    uint8_t subject_10e = rd8(m, c->es, (uint16_t)(c->di + PR_COMBATANT_SIDE));
    cmp8(c, get_al(c), subject_10e);
    if (get_al(c) != subject_10e)
        return false;

    read_output_field(m, c, PR_COMBATANT_CURRENT_HP);
    c->di = les(m, c, c->ss, frame_address(c, ARG_OUTPUT));
    c->di = les(m, c, c->es, c->di);
    uint8_t bound = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MAXIMUM_HP));
    cmp8(c, get_al(c), bound);
    if (get_al(c) >= bound)
        return false;

    read_output_field(m, c, PR_COMBATANT_CURRENT_HP);
    uint8_t best = frame_byte(m, c, BEST_11B);
    cmp8(c, get_al(c), best);
    return get_al(c) < best || subject_below_half(m, c);
}

static void save_occupant(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_OUTPUT),
                            POINTER_OFFSET, POINTER_SEGMENT);
    frame_store16(m, c, BEST_OFFSET, c->ax);
    frame_store16(m, c, BEST_SEGMENT, c->dx);
    read_output_field(m, c, PR_COMBATANT_CURRENT_HP);
    frame_store8(m, c, BEST_11B, get_al(c));
}

static void index_record(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->dx = RECORD_SIZE;
    mul16(c, c->dx);
    c->di = c->ax;
}

static bool fallback_matches(machine *m, cpu *c)
{
    index_record(m, c, RECORD_INDEX);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + RECORD_POINTER));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + RECORD_POINTER + 2)));
    if (c->ax == 0)
        return false;

    index_record(m, c, RECORD_INDEX);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + RECORD_POINTER));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + PR_FALLBACK_CHARACTER_CONDITION)));
    push_cs_pointer(m, c, EXCLUSION_SET);
    if (!call_0AF8_0DC0(m, c, 0x1D78))
        return false;
    /* FLAGS: SYSTEM set IN returns membership in ZF, not a register value. */
    if (!flag_z(c))
        return false;

    index_record(m, c, RECORD_INDEX);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + RECORD_X)));
    uint8_t x = frame_byte(m, c, CELL_X);
    cmp8(c, get_al(c), x);
    if (get_al(c) != x)
        return false;
    index_record(m, c, RECORD_INDEX);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + RECORD_Y)));
    uint8_t y = frame_byte(m, c, CELL_Y);
    cmp8(c, get_al(c), y);
    return get_al(c) == y;
}

static bool scan_fallbacks(machine *m, cpu *c)
{
    uint8_t map_byte = frame_byte(m, c, MAP_BYTE);
    cmp8(c, map_byte, 0x1F);
    if (map_byte != 0x1F)
        return true;
    set_al(c, rd8(m, c->ds, RECORD_COUNT));
    frame_store8(m, c, RECORD_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, RECORD_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    /* The last matching record wins, even across different empty cells. */
    frame_store8(m, c, RECORD_INDEX, get_al(c));
    for (;;) {
        bool match = fallback_matches(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (match) {
            set_al(c, frame_byte(m, c, RECORD_INDEX));
            frame_store8(m, c, FALLBACK_INDEX, get_al(c));
        }
        set_al(c, frame_byte(m, c, RECORD_INDEX));
        limit = frame_byte(m, c, RECORD_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return true;
        frame_store8(m, c, RECORD_INDEX, inc8(c, frame_byte(m, c, RECORD_INDEX)));
    }
}

static bool use_fallback(machine *m, cpu *c)
{
    uint8_t best = frame_byte(m, c, BEST_11B);
    cmp8(c, best, 8);
    if (best < 8)
        return false;
    uint8_t fallback = frame_byte(m, c, FALLBACK_INDEX);
    cmp8(c, fallback, 0);
    return fallback != 0;
}

static void publish_selection(machine *m, cpu *c)
{
    if (use_fallback(m, c)) {
        index_record(m, c, FALLBACK_INDEX);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + RECORD_POINTER));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + RECORD_POINTER + 2));
    } else {
        c->ax = frame_word(m, c, BEST_OFFSET);
        c->dx = frame_word(m, c, BEST_SEGMENT);
    }
    write_output_pointer(m, c);

    /* The output can alias its own address, so check the pointer through a fresh load. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_OUTPUT), POINTER_OFFSET);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + POINTER_SEGMENT)));
    frame_store8(m, c, FOUND, c->ax != 0);
    set_al(c, frame_byte(m, c, FOUND));
}

static void ovl_005e_1bf8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, BEST_OFFSET, c->ax);
    frame_store16(m, c, BEST_SEGMENT, c->ax);
    frame_store8(m, c, FALLBACK_INDEX, 0);
    frame_store8(m, c, BEST_11B, 0xFF);
    frame_store8(m, c, DISPLACEMENT_INDEX, 0);

    for (;;) {
        if (!read_neighbor_cell(m, c))
            return;
        uint8_t occupant = frame_byte(m, c, OCCUPANT_INDEX);
        cmp8(c, occupant, 0);
        if (occupant != 0) {
            if (prefer_occupant(m, c))
                save_occupant(m, c);
        } else if (!scan_fallbacks(m, c)) {
            return;
        }
        uint8_t index = frame_byte(m, c, DISPLACEMENT_INDEX);
        cmp8(c, index, 8);
        if (index == 8)
            break;
        frame_store8(m, c, DISPLACEMENT_INDEX, inc8(c, frame_byte(m, c, DISPLACEMENT_INDEX)));
    }
    publish_selection(m, c);
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_select_neighbor_occupant_or_fallback_record, 0x1BF8u, ovl_005e_1bf8)
