/* OVL_006A_1E6F, GAME.OVR unit 6Ah [1E6Fh,1FD9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_NEAR(0214)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(007C, 004D)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_NEAR(13F1)
DOS16_CALL_NEAR(077A)
DOS16_CALL_NEAR(1C59)
DOS16_CALL_FAR(00BA, 290B)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(03C5, 002F)

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_GAME_MODE));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    wr8(m, c->ds, PR_GAME_MODE, 2);

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6DD8, c->ax);

    c->di = 0x6DC2;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0E;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x1E96))
        return false;

    if (!call_00BA_27D9(m, c, 0x1E9B))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    if (!call_03F1_0137(m, c, 0x1EAC))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x12);
    push_byte_arg(m, c, 0x0A);
    c->di = (uint16_t)(c->bp - 0x1C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1E23;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1EC4))
        return false;
    if (!call_0709_0626(m, c, 0x1EC9))
        return false;

    if (!call_near_0214(m, c, 0x1ECD))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, c->di, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 0x20);

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        uint8_t done = rd8(m, c->es, c->di);
        cmp8(c, done, 0);
        if (done != 0)
            break;

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        c->di = 0x1E3B;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x1EF2))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;

        c->di = (uint16_t)(c->bp - 0x0B);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x1E5B;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1F06))
            return false;

        c->di = 0x0508;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 1);
        c->di = (uint16_t)(c->bp - 4);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x1F24))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, flag, 0);
        if (flag != 0) {
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
            if (!call_0085_0052(m, c, 0x1F36))
                return false;
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_00BA_0767(m, c, 0x1F43))
                return false;
            continue;
        }

        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        set_al(c, key);
        cmp8(c, key, 0x53);
        if (key == 0x53) {
            if (!call_007C_004D(m, c, 0x1F51))
                return false;
            c->di = (uint16_t)(c->bp - 0x11);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x1E62;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x1F60))
                return false;
            push_byte_arg(m, c, 0x0E);
            push_byte_arg(m, c, 0x0A);
            push_byte_arg(m, c, 0x0F);
            if (!call_03C5_0039(m, c, 0x1F6E))
                return false;
            cmp8(c, get_al(c), 0x59);
            if (get_al(c) == 0x59) {
                if (!call_0899_0000(m, c, 0x1F77))
                    return false;
            }
            continue;
        }

        cmp8(c, key, 0x56);
        if (key == 0x56) {
            c->di = (uint16_t)(c->bp - 3);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            if (!call_0085_0039(m, c, 0x1F87))
                return false;
            continue;
        }

        cmp8(c, key, 0x4D);
        if (key == 0x4D) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_near_13F1(m, c, 0x1F96))
                return false;
            continue;
        }

        cmp8(c, key, 0x52);
        if (key == 0x52) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_near_077A(m, c, 0x1FA5))
                return false;
            continue;
        }

        cmp8(c, key, 0x41);
        if (key == 0x41) {
            if (!call_near_1C59(m, c, 0x1FAF))
                return false;
        }
    }

    if (!call_near_0214(m, c, 0x1FB6))
        return false;

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_OFF, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_SEG, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    wr8(m, c->ds, PR_GAME_MODE, get_al(c));

    if (!call_00BA_290B(m, c, 0x1FC9))
        return false;
    if (!call_00BA_17E3(m, c, 0x1FCE))
        return false;
    return call_03C5_002F(m, c, 0x1FD3);
}

static void ovl_006a_1e6f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_run_camp_menu_and_restore_mode, 0x1E6Fu, ovl_006a_1e6f)
