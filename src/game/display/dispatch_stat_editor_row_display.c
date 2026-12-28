/* OVL_006C_2033: choose the Modify Character display from the selector
 * byte in the caller's frame. Arguments: caller BP and a display flag
 * (low byte only). No value is collected from either display path. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0085, 002F)
DOS16_CALL_FAR(00BA, 0973)

enum {
    CALLER_BP = 6,
    DISPLAY_FLAG = 8,
    STAT_SELECTOR = -0xD,
    STAT_COUNT = 6
};

static uint8_t caller_selector(machine *m, cpu *c)
{
    c->di = frame_word(m, c, CALLER_BP);
    return rd8(m, c->ss, (uint16_t)(c->di + STAT_SELECTOR));
}

static bool display_selection(machine *m, cpu *c)
{
    uint8_t selector = caller_selector(m, c);
    cmp8(c, selector, STAT_COUNT);
    if (selector < STAT_COUNT) {
        /* The stat display takes a fresh selector and the flag, both through AL. */
        push_byte_arg(m, c, caller_selector(m, c));
        push_byte_arg(m, c, frame_byte(m, c, DISPLAY_FLAG));
        return call_0085_002F(m, c, 0x2051);
    }

    push_live_member(m, c);
    PUSH_BYTE_ARGS(m, c, 4, 18);
    push_byte_arg(m, c, frame_byte(m, c, DISPLAY_FLAG));
    /* Resolved: display_record_11bh_byte_with_conditional_style - takes the live member, x=4, y=18 and flag; result unused */
    return call_00BA_0973(m, c, 0x206A);
}

static void ovl_006c_2033(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!display_selection(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_dispatch_stat_editor_row_display, 0x2033u, ovl_006c_2033)
