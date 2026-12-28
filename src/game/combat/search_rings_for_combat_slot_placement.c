/* OVL_0033_1577: search for a placement for the low byte of the slot word.
 * Walk until FOUND or EXHAUSTED is nonzero. Return AL = 0 if exhausted, else 1.
 * An outside position can leave FOUND at its incoming stack value. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(1403)
DOS16_CALL_NEAR(01AD)
DOS16_CALL_NEAR(1434)

enum {
    SLOT = 6,
    RESULT = -1, FOUND = -2, FIRST_RING = -3, EXHAUSTED = -4,
    OUTSIDE = -5, PROBE_MISS = -6, STATE = -7,
    FACING = -8, DIRECTION = -9, PROBE_INDEX = -0xA,
    STEP_X = -0xB, STEP_Y = -0xC,
    CELL_X = -0xD, CELL_Y = -0xE,
    RING = -0xF, STEP_LENGTH = -0x10,
    ORIGIN_X = -0x11, ORIGIN_Y = -0x12,
    STEP_COUNT = -0x13, PASS = -0x14,
    BASE_X = -0x15, BASE_Y = -0x16,
    POSITION_X = -0x17, POSITION_Y = -0x18,
};

enum {
    PROBE_FACINGS = 0x02D2, PASS_DIRECTIONS = 0x02E2,
    QUADRANT_FACINGS = 0x02F2, BASE_X_TABLE = 0x02F6, BASE_Y_TABLE = 0x02FE,
    STEP_X_TABLE = 0x2736, STEP_Y_TABLE = 0x273F,
    MAP_ORIGIN_X = 0x4650, MAP_ORIGIN_Y = 0x4652,
    MAP_STEP_LIMIT = 0x4654, MAP_ROW = 0x4656, PLACEMENT_MAP = 0x4658,
    MODE_BYTE = 0x49FA,
};

enum { START_RING = 1, FIRST_SIDE = 2, SECOND_SIDE = 3 };

static bool byte_equals(machine *m, cpu *c, int slot, uint8_t expected)
{
    uint8_t value = frame_byte(m, c, slot);
    cmp8(c, value, expected);
    return value == expected;
}

static void increment_byte(machine *m, cpu *c, int slot)
{
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
}

static void load_map_byte(machine *m, cpu *c, uint16_t table)
{
    set_al(c, rd8(m, c->ds, PLACEMENT_MAP));
    cbw(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
}

/* Both direction tables use four times the signed row plus an unsigned index. */
static void index_direction_table(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->dx = c->ax;
    load_map_byte(m, c, MAP_ROW);
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->dx);
}

static void load_step_component(machine *m, cpu *c, unsigned turns, uint16_t table, int step)
{
    /* The quadrant is (direction + turns) % 4. The two-turn path uses two INCs. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, DIRECTION));
    if (turns == 3) {
        c->ax = add16(c, c->ax, 3);
    } else {
        c->ax = inc16(c, c->ax);
        if (turns == 2)
            c->ax = inc16(c, c->ax);
    }
    cwd(c);
    c->cx = 4;
    idiv16(c, c->cx);
    uint16_t quotient = c->ax;
    c->ax = c->dx;
    c->dx = quotient;

    c->di = c->ax;
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + QUADRANT_FACINGS)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
    frame_store8(m, c, step, get_al(c));
}

static void load_step_vector(machine *m, cpu *c, unsigned turns)
{
    load_step_component(m, c, turns, STEP_X_TABLE, STEP_X);
    load_step_component(m, c, turns, STEP_Y_TABLE, STEP_Y);
}

/* Unsigned MUL of the zero-extended distance and the sign-extended step. */
static void scale_step(machine *m, cpu *c, int distance, int step)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, distance));
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, step));
    cbw(c);
    mul16(c, c->dx);
}

static void set_base_coordinate(machine *m, cpu *c, int step, uint16_t table, int base)
{
    scale_step(m, c, RING, step);
    c->cx = c->ax;

    /* Pass zero uses the first four entries; later passes use the next four. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, DIRECTION));
    c->dx = c->ax;
    uint8_t pass = frame_byte(m, c, PASS);
    cmp8(c, pass, 0);
    set_al(c, 0);
    if (pass > 0)
        c->ax = inc16(c, c->ax);
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
    cbw(c);
    c->ax = add16(c, c->ax, c->cx);
    frame_store8(m, c, base, get_al(c));
}

static void start_ring(machine *m, cpu *c)
{
    load_step_vector(m, c, 2);
    set_base_coordinate(m, c, STEP_X, BASE_X_TABLE, BASE_X);
    set_base_coordinate(m, c, STEP_Y, BASE_Y_TABLE, BASE_Y);
    set_al(c, frame_byte(m, c, BASE_X));
    frame_store8(m, c, POSITION_X, get_al(c));
    set_al(c, frame_byte(m, c, BASE_Y));
    frame_store8(m, c, POSITION_Y, get_al(c));
    frame_store8(m, c, STEP_LENGTH, 1);
    frame_store8(m, c, STATE, FIRST_SIDE);
    frame_store8(m, c, STEP_COUNT, 1);
}

static void step_from_base(machine *m, cpu *c, int step, int base, int position)
{
    scale_step(m, c, STEP_LENGTH, step);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, base));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, position, get_al(c));
}

static void next_position(machine *m, cpu *c)
{
    index_direction_table(m, c, PASS);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + PASS_DIRECTIONS)));
    c->ax = shr16(c, c->ax, 1);
    frame_store8(m, c, DIRECTION, get_al(c));

    set_al(c, frame_byte(m, c, STATE));
    cmp8(c, get_al(c), START_RING);
    if (get_al(c) == START_RING) {
        start_ring(m, c);
        return;
    }

    /* Alternate sides at the same distance before extending the walk. */
    cmp8(c, get_al(c), FIRST_SIDE);
    bool first_side = get_al(c) == FIRST_SIDE;
    if (!first_side) {
        cmp8(c, get_al(c), SECOND_SIDE);
        if (get_al(c) != SECOND_SIDE)
            return;
    }
    load_step_vector(m, c, first_side ? 1 : 3);
    step_from_base(m, c, STEP_X, BASE_X, POSITION_X);
    step_from_base(m, c, STEP_Y, BASE_Y, POSITION_Y);
    frame_store8(m, c, STATE, first_side ? SECOND_SIDE : FIRST_SIDE);
    if (!first_side)
        increment_byte(m, c, STEP_LENGTH);
    increment_byte(m, c, STEP_COUNT);
}

static bool position_in_grid(machine *m, cpu *c)
{
    uint8_t x = frame_byte(m, c, POSITION_X);
    cmp8(c, x, 0);
    if ((int8_t)x < 0)
        return false;
    uint8_t y = frame_byte(m, c, POSITION_Y);
    cmp8(c, y, 0);
    if ((int8_t)y < 0)
        return false;
    x = frame_byte(m, c, POSITION_X);
    cmp8(c, x, 10);
    if ((int8_t)x > 10)
        return false;
    y = frame_byte(m, c, POSITION_Y);
    cmp8(c, y, 5);
    return (int8_t)y <= 5;
}

static void push_position(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, POSITION_X));
    push_byte_arg(m, c, frame_byte(m, c, POSITION_Y));
}

/* U33_PLACE_SEARCH_1577: for an outside x,y, +1403 returns nonzero AL
 * when both axes are outside. Each caller tests AL separately. */
static bool call_axis_test(machine *m, cpu *c, uint16_t return_ip)
{
    push_position(m, c);
    return call_near_1403(m, c, return_ip);
}

static bool ring_limit_reached(machine *m, cpu *c)
{
    if (!byte_equals(m, c, FIRST_RING, 0)) {
        load_map_byte(m, c, MAP_STEP_LIMIT);
        cbw(c);
        c->dx = c->ax;
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, STEP_COUNT));
        cmp16(c, c->ax, c->dx);
        if ((int16_t)c->ax >= (int16_t)c->dx)
            return true;
    }

    if (!byte_equals(m, c, FIRST_RING, 0))
        return false;
    uint8_t steps = frame_byte(m, c, STEP_COUNT);
    cmp8(c, steps, 11);
    return steps > 11;
}

/* Add the signed byte in AL to the signed per-map origin, keeping the low byte. */
static void add_map_origin(machine *m, cpu *c, uint16_t table, int destination)
{
    cbw(c);
    c->dx = c->ax;
    load_map_byte(m, c, table);
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, destination, get_al(c));
}

static void locate_party_cell(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X));
    add_map_origin(m, c, MAP_ORIGIN_X, CELL_X);
    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    add_map_origin(m, c, MAP_ORIGIN_Y, CELL_Y);
}

static void push_cell_and_facing(machine *m, cpu *c)
{
    /* Each argument replaces AL only; the full AX word goes on the stack. */
    push_byte_arg(m, c, frame_byte(m, c, CELL_X));
    push_byte_arg(m, c, frame_byte(m, c, CELL_Y));
    push_byte_arg(m, c, frame_byte(m, c, FACING));
}

/* +01AD probes x, y and facing (U33_CELL_LOOKUP_012B). A skipped probe misses. */
static bool probe_party_cell(machine *m, cpu *c, int index_slot, uint16_t return_ip)
{
    index_direction_table(m, c, index_slot);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PROBE_FACINGS)));
    frame_store8(m, c, FACING, get_al(c));
    uint8_t mode = rd8(m, c->ds, MODE_BYTE);
    cmp8(c, mode, 1);
    if (mode > 1)
        return false;
    push_cell_and_facing(m, c);
    if (!call_near_01AD(m, c, return_ip))
        return false;
    cmp8(c, get_al(c), 1);
    return get_al(c) == 1;
}

static bool needs_ring_probes(machine *m, cpu *c)
{
    uint8_t map = rd8(m, c->ds, PLACEMENT_MAP);
    cmp8(c, map, 0);
    if (map != 0)
        return false;
    uint8_t row = rd8(m, c->ds, MAP_ROW);
    set_al(c, row);
    set_al(c, shr8(c, get_al(c), 1));
    return (row & 1) != 0 && byte_equals(m, c, PASS, 0) && byte_equals(m, c, RING, 1);
}

static bool probe_first_ring(machine *m, cpu *c)
{
    locate_party_cell(m, c);
    frame_store8(m, c, PROBE_MISS, 0);
    frame_store8(m, c, PROBE_INDEX, 1);
    for (;;) {
        bool hit = probe_party_cell(m, c, PROBE_INDEX, 0x1897);
        if (m->status != PR_DOS16_OK)
            return false;
        if (!hit)
            frame_store8(m, c, PROBE_MISS, 1);
        if (byte_equals(m, c, PROBE_INDEX, 3))
            break;
        increment_byte(m, c, PROBE_INDEX);
    }
    if (!byte_equals(m, c, PROBE_MISS, 0))
        increment_byte(m, c, RING);
    return true;
}

static bool update_ring(machine *m, cpu *c)
{
    uint8_t state = frame_byte(m, c, STATE);
    cmp8(c, state, START_RING);
    if (state <= START_RING)
        return true;

    /* Leaving just one axis ends the ring without checking the step count. */
    bool one_axis_outside = false;
    if (!byte_equals(m, c, OUTSIDE, 0)) {
        if (!call_axis_test(m, c, 0x17CB))
            return false;
        one_axis_outside = test_al(m, c) == 0;
    }
    if (!one_axis_outside && !ring_limit_reached(m, c))
        return true;

    increment_byte(m, c, RING);
    if (needs_ring_probes(m, c) && !probe_first_ring(m, c))
        return false;
    frame_store8(m, c, STATE, START_RING);
    frame_store8(m, c, FIRST_RING, 0);
    return true;
}

static void shift_origin(machine *m, cpu *c, uint16_t step_table, uint16_t origin_table, int origin)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, FACING));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + step_table)));
    add_map_origin(m, c, origin_table, origin);
}

static bool update_pass(machine *m, cpu *c)
{
    if (byte_equals(m, c, OUTSIDE, 0))
        return true;
    if (!call_axis_test(m, c, 0x18CB))
        return false;
    if (test_al(m, c) == 0)
        return true;

    /* Both axes are outside. Try later passes until a miss supplies a new origin. */
    frame_store8(m, c, FOUND, 0);
    frame_store8(m, c, STATE, 0);
    for (;;) {
        uint8_t pass = frame_byte(m, c, PASS);
        cmp8(c, pass, 3);
        if (pass >= 3 || byte_equals(m, c, STATE, START_RING))
            break;
        increment_byte(m, c, PASS);
        locate_party_cell(m, c);
        bool hit = probe_party_cell(m, c, PASS, 0x1953);
        if (m->status != PR_DOS16_OK)
            return false;
        if (hit)
            continue;

        shift_origin(m, c, STEP_X_TABLE, MAP_ORIGIN_X, ORIGIN_X);
        shift_origin(m, c, STEP_Y_TABLE, MAP_ORIGIN_Y, ORIGIN_Y);
        frame_store8(m, c, RING, 0);
        frame_store8(m, c, STATE, START_RING);
    }
    if (!byte_equals(m, c, STATE, START_RING))
        frame_store8(m, c, EXHAUSTED, 1);
    return true;
}

static bool try_placement(machine *m, cpu *c)
{
    if (!byte_equals(m, c, OUTSIDE, 0))
        return true;
    push_byte_arg(m, c, frame_byte(m, c, SLOT));
    push_position(m, c);
    push_byte_arg(m, c, frame_byte(m, c, ORIGIN_X));
    push_byte_arg(m, c, frame_byte(m, c, ORIGIN_Y));
    push_byte_arg(m, c, frame_byte(m, c, PASS));
    if (!call_near_1434(m, c, 0x19CA))
        return false;
    frame_store8(m, c, FOUND, get_al(c));
    return true;
}

static void ovl_0033_1577(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x18);
    frame_store8(m, c, FIRST_RING, 1);
    frame_store8(m, c, EXHAUSTED, 0);
    frame_store8(m, c, STATE, START_RING);
    frame_store8(m, c, RING, 0);
    frame_store8(m, c, PASS, 0);
    load_map_byte(m, c, MAP_ORIGIN_X);
    frame_store8(m, c, ORIGIN_X, get_al(c));
    load_map_byte(m, c, MAP_ORIGIN_Y);
    frame_store8(m, c, ORIGIN_Y, get_al(c));

    do {
        next_position(m, c);
        frame_store8(m, c, OUTSIDE, position_in_grid(m, c) ? 0 : 1);
        if (!update_ring(m, c) || !update_pass(m, c) || !try_placement(m, c))
            return;
    } while (byte_equals(m, c, FOUND, 0) && byte_equals(m, c, EXHAUSTED, 0));

    frame_store8(m, c, RESULT, byte_equals(m, c, EXHAUSTED, 0) ? 1 : 0);
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_search_rings_for_combat_slot_placement, 0x1577u, ovl_0033_1577)
