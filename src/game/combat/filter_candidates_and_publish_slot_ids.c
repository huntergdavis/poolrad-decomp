#include "dos16.h"
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0066)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_NEAR(23B7)
DOS16_CALL_FAR(0AF8, 1685)

/* DS addresses and frame offsets used more than once. */
enum {
    DS_ENTRY_PTR_BASE = 0x65B9u,
    DS_LIST_OFF       = 0x6716u,
    DS_LIST_SEG       = 0x6718u,
    DS_LIST_COUNT     = 0x671Au,
    DS_OUT_BYTES      = 0x6DE4u,
    FRAME_RET_VAL     = 1u,
    FRAME_COUNT       = 2u,
    FRAME_KEPT        = 3u,
    FRAME_IDX         = 4u,
    FRAME_LIMIT       = 5u,
    FRAME_ARG_PTR_OFF = 8u,
    FRAME_ARG_PTR_SEG = 0x0Au,
    FRAME_ARG_BYTE    = 6u
};

/* Computes DI = idx * 3 (with AX = SI = idx) for indexing DS:6718h. */
static uint16_t triple_index(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1u);
    c->di = add16(c, c->di, c->si);
    return c->di;
}

/* Pushes the far pointer arguments [bp+0Ah]:[bp+8]. */
static void push_arg_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + FRAME_ARG_PTR_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + FRAME_ARG_PTR_OFF)));
}

static void res_00ba_2433(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6u);

    /* 03E0:0066 removes only the top far pointer (four bytes). Earlier
     * words and its AX result remain for the 03DB:003E call. */
    push_arg_ptr(m, c);
    if (!call_03E0_005C(m, c, 0x2444u))
        return;
    push16(m, c, c->ax);

    push_arg_ptr(m, c);
    if (!call_03E0_0061(m, c, 0x2450u))
        return;
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + FRAME_ARG_BYTE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    set_al(c, 0xFFu);
    push16(m, c, c->ax);
    push_arg_ptr(m, c);
    if (!call_03E0_0066(m, c, 0x2465u))
        return;
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ds, DS_LIST_SEG));
    push16(m, c, rd16(m, c->ds, DS_LIST_OFF));
    if (!call_03DB_003E(m, c, 0x2473u))
        return;

    /* Initialize local count from DS:671Ah and kept count to 0. */
    set_al(c, rd8(m, c->ds, DS_LIST_COUNT));
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT), 0u);

    const uint8_t compared_83 = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT));
    cmp8(c, compared_83, 0u);
    if (compared_83 > 0u) {
        uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT));
        set_al(c, limit);
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT), limit);
        set_al(c, 1u);
        const uint8_t compared_89 = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT));
        cmp8(c, 1u, compared_89);
        if (1u <= compared_89) {
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX), 1u);
            for (;;) {
                /* Call near 23B7h with [bp+0Ah]:[bp+8] and compare AL to es:[di+10Eh]. */
                push_arg_ptr(m, c);
                if (!call_near_23B7(m, c, 0x24A5u))
                    return;
                set_dl(c, get_al(c));

                uint16_t src_off = triple_index(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX)));
                set_al(c, rd8(m, c->ds, (uint16_t)(src_off + DS_LIST_SEG)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->di = shl16(c, c->di, 1u);
                c->di = shl16(c, c->di, 1u);
                c->di = les(m, c, c->ds, (uint16_t)(c->di + DS_ENTRY_PTR_BASE));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Eu)));

                cmp8(c, get_al(c), get_dl(c));
                if (get_al(c) == get_dl(c)) {
                    uint8_t kept = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT)));
                    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT), kept);

                    /* Call 0AF8:1685 with DS:(6718h+3*idx), DS:(6718h+3*kept), and 3. */
                    c->di = add16(c, triple_index(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX))), DS_LIST_SEG);
                    push16(m, c, c->ds);
                    push16(m, c, c->di);

                    c->di = add16(c, triple_index(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT))), DS_LIST_SEG);
                    push16(m, c, c->ds);
                    push16(m, c, c->di);

                    c->ax = 3u;
                    push16(m, c, c->ax);
                    if (!call_0AF8_1685(m, c, 0x24FFu))
                        return;
                }

                uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX));
                uint8_t cur_limit = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT));
                set_al(c, cur);
                cmp8(c, cur, cur_limit);
                if (cur == cur_limit)
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX))));
            }
        }

        uint8_t kept = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT));
        set_al(c, kept);
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT), kept);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_KEPT)));
        wr8(m, c->ds, DS_LIST_COUNT, get_al(c));
    }

    /* Store count as return byte and copy DS:6718h[3*i] into DS:6DE4h[i] for i = 1..count. */
    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT));
    set_al(c, count);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_RET_VAL), count);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_COUNT)));
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT), get_al(c));
    set_al(c, 1u);
    const uint8_t compared_150 = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT));
    cmp8(c, 1u, compared_150);
    if (1u <= compared_150) {
        wr8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX), 1u);
        for (;;) {
            uint16_t off = triple_index(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX)));
            set_dl(c, rd8(m, c->ds, (uint16_t)(off + DS_LIST_SEG)));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ds, (uint16_t)(c->di + DS_OUT_BYTES), get_dl(c));

            uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX));
            uint8_t cur_limit = rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LIMIT));
            set_al(c, cur);
            cmp8(c, cur, cur_limit);
            if (cur == cur_limit)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_IDX))));
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_RET_VAL)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_filter_candidates_and_publish_slot_ids, 0x2433u, res_00ba_2433)
