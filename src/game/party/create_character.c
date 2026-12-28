/* OVL_006C_056C, GAME.OVR unit 6Ch [056Ch,1ED2h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(03C5, 003E)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(03C5, 0043)
DOS16_CALL_FAR(00AC, 0034)
DOS16_CALL_FAR(00AC, 002F)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0085, 0025)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0085, 002F)
DOS16_CALL_FAR(00AC, 002A)
DOS16_CALL_NEAR(4235)
DOS16_CALL_NEAR(3F31)
DOS16_CALL_FAR(0085, 002A)
DOS16_CALL_FAR(0085, 0034)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0709, 09E3)
DOS16_CALL_NEAR(33E7)
DOS16_CALL_NEAR(382D)
DOS16_CALL_FAR(007C, 0034)
DOS16_CALL_FAR(0AF8, 0254)

static bool call_b0_52(machine *m, cpu *c, uint8_t id, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push_byte_arg(m, c, id);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 0);
    return call_00B0_0052(m, c, ret_ip);
}

static bool run_menu(machine *m, cpu *c, uint16_t ret_b0b_1, uint16_t ret_b0b_2, uint16_t ret_34, bool *cancelled)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x0C));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0x0A));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x22), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x23), 1);

    for (;;) {
        c->di = (uint16_t)(c->bp - 0x24);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x04FE;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, ret_b0b_1))
            return false;

        c->di = (uint16_t)(c->bp - 0x25);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x04FE;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, ret_b0b_2))
            return false;

        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 2);
        push_byte_arg(m, c, 0x26);
        push_byte_arg(m, c, 0x16);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x22)));
        c->di = (uint16_t)(c->bp - 0x23);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 0x12);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 0x10);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_0034(m, c, ret_34))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - 0x16), get_al(c));
        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - 0x16));
        cmp8(c, key, 0);
        if (key == 0) {
            *cancelled = true;
            return true;
        }
        key = rd8(m, c->ss, (uint16_t)(c->bp - 0x16));
        cmp8(c, key, 0x0D);
        if (key == 0x0D) {
            *cancelled = false;
            return true;
        }
    }
}

static bool step_alloc_and_init(machine *m, cpu *c)
{
    c->ax = 0x011D;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x057C))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x011D;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x0593))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x27), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x25), c->es);

    wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 8);
        set_cl(c, 4);
        c->ax = shl16(c, c->ax, 4);
        c->dx = c->ax;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, c->dx);
        set_dl(c, get_al(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), get_dl(c));

        uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
        cmp8(c, index, 6);
        if (index == 6)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x13), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13))));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xA9), 0x32);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x2D), 0x28);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xBB), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xBC), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x6C), 1);

    c->ax = 0x0100;
    push16(m, c, c->ax);
    if (!call_0AF8_11C0(m, c, 0x0627))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xAB), get_al(c));
    return true;
}

static bool step_pick_race(machine *m, cpu *c, bool *cancelled)
{
    c->ax = 7;
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_003E(m, c, 0x063D))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 1);

    c->di = 0x04F1;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0658))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x17), 1);
    for (;;) {
        int8_t r = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 0x17));
        set_al(c, (uint8_t)r);
        cmp8(c, get_al(c), 1);
        bool in_1_5 = false;
        if (r >= 1) {
            cmp8(c, get_al(c), 5);
            in_1_5 = r <= 5;
        }
        if (in_1_5) {
            set_al(c, (uint8_t)r);
            cbw(c);
            push16(m, c, c->ax);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
            if (!call_03C5_0025(m, c, 0x067C))
                return false;
            wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
            c->di = (uint16_t)(c->bp - 0x123);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x04FB;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0692))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x17)));
            cbw(c);
            c->dx = 0x0A;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, 0x0F03);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x06A8))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x06B6))
                return false;
        } else if (r == 7) {
            set_al(c, (uint8_t)r);
            cbw(c);
            c->ax = dec16(c, c->ax);
            push16(m, c, c->ax);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
            if (!call_03C5_0025(m, c, 0x06CD))
                return false;
            wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
            c->di = (uint16_t)(c->bp - 0x123);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x04FB;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x06E3))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x17)));
            cbw(c);
            c->dx = 0x0A;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, 0x0F03);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x06F9))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0707))
                return false;
        }
        uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - 0x17));
        cmp8(c, index, 7);
        if (index == 7)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x17), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x17))));
    }

    if (!run_menu(m, c, 0x0738, 0x0747, 0x077A, cancelled) || *cancelled)
        return *cancelled;

    uint16_t choice = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
    cmp16(c, choice, 6);
    if (choice == 6)
        wr16(m, c->ss, (uint16_t)(c->bp - 0x12), inc16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x12))));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x27), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x25), c->es);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x12)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x2E), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    uint8_t race = get_al(c);
    cmp8(c, race, 5);
    if (race == 5) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 1);
        return call_b0_52(m, c, 0x5A, 0x07D3) && call_b0_52(m, c, 0x61, 0x07EA);
    }
    cmp8(c, race, 1);
    if (race == 1) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 1);
        return call_b0_52(m, c, 0x5A, 0x0811) && call_b0_52(m, c, 0x61, 0x0828) &&
               call_b0_52(m, c, 0x1A, 0x083F) && call_b0_52(m, c, 0x2F, 0x0856);
    }
    cmp8(c, race, 3);
    if (race == 3) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 1);
        return call_b0_52(m, c, 0x61, 0x087D) && call_b0_52(m, c, 0x12, 0x0894) &&
               call_b0_52(m, c, 0x2F, 0x08AB) && call_b0_52(m, c, 0x30, 0x08C2);
    }
    cmp8(c, race, 2);
    if (race == 2) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 2);
        return call_b0_52(m, c, 0x6B, 0x08E8);
    }
    cmp8(c, race, 4);
    if (race == 4) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 2);
        return call_b0_52(m, c, 0x7C, 0x090E);
    }
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xC0), 2);
    return true;
}

static bool step_pick_gender(machine *m, cpu *c, bool *cancelled)
{
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_0043(m, c, 0x0923))
        return false;

    c->ax = 3;
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_003E(m, c, 0x0931))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 1);

    c->di = 0x04FF;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x094C))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x18), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x18)));
        cbw(c);
        c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
        if (!call_03C5_0025(m, c, 0x0966))
            return false;
        wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
        c->di = (uint16_t)(c->bp - 0x123);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x04FB;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x097C))
            return false;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x18)));
        cbw(c);
        c->dx = 7;
        mul16(c, c->dx);
        c->di = add16(c, c->ax, 0x0FEC);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x0992))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x09A0))
            return false;
        uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - 0x18));
        cmp8(c, index, 1);
        if (index == 1)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x18), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x18))));
    }

    if (!run_menu(m, c, 0x09CE, 0x09DD, 0x0A10, cancelled) || *cancelled)
        return *cancelled;

    c->ax = dec16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x12)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0x9E), get_al(c));
    return true;
}

enum {
    BP_STAT_CUR_REC = 0x27, /* current record far pointer on the stack */
};

static uint16_t load_cur_rec(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC));
    return c->di;
}

static void write_cur_rec_u8(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    load_cur_rec(m, c);
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static bool step_pick_class(machine *m, cpu *c, bool *cancelled)
{
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_0043(m, c, 0x0A38))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    cbw(c);
    c->dx = 0x0C;
    mul16(c, c->dx);
    c->di = c->ax;
    uint8_t count = rd8(m, c->ds, (uint16_t)(c->di + 0x3E17));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x1C), count);

    set_al(c, count);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_003E(m, c, 0x0A5F))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 1);
    c->di = 0x050B;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0A7A))
        return false;

    count = rd8(m, c->ss, (uint16_t)(c->bp - 0x1C));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x24), count);
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x24));
    cmp8(c, 1, limit);
    if (limit >= 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            push16(m, c, c->ax);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
            if (!call_03C5_0025(m, c, 0x0AA0))
                return false;
            wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
            c->di = (uint16_t)(c->bp - 0x124);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x04FB;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0AB6))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->ax;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            cbw(c);
            c->dx = 0x0C;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, c->cx);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3E17)));
            cbw(c);
            c->dx = 0x1B;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, 0x0D38);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x0AE5))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0AF3))
                return false;
            uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
            limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x24));
            cmp8(c, index, limit);
            if (index == limit)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x13), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13))));
        }
    }

    if (!run_menu(m, c, 0x0B23, 0x0B32, 0x0B65, cancelled) || *cancelled)
        return *cancelled;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x27), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x25), c->es);
    c->cx = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    cbw(c);
    c->dx = 0x0C;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, c->cx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3E17)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x2F), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x73), 1);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    uint8_t cls_u8 = rd8(m, c->es, (uint16_t)(c->di + 0x2F));
    set_al(c, cls_u8);
    int8_t cls = (int8_t)cls_u8;
    bool in_0_7 = false;
    cmp8(c, cls_u8, 0);
    if (cls >= 0) {
        cmp8(c, cls_u8, 7);
        in_0_7 = (cls <= 7);
    }
    if (in_0_7) {
        set_al(c, cls_u8);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x96), 1);
    } else if (cls == 8) {
        cmp8(c, cls_u8, 8);
        write_cur_rec_u8(m, c, 0x96, 1);
        write_cur_rec_u8(m, c, 0x98, 1);
    } else if (cls == 9) {
        cmp8(c, cls_u8, 9);
        write_cur_rec_u8(m, c, 0x96, 1);
        write_cur_rec_u8(m, c, 0x98, 1);
        write_cur_rec_u8(m, c, 0x9B, 1);
    } else if (cls == 10) {
        cmp8(c, cls_u8, 10);
        write_cur_rec_u8(m, c, 0x96, 1);
        write_cur_rec_u8(m, c, 0x9A, 1);
    } else if (cls == 11) {
        cmp8(c, cls_u8, 11);
        write_cur_rec_u8(m, c, 0x96, 1);
        write_cur_rec_u8(m, c, 0x9B, 1);
    } else if (cls == 12) {
        cmp8(c, cls_u8, 12);
        write_cur_rec_u8(m, c, 0x96, 1);
        write_cur_rec_u8(m, c, 0x9C, 1);
    } else if (cls == 13) {
        cmp8(c, cls_u8, 13);
        write_cur_rec_u8(m, c, 0x98, 1);
        write_cur_rec_u8(m, c, 0x9B, 1);
    } else if (cls == 14) {
        cmp8(c, cls_u8, 14);
        write_cur_rec_u8(m, c, 0x98, 1);
        write_cur_rec_u8(m, c, 0x9C, 1);
    } else if (cls == 15) {
        cmp8(c, cls_u8, 15);
        write_cur_rec_u8(m, c, 0x98, 1);
        write_cur_rec_u8(m, c, 0x9B, 1);
        write_cur_rec_u8(m, c, 0x9C, 1);
    } else if (cls == 16) {
        cmp8(c, cls_u8, 16);
        write_cur_rec_u8(m, c, 0x9B, 1);
        write_cur_rec_u8(m, c, 0x9C, 1);
    } else {
        cmp8(c, cls_u8, 16);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    uint8_t mage_lvl = rd8(m, c->es, (uint16_t)(c->di + 0x9C));
    cmp8(c, mage_lvl, 0);
    if ((int8_t)mage_lvl > 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        if (!call_00AC_0034(m, c, 0x0CCE))
            return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0xB0), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
    wr8(m, c->es, (uint16_t)(c->di + 0x2D), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x19), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
        set_al(c, i);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        c->di = add16(c, c->di, c->ax);
        uint8_t lvl = rd8(m, c->es, (uint16_t)(c->di + 0x96));
        cmp8(c, lvl, 0);
        if ((int8_t)lvl > 0) {
            set_al(c, lvl);
            cbw(c);
            c->cx = c->ax;
            set_al(c, i);
            cbw(c);
            c->dx = 0x0B;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, c->cx);
            uint8_t val = rd8(m, c->ds, (uint16_t)(c->di + PR_CLASS_LEVEL_ATTACK_RATINGS));
            set_al(c, val);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
            uint8_t cur_2d = rd8(m, c->es, (uint16_t)(c->di + 0x2D));
            cmp8(c, val, cur_2d);
            if (val > cur_2d) {
                set_al(c, lvl);
                cbw(c);
                c->cx = c->ax;
                set_al(c, i);
                cbw(c);
                c->dx = 0x0B;
                mul16(c, c->dx);
                c->di = add16(c, c->ax, c->cx);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_CLASS_LEVEL_ATTACK_RATINGS)));
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
                wr8(m, c->es, (uint16_t)(c->di + 0x2D), get_al(c));
            }
            i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
            set_al(c, i);
            cbw(c);
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x05D6)));
            load_cur_rec(m, c);
            uint8_t nb = add8(c, rd8(m, c->es, (uint16_t)(c->di + 0xB0)), get_al(c));
            wr8(m, c->es, (uint16_t)(c->di + 0xB0), nb);
        }
        i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
        cmp8(c, i, 7);
        if (i == 7)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x19), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x19))));
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    return call_00AC_002F(m, c, 0x0D70);
}

static bool step_pick_alignment(machine *m, cpu *c, bool *cancelled)
{
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_0043(m, c, 0x0D7A))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)));
    cbw(c);
    c->dx = 0x0A;
    mul16(c, c->dx);
    uint8_t count = rd8(m, c->ds, (uint16_t)(c->ax + 0x3FE7));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x1C), count);

    set_al(c, count);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03C5_003E(m, c, 0x0DA1))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 1);
    c->di = 0x0516;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0DBC))
        return false;

    count = rd8(m, c->ss, (uint16_t)(c->bp - 0x1C));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x24), count);
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x24));
    cmp8(c, 1, limit);
    if (limit >= 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            push16(m, c, c->ax);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0C)));
            if (!call_03C5_0025(m, c, 0x0DE2))
                return false;
            wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
            c->di = (uint16_t)(c->bp - 0x124);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x04FB;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0DF8))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->ax;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)));
            cbw(c);
            c->dx = 0x0A;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, c->cx);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3FE7)));
            cbw(c);
            c->dx = 0x11;
            mul16(c, c->dx);
            c->di = add16(c, c->ax, 0x0F53);
            push16(m, c, c->ds);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x0E27))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0E35))
                return false;
            uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
            limit = rd8(m, c->ss, (uint16_t)(c->bp - 0x24));
            cmp8(c, index, limit);
            if (index == limit)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x13), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13))));
        }
    }

    if (!run_menu(m, c, 0x0E65, 0x0E74, 0x0EA7, cancelled) || *cancelled)
        return *cancelled;

    c->cx = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)));
    cbw(c);
    c->dx = 0x0A;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, c->cx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3FE7)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr8(m, c->es, (uint16_t)(c->di + 0xA0), get_al(c));

    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_03C5_0043(m, c, 0x0EE3);
}

static uint16_t load_age_race_off(machine *m, cpu *c)
{
    load_cur_rec(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    cbw(c);
    c->dx = 0x1C;
    mul16(c, c->dx);
    c->di = c->ax;
    return c->di;
}

static bool step_roll_age(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t cls_u8 = rd8(m, c->es, (uint16_t)(c->di + 0x2F));
    int8_t cls = (int8_t)cls_u8;
    cmp8(c, cls_u8, 7);
    if (cls <= 7) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2F)));
        cbw(c);
        c->cx = shl16(c, c->ax, 2);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
        cbw(c);
        c->dx = 0x1C;
        mul16(c, c->dx);
        c->di = add16(c, add16(c, c->ax, c->cx), 0x3E5B);
        wr16(m, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC), c->di);
        wr16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_CUR_REC - 2)), c->ds);
        load_cur_rec(m, c);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 2)));
        load_cur_rec(m, c);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 3)));
        if (!call_00B0_0048(m, c, 0x0F2B))
            return false;
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        load_cur_rec(m, c);
        c->ax = add16(c, c->ax, rd16(m, c->es, c->di));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        wr16(m, c->es, (uint16_t)(c->di + 0x30), c->ax);
        return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    wr16(m, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_CUR_REC - 2)), c->es);
    load_cur_rec(m, c);
    cls_u8 = rd8(m, c->es, (uint16_t)(c->di + 0x2F));
    set_al(c, cls_u8);
    cls = (int8_t)cls_u8;
    uint16_t base = 0;
    if (cls == 8) {
        cmp8(c, cls_u8, 8);
        base = 0x3E5B;
    } else if (cls == 9) {
        cmp8(c, cls_u8, 9);
        base = 0x3E5B;
    } else if (cls == 11) {
        cmp8(c, cls_u8, 11);
        base = 0x3E5B;
    } else if (cls == 12) {
        cmp8(c, cls_u8, 12);
        base = 0x3E5B;
    } else if (cls == 13) {
        cmp8(c, cls_u8, 13);
        base = 0x3E6F;
    } else if (cls == 14) {
        cmp8(c, cls_u8, 14);
        base = 0x3E63;
    } else if (cls == 15) {
        cmp8(c, cls_u8, 15);
        base = 0x3E6F;
    } else if (cls == 16) {
        cmp8(c, cls_u8, 16);
        base = 0x3E6F;
    } else {
        cmp8(c, cls_u8, 16);
        return true;
    }

    uint16_t di1 = load_age_race_off(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(di1 + base + 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    uint16_t di2 = load_age_race_off(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(di2 + base + 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, c->cx);
    c->cx = c->ax;
    uint16_t di3 = load_age_race_off(m, c);
    c->ax = add16(c, rd16(m, c->ds, (uint16_t)(di3 + base)), c->cx);
    load_cur_rec(m, c);
    wr16(m, c->es, (uint16_t)(c->di + 0x30), c->ax);
    return true;
}

/* Stack frame offsets (relative to BP) used in stat rolling and clamping. */
enum {
    BP_STAT_ROLL_SAVED_PTR = 0x08, /* saved 0x5D92:0x5D94 far pointer */
    BP_STAT_ROLL_REC       = 0x04, /* primary character record far pointer */
    BP_STAT_IDX            = 0x1B, /* current ability index (0=STR .. 5=CHA) */
    BP_STAT_ROLL_VAL       = 0x15, /* adjusted 3d6 roll */
    BP_STAT_ROLL_TRY       = 0x14, /* roll attempt counter (1..6) */
    BP_STAT_RACE_IDX       = 0x17, /* race modifier selector */
};

/* Character record field offsets (ES:DI based). */
enum {
    REC_ABILITY_BASE = 0x10, /* uint8_t[6] ability scores (STR..CHA) */
    REC_STR_EXC      = 0x16, /* exceptional strength (1..100) */
    REC_RACE         = 0x2E, /* race index */
    REC_CLASS        = 0x2F, /* class index */
    REC_AGE          = 0x30, /* character age (uint16_t) */
    REC_FIGHTER_FLAG = 0x98, /* nonzero if eligible for exceptional STR */
    REC_GENDER       = 0x9E, /* gender index */
};

/* DS table and global offsets and rule constants for stat rolling/clamping. */
enum {
    DS_ACTIVE_REC_PTR   = 0x5D92, /* far pointer to active character record */
    DS_RACE_GEN_STR_MIN = 0x3DA3, /* race/gender STR min table */
    DS_RACE_GEN_STR_MAX = 0x3DA5, /* race/gender STR max table */
    DS_RACE_GEN_EXC_MAX = 0x3DA7, /* race/gender exceptional STR cap table */
    DS_CLASS_STAT_MIN   = 0x3F81, /* class minimum ability table (6 bytes/class) */
    STR_MAX_FOR_EXC     = 0x12,   /* 18 */
    WIS_PALADIN_MIN     = 0x0D,   /* 13 */
    ROLL_TRIES_MAX      = 6,
};

/* ES:DI = *(far*)(SS:BP - rec_bp_off) + sign_extend(stat), AX = sign_extend(stat). */
static void point_stat_from_bp(machine *m, cpu *c, uint16_t rec_bp_off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX)));
    cbw(c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - rec_bp_off));
    c->di = add16(c, c->di, c->ax);
}

/* DL = DS[table + sign_extend(race) * 16]; sets CL = 4. */
static void load_race_gen_bound(machine *m, cpu *c, uint16_t table)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_RACE)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, 4);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
}

/* DL = DS[DS_CLASS_STAT_MIN + class * 6 + stat], DX = sign_extend(stat), SI = class * 2. */
static void load_class_stat_min(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX)));
    cbw(c);
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_CLASS)));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + DS_CLASS_STAT_MIN)));
}

/* DS[table + race * 16 + gender]; reloads BP-27h before each field read; sets DX = gender, CL = 4. */
static uint8_t load_race_gen_gender_bound(machine *m, cpu *c, uint16_t table)
{
    load_cur_rec(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_GENDER)));
    cbw(c);
    c->dx = c->ax;
    load_cur_rec(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_RACE)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, 4);
    c->di = add16(c, c->di, c->dx);
    return rd8(m, c->ds, (uint16_t)(c->di + table));
}

/* AL = DS[DS_RACE_GEN_EXC_MAX + race * 16 + gender], DX = sign_extend(gender), CL = 4. */
static void load_race_gen_exc_cap(machine *m, cpu *c)
{
    set_al(c, load_race_gen_gender_bound(m, c, DS_RACE_GEN_EXC_MAX));
}

/* Clamp current ability score using race/gender tables (min_tbl, max_tbl), then class minimum. */
static void clamp_str_race_gen(machine *m, cpu *c, uint16_t min_tbl, uint16_t max_tbl)
{
    set_dl(c, load_race_gen_gender_bound(m, c, min_tbl));
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) < get_dl(c)) {
        set_dl(c, load_race_gen_gender_bound(m, c, min_tbl));
        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
    }
    set_dl(c, load_race_gen_gender_bound(m, c, max_tbl));
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) > get_dl(c)) {
        set_dl(c, load_race_gen_gender_bound(m, c, max_tbl));
        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
    }
}

/* Clamp current ability score up to its class minimum, keeping AX, DI, DX, SI, and FLAGS. */
static void clamp_class_stat_min(machine *m, cpu *c)
{
    load_class_stat_min(m, c);
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) < get_dl(c)) {
        load_class_stat_min(m, c);
        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
    }
}

static bool clamp_stat(machine *m, cpu *c, uint8_t stat, uint16_t min_tbl, uint16_t max_tbl)
{
    (void)stat;
    load_race_gen_bound(m, c, min_tbl);
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) < get_dl(c)) {
        load_race_gen_bound(m, c, min_tbl);
        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
    }

    load_race_gen_bound(m, c, max_tbl);
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) > get_dl(c)) {
        load_race_gen_bound(m, c, max_tbl);
        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
    }

    clamp_class_stat_min(m, c);
    return true;
}

static uint16_t age_thresh(machine *m, cpu *c, uint16_t tbl)
{
    load_cur_rec(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_RACE)));
    cbw(c);
    c->dx = 0x0A;
    mul16(c, c->dx);
    return rd16(m, c->ds, (uint16_t)(c->ax + tbl));
}

static uint16_t read_cur_age(machine *m, cpu *c)
{
    load_cur_rec(m, c);
    return rd16(m, c->es, (uint16_t)(c->di + REC_AGE));
}

static bool age_above(machine *m, cpu *c, uint16_t tbl)
{
    c->ax = age_thresh(m, c, tbl);
    uint16_t age = read_cur_age(m, c);
    cmp16(c, c->ax, age);
    return c->ax < age;
}

static bool cur_stat_pos(machine *m, cpu *c)
{
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE));
    cmp8(c, val, 0);
    return val > 0;
}

static void add_cur_stat(machine *m, cpu *c, int8_t delta)
{
    point_stat_from_bp(m, c, BP_STAT_CUR_REC);
    uint8_t val = rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE));
    if (delta == 1)
        val = inc8(c, val);
    else if (delta == -1)
        val = dec8(c, val);
    else
        val = sub8(c, val, (uint8_t)(-delta));
    wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), val);
}

static void mod_roll_val(machine *m, cpu *c, int8_t delta)
{
    uint16_t off = (uint16_t)(c->bp - BP_STAT_ROLL_VAL);
    uint8_t val = rd8(m, c->ss, off);
    if (delta == 1)
        val = inc8(c, val);
    else if (delta == -1)
        val = dec8(c, val);
    else
        val = sub8(c, val, (uint8_t)(-delta));
    wr8(m, c->ss, off, val);
}

static bool step_roll_stats(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_ACTIVE_REC_PTR);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_ACTIVE_REC_PTR + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_SAVED_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_ROLL_SAVED_PTR - 2)), c->dx);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_REC));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_ROLL_REC - 2)));
    wr16(m, c->ds, DS_ACTIVE_REC_PTR, c->ax);
    wr16(m, c->ds, (uint16_t)(DS_ACTIVE_REC_PTR + 2), c->dx);

    if (!call_0085_0025(m, c, 0x1200))
        return false;

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_REC));
        wr8(m, c->es, (uint16_t)(c->di + REC_STR_EXC), 0);

        wr8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX), 0);
        for (;;) {
            point_stat_from_bp(m, c, BP_STAT_ROLL_REC);
            wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), 0);

            wr8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_TRY), 1);
            for (;;) {
                push_byte_arg(m, c, 3);
                push_byte_arg(m, c, 6);
                if (!call_00B0_0048(m, c, 0x1233))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_VAL), get_al(c));
                uint8_t race_idx = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_RACE_IDX));
                set_al(c, race_idx);
                cmp8(c, race_idx, 1);
                if (race_idx == 1) {
                    uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX));
                    set_al(c, s);
                    cmp8(c, s, 4);
                    if (s == 4) {
                        mod_roll_val(m, c, 1);
                    } else {
                        cmp8(c, s, 5);
                        if (s == 5)
                            mod_roll_val(m, c, -1);
                    }
                } else if (race_idx == 2) {
                    cmp8(c, race_idx, 2);
                    uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX));
                    set_al(c, s);
                    cmp8(c, s, 3);
                    if (s == 3) {
                        mod_roll_val(m, c, 1);
                    } else {
                        cmp8(c, s, 4);
                        if (s == 4)
                            mod_roll_val(m, c, -1);
                    }
                } else if (race_idx == 5) {
                    cmp8(c, race_idx, 5);
                    uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX));
                    set_al(c, s);
                    cmp8(c, s, 0);
                    if (s == 0) {
                        mod_roll_val(m, c, -1);
                    } else {
                        cmp8(c, s, 3);
                        if (s == 3)
                            mod_roll_val(m, c, 1);
                    }
                } else if (race_idx == 6) {
                    cmp8(c, race_idx, 6);
                    uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX));
                    set_al(c, s);
                    cmp8(c, s, 0);
                    if (s == 0) {
                        mod_roll_val(m, c, 1);
                    } else {
                        cmp8(c, s, 4);
                        if (s == 4) {
                            mod_roll_val(m, c, 1);
                        } else {
                            cmp8(c, s, 5);
                            if (s == 5)
                                mod_roll_val(m, c, -2);
                        }
                    }
                } else {
                    cmp8(c, race_idx, 6);
                }

                point_stat_from_bp(m, c, BP_STAT_ROLL_REC);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE)));
                uint8_t rolled = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_VAL));
                cmp8(c, get_al(c), rolled);
                if (get_al(c) < rolled) {
                    set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_VAL)));
                    point_stat_from_bp(m, c, BP_STAT_ROLL_REC);
                    wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), get_dl(c));
                }

                uint8_t try_num = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_TRY));
                cmp8(c, try_num, ROLL_TRIES_MAX);
                if (try_num == ROLL_TRIES_MAX)
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_TRY),
                    inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_TRY))));
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - BP_STAT_ROLL_REC));
            wr16(m, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC), c->di);
            wr16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_CUR_REC - 2)), c->es);

            uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - BP_STAT_IDX));
            set_al(c, s);
            cmp8(c, s, 0);
            if (s == 0) {
                if (cur_stat_pos(m, c) && age_above(m, c, 0x3F31))
                    add_cur_stat(m, c, 1);
                if (cur_stat_pos(m, c) && age_above(m, c, 0x3F33))
                    add_cur_stat(m, c, -1);
                if (cur_stat_pos(m, c) && age_above(m, c, 0x3F35))
                    add_cur_stat(m, c, -2);
                if (cur_stat_pos(m, c) && age_above(m, c, 0x3F37))
                    add_cur_stat(m, c, -1);
                clamp_str_race_gen(m, c, DS_RACE_GEN_STR_MIN, DS_RACE_GEN_STR_MAX);
                clamp_class_stat_min(m, c);
                load_cur_rec(m, c);
                uint8_t str_val = rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE));
                cmp8(c, str_val, STR_MAX_FOR_EXC);
                if (str_val == STR_MAX_FOR_EXC) {
                    load_cur_rec(m, c);
                    int8_t fighter_flag = (int8_t)rd8(m, c->es, (uint16_t)(c->di + REC_FIGHTER_FLAG));
                    cmp8(c, (uint8_t)fighter_flag, 0);
                    if (fighter_flag > 0) {
                        c->ax = 0x64;
                        push16(m, c, c->ax);
                        if (!call_0AF8_11C0(m, c, 0x14F8))
                            return false;
                        c->ax = inc16(c, c->ax);
                        write_cur_rec_u8(m, c, REC_STR_EXC, get_al(c));
                        load_race_gen_exc_cap(m, c);
                        load_cur_rec(m, c);
                        uint8_t exc_cur = rd8(m, c->es, (uint16_t)(c->di + REC_STR_EXC));
                        cmp8(c, get_al(c), exc_cur);
                        if (get_al(c) < exc_cur) {
                            load_race_gen_exc_cap(m, c);
                            write_cur_rec_u8(m, c, REC_STR_EXC, get_al(c));
                        }
                    }
                }
            } else if (s == 1) {
                cmp8(c, s, 1);
                if (age_above(m, c, 0x3F33))
                    add_cur_stat(m, c, 1);
                if (age_above(m, c, 0x3F37))
                    add_cur_stat(m, c, 1);
                clamp_stat(m, c, 1, 0x3DA9, 0x3DAA);
            } else if (s == 2) {
                cmp8(c, s, 2);
                if (!age_above(m, c, 0x3F31))
                    add_cur_stat(m, c, -1);
                if (age_above(m, c, 0x3F33))
                    add_cur_stat(m, c, 1);
                if (age_above(m, c, 0x3F35))
                    add_cur_stat(m, c, 1);
                if (age_above(m, c, 0x3F37))
                    add_cur_stat(m, c, 1);
                clamp_stat(m, c, 2, 0x3DAB, 0x3DAC);
                point_stat_from_bp(m, c, BP_STAT_CUR_REC);
                uint8_t wis_val = rd8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE));
                cmp8(c, wis_val, WIS_PALADIN_MIN);
                if (wis_val < WIS_PALADIN_MIN) {
                    load_cur_rec(m, c);
                    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + REC_CLASS)));
                    c->di = 0x0525;
                    push16(m, c, c->cs);
                    push16(m, c, c->di);
                    if (!call_0AF8_0DC0(m, c, 0x1836))
                        return false;
                    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
                        point_stat_from_bp(m, c, BP_STAT_CUR_REC);
                        wr8(m, c->es, (uint16_t)(c->di + REC_ABILITY_BASE), WIS_PALADIN_MIN);
                    }
                }
            } else if (s == 3) {
                cmp8(c, s, 3);
                if (age_above(m, c, 0x3F35))
                    add_cur_stat(m, c, -2);
                if (age_above(m, c, 0x3F37))
                    add_cur_stat(m, c, -1);
                clamp_stat(m, c, 3, 0x3DAD, 0x3DAE);
            } else if (s == 4) {
                cmp8(c, s, 4);
                if (age_above(m, c, 0x3F33))
                    add_cur_stat(m, c, -1);
                if (age_above(m, c, 0x3F35))
                    add_cur_stat(m, c, -1);
                if (age_above(m, c, 0x3F37))
                    add_cur_stat(m, c, -1);
                clamp_stat(m, c, 4, 0x3DAF, 0x3DB0);
            } else if (s == 5) {
                cmp8(c, s, 5);
                clamp_stat(m, c, 5, 0x3DB1, 0x3DB2);
            } else {
                cmp8(c, s, 5);
            }

            s = rd8(m, c->ss, (uint16_t)(c->bp - 0x1B));
            push_byte_arg(m, c, s);
            push_byte_arg(m, c, 0);
            if (!call_0085_002F(m, c, 0x1BD8))
                return false;

            s = rd8(m, c->ss, (uint16_t)(c->bp - 0x1B));
            if (s == 5)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x1B), inc8(c, s));
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        wr16(m, c->ss, (uint16_t)(c->bp - BP_STAT_CUR_REC), c->di);
        wr16(m, c->ss, (uint16_t)(c->bp - (BP_STAT_CUR_REC - 2)), c->es);
        load_cur_rec(m, c);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
        write_cur_rec_u8(m, c, 0x11B, get_al(c));
        write_cur_rec_u8(m, c, 0xA1, 2);
        write_cur_rec_u8(m, c, 0xA3, 1);
        write_cur_rec_u8(m, c, 0xA5, 2);
        write_cur_rec_u8(m, c, 0xAA, 1);
        write_cur_rec_u8(m, c, 0x72, 0x0C);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x21), 0);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x20), 0);

        wr8(m, c->ss, (uint16_t)(c->bp - 0x19), 0);
        for (;;) {
            uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
            set_al(c, i);
            cbw(c);
            load_cur_rec(m, c);
            c->di = add16(c, c->di, c->ax);
            uint8_t cls_lvl = rd8(m, c->es, (uint16_t)(c->di + 0x96));
            cmp8(c, cls_lvl, 0);
            if ((int8_t)cls_lvl > 0) {
                i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
                set_al(c, i);
                cmp8(c, i, 0);
                if (i == 0) {
                    write_cur_rec_u8(m, c, 0xB2, 1);
                } else {
                    cmp8(c, i, 5);
                    if (i == 5)
                        write_cur_rec_u8(m, c, 0xB5, 1);
                }

                i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
                set_al(c, i);
                cbw(c);
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x4263)));
                i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
                set_al(c, i);
                cbw(c);
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x4264)));
                if (!call_00B0_0048(m, c, 0x1C88))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - 0x21), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x21)), get_al(c)));
                wr8(m, c->ss, (uint16_t)(c->bp - 0x20), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x20))));

                i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
                set_al(c, i);
                cmp8(c, i, 0);
                if (i == 0) {
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
                    if (!call_00AC_002A(m, c, 0x1CA0))
                        return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 1);
                    for (;;) {
                        uint8_t sp = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
                        set_al(c, sp);
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = c->ax;
                        set_cl(c, 4);
                        c->di = shl16(c, c->di, 4);
                        c->di = add16(c, c->di, 0x31FA);
                        wr16(m, c->ss, (uint16_t)(c->bp - 0x2B), c->di);
                        wr16(m, c->ss, (uint16_t)(c->bp - 0x29), c->ds);
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x2B));
                        uint8_t b0 = rd8(m, c->es, c->di);
                        cmp8(c, b0, 0);
                        if (b0 == 0) {
                            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x2B));
                            uint8_t b1 = rd8(m, c->es, (uint16_t)(c->di + 1));
                            cmp8(c, b1, 1);
                            if (b1 == 1) {
                                sp = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
                                set_al(c, sp);
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                load_cur_rec(m, c);
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, (uint16_t)(c->di + 0x32), 1);
                            }
                        }
                        sp = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
                        cmp8(c, sp, 0x38);
                        if (sp == 0x38)
                            break;
                        wr8(m, c->ss, (uint16_t)(c->bp - 0x13), inc8(c, sp));
                    }
                } else {
                    cmp8(c, i, 5);
                    if (i == 5) {
                        write_cur_rec_u8(m, c, 0x3D, 1);
                        write_cur_rec_u8(m, c, 0x44, 1);
                        write_cur_rec_u8(m, c, 0x45, 1);
                        write_cur_rec_u8(m, c, 0x47, 1);
                    }
                }
            }
            i = rd8(m, c->ss, (uint16_t)(c->bp - 0x19));
            cmp8(c, i, 7);
            if (i == 7)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x19), inc8(c, i));
        }

        c->cx = rd8(m, c->ss, (uint16_t)(c->bp - 0x20));
        c->ax = rd8(m, c->ss, (uint16_t)(c->bp - 0x21));
        c->dx = 0x0A;
        mul16(c, c->dx);
        cwd(c);
        idiv16(c, c->cx);
        load_cur_rec(m, c);
        wr16(m, c->es, (uint16_t)(c->di + 0x8E), c->ax);

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        push_byte_arg(m, c, 0xFF);
        if (!call_near_4235(m, c, 0x1D3E))
            return false;
        write_cur_rec_u8(m, c, 0xB1, get_al(c));
        load_cur_rec(m, c);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)));
        write_cur_rec_u8(m, c, 0x32, get_al(c));

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        if (!call_near_3F31(m, c, 0x1D5F))
            return false;
        cbw(c);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x1E), c->ax);
        cmp16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x1E)), 0);
        if ((int16_t)rd16(m, c->ss, (uint16_t)(c->bp - 0x1E)) < 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x20)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->ax;
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x1E));
            cwd(c);
            c->ax = xor16(c, c->ax, c->dx);
            c->ax = sub16(c, c->ax, c->dx);
            c->ax = add16(c, c->ax, c->cx);
            c->dx = c->ax;
            load_cur_rec(m, c);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            cmp16(c, c->ax, c->dx);
            if ((int16_t)c->ax > (int16_t)c->dx) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x20)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->cx = c->ax;
                load_cur_rec(m, c);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x1E)));
                cwd(c);
                idiv16(c, c->cx);
                write_cur_rec_u8(m, c, 0x32, get_al(c));
            } else {
                write_cur_rec_u8(m, c, 0x32, 1);
            }
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x20)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = c->ax;
            load_cur_rec(m, c);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x1E)));
            cwd(c);
            idiv16(c, c->cx);
            write_cur_rec_u8(m, c, 0x32, get_al(c));
        }

        load_cur_rec(m, c);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
        write_cur_rec_u8(m, c, 0x11B, get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x20)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->cx = c->ax;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cwd(c);
        idiv16(c, c->cx);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x27));
        wr8(m, c->es, (uint16_t)(c->di + 0xB1), get_al(c));

        if (!call_0085_002A(m, c, 0x1DFF))
            return false;
        if (!call_0085_0034(m, c, 0x1E04))
            return false;

        c->di = (uint16_t)(c->bp - 0x39);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0545;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1E13))
            return false;

        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        if (!call_03C5_0039(m, c, 0x1E21))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x16), get_al(c));
        uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x16));
        cmp8(c, answer, 0x59);
        if (answer == 0x59)
            break;
    }

    return true;
}

static bool step_name_and_finish(machine *m, cpu *c)
{
    if (!call_0085_0025(m, c, 0x1E32))
        return false;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 6));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);

    do {
        c->di = (uint16_t)(c->bp - 0x134);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 0x34);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x055B;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1E54))
            return false;
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0F);
        if (!call_0709_09E3(m, c, 0x1E5F))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x0F;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1E6D))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        cmp8(c, rd8(m, c->es, c->di), 0);
    } while (rd8(m, c->es, c->di) == 0);

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);

    if (!call_near_33E7(m, c, 0x1E94))
        return false;
    if (!call_near_382D(m, c, 0x1E98))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    c->di = (uint16_t)(c->bp - 0x24);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x04FE;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1EAD))
        return false;
    if (!call_007C_0034(m, c, 0x1EB2))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 6));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    c->ax = 0x011D;
    push16(m, c, c->ax);
    return call_0AF8_0254(m, c, 0x1ECE);
}

static bool body(machine *m, cpu *c)
{
    bool cancelled = false;
    if (!step_alloc_and_init(m, c))
        return false;
    if (!step_pick_race(m, c, &cancelled))
        return false;
    if (cancelled)
        return true;
    if (!step_pick_gender(m, c, &cancelled))
        return false;
    if (cancelled)
        return true;
    if (!step_pick_class(m, c, &cancelled))
        return false;
    if (cancelled)
        return true;
    if (!step_pick_alignment(m, c, &cancelled))
        return false;
    if (cancelled)
        return true;
    if (!step_roll_age(m, c))
        return false;
    if (!step_roll_stats(m, c))
        return false;
    return step_name_and_finish(m, c);
}

static void ovl_006c_056c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0134);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_create_character, 0x056Cu, ovl_006c_056c)
