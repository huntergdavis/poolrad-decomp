/* OVL_005E_20C3, GAME.OVR unit 5Eh [20C3h,23F5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_NEAR(1E16)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(03E0, 0034)

/* Positive stack-frame argument offsets. */
enum {
    ARG_OUT_OFF = 0x06,
    ARG_FLAG_A = 0x0A,
    ARG_IDX_C = 0x0C
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_REM = 0x01,
    LOC_CNT = 0x02,
    LOC_J = 0x03,
    LOC_NODE_OFF = 0x0A,
    LOC_NODE_SEG = 0x08,
    LOC_FOUND = 0x0B,
    LOC_LIMIT = 0x0C,
    LOC_STR_21 = 0x21
};

static uint8_t load_table_flags(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_C)));
    set_ah(c, 0);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + PR_SPELL_TARGET_MODE));
}

static bool call_1e16_arg(machine *m, cpu *c, uint8_t mode, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_C)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_A)));
    push_byte_arg(m, c, mode);
    c->di = frame_below(c, LOC_NODE_OFF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_1E16(m, c, ret_ip);
}

static bool copy_list_from_6718(machine *m, cpu *c, uint8_t a3_mask, bool shift4,
                                uint16_t r_3e)
{
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBA));
    set_al(c, and8(c, load_table_flags(m, c), a3_mask));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    if (shift4) {
        c->cx = 4;
        c->ax = shr16(c, c->ax, c->cx);
    }
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 1);
    push16(m, c, rd16(m, c->ds, 0x6718));
    push16(m, c, rd16(m, c->ds, 0x6716));
    if (!call_03DB_003E(m, c, r_3e))
        return false;

    set_al(c, rd8(m, c->ds, 0x671A));
    wr8(m, c->ss, frame_below(c, LOC_LIMIT), get_al(c));
    set_al(c, 1);
    uint8_t lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
    cmp8(c, get_al(c), lim);
    if (get_al(c) <= lim) {
        wr8(m, c->ss, frame_below(c, LOC_CNT), get_al(c));
        for (;;) {
            set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
            set_ah(c, 0);
            c->di = c->ax;
            c->si = c->di;
            c->di = shl16(c, c->di, 1);
            c->di = add16(c, c->di, c->si);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6718)));
            set_ah(c, 0);
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            c->cx = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
            c->bx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));

            set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
            set_ah(c, 0);
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->cx);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->bx);

            uint8_t cur = rd8(m, c->ss, frame_below(c, LOC_CNT));
            set_al(c, cur);
            lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
            cmp8(c, cur, lim);
            if (cur == lim)
                break;
            wr8(m, c->ss, frame_below(c, LOC_CNT), inc8(c, cur));
        }
    }

    set_al(c, rd8(m, c->ds, 0x671A));
    wr8(m, c->ds, 0x6C94, get_al(c));
    wr8(m, c->ds, 0x6820, 1);
    return true;
}

static bool collect_multiple_targets(machine *m, cpu *c)
{
    set_al(c, and8(c, load_table_flags(m, c), 3));
    set_ah(c, 0);
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, frame_below(c, LOC_REM), get_al(c));
    wr8(m, c->ss, frame_below(c, LOC_CNT), 0);

    for (;;) {
        uint8_t rem = rd8(m, c->ss, frame_below(c, LOC_REM));
        cmp8(c, rem, 0);
        if (rem == 0)
            break;

        if (!call_1e16_arg(m, c, 0, 0x230E))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            wr8(m, c->ss, frame_below(c, LOC_REM), dec8(c, rd8(m, c->ss, frame_below(c, LOC_REM))));
            continue;
        }

        wr8(m, c->ss, frame_below(c, LOC_FOUND), 0);
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
        wr8(m, c->ss, frame_below(c, LOC_LIMIT), get_al(c));
        set_al(c, 1);
        uint8_t lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
        cmp8(c, get_al(c), lim);
        if (get_al(c) <= lim) {
            wr8(m, c->ss, frame_below(c, LOC_J), get_al(c));
            for (;;) {
                set_al(c, rd8(m, c->ss, frame_below(c, LOC_J)));
                set_ah(c, 0);
                c->di = shl16(c, c->ax, 1);
                c->di = shl16(c, c->di, 1);
                c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x6C91));
                c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x6C93));
                uint16_t n_seg = rd16(m, c->ss, frame_below(c, LOC_NODE_SEG));
                cmp16(c, c->dx, n_seg);
                if (c->dx == n_seg) {
                    uint16_t n_off = rd16(m, c->ss, frame_below(c, LOC_NODE_OFF));
                    cmp16(c, c->ax, n_off);
                    if (c->ax == n_off)
                        wr8(m, c->ss, frame_below(c, LOC_FOUND), 1);
                }
                uint8_t j = rd8(m, c->ss, frame_below(c, LOC_J));
                set_al(c, j);
                lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
                cmp8(c, j, lim);
                if (j == lim)
                    break;
                wr8(m, c->ss, frame_below(c, LOC_J), inc8(c, j));
            }
        }

        uint8_t found = rd8(m, c->ss, frame_below(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found == 0) {
            wr8(m, c->ss, frame_below(c, LOC_CNT), inc8(c, rd8(m, c->ss, frame_below(c, LOC_CNT))));
            c->cx = rd16(m, c->ss, frame_below(c, LOC_NODE_OFF));
            c->bx = rd16(m, c->ss, frame_below(c, LOC_NODE_SEG));
            set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
            set_ah(c, 0);
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->cx);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->bx);
            wr8(m, c->ss, frame_below(c, LOC_REM), dec8(c, rd8(m, c->ss, frame_below(c, LOC_REM))));
        } else {
            uint8_t fa = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_A));
            cmp8(c, fa, 0);
            if (fa == 0) {
                c->di = frame_below(c, LOC_STR_21);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x20AD;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x2393))
                    return false;
                if (!call_00BA_1693(m, c, 0x2398))
                    return false;
            } else {
                wr8(m, c->ss, frame_below(c, LOC_REM), dec8(c, rd8(m, c->ss, frame_below(c, LOC_REM))));
            }
        }

        set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
        set_ah(c, 0);
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C93)));
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C91)));
        if (!call_03E0_005C(m, c, 0x23B5))
            return false;
        push16(m, c, c->ax);

        set_al(c, rd8(m, c->ss, frame_below(c, LOC_CNT)));
        set_ah(c, 0);
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C93)));
        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C91)));
        if (!call_03E0_0061(m, c, 0x23CE))
            return false;
        push16(m, c, c->ax);
        if (!call_03E0_0034(m, c, 0x23D4))
            return false;
    }

    uint8_t cnt = rd8(m, c->ss, frame_below(c, LOC_CNT));
    set_al(c, cnt);
    wr8(m, c->ds, 0x6C94, cnt);
    cmp8(c, cnt, 0);
    if (cnt == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        wr8(m, c->es, c->di, 0);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    wr8(m, c->es, c->di, 1);
    wr8(m, c->ds, 0x6C94, 0);
    wr8(m, c->ds, 0x6820, 0);

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_03E0_005C(m, c, 0x20E7))
        return false;
    wr8(m, c->ds, 0x6DB9, get_al(c));

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_03E0_0061(m, c, 0x20F7))
        return false;
    wr8(m, c->ds, 0x6DBA, get_al(c));

    uint8_t mode = and8(c, load_table_flags(m, c), 0x0F);
    set_al(c, mode);
    cmp8(c, mode, 0);
    if (mode == 0) {
        c->ax = rd16(m, c->ds, 0x5D92);
        c->dx = rd16(m, c->ds, 0x5D94);
        wr16(m, c->ds, 0x6C95, c->ax);
        wr16(m, c->ds, 0x6C97, c->dx);
        wr8(m, c->ds, 0x6C94, 1);
        return true;
    }

    cmp8(c, mode, 0x0F);
    if (mode == 0x0F) {
        if (!call_1e16_arg(m, c, 0, 0x2140))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
            wr8(m, c->es, c->di, 0);
            return true;
        }
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
        if (c->ax != 0) {
            c->di = les(m, c, c->ds, 0x5D92);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
            wr16(m, c->ds, 0x6C95, c->ax);
            wr16(m, c->ds, 0x6C97, c->dx);
            wr8(m, c->ds, 0x6C94, 1);
            return true;
        }
        return copy_list_from_6718(m, c, 0x0F, true, 0x21AE);
    }

    cmp8(c, mode, 8);
    if (mode >= 8) {
        cmp8(c, mode, 0x0E);
        if (mode <= 0x0E) {
            if (!call_1e16_arg(m, c, 1, 0x2238))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
                wr8(m, c->es, c->di, 0);
                return true;
            }
            return copy_list_from_6718(m, c, 7, false, 0x226E);
        }
    }

    return collect_multiple_targets(m, c);
}

static void ovl_005e_20c3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x22);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_collect_spell_target_pointers_by_row_mode, 0x20C3u, ovl_005e_20c3)
