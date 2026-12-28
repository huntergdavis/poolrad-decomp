/* OVL_005E_263D: find a direction for two far slot pointers.
 * Start at zero and return the direction byte in AL when the predicate
 * accepts it. The byte wraps if no direction succeeds. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03DB, 0034)

enum {
    ARG_SECOND_SLOT = 6,
    ARG_FIRST_SLOT = 0xA,
    RESULT = -1,
    DIRECTION = -2,
    FIRST_X = -3,
    FIRST_Y = -4,
    SECOND_X = -5,
    SECOND_Y = -6,
};

static bool read_slot_coordinates(machine *m, cpu *c, uint16_t slot,
                                  int x, int y, uint16_t x_return, uint16_t y_return)
{
    /* Each U3C6 getter takes a fresh copy of the slot pointer and returns a byte in AL. */
    push_frame_far_pointer(m, c, slot);
    if (!call_03E0_005C(m, c, x_return))
        return false;
    frame_store8(m, c, x, get_al(c));
    push_frame_far_pointer(m, c, slot);
    if (!call_03E0_0061(m, c, y_return))
        return false;
    frame_store8(m, c, y, get_al(c));
    return true;
}

static bool search_directions(machine *m, cpu *c)
{
    frame_store8(m, c, DIRECTION, 0);
    for (;;) {
        /* U3C2 +057B takes five AX words. Each byte replaces AL but retains AH. */
        push_byte_arg(m, c, frame_byte(m, c, FIRST_X));
        push_byte_arg(m, c, frame_byte(m, c, FIRST_Y));
        push_byte_arg(m, c, frame_byte(m, c, SECOND_X));
        push_byte_arg(m, c, frame_byte(m, c, SECOND_Y));
        push_byte_arg(m, c, frame_byte(m, c, DIRECTION));
        if (!call_03DB_0034(m, c, 0x2698))
            return false;
        if (test_al(m, c) != 0)
            return true;
        frame_store8(m, c, DIRECTION, inc8(c, frame_byte(m, c, DIRECTION)));
    }
}

static void ovl_005e_263d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!read_slot_coordinates(m, c, ARG_FIRST_SLOT, FIRST_X, FIRST_Y, 0x264E, 0x265C))
        return;
    if (!read_slot_coordinates(m, c, ARG_SECOND_SLOT, SECOND_X, SECOND_Y, 0x266A, 0x2678))
        return;
    if (!search_directions(m, c))
        return;

    set_al(c, frame_byte(m, c, DIRECTION));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_find_first_accepted_slot_direction, 0x263Du, ovl_005e_263d)
