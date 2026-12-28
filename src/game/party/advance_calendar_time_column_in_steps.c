/* OVL_007D_03D5, GAME.OVR unit 7Dh [03D5h,047Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(02F2)
DOS16_CALL_NEAR(0000)

enum {
    ARG_SLOT = 0x06,
    ARG_COUNT = 0x08,
    LOC_BUF = 0x0E,
    LOC_I = 0x0F,
    LOC_STEP = 0x10,
    LOC_LIMIT = 0x11
};

static uint16_t slot_addr_49d2(machine *m, cpu *c, uint8_t idx)
{
    set_al(c, idx);
    cbw(c);
    c->ax = add16(c, c->ax, 0x49C6);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ds, 0x49D2);
    c->di = add16(c, c->di, c->ax);
    return c->di;
}

static void copy_from_49d2(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        uint16_t off = slot_addr_49d2(m, c, i);
        c->dx = rd16(m, c->es, (uint16_t)(off + 0x6E00));
        set_al(c, i);
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        wr16(m, c->ss, (uint16_t)(c->bp + c->di - LOC_BUF), c->dx);
        /* Re-read [bp - 0Fh] (+0403): the listing compares memory after +0400. */
        i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        cmp8(c, i, 6);
        if (i == 6)
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }
}

static void copy_to_49d2(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        set_al(c, i);
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + c->di - LOC_BUF));
        uint16_t off = slot_addr_49d2(m, c, i);
        wr16(m, c->es, (uint16_t)(off + 0x6E00), c->dx);
        /* Re-read [bp - 0Fh] (+0462): the write at +045D can hit the counter. */
        i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        cmp8(c, i, 6);
        if (i == 6)
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }
}

static bool increment_and_call(machine *m, cpu *c)
{
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp + ARG_COUNT));
    set_al(c, limit);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT), limit);
    set_al(c, 1);
    cmp8(c, 1, limit);
    if (1 > limit)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        uint16_t addr = (uint16_t)(c->bp + c->di - LOC_BUF);
        wr16(m, c->ss, addr, inc16(c, rd16(m, c->ss, addr)));

        c->di = (uint16_t)(c->bp - LOC_BUF);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_02F2(m, c, 0x0432))
            return false;

        uint8_t step = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP));
        limit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT));
        set_al(c, step);
        cmp8(c, step, limit);
        if (step == limit)
            return true;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP), inc8(c, step));
    }
}

static void ovl_007d_03d5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);

    copy_from_49d2(m, c);
    if (!increment_and_call(m, c))
        return;
    copy_to_49d2(m, c);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COUNT)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    push16(m, c, c->ax);
    if (!call_near_0000(m, c, 0x0474))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_advance_calendar_time_column_in_steps, 0x03D5u, ovl_007d_03d5)
