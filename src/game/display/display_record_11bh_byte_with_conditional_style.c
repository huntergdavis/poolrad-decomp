/* RES_00BA_0973: print the node's +11B byte in decimal at (x, y).
 * Takes a far node pointer and byte arguments x, y and style override.
 * A nonzero override selects style 0D. Returns the printer's AL. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(1037)
DOS16_CALL_FAR(0709, 0626)

enum {
    ARG_OVERRIDE = 6,
    ARG_Y = 8,
    ARG_X = 0xA,
    ARG_NODE = 0xC,
    LOCAL_STYLE = -1,
    LOCAL_TEXT = -0x102,
    PR_CHARACTER_MAXIMUM_HP = 0x32,   /* byte used as the unsigned style threshold */
    PR_CHARACTER_CURRENT_HP = 0x11B, /* Resolved: PR_CHARACTER_CURRENT_HP - Current HP shown by the resident character display leaf. */
};

static void select_print_style(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_NODE), PR_CHARACTER_CURRENT_HP);
    c->di = les(m, c, c->ss, frame_address(c, ARG_NODE));
    uint8_t threshold = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MAXIMUM_HP));
    cmp8(c, get_al(c), threshold);
    frame_store8(m, c, LOCAL_STYLE, get_al(c) < threshold ? 0x0E : 0x0A);

    uint8_t override_style = frame_byte(m, c, ARG_OVERRIDE);
    cmp8(c, override_style, 0);
    if (override_style != 0)
        frame_store8(m, c, LOCAL_STYLE, 0x0D);
}

static void push_print_y_and_style(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, ARG_Y));
    push_byte_arg(m, c, frame_byte(m, c, LOCAL_STYLE));
}

static void res_00ba_0973(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x102);
    select_print_style(m, c);

    /* The formatter leaves the text pointer on the stack for the printer. */
    push_byte_arg(m, c, frame_byte(m, c, ARG_X));
    push_print_y_and_style(m, c);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_TEXT));
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_NODE), PR_CHARACTER_CURRENT_HP);
    push16(m, c, c->ax);
    if (!call_near_1037(m, c, 0x09BE))
        return;
    if (!call_0709_0626(m, c, 0x09C3))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_display_record_11bh_byte_with_conditional_style, 0x0973u, res_00ba_0973)
