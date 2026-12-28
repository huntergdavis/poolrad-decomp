/* OVL_0086_1B11, GAME.OVR unit 86h [1B11h,1F35h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(03E0, 003E)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00B0, 0034)

/* Stack frame offsets below bp. */
enum {
    LOC_SCAN      = 0x004,
    LOC_NODE      = 0x008,
    LOC_IDS       = 0x00D,
    LOC_COUNT     = 0x00E,
    LOC_CELL      = 0x00F,
    LOC_VAL_10    = 0x010,
    LOC_IDX       = 0x011,
    LOC_DIR       = 0x012,
    LOC_LIMIT_13  = 0x013,
    LOC_MSG_2A    = 0x02A,
    FRAME_SIZE    = 0x02A
};

/* Global addresses in DS. */
enum {
    DS_2736 = 0x2736,
    DS_273F = 0x273F,
    DS_2744 = 0x2744,
    DS_290D = 0x290D,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_65B9 = 0x65B9,
    DS_65BB = 0x65BB,
    DS_66DA = 0x66DA,
    DS_66DB = 0x66DB,
    DS_66DC = 0x66DC,
    DS_6715 = 0x6715,
    DS_6716 = 0x6716,
    DS_6820 = 0x6820,
    DS_6DB9 = 0x6DB9,
    DS_6DBA = 0x6DBA,
    DS_6DBB = 0x6DBB,
    DS_6DBD = 0x6DBD
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static uint16_t dir_coord(machine *m, cpu *c, uint16_t table, uint16_t base_ds)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, base_ds));
    cbw(c);
    return add16(c, c->ax, c->dx);
}

static bool append_node(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_6DBB);
    c->dx = rd16(m, c->ds, DS_6DBD);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2), c->dx);

    c->ax = rd16(m, c->ds, DS_6DBB);
    c->ax = or16(c, c->ax, rd16(m, c->ds, DS_6DBD));
    if (c->ax == 0) {
        c->ax = 0x13; push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x1B4B)) return false;
        wr16(m, c->ds, DS_6DBB, c->ax);
        wr16(m, c->ds, DS_6DBD, c->dx);
        c->ax = rd16(m, c->ds, DS_6DBB);
        c->dx = rd16(m, c->ds, DS_6DBD);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2), c->dx);
    } else {
        for (;;) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 4));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 6)));
            if (c->ax == 0)
                break;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
            c->ax = rd16(m, c->es, c->di);
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
            cmp16(c, c->dx, rd16(m, c->ds, DS_5D94));
            if (c->dx == rd16(m, c->ds, DS_5D94)) {
                cmp16(c, c->ax, rd16(m, c->ds, DS_5D92));
                if (c->ax == rd16(m, c->ds, DS_5D92))
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT),
                        inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT))));
            }
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 4));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 6));
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2), c->dx);
        }
        c->ax = 0x13; push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x1BA3)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        wr16(m, c->es, (uint16_t)(c->di + 4), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 6), c->dx);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 4));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 6));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2), c->dx);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x13; push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, 0x1BD0);
}

static void resolve_tile_1e(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_6DBB);
    c->dx = rd16(m, c->ds, DS_6DBD);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN + 2), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN + 2)));
        if (c->ax == 0)
            return;

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN + 2));
        bool same = false;
        cmp16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2)));
        if (c->dx == rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE + 2))) {
            cmp16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE)));
            if (c->ax == rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE)))
                same = true;
        }
        if (!same) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDS), 1);
            for (;;) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                c->di = add16(c, c->di, c->ax);
                uint8_t b0b = rd8(m, c->es, (uint16_t)(c->di + 0x0B));
                cmp8(c, b0b, 0);
                if (b0b != 0) {
                    c->cx = dir_coord(m, c, DS_2736, DS_6DB9);
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->di = c->ax;
                    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_290D)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->di = c->ax;
                    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_2736)));
                    cbw(c);
                    c->dx = c->ax;
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10)));
                    cbw(c);
                    c->ax = add16(c, c->ax, c->dx);
                    cmp16(c, c->ax, c->cx);
                    if (c->ax == c->cx) {
                        c->cx = dir_coord(m, c, DS_273F, DS_6DBA);
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = c->ax;
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_290D)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = c->ax;
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_273F)));
                        cbw(c);
                        c->dx = c->ax;
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11)));
                        cbw(c);
                        c->ax = add16(c, c->ax, c->dx);
                        cmp16(c, c->ax, c->cx);
                        if (c->ax == c->cx) {
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                            c->di = add16(c, c->di, c->ax);
                            uint8_t b7 = rd8(m, c->es, (uint16_t)(c->di + 7));
                            cmp8(c, b7, 0x1E);
                            if (b7 != 0x1E) {
                                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELL),
                                    rd8(m, c->es, (uint16_t)(c->di + 7)));
                            }
                        }
                    }
                }
                uint8_t j = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS));
                cmp8(c, j, 4);
                if (j == 4)
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDS), inc8(c, j));
            }
        }
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SCAN));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 4));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 6));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SCAN + 2), c->dx);
    }
}

static void resolve_tile_1f(machine *m, cpu *c)
{
    uint8_t lim = rd8(m, c->ds, DS_6715);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT_13), lim);
    cmp8(c, 1, lim);
    if (1 > lim)
        return;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDS), 1);
    for (;;) {
        c->cx = dir_coord(m, c, DS_2736, DS_6DB9);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = 7; mul16(c, c->dx);
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_66DA)));
        cbw(c);
        cmp16(c, c->ax, c->cx);
        if (c->ax == c->cx) {
            c->cx = dir_coord(m, c, DS_273F, DS_6DBA);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = 7; mul16(c, c->dx);
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_66DB)));
            cbw(c);
            cmp16(c, c->ax, c->cx);
            if (c->ax == c->cx) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->dx = 7; mul16(c, c->dx);
                c->di = c->ax;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELL),
                    rd8(m, c->ds, (uint16_t)(c->di + DS_66DC)));
            }
        }
        uint8_t j = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDS));
        lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT_13));
        cmp8(c, j, lim);
        if (j == lim)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDS), inc8(c, j));
    }
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_6820, 1);
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x1B25)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_10), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), 0);

    if (!append_node(m, c))
        return false;

    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    push_byte_arg(m, c, 0x28);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_10)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    set_cl(c, 4);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_10)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    if (!call_00B0_0052(m, c, 0x1BFC)) return false;

    c->ax = rd16(m, c->ds, DS_5D92);
    c->dx = rd16(m, c->ds, DS_5D94);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
    wr8(m, c->es, (uint16_t)(c->di + 0x12), get_al(c));
    set_al(c, rd8(m, c->ds, DS_6DB9));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
    wr8(m, c->es, (uint16_t)(c->di + 0x10), get_al(c));
    set_al(c, rd8(m, c->ds, DS_6DBA));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
    wr8(m, c->es, (uint16_t)(c->di + 0x11), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), rd8(m, c->ds, (uint16_t)(c->di + DS_290D)));

        push16(m, c, dir_coord(m, c, DS_2736, DS_6DB9));
        push16(m, c, dir_coord(m, c, DS_273F, DS_6DBA));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp + c->ax - LOC_IDS));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL));
        if (!call_03E0_003E(m, c, 0x1C82)) return false;

        uint8_t cell = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL));
        cmp8(c, cell, 0);
        uint8_t ok = 0;
        if (cell > 0) {
            set_al(c, cell);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            uint8_t b = rd8(m, c->ds, (uint16_t)(c->di + DS_2744));
            cmp8(c, b, 0xFF);
            if (b < 0xFF)
                ok = 1;
        }
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x0B), ok);

        cell = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL));
        cmp8(c, cell, 0x1E);
        if (cell == 0x1E)
            resolve_tile_1e(m, c);
        else if (cmp8(c, cell, 0x1F), cell == 0x1F)
            resolve_tile_1f(m, c);

        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL)));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 7), get_dl(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->di = add16(c, c->di, c->ax);
        if (cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x0B)), 0),
            rd8(m, c->es, (uint16_t)(c->di + 0x0B)) != 0) {
            c->cx = dir_coord(m, c, DS_2736, DS_6DB9);
            c->ax = dir_coord(m, c, DS_273F, DS_6DBA);
            c->dx = 0x32; mul16(c, c->dx);
            c->di = les(m, c, c->ds, DS_6716);
            c->di = add16(c, c->di, c->ax);
            c->di = add16(c, c->di, c->cx);
            wr8(m, c->es, (uint16_t)(c->di + 7), 0x1E);
        }

        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, i, 4);
        if (i == 4)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, i));
    }

    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_2A));
    push_ptr(m, c, c->cs, 0x1AF9);
    if (!call_0AF8_0B0B(m, c, 0x1ECE)) return false;
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x1ED9)) return false;

    push_byte_arg(m, c, rd8(m, c->ds, DS_6DB9));
    push_byte_arg(m, c, rd8(m, c->ds, DS_6DBA));
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 8);
    if (!call_03E0_0052(m, c, 0x1EEC)) return false;
    if (!call_0709_0DBE(m, c, 0x1EF1)) return false;
    if (!call_00BA_17E3(m, c, 0x1EF6)) return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        uint8_t id = rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_IDS));
        cmp8(c, id, 0);
        if (id > 0) {
            set_al(c, id);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_65BB)));
            push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_65B9)));
            if (!call_00B0_0034(m, c, 0x1F2B)) return false;
        }
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, i, 4);
        if (i == 4)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, i));
    }
    return true;
}

static void ovl_0086_1b11(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_append_cloud_node_and_process_four_grid_entries, 0x1B11u, ovl_0086_1b11)
