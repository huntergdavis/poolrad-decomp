/* OVL_0075_02A4, GAME.OVR unit 75h [02A4h,06B3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_NEAR(0006)
DOS16_CALL_FAR(0709, 0DBE)

enum {
    LOC_BUF_100 = 0x100
};

static bool clear_text_area(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    return call_0709_0DD3(m, c, ret_ip);
}

static bool draw_text_row(machine *m, cpu *c, uint8_t row, uint16_t loc,
                          uint16_t cs_off, uint16_t r_copy, uint16_t r_draw)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, row);
    push_byte_arg(m, c, 0x0A);
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, r_copy))
        return false;
    return call_0709_0626(m, c, r_draw);
}

static bool open_and_blit(machine *m, cpu *c, uint8_t id, uint16_t x, uint16_t y,
                          uint16_t r_copy, uint16_t r_cat, uint16_t r_open, uint16_t r_blit)
{
    c->di = (uint16_t)(c->bp - LOC_BUF_100);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0175;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, r_copy)) return false;
    c->di = 0x4713;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, r_cat)) return false;

    push_byte_arg(m, c, id);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    c->di = 0x470E;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_0111(m, c, r_open)) return false;

    c->ax = x;
    if (x == 0)
        c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->ax = y;
    if (y == 0)
        c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push16(m, c, rd16(m, c->ds, 0x4710));
    push16(m, c, rd16(m, c->ds, 0x470E));
    push16(m, c, rd16(m, c->ds, 0x4A22));
    push16(m, c, rd16(m, c->ds, 0x4A20));
    return call_0464_0D71(m, c, r_blit);
}

static bool call_pause_scaled(machine *m, cpu *c, uint16_t a1, uint16_t a2, uint8_t a3, uint16_t ret_ip)
{
    c->ax = a1;
    push16(m, c, c->ax);
    c->ax = a2;
    push16(m, c, c->ax);
    push_byte_arg(m, c, a3);
    set_al(c, rd8(m, c->ds, 0x49E2));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->ax = 0x0A;
    c->ax = sub16(c, c->ax, c->dx);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->ax = shr16(c, c->ax, 1);
    push16(m, c, c->ax);
    return call_near_0006(m, c, ret_ip);
}

static void ovl_0075_02a4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0100);

    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = 0x4713;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x02C5)) return;

    set_al(c, rd8(m, c->ds, PR_GAME_MODE));
    wr8(m, c->ds, 0x4712, get_al(c));
    wr8(m, c->ds, PR_GAME_MODE, 7);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x470E, c->ax);
    wr16(m, c->ds, 0x4710, c->ax);

    if (!clear_text_area(m, c, 0x02E9)) return;
    if (!draw_text_row(m, c, 0x11, 0x24, 0x0114, 0x0301, 0x0306)) return;
    if (!draw_text_row(m, c, 0x12, 0x25, 0x0138, 0x031E, 0x0323)) return;
    if (!draw_text_row(m, c, 0x13, 0x18, 0x015D, 0x033B, 0x0340)) return;
    if (!call_00BA_27D9(m, c, 0x0345)) return;

    if (!open_and_blit(m, c, 1, 0, 0, 0x0355, 0x035F, 0x0372, 0x0393)) return;
    if (!call_pause_scaled(m, c, 3, 5, 2, 0x03B9)) return;
    if (!open_and_blit(m, c, 3, 0, 0, 0x03C9, 0x03D3, 0x03E6, 0x0407)) return;

    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x67C));
    cmp16(c, count, 1);
    if (count > 1) {
        if (!open_and_blit(m, c, 4, 0, 0x0B, 0x0423, 0x042D, 0x0440, 0x0462)) return;
    }
    c->di = les(m, c, c->ds, 0x49D6);
    count = rd16(m, c->es, (uint16_t)(c->di + 0x67C));
    cmp16(c, count, 2);
    if (count > 2) {
        if (!open_and_blit(m, c, 5, 0x0D, 9, 0x047E, 0x0488, 0x049B, 0x04BE)) return;
    }
    c->di = les(m, c, c->ds, 0x49D6);
    count = rd16(m, c->es, (uint16_t)(c->di + 0x67C));
    cmp16(c, count, 3);
    if (count > 3) {
        if (!open_and_blit(m, c, 6, 0, 9, 0x04DA, 0x04E4, 0x04F7, 0x0519)) return;
    }

    if (!clear_text_area(m, c, 0x052A)) return;
    if (!draw_text_row(m, c, 0x11, 0x24, 0x017B, 0x0542, 0x0547)) return;
    if (!draw_text_row(m, c, 0x12, 0x25, 0x019F, 0x055F, 0x0564)) return;
    if (!draw_text_row(m, c, 0x13, 0x27, 0x01C4, 0x057C, 0x0581)) return;
    if (!draw_text_row(m, c, 0x14, 0x20, 0x01EB, 0x0599, 0x059E)) return;
    if (!draw_text_row(m, c, 0x15, 0x25, 0x020B, 0x05B6, 0x05BB)) return;
    if (!draw_text_row(m, c, 0x16, 0x09, 0x0230, 0x05D3, 0x05D8)) return;

    if (!call_pause_scaled(m, c, 3, 1, 7, 0x05FE)) return;

    if (!clear_text_area(m, c, 0x060F)) return;
    if (!draw_text_row(m, c, 0x11, 0x27, 0x0239, 0x0627, 0x062C)) return;
    if (!draw_text_row(m, c, 0x12, 0x28, 0x0260, 0x0644, 0x0649)) return;
    if (!draw_text_row(m, c, 0x13, 0x13, 0x0288, 0x0661, 0x0666)) return;
    if (!draw_text_row(m, c, 0x14, 0x09, 0x029B, 0x067E, 0x0683)) return;

    c->ax = 3;
    push16(m, c, c->ax);
    c->ax = 1;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, 1);
    if (!call_near_0006(m, c, 0x0695)) return;

    if (!call_0709_0DBE(m, c, 0x069A)) return;
    if (!call_0709_0DBE(m, c, 0x069F)) return;
    if (!call_0709_0DBE(m, c, 0x06A4)) return;

    set_al(c, rd8(m, c->ds, 0x4712));
    wr8(m, c->ds, PR_GAME_MODE, get_al(c));
    if (!call_00BA_27D9(m, c, 0x06AF)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_final_scene_text_and_bitmap_sequence, 0x02A4u, ovl_0075_02a4)
