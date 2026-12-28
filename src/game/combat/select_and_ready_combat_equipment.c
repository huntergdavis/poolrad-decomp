/* OVL_0031_13CA, GAME.OVR unit 31h [13CAh,1922h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(128D)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(0085, 0043)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(0068, 003E)
DOS16_CALL_FAR(00BA, 09E3)

/* Stack frame offsets. */
enum {
    ARG_REC        = 0x006,
    LOC_BEST_B     = 0x004,
    LOC_BEST_A     = 0x008,
    LOC_BEST_C     = 0x00C,
    LOC_CUR        = 0x010,
    LOC_ALT_PTR    = 0x014,
    LOC_SCORE_B    = 0x015,
    LOC_SCORE_A    = 0x016,
    LOC_SCORE_C    = 0x017,
    LOC_SCORE_CUR  = 0x018,
    LOC_TYPE_IDX   = 0x019,
    LOC_FLAGS_B    = 0x01A,
    LOC_DO_SWAP    = 0x01C,
    LOC_CHANGED    = 0x01D,
    LOC_HAS_BOTH   = 0x01E,
    LOC_HAS_ALT    = 0x01F,
    FRAME_SIZE     = 0x020
};

/* Global table base addresses in DS. */
enum {
    DS_5582 = 0x5582,
    DS_558E = 0x558E,
    DS_558F = 0x558F,
};

static void push_fp(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

static bool ptr_is_null(machine *m, cpu *c, uint16_t off)
{
    c->ax = rd16(m, c->ss, off);
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(off + 2)));
    return c->ax == 0;
}

static uint16_t type_table_off(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

static void subtract_slot_cost(machine *m, cpu *c, uint16_t rec_field)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + rec_field));
    uint16_t tbl = type_table_off(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    set_al(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_HANDS_REQUIRED)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x100)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->es, (uint16_t)(c->di + 0x100), get_al(c));
}

static void store_if_better(machine *m, cpu *c, uint16_t best_disp, uint16_t score_disp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_CUR)));
    uint8_t prev = rd8(m, c->ss, (uint16_t)(c->bp - score_disp));
    cmp8(c, get_al(c), prev);
    if (get_al(c) > prev) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2));
        wr16(m, c->ss, (uint16_t)(c->bp - best_disp), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - best_disp + 2), c->dx);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_CUR)));
        wr8(m, c->ss, (uint16_t)(c->bp - score_disp), get_al(c));
    }
}

static bool scan_candidates(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_B), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_B + 2), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_A), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_A + 2), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C + 2), c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_B), 1);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xA3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xA5)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_A), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    int8_t bonus = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0xA7));
    cmp8(c, (uint8_t)bonus, 0);
    if (bonus > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xA7)));
        cbw(c);
        c->ax = shl16(c, c->ax, 1);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_A)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_A), get_al(c));
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_C), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2), c->dx);

    while (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_CUR))) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CUR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX), get_al(c));

        uint16_t tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
        uint8_t kind = rd8(m, c->ds, (uint16_t)(tbl + DS_5582));
        cmp8(c, kind, 0);
        if (kind == 0) {
            tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
            set_al(c, rd8(m, c->ds, (uint16_t)(tbl + DS_558F)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            set_al(c, and8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0xB0))));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
                push_fp(m, c, (uint16_t)(c->bp - LOC_CUR));
                if (!call_near_128D(m, c, 0x1516))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_CUR), get_al(c));

                tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
                set_al(c, and8(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_TYPE_FLAGS)), 0x08));
                set_al(c, or8(c, get_al(c), get_al(c)));
                bool is_b = get_al(c) != 0;
                if (!is_b) {
                    tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
                    set_al(c, and8(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_TYPE_FLAGS)), 0x10));
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    is_b = get_al(c) != 0;
                }
                if (is_b)
                    store_if_better(m, c, LOC_BEST_B, LOC_SCORE_B);

                tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
                set_al(c, and8(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_TYPE_FLAGS)), 0x08));
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) == 0)
                    store_if_better(m, c, LOC_BEST_A, LOC_SCORE_A);
            }
        }

        tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
        kind = rd8(m, c->ds, (uint16_t)(tbl + DS_5582));
        cmp8(c, kind, 1);
        if (kind == 1) {
            tbl = type_table_off(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TYPE_IDX)));
            set_al(c, rd8(m, c->ds, (uint16_t)(tbl + DS_558F)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            set_al(c, and8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0xB0))));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) > 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CUR));
                int8_t v = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x32));
                cmp8(c, (uint8_t)v, 0);
                if (v >= 0) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CUR));
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
                    cbw(c);
                    c->ax = inc16(c, c->ax);
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_CUR), get_al(c));
                } else {
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_CUR), 0);
                }
                store_if_better(m, c, LOC_BEST_C, LOC_SCORE_C);
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_CUR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2), c->dx);
    }
    return true;
}

static bool pick_weapon(machine *m, cpu *c)
{
    bool has_both = false;
    if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_BEST_B))) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_BEST_B));
        uint16_t tbl = type_table_off(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
        uint8_t v = rd8(m, c->ds, (uint16_t)(tbl + DS_558E));
        cmp8(c, v, 1);
        if (v > 1) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_BEST_B));
            tbl = type_table_off(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            set_al(c, and8(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_TYPE_FLAGS)), 0x14));
            cmp8(c, get_al(c), 0x14);
            if (get_al(c) == 0x14)
                has_both = true;
        }
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_BOTH), has_both ? 1 : 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_ALT), 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR + 2), c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B), 0);

    if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_BEST_B))) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_BEST_B));
        uint16_t tbl = type_table_off(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
        set_al(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_TYPE_FLAGS)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B), get_al(c));

        set_al(c, and8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)), 0x10));
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_B));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_B + 2));
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR + 2), c->dx);
        }

        set_al(c, and8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)), 0x08));
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            set_al(c, and8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)), 0x01));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xF8));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xFA));
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR + 2), c->dx);
            }
            set_al(c, and8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)), 0x80));
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xFC));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xFE));
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_ALT_PTR + 2), c->dx);
            }
        }
    }

    if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_ALT_PTR)) ||
        (cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)), 0x0A),
         rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAGS_B)) == 0x0A)) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_ALT), 1);
    }

    bool use_b = false;
    if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_BEST_B))) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_A)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shr16(c, c->ax, 1);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCORE_B)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cmp16(c, c->ax, c->dx);
        if ((int16_t)c->ax > (int16_t)c->dx) {
            uint8_t has_alt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_ALT));
            cmp8(c, has_alt, 0);
            if (has_alt != 0) {
                uint8_t both = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_BOTH));
                cmp8(c, both, 0);
                if (both != 0) {
                    use_b = true;
                } else {
                    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
                    push_byte_arg(m, c, 1);
                    if (!call_00BA_2433(m, c, 0x170E))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    use_b = (get_al(c) == 0);
                }
            }
        }
    }

    uint16_t src = use_b ? LOC_BEST_B : LOC_BEST_A;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - src));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - src + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2), c->dx);
    return true;
}

static bool apply_equipment(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHANGED), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP), 1);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    if (c->ax != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCE));
        bool same = false;
        cmp16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2)));
        if (c->dx == rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR + 2))) {
            cmp16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR)));
            if (c->ax == rd16(m, c->ss, (uint16_t)(c->bp - LOC_CUR)))
                same = true;
        }
        if (!same) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
            uint8_t lock = rd8(m, c->es, (uint16_t)(c->di + 0x36));
            cmp8(c, lock, 0);
            if (lock != 0)
                same = true;
        }
        if (same)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP), 0);
    }

    uint8_t do_swap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP));
    cmp8(c, do_swap, 0);
    if (do_swap != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        if (c->ax != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCC)));
            if (!call_0085_0043(m, c, 0x1797))
                return false;
        }
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_0BB8(m, c, 0x17A2))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
        if (c->ax != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xD0));
            uint8_t lock = rd8(m, c->es, (uint16_t)(c->di + 0x36));
            cmp8(c, lock, 0);
            if (lock == 0)
                subtract_slot_cost(m, c, 0xD0);
        }

        if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_CUR))) {
            push_fp(m, c, (uint16_t)(c->bp - LOC_CUR));
            if (!call_0085_0043(m, c, 0x1803))
                return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHANGED), 1);
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_0BB8(m, c, 0x1812))
        return false;
    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_0068_003E(m, c, 0x181D))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
    if (c->ax != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xD2));
        bool same = false;
        cmp16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C + 2)));
        if (c->dx == rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C + 2))) {
            cmp16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C)));
            if (c->ax == rd16(m, c->ss, (uint16_t)(c->bp - LOC_BEST_C)))
                same = true;
        }
        if (!same) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xD0));
            uint8_t lock = rd8(m, c->es, (uint16_t)(c->di + 0x36));
            cmp8(c, lock, 0);
            if (lock != 0)
                same = true;
        }
        if (same)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP), 0);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t cost = rd8(m, c->es, (uint16_t)(c->di + 0x100));
    cmp8(c, cost, 2);
    if (cost > 2) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
        bool unequip_cur = (c->ax == 0);
        if (!unequip_cur) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xD0));
            uint8_t lock = rd8(m, c->es, (uint16_t)(c->di + 0x36));
            cmp8(c, lock, 0);
            unequip_cur = (lock != 0);
        }
        if (unequip_cur) {
            push_fp(m, c, (uint16_t)(c->bp - LOC_CUR));
            if (!call_0085_0043(m, c, 0x188E))
                return false;
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xD0)));
            if (!call_0085_0043(m, c, 0x18A6))
                return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHANGED), 1);
    } else if (cost < 2) {
        do_swap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DO_SWAP));
        cmp8(c, do_swap, 0);
        if (do_swap != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
            if (c->ax != 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xD0)));
                if (!call_0085_0043(m, c, 0x18DE))
                    return false;
            }
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            if (!call_00BA_0BB8(m, c, 0x18E9))
                return false;
            if (!ptr_is_null(m, c, (uint16_t)(c->bp - LOC_BEST_C))) {
                push_fp(m, c, (uint16_t)(c->bp - LOC_BEST_C));
                if (!call_0085_0043(m, c, 0x18FC))
                    return false;
            }
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHANGED), 1);
        }
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_0BB8(m, c, 0x190B))
        return false;

    uint8_t chg = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHANGED));
    cmp8(c, chg, 0);
    if (chg != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        return call_00BA_09E3(m, c, 0x191C);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    if (c->ax != 0)
        subtract_slot_cost(m, c, 0xCC);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xD0));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xD2)));
    if (c->ax != 0)
        subtract_slot_cost(m, c, 0xD0);

    if (!scan_candidates(m, c))
        return false;
    if (!pick_weapon(m, c))
        return false;
    return apply_equipment(m, c);
}

static void ovl_0031_13ca(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_select_and_ready_combat_equipment, 0x13CAu, ovl_0031_13ca)
