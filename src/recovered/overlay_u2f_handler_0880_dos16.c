/* OVL_002F_0880, GAME.OVR unit 2Fh [0880h,09B4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(008C, 0025)
DOS16_CALL_FAR(0068, 007F)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(00B0, 0034)
DOS16_CALL_NEAR(0FFF)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 23DB)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03C5, 0039)

/* Frame offsets relative to BP. */
static const uint16_t ARG_OUT     = 0x0006;
static const uint16_t LOCAL_NODE  = (uint16_t)(-0x0004);
static const uint16_t LOCAL_COUNT = (uint16_t)(-0x0006);
static const uint16_t LOCAL_STR1  = (uint16_t)(-0x001D);
static const uint16_t LOCAL_STR2  = (uint16_t)(-0x0017);

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static void push_local_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

static bool body(machine *m, cpu *c)
{
    push_al(m, c, 1);
    push_al(m, c, 1);
    if (!call_008C_0025(m, c, 0x0891))
        return false;

    wr8(m, c->ds, 0x6DE3, inc8(c, rd8(m, c->ds, 0x6DE3)));
    if (!call_0068_007F(m, c, 0x089A))
        return false;

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE + 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT), 1);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE + 2)));
        if (flag_z(c))
            break;

        push_al(m, c, 0x13);
        push_local_ptr(m, c, LOCAL_NODE);
        if (!call_00B0_002F(m, c, 0x08C1))
            return false;

        push_local_ptr(m, c, LOCAL_NODE);
        if (!call_00B0_0034(m, c, 0x08CC))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x010C)), 5);
        if (flag_z(c)) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
            uint8_t v = inc8(c, rd8(m, c->es, (uint16_t)(c->di + 0x000E)));
            wr8(m, c->es, (uint16_t)(c->di + 0x000E), v);

            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
            uint8_t cur = rd8(m, c->es, (uint16_t)(c->di + 0x000E));
            cmp8(c, cur, 9);
            if (cur > 9) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
                wr8(m, c->es, (uint16_t)(c->di + 0x010C), 6);
            }
        }

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT))));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_NODE));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE + 2), c->dx);
    }

    push_al(m, c, 0);
    if (!call_near_0FFF(m, c, 0x091A))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (!flag_z(c)) {
        c->di = (uint16_t)(c->bp + LOCAL_STR1);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0858;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x092D))
            return false;
        if (!call_00BA_1693(m, c, 0x0932))
            return false;
    }

    if (!call_00BA_23DB(m, c, 0x0937))
        return false;

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    push_al(m, c, 0xFF);
    push_al(m, c, 8);
    if (!call_03E0_0052(m, c, 0x095C))
        return false;

    bool set_out = false;
    cmp8(c, rd8(m, c->ds, 0x6814), 0);
    if (flag_z(c)) {
        set_out = true;
    } else {
        cmp8(c, rd8(m, c->ds, 0x6815), 0);
        if (flag_z(c))
            set_out = true;
    }
    if (set_out) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, 1);
    }

    uint8_t v6814 = rd8(m, c->ds, 0x6814);
    cmp8(c, v6814, 0);
    if (v6814 > 0) {
        cmp8(c, rd8(m, c->ds, 0x6815), 0);
        if (flag_z(c)) {
            cmp8(c, rd8(m, c->ds, 0x49F4), 0);
            if (flag_z(c)) {
                c->di = (uint16_t)(c->bp + LOCAL_STR2);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x086F;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x0995))
                    return false;

                push_al(m, c, 0x0D);
                push_al(m, c, 0x0A);
                push_al(m, c, 0x0F);
                if (!call_03C5_0039(m, c, 0x09A3))
                    return false;

                cmp8(c, get_al(c), 0x59);
                if (flag_z(c)) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
                    wr8(m, c->es, c->di, 0);
                }
            }
        }
    }

    return true;
}

static void ovl_002f_0880(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x001E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_002f_0880, 0x0880u, ovl_002f_0880)
