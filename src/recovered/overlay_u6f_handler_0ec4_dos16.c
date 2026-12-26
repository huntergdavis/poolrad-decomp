#include "dos16.h"
#define DOS16_SEG_0EE3 0x2345u
#define DOS16_SEG_0EF3 0x2345u
#define DOS16_SEG_0EFD 0x2345u
#define DOS16_SEG_0F07 0x2345u
#define DOS16_SEG_0F17 0x2345u
#define DOS16_SEG_0F2A 0x369Cu
#define DOS16_SEG_0F42 0x2345u
#define DOS16_SEG_0F47 0x49F3u
#define DOS16_SEG_0F4C 0x5D4Au
#define DOS16_SEG_0F5F 0x2345u
#define DOS16_SEG_0FEE 0x70A1u
#define DOS16_SEG_103B 0x70A1u
#define DOS16_SEG_1079 0x2345u
#define DOS16_SEG_108E 0x2345u
#define DOS16_SEG_1098 0x2345u
#define DOS16_SEG_10A2 0x2345u
#define DOS16_SEG_10B2 0x2345u
#define DOS16_SEG_10C5 0x369Cu
#define DOS16_SEG_10DC 0x2345u
#define DOS16_SEG_1112 0x2345u
#define DOS16_SEG_1134 0x2345u
#define DOS16_SEG_1166 0x2345u
#define DOS16_SEG_1176 0x2345u
#define DOS16_SEG_1180 0x2345u
#define DOS16_SEG_118A 0x2345u
#define DOS16_SEG_119A 0x2345u
#define DOS16_SEG_11AD 0x369Cu
#define DOS16_SEG_11C4 0x2345u
#define DOS16_SEG_11FC 0x2345u
#define DOS16_SEG_121E 0x2345u
#define DOS16_SEG_1250 0x2345u
#define DOS16_SEG_125A 0x5D4Au
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0899, 0104)

/* Shared external-call sequence; the callees' higher-level effects are UNKNOWN here. */
static bool call_with_cs_operand(machine *m, cpu *c, uint16_t bp, uint16_t suffix_off, uint16_t ret_after) {
    c->di = (uint16_t)(bp - 0x114);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0e98;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, (uint16_t)(ret_after - 0x37))) return false;

    c->di = (uint16_t)(bp - 0x12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, (uint16_t)(ret_after - 0x2d))) return false;

    c->di = suffix_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, (uint16_t)(ret_after - 0x23))) return false;

    c->di = (uint16_t)(bp - 0x119);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x0ea0;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, (uint16_t)(ret_after - 0x13))) return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0a)));
    push16(m, c, c->ax);
    c->di = (uint16_t)(bp - 2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(bp - 6);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0802_0716(m, c, ret_after)) return false;

    return true;
}

static bool call_0048_and_store(machine *m, cpu *c, uint16_t bp,
                                uint8_t first, uint8_t last, uint16_t ret_after)
{
    const uint16_t index = (uint16_t)(bp - 0x13u);
    const uint16_t value = (uint16_t)(bp - 0x14u);
    const uint16_t pointer = (uint16_t)(bp - 0x18u);
    wr8(m, c->ss, index, first);
    for (;;) {
        /* +0FE5/+1032 and their following loads set AL without changing AH. */
        set_al(c, 1u);
        push16(m, c, c->ax);
        set_al(c, 6u);
        push16(m, c, c->ax);
        if (!call_00B0_0048(m, c, ret_after)) return false;
        wr8(m, c->ss, value, get_al(c));
        set_al(c, rd8(m, c->ss, value));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 8u);
        c->cx = 4u;
        c->ax = shl16(c, c->ax, (uint8_t)c->cx);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, value));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, c->dx);
        set_dl(c, get_al(c));
        set_al(c, rd8(m, c->ss, index));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, pointer);
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0xc0u), get_dl(c));
        const uint8_t current = rd8(m, c->ss, index);
        cmp8(c, current, last);
        if (current == last) return true;
        wr8(m, c->ss, index, inc8(c, rd8(m, c->ss, index)));
    }
}

static void ovl_006f_0ec4(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x11au);
    uint16_t bp = c->bp;

    /* Pass the DS:5376 byte and SS:[BP-12h] to the external call. */
    uint8_t gval = rd8(m, c->ds, 0x5376);
    c->ax = (uint16_t)gval;
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(bp - 0x12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x0ee5)) return;

    if (!call_with_cs_operand(m, c, bp, 0x0e9c, 0x0f2c)) return;

    uint16_t size = rd16(m, c->ss, (uint16_t)(bp - 2));
    cmp16(c, size, 0);
    if (size == 0) {
        set_al(c, 0x0f);
        push16(m, c, c->ax);
        c->di = (uint16_t)(bp - 0x2b);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0ea5;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0f44)) return;
        if (!call_0709_0BF5(m, c, 0x0f49)) return;
        if (!call_0899_0000(m, c, 0x0f4e)) return;
    }

    /* Pass two far pointers and 11Dh to 0AF8:1685. */
    uint16_t src_off = les(m, c, c->ss, (uint16_t)(bp - 6));
    uint16_t src_seg = c->es;
    push16(m, c, src_seg);
    push16(m, c, src_off);
    uint16_t dst_off = les(m, c, c->ss, (uint16_t)(bp + 6));
    uint16_t dst_seg = c->es;
    c->di = dst_off;
    push16(m, c, dst_seg);
    push16(m, c, dst_off);
    c->ax = 0x11d;
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x0f61)) return;

    const uint16_t record_pointer = (uint16_t)(bp - 0x18u);
    c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
    wr16(m, c->ss, record_pointer, c->di);
    wr16(m, c->ss, (uint16_t)(record_pointer + 2u), c->es);

    /* +0F6A/+0F79/+0F87/+0F96 each reload the far pair. */
    const uint16_t pair_fields[] = {0xc8u, 0x7fu, 0x104u, 0x108u};
    for (unsigned i = 0; i < sizeof pair_fields / sizeof *pair_fields; ++i) {
        c->di = les(m, c, c->ss, record_pointer);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + pair_fields[i]), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + pair_fields[i] + 2u), c->ax);
    }

    c->di = les(m, c, c->ss, record_pointer);
    uint8_t cls = rd8(m, c->es, (uint16_t)(c->di + 0x2eu));
    set_al(c, cls);
    bool grp1 = false;
    cmp8(c, cls, 1);
    if (cls == 1) grp1 = true;
    else {
        cmp8(c, cls, 3);
        if (cls == 3) grp1 = true;
        else {
            cmp8(c, cls, 5);
            if (cls == 5) grp1 = true;
        }
    }
    if (grp1) {
        c->di = les(m, c, c->ss, record_pointer);
        wr8(m, c->es, (uint16_t)(c->di + 0xc0u), 1u);
    } else {
        bool grp2 = false;
        cmp8(c, cls, 2);
        if (cls == 2) grp2 = true;
        else {
            cmp8(c, cls, 4);
            if (cls == 4) grp2 = true;
            else {
                cmp8(c, cls, 6);
                if (cls == 6) grp2 = true;
                else {
                    cmp8(c, cls, 7);
                    if (cls == 7) grp2 = true;
                }
            }
        }
        if (grp2) {
            c->di = les(m, c, c->ss, record_pointer);
            wr8(m, c->es, (uint16_t)(c->di + 0xc0u), 2u);
        }
    }

    if (!call_0048_and_store(m, c, bp, 1u, 3u, 0x0ff0u)) return;
    c->di = les(m, c, c->ss, record_pointer);
    wr8(m, c->es, (uint16_t)(c->di + 0xc4u), 0xc4u);
    if (!call_0048_and_store(m, c, bp, 5u, 6u, 0x103du)) return;

    /* Pass the three saved words to 0AF8:0254. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 4)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 2)));
    if (!call_0AF8_0254(m, c, 0x107b)) return;

    wr8(m, c->ds, 0x557c, 1);

    /* Run the shared sequence with CS:0EBCh before handling field +7Fh. */
    if (!call_with_cs_operand(m, c, bp, 0x0ebc, 0x10c7)) return;
    size = rd16(m, c->ss, (uint16_t)(bp - 2));
    cmp16(c, size, 0);
    if (size != 0) {
        uint16_t off = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(bp - 8), off);
        c->ax = 9;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x10de)) return;
        dst_off = les(m, c, c->ss, (uint16_t)(bp + 6));
        dst_seg = c->es;
        wr16(m, dst_seg, (uint16_t)(dst_off + 0x7f), c->ax);
        wr16(m, dst_seg, (uint16_t)(dst_off + 0x81), c->dx);
        uint16_t cur_off = rd16(m, dst_seg, (uint16_t)(dst_off + 0x7f));
        uint16_t cur_seg = rd16(m, dst_seg, (uint16_t)(dst_off + 0x81));
        wr16(m, c->ss, (uint16_t)(bp - 0x10), cur_off);
        wr16(m, c->ss, (uint16_t)(bp - 0x0e), cur_seg);

        for (;;) {
            off = rd16(m, c->ss, (uint16_t)(bp - 8));
            src_off = les(m, c, c->ss, (uint16_t)(bp - 6));
            src_seg = c->es;
            push16(m, c, src_seg);
            push16(m, c, add16(c, src_off, off));
            cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x10));
            cur_seg = c->es;
            c->di = cur_off;
            push16(m, c, cur_seg);
            push16(m, c, cur_off);
            c->ax = 9;
            push16(m, c, c->ax);
            if (!call_0AF8_1685(m, c, 0x1114)) return;

            cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x10));
            cur_seg = c->es;
            c->di = cur_off;
            wr16(m, cur_seg, (uint16_t)(cur_off + 5), 0);
            wr16(m, cur_seg, (uint16_t)(cur_off + 7), 0);
            off = add16(c, rd16(m, c->ss, (uint16_t)(bp - 8)), 9);
            wr16(m, c->ss, (uint16_t)(bp - 8), off);
            size = rd16(m, c->ss, (uint16_t)(bp - 2));
            cmp16(c, off, size);
            if (off < size) {
                c->ax = 9;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x1136)) return;
                cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x10));
                cur_seg = c->es;
                wr16(m, cur_seg, (uint16_t)(cur_off + 5), c->ax);
                wr16(m, cur_seg, (uint16_t)(cur_off + 7), c->dx);
                uint16_t next_off = rd16(m, cur_seg, (uint16_t)(cur_off + 5));
                uint16_t next_seg = rd16(m, cur_seg, (uint16_t)(cur_off + 7));
                wr16(m, c->ss, (uint16_t)(bp - 0x10), next_off);
                wr16(m, c->ss, (uint16_t)(bp - 0x0e), next_seg);
            }
            c->ax = rd16(m, c->ss, (uint16_t)(bp - 8));
            size = rd16(m, c->ss, (uint16_t)(bp - 2));
            cmp16(c, c->ax, size);
            if (c->ax >= size) break;
        }

        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 4)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 6)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 2)));
        if (!call_0AF8_0254(m, c, 0x1168)) return;
    }

    /* Run the shared sequence with CS:0EC0h before handling field +C8h. */
    if (!call_with_cs_operand(m, c, bp, 0x0ec0, 0x11af)) return;
    size = rd16(m, c->ss, (uint16_t)(bp - 2));
    cmp16(c, size, 0);
    if (size != 0) {
        uint16_t off = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(bp - 8), off);
        c->ax = 0x3f;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x11c6)) return;
        dst_off = les(m, c, c->ss, (uint16_t)(bp + 6));
        dst_seg = c->es;
        wr16(m, dst_seg, (uint16_t)(dst_off + 0xc8), c->ax);
        wr16(m, dst_seg, (uint16_t)(dst_off + 0xca), c->dx);
        uint16_t cur_off = rd16(m, dst_seg, (uint16_t)(dst_off + 0xc8));
        uint16_t cur_seg = rd16(m, dst_seg, (uint16_t)(dst_off + 0xca));
        wr16(m, c->ss, (uint16_t)(bp - 0x0c), cur_off);
        wr16(m, c->ss, (uint16_t)(bp - 0x0a), cur_seg);

        for (;;) {
            off = rd16(m, c->ss, (uint16_t)(bp - 8));
            src_off = les(m, c, c->ss, (uint16_t)(bp - 6));
            src_seg = c->es;
            push16(m, c, src_seg);
            push16(m, c, add16(c, src_off, off));
            cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x0c));
            cur_seg = c->es;
            c->di = cur_off;
            push16(m, c, cur_seg);
            push16(m, c, cur_off);
            c->ax = 0x3f;
            push16(m, c, c->ax);
            if (!call_0AF8_1685(m, c, 0x11fe)) return;

            cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x0c));
            cur_seg = c->es;
            c->di = cur_off;
            wr16(m, cur_seg, (uint16_t)(cur_off + 0x2a), 0);
            wr16(m, cur_seg, (uint16_t)(cur_off + 0x2c), 0);
            off = add16(c, rd16(m, c->ss, (uint16_t)(bp - 8)), 0x3f);
            wr16(m, c->ss, (uint16_t)(bp - 8), off);
            size = rd16(m, c->ss, (uint16_t)(bp - 2));
            cmp16(c, off, size);
            if (off < size) {
                c->ax = 0x3f;
                push16(m, c, c->ax);
                if (!call_0AF8_023F(m, c, 0x1220)) return;
                cur_off = les(m, c, c->ss, (uint16_t)(bp - 0x0c));
                cur_seg = c->es;
                wr16(m, cur_seg, (uint16_t)(cur_off + 0x2a), c->ax);
                wr16(m, cur_seg, (uint16_t)(cur_off + 0x2c), c->dx);
                uint16_t next_off = rd16(m, cur_seg, (uint16_t)(cur_off + 0x2a));
                uint16_t next_seg = rd16(m, cur_seg, (uint16_t)(cur_off + 0x2c));
                wr16(m, c->ss, (uint16_t)(bp - 0x0c), next_off);
                wr16(m, c->ss, (uint16_t)(bp - 0x0a), next_seg);
            }
            c->ax = rd16(m, c->ss, (uint16_t)(bp - 8));
            size = rd16(m, c->ss, (uint16_t)(bp - 2));
            cmp16(c, c->ax, size);
            if (c->ax >= size) break;
        }

        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 4)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 6)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 2)));
        if (!call_0AF8_0254(m, c, 0x1252)) return;
    }

    wr8(m, c->ds, 0x557c, 0);
    if (!call_0899_0104(m, c, 0x125c)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 6u);
}

DOS16_HANDLER(pr_ovl_006f_0ec4, 0x0EC4u, ovl_006f_0ec4)
