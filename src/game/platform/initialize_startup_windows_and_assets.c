/* OVL_0036_002D, GAME.OVR unit 36h [002Dh,0615h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0464, 248E)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 017C)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0428, 0025)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 025D)
DOS16_CALL_FAR(0AF8, 1410)
DOS16_CALL_FAR(0AF8, 1563)
DOS16_CALL_FAR(0AF8, 14FB)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0AF8, 1247)
DOS16_CALL_FAR(0096, 0052)
DOS16_CALL_FAR(0041, 0025)

static bool alloc_to(machine *m, cpu *c, uint16_t size, uint16_t dst, uint16_t ret_ip)
{
    c->ax = size;
    push16(m, c, size);
    if (!call_0AF8_023F(m, c, ret_ip))
        return false;
    wr16(m, c->ds, dst, c->ax);
    wr16(m, c->ds, (uint16_t)(dst + 2u), c->dx);
    return true;
}

static bool init_win(machine *m, cpu *c, uint16_t h, uint16_t w, uint8_t a, uint8_t b, uint16_t off, uint16_t ret_ip)
{
    c->ax = h;
    push16(m, c, h);
    c->ax = w;
    push16(m, c, w);
    set_al(c, a);
    push16(m, c, c->ax);
    set_al(c, b);
    push16(m, c, c->ax);
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, off);
    return call_0464_248E(m, c, ret_ip);
}

static bool memset_ds(machine *m, cpu *c, uint16_t off, uint16_t len, uint8_t val, uint16_t ret_ip)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, off);
    c->ax = len;
    push16(m, c, len);
    set_al(c, val);
    push16(m, c, c->ax);
    return call_0AF8_16A8(m, c, ret_ip);
}

static bool memset_ptr(machine *m, cpu *c, uint16_t ptr_off, uint16_t len, uint8_t val, uint16_t ret_ip)
{
    uint16_t di = les(m, c, c->ds, ptr_off);
    c->di = di;
    push16(m, c, c->es);
    push16(m, c, di);
    c->ax = len;
    push16(m, c, len);
    set_al(c, val);
    push16(m, c, c->ax);
    return call_0AF8_16A8(m, c, ret_ip);
}

static bool copy_cs_str(machine *m, cpu *c, uint16_t bp_off, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = cs_off;
    push16(m, c, c->ss);
    push16(m, c, bp_off);
    push16(m, c, c->cs);
    push16(m, c, cs_off);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static void ovl_0036_002d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0206);

    if (!alloc_to(m, c, 0x0800, 0x49D2, 0x003D)) return;
    if (!alloc_to(m, c, 0x0800, 0x49D6, 0x004D)) return;
    if (!alloc_to(m, c, 0x0400, 0x49DA, 0x005D)) return;
    if (!alloc_to(m, c, 0x1E00, 0x49DE, 0x006D)) return;
    if (!alloc_to(m, c, 0x0588, 0x5E20, 0x007D)) return;
    if (!alloc_to(m, c, 0x0924, 0x6A58, 0x008D)) return;
    if (!alloc_to(m, c, 0x0400, 0x6A5C, 0x009D)) return;

    if (!init_win(m, c, 0x0008, 0x0001, 1, 0, 0x5E4E, 0x00BC)) return;
    if (!init_win(m, c, 0x00A8, 0x0015, 1, 0, 0x4A20, 0x00D4)) return;
    if (!init_win(m, c, 0x0018, 0x0003, 1, 0, 0x4A24, 0x00EC)) return;

    if (!memset_ds(m, c, 0x4A28, 0x00A8, 0x00, 0x00FD)) return;
    if (!memset_ds(m, c, 0x4AD0, 0x0150, 0x00, 0x010E)) return;
    if (!memset_ds(m, c, 0x4C20, 0x0150, 0xFF, 0x011F)) return;
    if (!memset_ds(m, c, 0x4D70, 0x0150, 0x00, 0x0130)) return;

    wr8(m, c->ds, 0x465C, 0);
    for (;;) {
        uint8_t y = rd8(m, c->ds, 0x465C);
        uint16_t bank = (y & 1u) ? 0xBA00u : 0xB800u;
        uint16_t half = (uint16_t)(y >> 1);
        uint16_t di = (uint16_t)((uint16_t)y << 1);
        c->si = half;
        wr16(m, c->ds, (uint16_t)(di + 0x4EC0), (uint16_t)(half * 5u + bank));

        /* Re-read [0x465C] after each indexed write (0186h, 019Fh, 0245h). */
        y = rd8(m, c->ds, 0x465C);
        di = (uint16_t)((uint16_t)y << 1);
        wr16(m, c->ds, (uint16_t)(di + 0x5050), (uint16_t)((uint16_t)y * 0x28u));

        y = rd8(m, c->ds, 0x465C);
        c->ax = y;
        cwd(c);
        c->cx = 4;
        idiv16(c, 4);
        uint16_t rem = c->dx;
        static const uint16_t cga_bank[4] = {0xB800u, 0xBA00u, 0xBC00u, 0xBE00u};
        if (rem < 4u) {
            di = (uint16_t)((uint16_t)y << 1);
            uint16_t row = (uint16_t)((y >> 2) * 0x0Au + cga_bank[rem]);
            c->dx = row;
            wr16(m, c->ds, (uint16_t)(di + 0x51E0), row);
        }

        y = rd8(m, c->ds, 0x465C);
        cmp8(c, y, 0xC7);
        if (y == 0xC7)
            break;
        wr8(m, c->ds, 0x465C, inc8(c, y));
    }

    if (!memset_ds(m, c, 0x5E3A, 0x0014, 0x00, 0x0260)) return;
    if (!memset_ds(m, c, 0x5E52, 0x0008, 0x00, 0x0271)) return;
    if (!memset_ptr(m, c, 0x49D2, 0x0800, 0x00, 0x0283)) return;
    if (!memset_ptr(m, c, 0x49D6, 0x0800, 0x00, 0x0295)) return;
    if (!memset_ptr(m, c, 0x49DA, 0x0400, 0x00, 0x02A7)) return;
    if (!memset_ptr(m, c, 0x49DE, 0x1E00, 0x00, 0x02B9)) return;
    if (!memset_ds(m, c, 0x5E5A, 0x00D0, 0x00, 0x02CA)) return;

    wr8(m, c->ds, 0x465C, 1);
    for (;;) {
        uint8_t i = rd8(m, c->ds, 0x465C);
        uint16_t di = (uint16_t)((uint16_t)i * 5u);
        c->si = i;
        wr8(m, c->ds, (uint16_t)(di + 0x6AFB), 0xFF);
        /* Re-read [0x465C] after indexed writes (02E9h, 0302h). */
        i = rd8(m, c->ds, 0x465C);
        di = (uint16_t)((uint16_t)i * 5u);
        c->si = i;
        wr16(m, c->ds, (uint16_t)(di + 0x6AFC), 0);
        wr16(m, c->ds, (uint16_t)(di + 0x6AFE), 0);
        i = rd8(m, c->ds, 0x465C);
        cmp8(c, i, 2);
        if (i == 2)
            break;
        wr8(m, c->ds, 0x465C, inc8(c, i));
    }

    if (!memset_ds(m, c, 0x6ABE, 0x0042, 0x00, 0x031A)) return;
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6810, c->ax);
    wr16(m, c->ds, 0x6812, c->ax);
    if (!memset_ds(m, c, 0x6AAD, 0x0005, 0x00, 0x0333)) return;
    wr8(m, c->ds, PR_PARTY_MAP_X, 0x0F);
    wr8(m, c->ds, PR_PARTY_MAP_Y, 0x01);
    wr8(m, c->ds, PR_PARTY_FACING, 0x06);
    if (!memset_ds(m, c, 0x6DDE, 0x0003, 0x01, 0x0353)) return;
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6AB2, c->ax);
    wr16(m, c->ds, 0x6AB4, 1);

    wr8(m, c->ds, 0x465C, 2);
    for (;;) {
        uint8_t i = rd8(m, c->ds, 0x465C);
        uint16_t di = (uint16_t)((uint16_t)i << 2);
        wr16(m, c->ds, (uint16_t)(di + 0x6AAE), 0xFFFF);
        /* Re-read [0x465C] after indexed writes (037Ah, 038Bh). */
        i = rd8(m, c->ds, 0x465C);
        di = (uint16_t)((uint16_t)i << 2);
        wr16(m, c->ds, (uint16_t)(di + 0x6AB0), 0xFFFF);
        i = rd8(m, c->ds, 0x465C);
        cmp8(c, i, 3);
        if (i == 3)
            break;
        wr8(m, c->ds, 0x465C, inc8(c, i));
    }

    wr8(m, c->ds, 0x49F5, 1);
    wr8(m, c->ds, 0x49F6, 1);
    wr8(m, c->ds, 0x49F7, 0);
    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 1);
    wr8(m, c->ds, 0x49F8, 0);
    wr16(m, c->ds, 0x49FB, 0);
    wr16(m, c->ds, 0x5D96, 0);
    wr16(m, c->ds, 0x5D98, 0);
    wr16(m, c->ds, 0x5D92, 0);
    wr16(m, c->ds, 0x5D94, 0);
    wr16(m, c->ds, 0x49ED, 0x9900);
    wr8(m, c->ds, 0x49E2, 1);
    wr8(m, c->ds, 0x49F4, 0);
    wr8(m, c->ds, PR_RESOURCE_FILE_NUMBER, 1);
    wr8(m, c->ds, 0x5377, 1);
    wr16(m, c->ds, 0x547A, 1);
    wr16(m, c->ds, 0x5378, 1);
    wr8(m, c->ds, 0x6AAC, 0);
    wr8(m, c->ds, 0x49F9, 1);
    wr8(m, c->ds, 0x49FA, 1);

    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x067C), 0);

    wr8(m, c->ds, 0x6DDC, 0);
    wr16(m, c->ds, 0x6B29, 1);
    wr8(m, c->ds, 0x84D4, 0);
    wr8(m, c->ds, 0x6DDA, 0);
    wr8(m, c->ds, 0x84DD, 0);
    wr8(m, c->ds, PR_IS_SCRIPT_BOX_CLEARED, 0);
    wr8(m, c->ds, 0x84DF, 0);
    wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0);
    wr8(m, c->ds, 0x49FF, 0);
    wr8(m, c->ds, 0x5370, 1);
    wr8(m, c->ds, 0x84E3, 0);
    wr8(m, c->ds, 0x557C, 0);
    wr8(m, c->ds, 0x6B0A, 0);
    wr8(m, c->ds, 0x6B1C, 0xFF);
    wr8(m, c->ds, 0x557D, 0);
    wr8(m, c->ds, 0x6F69, 0xE8);
    wr8(m, c->ds, 0x6F68, 0xDB);
    wr8(m, c->ds, 0x84E9, 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x5374, c->ax);

    c->ax = 0x0064;
    push16(m, c, c->ax);
    if (!call_08AE_01A5(m, c, 0x0469)) return;

    c->di = 0x547C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = 0x4661;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x047C)) return;

    wr8(m, c->ds, 0x547C, 0);
    if (!call_0709_017C(m, c, 0x0486)) return;
    if (!call_03C5_002F(m, c, 0x048B)) return;

    set_al(c, 0x00); push16(m, c, c->ax);
    set_al(c, 0x18); push16(m, c, c->ax);
    set_al(c, 0x0A); push16(m, c, c->ax);
    if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x16), 0x0000, 0x04A3)) return;
    if (!call_0709_0626(m, c, 0x04A8)) return;

    set_al(c, 0xCA); push16(m, c, c->ax);
    set_al(c, 0x04); push16(m, c, c->ax);
    if (!call_0428_0025(m, c, 0x04B3)) return;

    set_al(c, 0xCB); push16(m, c, c->ax);
    set_al(c, 0x00); push16(m, c, c->ax);
    if (!call_0428_0025(m, c, 0x04BE)) return;

    if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x08), 0x0016, 0x04CD)) return;
    set_al(c, 1); push16(m, c, c->ax);
    set_al(c, 0); push16(m, c, c->ax);
    set_al(c, 0); push16(m, c, c->ax);
    c->di = 0x5E52;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_0111(m, c, 0x04E0)) return;

    if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x08), 0x0016, 0x04EF)) return;
    set_al(c, 2); push16(m, c, c->ax);
    set_al(c, 0); push16(m, c, c->ax);
    set_al(c, 0); push16(m, c, c->ax);
    c->di = 0x5E56;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_0111(m, c, 0x0502)) return;

    wr8(m, c->ds, 0x465C, 0);
    for (;;) {
        if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x07), 0x001E, 0x051C)) return;
        uint8_t i = rd8(m, c->ds, 0x465C);
        set_al(c, i);
        push16(m, c, c->ax);
        /* Re-read [0x465C] after the stack push (0520h). */
        c->ax = rd8(m, c->ds, 0x465C);
        c->ax = add16(c, c->ax, 0x0D);
        push16(m, c, c->ax);
        if (!call_03E9_0034(m, c, 0x052E)) return;
        i = rd8(m, c->ds, 0x465C);
        cmp8(c, i, 0x0B);
        if (i == 0x0B)
            break;
        wr8(m, c->ds, 0x465C, inc8(c, rd8(m, c->ds, 0x465C)));
    }

    if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x07), 0x001E, 0x0544)) return;
    set_al(c, 0x19); push16(m, c, c->ax);
    set_al(c, 0x19); push16(m, c, c->ax);
    if (!call_03E9_0034(m, c, 0x054F)) return;

    if (!copy_cs_str(m, c, (uint16_t)(c->bp - 0x06), 0x0025, 0x055E)) return;

    c->di = (uint16_t)(c->bp - 0x0206);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER);
    c->dx = 0x1E;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, 0x2614u);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x057B)) return;

    c->di = (uint16_t)(c->bp - 0x0106);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, rd8(m, c->ds, 0x547D));
    push16(m, c, c->ax);
    if (!call_0AF8_0C3B(m, c, 0x058A)) return;
    if (!call_0AF8_0B98(m, c, 0x058F)) return;

    c->di = 0x002B;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x0599)) return;

    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = 0x468C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0802_025D(m, c, 0x05A6)) return;
    wr8(m, c->ds, 0x4660, get_al(c));

    c->di = 0x468C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0001;
    push16(m, c, c->ax);
    if (!call_0AF8_1410(m, c, 0x05B7)) return;

    c->di = 0x468C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0002;
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    if (!call_0AF8_1563(m, c, 0x05C8)) return;

    c->di = 0x468C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = 0x5582;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0810;
    push16(m, c, c->ax);
    c->di = 0x5E1E;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_14FB(m, c, 0x05E0)) return;

    c->di = 0x468C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_1491(m, c, 0x05EA)) return;

    c->di = 0x4661;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = 0x547C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x05FD)) return;

    if (!call_03C5_002F(m, c, 0x0602)) return;
    if (!call_0AF8_1247(m, c, 0x0607)) return;
    if (!call_0096_0052(m, c, 0x060C)) return;
    if (!call_0041_0025(m, c, 0x0611)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_initialize_startup_windows_and_assets, 0x002Du, ovl_0036_002d)
