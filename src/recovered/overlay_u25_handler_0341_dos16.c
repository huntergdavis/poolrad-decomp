#include "dos16.h"
#define DOS16_SEG_0358 0x2345u
#define DOS16_SEG_0362 0x369Cu
#define DOS16_SEG_037A 0x2345u
#define DOS16_SEG_037F 0x49F3u
#define DOS16_SEG_0399 0x2345u
#define DOS16_SEG_03A9 0x2345u
#define DOS16_SEG_03B3 0x2345u
#define DOS16_SEG_03C3 0x2345u
#define DOS16_SEG_03D6 0x5D4Au
#define DOS16_SEG_03F6 0x2345u
#define DOS16_SEG_0404 0x2345u
#define DOS16_SEG_0409 0x369Cu
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 0254)

/*
 * OVL_0025_0341
 *
 * Passes the far pointer stored at DS:49DE and 1E00h to 0AF8:16A8,
 * sets DS:557C, and repeats the call sequence until [BP-8] is at least 2.
 * Passes [BP-0Ch]+2 and the pointer stored at DS:49DE to 0AF8:1685,
 * then calls 0AF8:0254 and 03C5:002F. Returns with RETF 2.
 */
static void ovl_0025_0341(machine *m, cpu *c)
{
    uint16_t bp = (uint16_t)(c->sp - 2u);

    push16(m, c, c->bp);
    c->bp = bp;
    c->sp = sub16(c, c->sp, 0x112u);

    c->di = les(m, c, c->ds, 0x49deu);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x1e00u;
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x035au)) {
        return;
    }

    wr8(m, c->ds, 0x557cu, 0u);

    for (;;) {
        if (!call_03C5_002F(m, c, 0x0364u)) {
            return;
        }

        set_al(c, 0u);
        push16(m, c, c->ax);
        set_al(c, 0x18u);
        push16(m, c, c->ax);
        set_al(c, 0x0fu);
        push16(m, c, c->ax);
        c->di = (uint16_t)(bp - 0x22u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0322u;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x037cu)) {
            return;
        }

        if (!call_0709_0626(m, c, 0x0381u)) {
            return;
        }

        set_al(c, rd8(m, c->ds, 0x5376u));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        c->di = (uint16_t)(bp - 6u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->ax = 1u;
        push16(m, c, c->ax);
        if (!call_0AF8_1366(m, c, 0x039bu)) {
            return;
        }

        c->di = (uint16_t)(bp - 0x10cu);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0338u;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x03abu)) {
            return;
        }

        c->di = (uint16_t)(bp - 6u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x03b5u)) {
            return;
        }

        c->di = (uint16_t)(bp - 0x111u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x033cu;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x03c5u)) {
            return;
        }

        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 6u)));
        push16(m, c, c->ax);
        c->di = (uint16_t)(bp - 8u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(bp - 0xcu);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0802_0716(m, c, 0x03d8u)) {
            return;
        }

        cmp16(c, rd16(m, c->ss, (uint16_t)(bp - 8u)), 2u);
        if (!flag_c(c)) {
            break;
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(bp - 0xcu));
    c->di = add16(c, c->di, 2u);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = les(m, c, c->ds, 0x49deu);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = rd16(m, c->ss, (uint16_t)(bp - 8u));
    c->ax = dec16(c, c->ax);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x03f8u)) {
        return;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0xau)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0xcu)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 8u)));
    if (!call_0AF8_0254(m, c, 0x0406u)) {
        return;
    }

    if (!call_03C5_002F(m, c, 0x040bu)) {
        return;
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_ovl_0025_0341, 0x0341u, ovl_0025_0341)
