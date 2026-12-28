/* OVL_005E_1E16, GAME.OVR unit 5Eh [1E16h,20ADh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0096, 002F)
DOS16_CALL_NEAR(3558)
DOS16_CALL_NEAR(1BF8)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_NEAR(37E4)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(00BA, 0B73)
DOS16_CALL_FAR(0AF8, 16A8)

/* Positive stack-frame argument offsets. */
enum {
    ARG_OUT_OFF = 0x06,
    ARG_FLAG_A = 0x0A,
    ARG_MODE_C = 0x0C,
    ARG_IDX_E = 0x0E
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_OK = 0x02,
    LOC_VALID = 0x03,
    LOC_NODE_OFF = 0x07,
    LOC_NODE_SEG = 0x05,
    LOC_J = 0x08,
    LOC_TRIES = 0x09,
    LOC_LIMIT = 0x0A
};

static uint16_t idx_e_shift4(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_E)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

static bool store_coords_to_out(machine *m, cpu *c, uint16_t r_5c, uint16_t r_61)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2)));
    push16(m, c, rd16(m, c->es, c->di));
    if (!call_03E0_005C(m, c, r_5c))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2)));
    push16(m, c, rd16(m, c->es, c->di));
    if (!call_03E0_0061(m, c, r_61))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 5), get_al(c));
    wr8(m, c->ss, frame_below(c, LOC_OK), 1);
    return true;
}

static bool try_find_target(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_VALID), 1);
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_E)));
    if (!call_0096_002F(m, c, 0x1F07))
        return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 1);
    if (!call_near_37E4(m, c, 0x1F12))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    c->di = les(m, c, c->ds, 0x5D92);
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);

    idx_e_shift4(m, c);
    uint8_t b3209 = rd8(m, c->ds, (uint16_t)(c->di + 0x3209));
    cmp8(c, b3209, 0);
    if (b3209 > 0) {
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_OFF)));
        if (!call_03E0_005C(m, c, 0x1F50))
            return false;
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_OFF)));
        if (!call_03E0_0061(m, c, 0x1F5C))
            return false;
        push16(m, c, c->ax);
        idx_e_shift4(m, c);
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3209)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0xFF);
        push_byte_arg(m, c, 1);
        push16(m, c, rd16(m, c->ds, 0x6718));
        push16(m, c, rd16(m, c->ds, 0x6716));
        if (!call_03DB_003E(m, c, 0x1F82))
            return false;

        set_al(c, rd8(m, c->ds, 0x671A));
        wr8(m, c->ss, frame_below(c, LOC_LIMIT), get_al(c));
        set_al(c, 1);
        uint8_t lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
        cmp8(c, get_al(c), lim);
        if (get_al(c) <= lim) {
            wr8(m, c->ss, frame_below(c, LOC_J), get_al(c));
            for (;;) {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                if (!call_00BA_23B7(m, c, 0x1FA4))
                    return false;
                set_dl(c, get_al(c));
                set_al(c, rd8(m, c->ss, frame_below(c, LOC_J)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->si = c->di;
                c->di = shl16(c, c->di, 1);
                c->di = add16(c, c->di, c->si);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6718)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = shl16(c, c->ax, 1);
                c->di = shl16(c, c->di, 1);
                c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x65B9));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
                cmp8(c, get_al(c), get_dl(c));
                if (get_al(c) != get_dl(c))
                    wr8(m, c->ss, frame_below(c, LOC_VALID), 0);

                uint8_t j = rd8(m, c->ss, frame_below(c, LOC_J));
                set_al(c, j);
                lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
                cmp8(c, j, lim);
                if (j == lim)
                    break;
                wr8(m, c->ss, frame_below(c, LOC_J), inc8(c, j));
            }
        }
    }

    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_OFF)));
    if (!call_00BA_0B73(m, c, 0x1FE3))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, frame_below(c, LOC_J), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, frame_below(c, LOC_J)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + 0x286B)));
            idx_e_shift4(m, c);
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3204)));
            cmp8(c, get_al(c), get_dl(c));
            if (get_al(c) == get_dl(c))
                wr8(m, c->ss, frame_below(c, LOC_VALID), 0);
            uint8_t j = rd8(m, c->ss, frame_below(c, LOC_J));
            cmp8(c, j, 4);
            if (j == 4)
                break;
            wr8(m, c->ss, frame_below(c, LOC_J), inc8(c, j));
        }
    }

    uint8_t valid = rd8(m, c->ss, frame_below(c, LOC_VALID));
    cmp8(c, valid, 0);
    if (valid != 0) {
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        wr16(m, c->es, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
        return store_coords_to_out(m, c, 0x2048, 0x205E);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_OK), 0);
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_C));
    cmp8(c, mode, 0);
    if (mode == 0) {
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_E)));
        if (!call_0096_002F(m, c, 0x1E37))
            return false;
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_A)));
        c->di = frame_below(c, LOC_OK);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_near_3558(m, c, 0x1E4D))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        c->ax = rd16(m, c->es, c->di);
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
        c->di = les(m, c, c->ds, 0x5D92);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);
    } else {
        idx_e_shift4(m, c);
        uint8_t b3208 = rd8(m, c->ds, (uint16_t)(c->di + 0x3208));
        cmp8(c, b3208, 0);
        if (b3208 == 0) {
            c->ax = rd16(m, c->ds, 0x5D92);
            c->dx = rd16(m, c->ds, 0x5D94);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
            wr16(m, c->es, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);

            bool proceed = true;
            uint8_t idx_e = rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_E));
            cmp8(c, idx_e, 3);
            if (idx_e == 3) {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
                push16(m, c, c->es);
                push16(m, c, c->di);
                if (!call_near_1BF8(m, c, 0x1EA5))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) == 0)
                    proceed = false;
            }
            if (proceed) {
                if (!store_coords_to_out(m, c, 0x1EB8, 0x1ECE))
                    return false;
            }
        } else {
            wr8(m, c->ss, frame_below(c, LOC_TRIES), 0x14);
            for (;;) {
                uint8_t tries = rd8(m, c->ss, frame_below(c, LOC_TRIES));
                cmp8(c, tries, 0);
                if (tries == 0)
                    break;
                uint8_t ok = rd8(m, c->ss, frame_below(c, LOC_OK));
                cmp8(c, ok, 0);
                if (ok != 0)
                    break;
                if (!try_find_target(m, c))
                    return false;
                wr8(m, c->ss, frame_below(c, LOC_TRIES), dec8(c, rd8(m, c->ss, frame_below(c, LOC_TRIES))));
            }
        }
    }

    uint8_t ok = rd8(m, c->ss, frame_below(c, LOC_OK));
    cmp8(c, ok, 0);
    if (ok != 0) {
        wr8(m, c->ss, frame_below(c, LOC_RESULT), 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 4)));
        wr8(m, c->ds, 0x6DB9, get_al(c));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 5)));
        wr8(m, c->ds, 0x6DBA, get_al(c));
    } else {
        wr8(m, c->ss, frame_below(c, LOC_RESULT), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 7;
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0);
        if (!call_0AF8_16A8(m, c, 0x20A4))
            return false;
    }

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_RESULT)));
    return true;
}

static void ovl_005e_1e16(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_resolve_aim_target_and_publish_coordinates, 0x1E16u, ovl_005e_1e16)
