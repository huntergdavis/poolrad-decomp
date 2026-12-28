#include "dos16.h" /* OVL_0086_059C: Step 4 stable address. */
DOS16_CALL_NEAR(028D)
DOS16_CALL_NEAR(044E)
DOS16_CALL_NEAR(051C)

enum {
    DS_FLAG_LO = 0x4766,
    DS_FLAG_HI = 0x4768,
    DS_BYTES = 0x476A,
    DS_PTR = 0x5D92,
    DS_ROW_A = 0x31FA,
    DS_ROW_B = 0x31FB,
    OFF_B17 = 0x17,
    OFF_B32 = 0x32,
    OFF_BB1 = 0xB1,
    LOC_RES = 1,
    LOC_IDX = 2,
    ARG_MODE = 6
};

static uint16_t load_ptr_plus_idx(machine *m, cpu *c)
{
    uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
    set_al(c, i);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_PTR);
    c->di = add16(c, c->di, c->ax);
    return c->di;
}

static bool call_028d_with(machine *m, cpu *c, uint8_t val, uint16_t ret_ip)
{
    set_al(c, val);
    push16(m, c, c->ax);
    return call_near_028D(m, c, ret_ip);
}

static void ovl_0086_059c(machine *m, cpu *c)
{
    uint8_t mode;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RES), 0u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, DS_FLAG_LO, c->ax);
    wr16(m, c->ds, DS_FLAG_HI, c->ax);

    /* Clear DS:[476A..477E]. */
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0u);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        set_al(c, i);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ds, (uint16_t)(c->di + DS_BYTES), 0u);
        const uint8_t compared_59 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, compared_59, 0x14u);
        if (compared_59 == 0x14u)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
    }

    mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    set_al(c, mode);
    cmp8(c, mode, 0u);
    if (mode == 0u) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0u);
        for (;;) {
            uint16_t di = load_ptr_plus_idx(m, c);
            uint8_t v = rd8(m, c->es, (uint16_t)(di + OFF_B17));
            cmp8(c, v, 0u);
            if (v > 0u) {
                di = load_ptr_plus_idx(m, c);
                v = rd8(m, c->es, (uint16_t)(di + OFF_B17));
                cmp8(c, v, 0x80u);
                if (v < 0x80u) {
                    di = load_ptr_plus_idx(m, c);
                    v = rd8(m, c->es, (uint16_t)(di + OFF_B17));
                    if (!call_028d_with(m, c, v, 0x0611u))
                        return;
                }
            }
            const uint8_t compared_86 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            cmp8(c, compared_86, 0x14u);
            if (compared_86 == 0x14u)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
        }
    } else if (cmp8(c, mode, 5u), mode == 5u) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0u);
        for (;;) {
            uint16_t di = load_ptr_plus_idx(m, c);
            uint8_t v = rd8(m, c->es, (uint16_t)(di + OFF_B17));
            cmp8(c, v, 0x7Fu);
            if (v > 0x7Fu) {
                di = load_ptr_plus_idx(m, c);
                v = rd8(m, c->es, (uint16_t)(di + OFF_B17));
                if (!call_028d_with(m, c, v, 0x064Du))
                    return;
            }
            const uint8_t compared_104 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            cmp8(c, compared_104, 0x14u);
            if (compared_104 == 0x14u)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
        }
    } else if (cmp8(c, mode, 1u), mode == 1u) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1u);
        for (;;) {
            uint16_t di = load_ptr_plus_idx(m, c);
            uint8_t v = rd8(m, c->es, (uint16_t)(di + OFF_B32));
            cmp8(c, v, 0u);
            if (v != 0u) {
                if (!call_028d_with(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)), 0x067Du))
                    return;
            }
            const uint8_t compared_120 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            cmp8(c, compared_120, 0x37u);
            if (compared_120 == 0x37u)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
        }
    } else if (cmp8(c, mode, 2u), mode == 2u) {
        set_al(c, 0u);
        push16(m, c, c->ax);
        if (!call_near_044E(m, c, 0x0691u))
            return;
    } else if (cmp8(c, mode, 3u), mode == 3u) {
        set_al(c, 0u);
        push16(m, c, c->ax);
        if (!call_near_051C(m, c, 0x069Fu))
            return;
    } else if (cmp8(c, mode, 6u), mode == 6u) {
        set_al(c, 1u);
        push16(m, c, c->ax);
        if (!call_near_051C(m, c, 0x06ACu))
            return;
    } else if (cmp8(c, mode, 4u), mode == 4u) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1u);
        for (;;) {
            uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            uint16_t di;
            set_al(c, i);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 4u);
            c->di = shl16(c, c->di, get_cl(c));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_ROW_B)));
            cbw(c);
            c->dx = c->ax;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 4u);
            c->di = shl16(c, c->di, get_cl(c));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_ROW_A)));
            cbw(c);
            c->si = c->ax;
            c->ax = shl16(c, c->ax, 1u);
            c->ax = add16(c, c->ax, c->si);
            di = les(m, c, c->ds, DS_PTR);
            di = add16(c, di, c->ax);
            di = add16(c, di, c->dx);
            c->di = di;

            const uint8_t compared_170 = rd8(m, c->es, (uint16_t)(di + OFF_BB1));
            cmp8(c, compared_170, 0u);
            if (compared_170 > 0u) {
                di = load_ptr_plus_idx(m, c);
                const uint8_t compared_173 = rd8(m, c->es, (uint16_t)(di + OFF_B32));
                cmp8(c, compared_173, 0u);
                if (compared_173 == 0u) {
                    if (!call_028d_with(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)), 0x070Du))
                        return;
                }
            }

            const uint8_t compared_180 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            cmp8(c, compared_180, 0x38u);
            if (compared_180 == 0x38u)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
        }
    }

    c->ax = rd16(m, c->ds, DS_FLAG_LO);
    c->ax = or16(c, c->ax, rd16(m, c->ds, DS_FLAG_HI));
    if (c->ax != 0u)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_RES), 1u);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RES)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_build_spell_choice_list_for_mode, 0x059Cu, ovl_0086_059c)
