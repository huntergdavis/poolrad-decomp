/* RES_0709_0CAB clears the screen according to the mode byte at DS:4A1E.
 * Modes 0 and 2 zero two and four 8000-byte regions respectively; mode 1
 * fills two full-screen rectangles. Other modes do neither.
 * No arguments or scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(00B7)

enum {
    SCREEN_CLEAR_MODE = 0x4A1E,
};

/* FillChar takes segment:0000, a byte count and a zero fill byte.
 * The last push retains AH from the count. */
static bool clear_region(machine *m, cpu *c, uint16_t segment, uint16_t ret_ip)
{
    c->di = 0;
    push_word_arg(m, c, segment);
    push16(m, c, c->di);
    push_word_arg(m, c, 0x1F40);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, ret_ip);
}

static bool fill_screen_rectangle(machine *m, cpu *c,
    uint8_t PR_REQUESTED_PAGE, /* Resolved: PR_REQUESTED_PAGE - fifth byte for 00B7, 0 on the first fill and 1 on the second.
                        * Earlier guess: page number; because 00B7 calls the page selector 00A0. */
    uint16_t ret_ip)
{
    PUSH_BYTE_ARGS(m, c, 0, 0, 0x27, 0x18, PR_REQUESTED_PAGE, 0);
    return call_near_00B7(m, c, ret_ip);
}

static bool clear_screen(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, SCREEN_CLEAR_MODE));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        return clear_region(m, c, 0xBA00, 0x0CC9)
            && clear_region(m, c, 0xB800, 0x0CDD);

    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return fill_screen_rectangle(m, c, 0, 0x0CFA)
            && fill_screen_rectangle(m, c, 1, 0x0D10);

    cmp8(c, get_al(c), 2);
    if (get_al(c) != 2)
        return true;
    return clear_region(m, c, 0xB800, 0x0D2A)
        && clear_region(m, c, 0xBA00, 0x0D3E)
        && clear_region(m, c, 0xBC00, 0x0D52)
        && clear_region(m, c, 0xBE00, 0x0D66);
}

static void res_0709_0cab(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!clear_screen(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_clear_video_screen_storage_by_mode, 0x0CABu, res_0709_0cab)
