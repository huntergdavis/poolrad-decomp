#include "dos16.h" /* OVL_007D_047A: Step 4 stable address. */
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(03A3)

enum {
    DS_COUNTS = 0x6DC2,
    DS_RATES = 0x363A,
    ARG_SLOT = 6,
    ARG_AMOUNT = 8,
    LOC_SCAN = 1,
    LOC_IDX = 2,
    LOC_START = 3
};

static uint16_t slot_offset(cpu *c, uint8_t slot)
{
    set_al(c, slot);
    cbw(c);
    c->di = shl16(c, c->ax, 1u);
    return c->di;
}

static bool any_upper_count_nonzero(machine *m, cpu *c)
{
    static const uint16_t addrs[4] = {0x6DCA, 0x6DC8, 0x6DC6, 0x6DC4};
    int i;
    for (i = 0; i < 4; i++) {
        uint16_t v = rd16(m, c->ds, addrs[i]);
        cmp16(c, v, 0u);
        if (v != 0u)
            return true;
    }
    return false;
}

static void ovl_007d_047a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4u);

    if (any_upper_count_nonzero(m, c)) {
        for (;;) {
            uint16_t di = slot_offset(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
            uint16_t avail = rd16(m, c->ds, (uint16_t)(di + DS_COUNTS));
            uint8_t amt = rd8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
            c->dx = avail;
            set_al(c, amt);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            cmp16(c, c->ax, c->dx);
            if (c->ax <= c->dx)
                break;

            /* Find the first slot above ARG_SLOT with a non-zero word, up to 5. */
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT))));
            for (;;) {
                uint8_t scan = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                di = slot_offset(c, scan);
                const uint16_t compared_60 = rd16(m, c->ds, (uint16_t)(di + DS_COUNTS));
                cmp16(c, compared_60, 0u);
                if (compared_60 != 0u)
                    break;
                const uint8_t compared_63 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                cmp8(c, compared_63, 5u);
                if ((int8_t)compared_63 >= 5)
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN),
                    inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN))));
            }

            const uint8_t compared_70 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
            cmp8(c, compared_70, 5u);
            if (compared_70 == 5u) {
                /* Call 0AF8:16A8 with DS:6DC2, word 0x000E, word AX (AL=0). */
                c->di = DS_COUNTS;
                push16(m, c, c->ds);
                push16(m, c, c->di);
                c->ax = 0x0Eu;
                push16(m, c, c->ax);
                set_al(c, 0u);
                push16(m, c, c->ax);
                if (!call_0AF8_16A8(m, c, 0x04F5u))
                    return;
                wr8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT), 0u);
            } else {
                uint8_t start = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
                uint8_t scan;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_START), start);
                scan = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                set_al(c, scan);
                start = rd8(m, c->ss, (uint16_t)(c->bp - LOC_START));
                cmp8(c, scan, start);
                if ((int8_t)scan >= (int8_t)start) {
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), scan);
                    for (;;) {
                        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
                        uint16_t off = slot_offset(c, idx);
                        uint16_t prev_off;
                        uint16_t add_val;
                        wr16(m, c->ds, (uint16_t)(off + DS_COUNTS),
                             dec16(c, rd16(m, c->ds, (uint16_t)(off + DS_COUNTS))));

                        prev_off = slot_offset(c, dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
                        c->dx = rd16(m, c->ds, (uint16_t)(prev_off + DS_RATES));
                        add_val = c->dx;

                        prev_off = slot_offset(c, dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
                        wr16(m, c->ds, (uint16_t)(prev_off + DS_COUNTS),
                             add16(c, rd16(m, c->ds, (uint16_t)(prev_off + DS_COUNTS)), add_val));

                        idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
                        set_al(c, idx);
                        const uint8_t compared_110 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_START));
                        cmp8(c, idx, compared_110);
                        if (idx == compared_110)
                            break;
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
                            dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
                    }
                }
            }
        }

        /* Subtract zero-extended ARG_AMOUNT from DS:[6DC2 + 2*ARG_SLOT], then call 03A3. */
        {
            uint8_t amt = rd8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
            uint16_t di;
            set_al(c, amt);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = c->ax;
            di = slot_offset(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
            wr16(m, c->ds, (uint16_t)(di + DS_COUNTS),
                 sub16(c, rd16(m, c->ds, (uint16_t)(di + DS_COUNTS)), c->dx));
            if (!call_near_03A3(m, c, 0x055Du))
                return;
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_subtract_rest_time_column_with_borrow, 0x047Au, ovl_007d_047a)
