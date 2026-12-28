/* OVL_0033_1434: try to claim one position in an 11 by 6 placement grid.
 * The six argument words supply low bytes: slot, signed x and y, ARG_A,
 * ARG_8 and ARG_6. An available cell gets a slot origin before the scan.
 * AL reloads the result byte: 0 on failure, 1 on a claim unless clearing
 * the availability byte also clears the result at the same address. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 0070)

enum {
    PR_ARG_PLACEMENT_SEARCH_PASS = 6,   /* Resolved: PR_ARG_PLACEMENT_SEARCH_PASS - Placement search pass byte selecting one availability-grid plane. */
    PR_ORIGIN_Y = 8,   /* Resolved: PR_ORIGIN_Y - signed byte scaled by 5 in both origin coordinates */
    PR_ORIGIN_X = 0xA, /* Resolved: PR_ORIGIN_X - signed byte scaled by 6 in the x origin only */
    CELL_Y = 0xC,
    CELL_X = 0xE,
    SLOT = 0x10,
    CLAIM_RESULT = -1,
    OCCUPANT = -2,
    BEST_CLASS = -3,

    CLASS_WEIGHTS = 0x2744,
    AVAILABILITY = 0x4440,
    MAP_BYTE = 0x4658,
    SLOT_POINTERS = 0x65B9,
};

/* DI = 264 * map byte + 66 * ARG_6 + 11 * y + x, modulo 65536.
 * Only ARG_6 is zero-extended. The unsigned multiplies contribute their low words. */
static void load_availability_index(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CELL_X));
    cbw(c);
    push16(m, c, c->ax);

    set_al(c, frame_byte(m, c, CELL_Y));
    cbw(c);
    c->dx = 11;
    mul16(c, c->dx);
    c->bx = c->ax;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PR_ARG_PLACEMENT_SEARCH_PASS));
    c->dx = 66;
    mul16(c, c->dx);
    c->cx = c->ax;

    set_al(c, rd8(m, c->ds, MAP_BYTE));
    cbw(c);
    c->dx = 264;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    c->di = add16(c, c->di, c->bx);
    c->ax = pop16(m, c);
    c->di = add16(c, c->di, c->ax);
}

static bool cell_available(machine *m, cpu *c)
{
    /* Each signed bound check reads its coordinate anew. */
    uint8_t x = frame_byte(m, c, CELL_X);
    cmp8(c, x, 0);
    if ((int8_t)x < 0)
        return false;
    uint8_t y = frame_byte(m, c, CELL_Y);
    cmp8(c, y, 0);
    if ((int8_t)y < 0)
        return false;

    x = frame_byte(m, c, CELL_X);
    cmp8(c, x, 10);
    if ((int8_t)x > 10)
        return false;
    y = frame_byte(m, c, CELL_Y);
    cmp8(c, y, 5);
    if ((int8_t)y > 5)
        return false;

    load_availability_index(m, c);
    uint8_t available = rd8(m, c->ds, (uint16_t)(c->di + AVAILABILITY));
    cmp8(c, available, 0);
    return available != 0;
}

static void load_four_byte_record_offset(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static void load_shared_origin_term(machine *m, cpu *c)
{
    /* AX = 5 * sign-extended ARG_8. */
    set_al(c, frame_byte(m, c, PR_ORIGIN_Y));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
}

static void record_slot_origin(machine *m, cpu *c)
{
    /* Store the low byte of x + 6 * ARG_A + 5 * ARG_8 + 22. */
    load_shared_origin_term(m, c);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, PR_ORIGIN_X));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, CELL_X));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = add16(c, c->ax, 22);
    set_dl(c, get_al(c));
    load_four_byte_record_offset(m, c, SLOT);
    wr8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_SLOT_X), get_dl(c));

    /* Read the arguments again for y + 5 * ARG_8 + 10. */
    load_shared_origin_term(m, c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, CELL_Y));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, 10);
    set_dl(c, get_al(c));
    load_four_byte_record_offset(m, c, SLOT);
    wr8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_SLOT_Y), get_dl(c));
}

static bool scan_neighbourhood(machine *m, cpu *c)
{
    /* U33_CELL_CLAIM_1434: unit 3C6 +0CB9 takes the slot pointer, AX
     * with AL = 8, and far addresses for the occupant and best class. */
    load_four_byte_record_offset(m, c, SLOT);
    push_far_pointer_at(m, c, c->ds, (uint16_t)(c->di + SLOT_POINTERS));
    push_byte_arg(m, c, 8);
    dos16_push_ss_di_offset(m, c, frame_address(c, OCCUPANT));
    dos16_push_ss_di_offset(m, c, frame_address(c, BEST_CLASS));
    return call_03E0_0070(m, c, 0x1513);
}

static bool scan_blocks_claim(machine *m, cpu *c)
{
    uint8_t occupant = frame_byte(m, c, OCCUPANT);
    cmp8(c, occupant, 0);
    if (occupant != 0)
        return true;

    uint8_t best_class = frame_byte(m, c, BEST_CLASS);
    cmp8(c, best_class, 0);
    if (best_class == 0)
        return true;

    load_four_byte_record_offset(m, c, BEST_CLASS);
    uint8_t weight = rd8(m, c->ds, (uint16_t)(c->di + CLASS_WEIGHTS));
    cmp8(c, weight, 0xFF);
    return weight == 0xFF;
}

static void ovl_0033_1434(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    bool claim = cell_available(m, c);
    if (claim) {
        record_slot_origin(m, c);
        bool blocked = scan_neighbourhood(m, c) && scan_blocks_claim(m, c);
        if (m->status != PR_DOS16_OK)
            return;
        claim = !blocked;
    }

    frame_store8(m, c, CLAIM_RESULT, claim ? 1 : 0);
    if (claim) {
        /* The scan and result store can alias the inputs to this index. */
        load_availability_index(m, c);
        wr8(m, c->ds, (uint16_t)(c->di + AVAILABILITY), 0);
    }
    set_al(c, frame_byte(m, c, CLAIM_RESULT));
    LEAVE_FRAME(m, c, 0xC);
}

DOS16_HANDLER(pr_claim_available_combat_placement_cell, 0x1434u, ovl_0033_1434)
