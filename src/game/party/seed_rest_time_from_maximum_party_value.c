/* OVL_006A_077A, GAME.OVR unit 6Ah [077Ah,0824h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(008C, 002A)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00BA, 290B)

/* Local slots all sit below BP, so the frame offsets stay signed ints. */
static uint16_t slot(machine *m, cpu *c, int off)
{
    return rd16(m, c->ss, (uint16_t)(c->bp + off));
}

static void put_slot(machine *m, cpu *c, int off, uint16_t value)
{
    wr16(m, c->ss, (uint16_t)(c->bp + off), value);
}

/* The pair of words at bp-4 and bp-2 is replaced with the words found two
   bytes past 104h into the record they currently point at, and the pair is
   kept going while the OR of the two words is not 0. */
static bool follow_pair(machine *m, cpu *c)
{
    while (true) {
        c->ax = slot(m, c, -4);
        c->ax = or16(c, c->ax, slot(m, c, -2));
        if (c->ax == 0)
            return true;                    /* JE leaves for the tail below */

        push16(m, c, slot(m, c, -2));
        push16(m, c, slot(m, c, -4));
        if (!call_near_0000(m, c, 0x07A4))
            return false;

        /* The call's AX is kept in bp-8; bp-6 keeps the smaller of bp-6 and bp-8. */
        put_slot(m, c, -8, c->ax);
        cmp16(c, slot(m, c, -6), slot(m, c, -8));
        if (slot(m, c, -6) < slot(m, c, -8)) {   /* JAE skips when bp-6 is at or above bp-8 */
            c->ax = slot(m, c, -8);
            put_slot(m, c, -6, c->ax);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        put_slot(m, c, -4, c->ax);
        put_slot(m, c, -2, c->dx);
    }
}

/* Splits bp-6 by 3Ch, then by Ah twice, storing the quotients at 6DC8h,
   6DC6h and 6DC4h, and writes AL to the far pointer the caller passed. */
static bool split_and_write(machine *m, cpu *c)
{
    c->ax = slot(m, c, -6);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 0x3C;
    div16(c, c->cx);
    wr16(m, c->ds, 0x6DC8, c->ax);

    c->ax = 0x3C;
    mul16(c, rd16(m, c->ds, 0x6DC8));       /* DX:AX = AX * [6DC8h] */
    c->dx = c->ax;
    c->ax = slot(m, c, -6);
    c->ax = sub16(c, c->ax, c->dx);

    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 0x0A;
    div16(c, c->cx);
    wr16(m, c->ds, 0x6DC6, c->ax);

    c->ax = slot(m, c, -6);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 0x0A;
    div16(c, c->cx);
    uint16_t old_dx = c->dx;                /* XCHG DX,AX */
    c->dx = c->ax;
    c->ax = old_dx;
    wr16(m, c->ds, 0x6DC4, c->ax);

    if (!call_008C_002A(m, c, 0x0802))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, c->di, get_al(c));

    c->di = 0x6DC2;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x0E;
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);                   /* AX is pushed whole */
    if (!call_0AF8_16A8(m, c, 0x0819))
        return false;
    return call_00BA_290B(m, c, 0x081E);
}

static void ovl_006a_077a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);

    c->ax = xor16(c, c->ax, c->ax);
    put_slot(m, c, -6, c->ax);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    put_slot(m, c, -4, c->ax);
    put_slot(m, c, -2, c->dx);

    if (!follow_pair(m, c))
        return;                                /* a callee did not come back */
    if (!split_and_write(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_seed_rest_time_from_maximum_party_value, 0x077Au, ovl_006a_077a)
