/* OVL_0020_0D38, GAME.OVR unit 20h [0D38h,0E2Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(008F, 0034)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_NEAR(0C06)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(008F, 004D)

enum {
    ARG_B = 0x06,
    ARG_A = 0x0A,
    LOC_KEY = 0x01,
    LOC_DONE = 0x02,
    LOC_MENU_OUT = 0x03,
    LOC_PROMPT = 0x0A,
    LOC_TITLE = 0x1B
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool dispatch_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 0x4D);
    if (key == 0x4D) {
        if (!call_008F_0034(m, c, 0x0DA0)) return false;
        return call_00BA_27D9(m, c, 0x0DA5);
    }
    cmp8(c, key, 0x49);
    if (key == 0x49)
        return call_near_0C06(m, c, 0x0DAF);
    cmp8(c, key, 0x45);
    if (key == 0x45) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        return true;
    }
    cmp8(c, key, 0);
    if (key == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        return true;
    }
    cmp8(c, key, 0x47);
    if (key == 0x47) {
        push_al(m, c, key);
        return call_0085_0052(m, c, 0x0DCC);
    }
    cmp8(c, key, 0x4F);
    if (key == 0x4F) {
        push_al(m, c, key);
        return call_0085_0052(m, c, 0x0DDB);
    }
    return true;
}

static bool menu_loop(machine *m, cpu *c)
{
    for (;;) {
        push_ss_loc(m, c, LOC_PROMPT);
        push_cs_off(m, c, 0x0D20);
        if (!call_0AF8_0B0B(m, c, 0x0D69)) return false;
        push_ss_loc(m, c, LOC_TITLE);
        push_cs_off(m, c, 0x0D27);
        if (!call_0AF8_0B0B(m, c, 0x0D78)) return false;

        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 1);
        push_al(m, c, 1);
        push_ss_loc(m, c, LOC_MENU_OUT);
        if (!call_03C5_002A(m, c, 0x0D91)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

        if (!dispatch_key(m, c)) return false;

        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        if (!call_00BA_0767(m, c, 0x0DE8)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_B));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_008F_004D(m, c, 0x0DF7)) return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
        uint8_t a0 = rd8(m, c->es, c->di);
        cmp8(c, a0, 0);
        if (a0 == 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_B));
            uint8_t b0 = rd8(m, c->es, c->di);
            cmp8(c, b0, 0);
            if (b0 == 0)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        }

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            return true;
    }
}

static void ovl_0020_0d38(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1C);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
    uint8_t a0 = rd8(m, c->es, c->di);
    cmp8(c, a0, 0);
    if (a0 == 0) {
        if (!call_near_0C06(m, c, 0x0E28)) return;
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_B));
        uint8_t b0 = rd8(m, c->es, c->di);
        cmp8(c, b0, 0);
        if (b0 == 0) {
            if (!call_008F_0034(m, c, 0x0E1D)) return;
            if (!call_00BA_27D9(m, c, 0x0E22)) return;
        } else {
            if (!menu_loop(m, c)) return;
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_0020_0d38, 0x0D38u, ovl_0020_0d38)
