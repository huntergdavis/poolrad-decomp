/* OVL_03B6_0207, GAME.OVR unit 3B6h [0207h,0283h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)

/* Constants. */
enum {
    CS_TITLE = 0x0206,
    FRAME_SZ = 2
};

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Push rectangle coordinates, zero flags, and empty title string pointer, then draw via 03F1:02E8. */
static bool draw_box(machine *m, cpu *c, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                     uint16_t ret_str, uint16_t ret_draw)
{
    push_al(m, c, x1);
    push_al(m, c, y1);
    push_al(m, c, x2);
    push_al(m, c, y2);
    push_al(m, c, 0);
    push_al(m, c, 0);

    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    c->di = CS_TITLE;
    push16(m, c, c->cs);
    push16(m, c, c->di);

    if (!call_0AF8_0B0B(m, c, ret_str))
        return false;
    return call_03F1_02E8(m, c, ret_draw);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!draw_box(m, c, 0x01, 0x01, 0x0F, 0x0F, 0x022E, 0x0233))
        return false;
    if (!draw_box(m, c, 0x11, 0x01, 0x26, 0x0F, 0x0254, 0x0259))
        return false;
    return draw_box(m, c, 0x01, 0x11, 0x26, 0x16, 0x027A, 0x027F);
}

static void ovl_03b6_0207(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_03b6_0207, 0x0207u, ovl_03b6_0207)
