#include "dos16.h" /* OVL_0033_12E1: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)

static void ovl_0033_12e1(machine *m, cpu *c)
{
    uint16_t cur_off, cur_seg, count, masked;

    push16(m, c, c->bp);
    c->bp = c->sp;
    cur_off = (uint16_t)(c->bp - 4u);
    cur_seg = (uint16_t)(c->bp - 2u);
    count = (uint16_t)(c->bp - 5u);
    masked = (uint16_t)(c->bp - 6u);
    c->sp = sub16(c, c->sp, 6u);

    c->ax = rd16(m, c->ds, 0x5D96u);
    c->dx = rd16(m, c->ds, 0x5D98u);
    wr16(m, c->ss, cur_off, c->ax);
    wr16(m, c->ss, cur_seg, c->dx);
    wr8(m, c->ss, count, 0u);

    for (;;) {
        c->ax = rd16(m, c->ss, cur_off);
        c->ax = or16(c, c->ax, rd16(m, c->ss, cur_seg));
        if (c->ax == 0u)
            break;

        /* Call 00BA:0BB8 with cur_ptr. */
        push16(m, c, rd16(m, c->ss, cur_seg));
        push16(m, c, rd16(m, c->ss, cur_off));
        if (!call_00BA_0BB8(m, c, 0x130Eu))
            return;

        wr8(m, c->ss, count, inc8(c, rd8(m, c->ss, count)));

        /* Call 0AF8:023F with 16h and store returned far pointer at cur_ptr+108h. */
        c->ax = 0x0016u;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x131Au))
            return;
        c->di = les(m, c, c->ss, cur_off);
        wr16(m, c->es, (uint16_t)(c->di + 0x108u), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x10Au), c->dx);

        /* Call 0AF8:16A8 with [cur_ptr+108h], 16h, and byte 0 (in AX). */
        c->di = les(m, c, c->ss, cur_off);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x0016u;
        push16(m, c, c->ax);
        set_al(c, 0u);
        push16(m, c, c->ax);
        if (!call_0AF8_16A8(m, c, 0x133Du))
            return;

        /* Set sub+13h to 1 when count (unsigned) > [DS:49D6h]+67Ch. */
        set_al(c, rd8(m, c->ss, count));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, 0x49D6u);
        uint16_t limit = rd16(m, c->es, (uint16_t)(c->di + 0x67Cu));
        cmp16(c, c->ax, limit);
        if (c->ax > limit) {
            c->di = les(m, c, c->ss, cur_off);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 0x13u), 1u);
        }

        /* Load sub+9 from DS:[(DS:6AAFh >> 1) + 2F2h]. */
        set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shr16(c, c->ax, 1u);
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x02F2u)));
        c->di = les(m, c, c->ss, cur_off);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
        wr8(m, c->es, (uint16_t)(c->di + 9u), get_al(c));

        /* When cur_ptr+10Eh is 1, replace sub+9 with (sub+9 + 4) % 8 (signed idiv). */
        c->di = les(m, c, c->ss, cur_off);
        uint8_t flag_10e = rd8(m, c->es, (uint16_t)(c->di + 0x10Eu));
        cmp8(c, flag_10e, 1u);
        if (flag_10e == 1u) {
            c->di = les(m, c, c->ss, cur_off);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 9u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 4u);
            cwd(c);
            c->cx = 8u;
            idiv16(c, c->cx);
            uint16_t tmp = c->dx;
            c->dx = c->ax;
            c->ax = tmp;
            c->di = les(m, c, c->ss, cur_off);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 9u), get_al(c));
        }

        c->di = les(m, c, c->ss, cur_off);
        set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x84u)), 0x7Fu));
        wr8(m, c->ss, masked, get_al(c));

        /* Update cur_ptr+84h when +10Eh is 0, sub+13h is 1, and masked is 0 or > 66h. */
        c->di = les(m, c, c->ss, cur_off);
        flag_10e = rd8(m, c->es, (uint16_t)(c->di + 0x10Eu));
        cmp8(c, flag_10e, 0u);
        if (flag_10e == 0u) {
            c->di = les(m, c, c->ss, cur_off);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            uint8_t sub_13 = rd8(m, c->es, (uint16_t)(c->di + 0x13u));
            cmp8(c, sub_13, 1u);
            if (sub_13 == 1u) {
                uint8_t mval = rd8(m, c->ss, masked);
                bool update;
                cmp8(c, mval, 0u);
                update = (mval == 0u);
                if (!update) {
                    mval = rd8(m, c->ss, masked);
                    cmp8(c, mval, 0x66u);
                    update = (mval > 0x66u);
                }
                if (update) {
                    c->di = les(m, c, c->ds, 0x49D6u);
                    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x58Cu));
                    c->ax = add16(c, c->ax, 0x80u);
                    c->di = les(m, c, c->ss, cur_off);
                    wr8(m, c->es, (uint16_t)(c->di + 0x84u), get_al(c));
                }
            }
        }

        c->di = les(m, c, c->ss, cur_off);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
        wr16(m, c->ss, cur_off, c->ax);
        wr16(m, c->ss, cur_seg, c->dx);
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_allocate_and_initialize_combat_attachment_for_party_records, 0x12E1u, ovl_0033_12e1)
