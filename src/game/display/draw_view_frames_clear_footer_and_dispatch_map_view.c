/* RES_00BA_2B88, START.EXE segment BAh [2B88h,2C19h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(03E0, 0052)

/* Constants and globals. */
enum {
    CS_TITLE    = 0x2B87,
    DS_VIEW_PTR = 0x6716,
    VIEW_X      = 2,
    VIEW_Y      = 3,
    FRAME_SZ    = 2
};

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
/* Draw a framed box with empty title string at CS:2B87. */
static bool draw_box(machine *m, cpu *c, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                     uint16_t ret_str, uint16_t ret_draw)
{
    push_byte_arg(m, c, x1);
    push_byte_arg(m, c, y1);
    push_byte_arg(m, c, x2);
    push_byte_arg(m, c, y2);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);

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

/* Push view coordinate + 3 (sign-extended from byte) using DS:6716. */
static void push_view_coord(machine *m, cpu *c, uint16_t field_off)
{
    c->di = les(m, c, c->ds, DS_VIEW_PTR);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!call_03E0_002A(m, c, 0x2B93))
        return false;

    if (!draw_box(m, c, 0x01, 0x01, 0x15, 0x15, 0x2BB4, 0x2BB9))
        return false;
    if (!draw_box(m, c, 0x17, 0x01, 0x26, 0x15, 0x2BDA, 0x2BDF))
        return false;

    push_byte_arg(m, c, 0x00);
    push_byte_arg(m, c, 0x17);
    push_byte_arg(m, c, 0x27);
    push_byte_arg(m, c, 0x18);
    if (!call_03F1_0137(m, c, 0x2BF0))
        return false;

    push_view_coord(m, c, VIEW_X);
    push_view_coord(m, c, VIEW_Y);
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 0x08);
    return call_03E0_0052(m, c, 0x2C15);
}

static void res_00ba_2b88(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_draw_view_frames_clear_footer_and_dispatch_map_view, 0x2B88u, res_00ba_2b88)
