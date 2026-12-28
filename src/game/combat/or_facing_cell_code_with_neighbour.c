/* OVL_0033_01AD: look up two adjacent cells from opposite facings.
 * The argument words supply the low bytes of x, y and facing.
 * AL returns the bitwise OR of the two lookup result bytes. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(012B)

enum {
    FACING = 6,
    CELL_Y = 8,
    CELL_X = 0xA,
    PAIR_RESULT = -1,
    CELL_RESULT = -2,
    NEIGHBOUR_RESULT = -3,
    OPPOSITE_FACING = -4,

    X_STEP_BY_FACING = 0x2736,
    Y_STEP_BY_FACING = 0x273F,
};

static void save_opposite_facing(machine *m, cpu *c)
{
    /* The signed remainder of (zero-extended facing + 4) / 8 is in DX. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FACING));
    c->ax = add16(c, c->ax, 4);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t quotient = c->ax;
    c->ax = c->dx;
    c->dx = quotient;
    frame_store8(m, c, OPPOSITE_FACING, get_al(c));
}

static void push_neighbour_coordinate(machine *m, cpu *c, int coordinate, uint16_t steps)
{
    /* Index by unsigned facing, but sign-extend both bytes of the sum separately. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FACING));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + steps)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, coordinate));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
}

/* U33_CELL_PAIR_01AD: +012B takes the two words already pushed, facing
 * in a full AX push (AH retained), and this frame's BP. Save its AL. */
static bool lookup_cell(machine *m, cpu *c, int facing, uint16_t return_ip, int result)
{
    push_byte_arg(m, c, frame_byte(m, c, facing));
    push16(m, c, c->bp);
    if (!call_near_012B(m, c, return_ip))
        return false;
    frame_store8(m, c, result, get_al(c));
    return true;
}

static void ovl_0033_01ad(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    save_opposite_facing(m, c);

    /* Only the first pair of coordinate pushes retains AH. */
    push_byte_arg(m, c, frame_byte(m, c, CELL_X));
    push_byte_arg(m, c, frame_byte(m, c, CELL_Y));
    if (!lookup_cell(m, c, FACING, 0x01D6, CELL_RESULT))
        return;

    push_neighbour_coordinate(m, c, CELL_X, X_STEP_BY_FACING);
    push_neighbour_coordinate(m, c, CELL_Y, Y_STEP_BY_FACING);
    if (!lookup_cell(m, c, OPPOSITE_FACING, 0x020C, NEIGHBOUR_RESULT))
        return;

    set_al(c, frame_byte(m, c, CELL_RESULT));
    set_al(c, or8(c, get_al(c), frame_byte(m, c, NEIGHBOUR_RESULT)));
    frame_store8(m, c, PAIR_RESULT, get_al(c));
    set_al(c, frame_byte(m, c, PAIR_RESULT));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_or_facing_cell_code_with_neighbour, 0x01ADu, ovl_0033_01ad)
