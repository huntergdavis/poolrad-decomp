/* OVL_001C_18F8: ECL ON GOTO / ON GOSUB. No stack arguments.
 * Load a zero-based selector, count and target list. Jump to the selected
 * target, saving the return PC for GOSUB. An out-of-range selector leaves
 * the script PC after the list.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0075)

enum {
    SCRIPT_PC = 0x49ED,
    ECL_OPCODE = 0x6F7F,
    ON_GOTO_OPCODE = 0x25,
    SLOT_LOW_BASE = 0x7085,
    SLOT_HIGH_BASE = 0x7045,
    SELECTOR = -1,
    TARGET_COUNT = -2,
    TARGET_INDEX = -4,
    MATCH_FOUND = -5,
};

static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static bool load_target_list(machine *m, cpu *c)
{
    if (!load_operands(m, c, 2, 0x190A))
        return false;
    if (!read_slot(m, c, 1, 0x1912))
        return false;
    frame_store8(m, c, SELECTOR, get_al(c));
    if (!read_slot(m, c, 2, 0x191D))
        return false;
    frame_store8(m, c, TARGET_COUNT, get_al(c));

    /* Undo the loader's final PC advance before loading the target operands. */
    wr16(m, c->ds, SCRIPT_PC, dec16(c, rd16(m, c->ds, SCRIPT_PC)));
    return load_operands(m, c, frame_byte(m, c, TARGET_COUNT), 0x192D);
}

static bool more_targets(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, TARGET_INDEX));
    uint8_t count = frame_byte(m, c, TARGET_COUNT);
    cmp8(c, get_al(c), count);
    if (get_al(c) >= count)
        return false;

    uint8_t found = frame_byte(m, c, MATCH_FOUND);
    cmp8(c, found, 0);
    return found == 0;
}

static void load_target_slot(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TARGET_INDEX));
    c->ax = inc16(c, c->ax);
}

static void push_target_byte(machine *m, cpu *c, uint16_t table_base)
{
    load_target_slot(m, c);
    c->di = c->ax;
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + table_base)));
}

static bool jump_to_target(machine *m, cpu *c)
{
    uint8_t opcode = rd8(m, c->ds, ECL_OPCODE);
    cmp8(c, opcode, ON_GOTO_OPCODE);
    if (opcode == ON_GOTO_OPCODE) {
        /* Recompute the one-based slot separately for the two raw bytes. */
        push_target_byte(m, c, SLOT_LOW_BASE);
        push_target_byte(m, c, SLOT_HIGH_BASE);
        if (!call_002B_004D(m, c, 0x196D))
            return false;
        wr16(m, c->ds, SCRIPT_PC, c->ax);
        return true;
    }

    /* GOSUB takes the slot number, not the assembled address. */
    load_target_slot(m, c);
    push16(m, c, c->ax);
    return call_002B_0075(m, c, 0x197E);
}

static void ovl_001c_18f8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    frame_store8(m, c, MATCH_FOUND, 0);
    if (!load_target_list(m, c))
        return;

    frame_store8(m, c, TARGET_INDEX, 0);
    while (more_targets(m, c)) {
        set_al(c, frame_byte(m, c, SELECTOR));
        uint8_t index = frame_byte(m, c, TARGET_INDEX);
        cmp8(c, get_al(c), index);
        if (get_al(c) != index) {
            frame_store8(m, c, TARGET_INDEX, inc8(c, frame_byte(m, c, TARGET_INDEX)));
            continue;
        }
        if (!jump_to_target(m, c))
            return;
        frame_store8(m, c, MATCH_FOUND, 1);
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_indexed_goto_or_gosub, 0x18F8u, ovl_001c_18f8)
