#include "dos16.h"
#define DOS16_SEG_0564 0x2345u
#define DOS16_SEG_0595 0x2345u
#define DOS16_SEG_05B5 0x369Cu
#define DOS16_SEG_05DF 0x369Cu
#define DOS16_SEG_05FF 0x369Cu
#define DOS16_SEG_062E 0x2345u
#define DOS16_SEG_0638 0x2345u
DOS16_CALL_FAR(0464, 248E)
DOS16_CALL_FAR(0464, 15C7)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 2595)

/* Compute DI = (uint16_t)bp[6] * 8 + (uint16_t)bp[8] * 4 for DS:5E5A lookup */
static uint16_t table_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1u);
    c->ax = shl16(c, c->ax, 1u);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3u);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
    return c->di;
}

static void push_field_17(machine *m, cpu *c, uint16_t frame_off)
{
    c->di = les(m, c, c->ss, frame_off);
    c->di = add16(c, c->di, 0x17u);
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static void push_field_13_ptr(machine *m, cpu *c, uint16_t frame_off)
{
    c->di = les(m, c, c->ss, frame_off);
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13u));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static void push_triple_arg(machine *m, cpu *c, uint16_t arg_off)
{
    set_al(c, rd8(m, c->ss, arg_off));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1u);
    c->ax = add16(c, c->ax, c->si);
    push16(m, c, c->ax);
}

static void ovl_03ce_04fc(machine *m, cpu *c)
{
    uint16_t src_off, dst_off, di;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8u);

    src_off = (uint16_t)(c->bp - 8u);
    dst_off = (uint16_t)(c->bp - 4u);

    /* Return immediately if DS:5E5A[di] far pointer is null */
    di = table_offset(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(di + 0x5E5Au));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(di + 0x5E5Cu)));
    if (c->ax != 0u) {
        uint8_t sel;

        /* Load DS:5E5A[di] far pointer into [BP-8] */
        di = table_offset(m, c);
        c->di = les(m, c, c->ds, (uint16_t)(di + 0x5E5Au));
        wr16(m, c->ss, src_off, c->di);
        wr16(m, c->ss, (uint16_t)(src_off + 2u), c->es);

        /* Call 0464:248E with first two words from [BP-8], 1, 1, and SS:(BP-4) */
        c->di = les(m, c, c->ss, src_off);
        push16(m, c, rd16(m, c->es, c->di));
        c->di = les(m, c, c->ss, src_off);
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2u)));
        set_al(c, 1u);
        push16(m, c, c->ax);
        set_al(c, 1u);
        push16(m, c, c->ax);
        c->di = dst_off;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0464_248E(m, c, 0x0566u))
            return;

        /* Unsigned test of byte at [BP+0Ah] against 3 */
        sel = rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au));
        cmp8(c, sel, 3u);
        if (sel > 3u) {
            di = table_offset(m, c);
            push16(m, c, rd16(m, c->ds, (uint16_t)(di + 0x5E5Cu)));
            push16(m, c, rd16(m, c->ds, (uint16_t)(di + 0x5E5Au)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(dst_off + 2u)));
            push16(m, c, rd16(m, c->ss, dst_off));
            if (!call_0464_15C7(m, c, 0x0597u))
                return;
        } else {
            uint8_t mode;

            /* Call 0AF8:1685 with +17h pointers and word at [BP-8]+11h */
            push_field_17(m, c, src_off);
            push_field_17(m, c, dst_off);
            c->di = les(m, c, c->ss, src_off);
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x11u)));
            if (!call_0AF8_1685(m, c, 0x05B7u))
                return;

            /* Call 0AF8:1685 with +13h pointers; shift length right by 2 when DS:4A1E == 1 */
            mode = rd8(m, c->ds, 0x4A1Eu);
            cmp8(c, mode, 1u);
            push_field_13_ptr(m, c, src_off);
            push_field_13_ptr(m, c, dst_off);
            c->di = les(m, c, c->ss, src_off);
            if (mode == 1u) {
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11u));
                c->ax = shr16(c, c->ax, 1u);
                c->ax = shr16(c, c->ax, 1u);
                push16(m, c, c->ax);
                if (!call_0AF8_1685(m, c, 0x05E1u))
                    return;
            } else {
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x11u)));
                if (!call_0AF8_1685(m, c, 0x0601u))
                    return;
            }
        }

        /* Call 0464:0D71 with 3*[BP+0Eh], 3*[BP+0Ch], AX with AL=0, AX with AL=1, [BP-4], DS:4A20; AH is retained */
        push_triple_arg(m, c, (uint16_t)(c->bp + 0x0Eu));
        push_triple_arg(m, c, (uint16_t)(c->bp + 0x0Cu));
        set_al(c, 0u);
        push16(m, c, c->ax);
        set_al(c, 1u);
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, (uint16_t)(dst_off + 2u)));
        push16(m, c, rd16(m, c->ss, dst_off));
        push16(m, c, rd16(m, c->ds, 0x4A22u));
        push16(m, c, rd16(m, c->ds, 0x4A20u));
        if (!call_0464_0D71(m, c, 0x0630u))
            return;

        /* Call 0464:2595 with SS:(BP-4) */
        c->di = dst_off;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0464_2595(m, c, 0x063Au))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0Au);
}

DOS16_HANDLER(pr_ovl_03ce_04fc, 0x04FCu, ovl_03ce_04fc)
