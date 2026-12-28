/* OVL_03C2_057B: test whether a target lies in the selected directional region.
 * Five word slots supply low bytes: direction, target Y/X and origin Y/X.
 * Out-of-grid coordinates return AL=0. Matching either origin returns AL=1.
 * Otherwise directions 0..7 return a predicate in AL, 8 (also FF) accepts,
 * and 9..254 return the preexisting byte at BP-1. RETF 10. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    DIRECTION = 6,
    TARGET_Y = 8,
    TARGET_X = 0x0A,
    ORIGIN_Y = 0x0C,
    ORIGIN_X = 0x0E,
    RESULT = -1,
    DISPLACED_X = -2,
    DISPLACED_Y = -3,

    MAX_X = 49,
    MAX_Y = 24,
    X_DISPLACEMENTS = 0x2736,
    Y_DISPLACEMENTS = 0x273F,
    ANY_DIRECTION = 8
};

static bool in_bounds(machine *m, cpu *c, int slot, uint8_t maximum)
{
    uint8_t coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, 0);
    if ((int8_t)coordinate < 0)
        return false;
    coordinate = frame_byte(m, c, slot);
    cmp8(c, coordinate, maximum);
    return (int8_t)coordinate <= (int8_t)maximum;
}

static void load_signed_coordinate(machine *m, cpu *c, int slot)
{
    set_al(c, frame_byte(m, c, slot));
    cbw(c);
}

static void displace_coordinate(machine *m, cpu *c, int origin, uint16_t table, int displaced)
{
    /* The index is unsigned. Sign-extend both addends and keep only the low byte. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, DIRECTION));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
    cbw(c);
    c->dx = c->ax;
    load_signed_coordinate(m, c, origin);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, displaced, get_al(c));
}

static bool target_matches(machine *m, cpu *c, int x_slot, int y_slot)
{
    set_al(c, frame_byte(m, c, x_slot));
    uint8_t target_x = frame_byte(m, c, TARGET_X);
    cmp8(c, get_al(c), target_x);
    if (get_al(c) != target_x)
        return false;

    set_al(c, frame_byte(m, c, y_slot));
    uint8_t target_y = frame_byte(m, c, TARGET_Y);
    cmp8(c, get_al(c), target_y);
    return get_al(c) == target_y;
}

/* Describe octants relative to the displaced origin. Right increases X; up decreases Y. */
enum horizontal_side { LEFT, RIGHT };
enum vertical_side { UP, DOWN };

static bool negative_slope(enum horizontal_side horizontal, enum vertical_side vertical)
{
    return (horizontal == RIGHT && vertical == UP) ||
           (horizontal == LEFT && vertical == DOWN);
}

/* Compare target Y with displaced Y + (positive X term - negative X term). */
static void compare_y_boundary(machine *m, cpu *c, int positive_x, int negative_x)
{
    load_signed_coordinate(m, c, DISPLACED_Y);
    c->cx = c->ax;
    load_signed_coordinate(m, c, negative_x);
    c->dx = c->ax;
    load_signed_coordinate(m, c, positive_x);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = c->ax;
    load_signed_coordinate(m, c, TARGET_Y);
    cmp16(c, c->ax, c->dx);
}

/* Compare target X with displaced X + positive Y term - negative Y term. */
static void compare_x_boundary(machine *m, cpu *c, int positive_y, int negative_y)
{
    load_signed_coordinate(m, c, negative_y);
    c->cx = c->ax;
    load_signed_coordinate(m, c, positive_y);
    c->dx = c->ax;
    load_signed_coordinate(m, c, DISPLACED_X);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = c->ax;
    load_signed_coordinate(m, c, TARGET_X);
    cmp16(c, c->ax, c->dx);
}

/* From the vertical axis to the diagonal, inclusive. Test the X side first. */
static bool vertical_octant(machine *m, cpu *c, enum vertical_side vertical,
                            enum horizontal_side horizontal)
{
    set_al(c, frame_byte(m, c, TARGET_X));
    uint8_t x = frame_byte(m, c, DISPLACED_X);
    cmp8(c, get_al(c), x);
    if (horizontal == RIGHT && (int8_t)get_al(c) < (int8_t)x)
        return false;
    if (horizontal == LEFT && (int8_t)get_al(c) > (int8_t)x)
        return false;

    if (negative_slope(horizontal, vertical))
        compare_y_boundary(m, c, DISPLACED_X, TARGET_X);
    else
        compare_y_boundary(m, c, TARGET_X, DISPLACED_X);
    if (vertical == UP)
        return (int16_t)c->ax <= (int16_t)c->dx;
    return (int16_t)c->ax >= (int16_t)c->dx;
}

/* From the horizontal axis to the diagonal, inclusive. Test the diagonal first. */
static bool horizontal_octant(machine *m, cpu *c, enum horizontal_side horizontal,
                              enum vertical_side vertical)
{
    if (negative_slope(horizontal, vertical))
        compare_x_boundary(m, c, DISPLACED_Y, TARGET_Y);
    else
        compare_x_boundary(m, c, TARGET_Y, DISPLACED_Y);
    if (horizontal == RIGHT && (int16_t)c->ax < (int16_t)c->dx)
        return false;
    if (horizontal == LEFT && (int16_t)c->ax > (int16_t)c->dx)
        return false;

    set_al(c, frame_byte(m, c, TARGET_Y));
    uint8_t y = frame_byte(m, c, DISPLACED_Y);
    cmp8(c, get_al(c), y);
    if (vertical == UP)
        return (int8_t)get_al(c) <= (int8_t)y;
    return (int8_t)get_al(c) >= (int8_t)y;
}

static bool direction_is(cpu *c, uint8_t direction)
{
    cmp8(c, get_al(c), direction);
    return get_al(c) == direction;
}

static void test_direction(machine *m, cpu *c)
{
    /* Each region spans two adjacent octants. A match skips the second test. */
    set_al(c, frame_byte(m, c, DIRECTION));
    bool inside;
    if (direction_is(c, 0))
        inside = vertical_octant(m, c, UP, RIGHT) || vertical_octant(m, c, UP, LEFT);
    else if (direction_is(c, 1))
        inside = vertical_octant(m, c, UP, RIGHT) || horizontal_octant(m, c, RIGHT, UP);
    else if (direction_is(c, 2))
        inside = horizontal_octant(m, c, RIGHT, UP) || horizontal_octant(m, c, RIGHT, DOWN);
    else if (direction_is(c, 3))
        inside = horizontal_octant(m, c, RIGHT, DOWN) || vertical_octant(m, c, DOWN, RIGHT);
    else if (direction_is(c, 4))
        inside = vertical_octant(m, c, DOWN, RIGHT) || vertical_octant(m, c, DOWN, LEFT);
    else if (direction_is(c, 5))
        inside = vertical_octant(m, c, DOWN, LEFT) || horizontal_octant(m, c, LEFT, DOWN);
    else if (direction_is(c, 6))
        inside = horizontal_octant(m, c, LEFT, DOWN) || horizontal_octant(m, c, LEFT, UP);
    else if (direction_is(c, 7))
        inside = horizontal_octant(m, c, LEFT, UP) || vertical_octant(m, c, UP, LEFT);
    else {
        /* Other than 8, the remaining modes leave the result slot untouched. */
        if (direction_is(c, ANY_DIRECTION))
            frame_store8(m, c, RESULT, 1);
        return;
    }
    set_al(c, inside);
    frame_store8(m, c, RESULT, get_al(c));
}

static void check_target(machine *m, cpu *c)
{
    if (!in_bounds(m, c, ORIGIN_X, MAX_X) || !in_bounds(m, c, ORIGIN_Y, MAX_Y) ||
        !in_bounds(m, c, TARGET_X, MAX_X) || !in_bounds(m, c, TARGET_Y, MAX_Y)) {
        frame_store8(m, c, RESULT, 0);
        return;
    }

    uint8_t direction = frame_byte(m, c, DIRECTION);
    cmp8(c, direction, 0xFF);
    if (direction == 0xFF)
        frame_store8(m, c, DIRECTION, ANY_DIRECTION);

    /* Both table reads precede even a match at the original point. */
    displace_coordinate(m, c, ORIGIN_X, X_DISPLACEMENTS, DISPLACED_X);
    displace_coordinate(m, c, ORIGIN_Y, Y_DISPLACEMENTS, DISPLACED_Y);
    if (target_matches(m, c, ORIGIN_X, ORIGIN_Y) ||
        target_matches(m, c, DISPLACED_X, DISPLACED_Y)) {
        frame_store8(m, c, RESULT, 1);
        return;
    }
    test_direction(m, c);
}

static void ovl_03c2_057b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    check_target(m, c);
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_test_grid_target_against_directional_region, 0x057Bu, ovl_03c2_057b)
