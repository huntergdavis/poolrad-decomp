/* OVL_005E_1406, GAME.OVR unit 5Eh [1406h,17F6h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 0B73)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_NEAR(02F9)
DOS16_CALL_FAR(00B0, 005C)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_NEAR(2574)
DOS16_CALL_NEAR(263D)
DOS16_CALL_NEAR(1B1E)
DOS16_CALL_FAR(00B0, 003E)
DOS16_CALL_NEAR(0191)
DOS16_CALL_FAR(00BA, 2637)

/* Stack frame offsets. */
enum {
    ARG_OUT_FLAG  = 0x006,
    ARG_FLAG_0A   = 0x00A,
    ARG_TGT       = 0x00C,
    ARG_SRC       = 0x010,
    LOC_TBL_COPY  = 0x010,
    LOC_HIT       = 0x011,
    LOC_STOP      = 0x012,
    LOC_FLAG_13   = 0x013,
    LOC_PARAM_14  = 0x014,
    LOC_SLOT      = 0x015,
    LOC_START_16  = 0x016,
    LOC_MODE_17   = 0x017,
    LOC_IDX_18    = 0x018,
    FRAME_SIZE    = 0x018
};

/* Global addresses in DS. */
enum {
    DS_2622 = 0x2622,
    DS_2626 = 0x2626,
    DS_5582 = 0x5582,
    DS_6822 = 0x6822,
    DS_6823 = 0x6823,
    DS_6824 = 0x6824,
    DS_6E2C = 0x6E2C,
    DS_6E2D = 0x6E2D,
    DS_6E2E = 0x6E2E
};

static void push_fp(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool handle_special_target(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, DS_2622));
    if (!call_08AE_00DC(m, c, 0x1462))
        return false;

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 4)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
        c->di = add16(c, c->di, c->ax);
        uint8_t cnt = rd8(m, c->es, (uint16_t)(c->di + 0x112));
        cmp8(c, cnt, 0);
        if (cnt != 0)
            break;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint16_t off = (uint16_t)(c->di + 4);
        wr8(m, c->es, off, dec8(c, rd8(m, c->es, off)));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    uint16_t g = (uint16_t)(c->di + DS_6E2C);
    wr8(m, c->ds, g, inc8(c, rd8(m, c->ds, g)));

    push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    push_byte_arg(m, c, 3);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 5);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    if (!call_near_02F9(m, c, 0x14C6))
        return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
    if (!call_00B0_005C(m, c, 0x14D1))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + 0x112), 0);
        uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT));
        cmp8(c, s, 2);
        if (s == 2)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), inc8(c, s));
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HIT), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 1);
    return true;
}

static bool maybe_copy_weapon(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    if (c->ax == 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
    uint8_t b6c = rd8(m, c->es, (uint16_t)(c->di + 0x6C));
    cmp8(c, b6c, 0x80);
    if (b6c <= 0x80) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x6C)), 7));
        cmp8(c, get_al(c), 1);
        if (get_al(c) <= 1)
            return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, DS_5582);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TBL_COPY));
    c->ax = 0x10;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, 0x154C))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0E)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    wr8(m, c->es, (uint16_t)(c->di + 0x115), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    wr8(m, c->es, (uint16_t)(c->di + 0x117), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0C)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x05)));
    cbw(c);
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x119)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    wr8(m, c->es, (uint16_t)(c->di + 0x119), get_al(c));
    return true;
}

static bool choose_param_14(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX_18), 0);
    push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_near_2574(m, c, 0x15B0))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x112)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = dec16(c, c->ax);
        c->ax = dec16(c, c->ax);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_PARAM_14), get_al(c));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t b0f = rd8(m, c->es, (uint16_t)(c->di + 0x0F));
        cmp8(c, b0f, 1);
        if (b0f > 1) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
            push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
            if (!call_near_263D(m, c, 0x15E4))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            uint8_t b9 = rd8(m, c->es, (uint16_t)(c->di + 9));
            cmp8(c, get_al(c), b9);
            if (get_al(c) == b9) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
                c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
                uint8_t b12 = rd8(m, c->es, (uint16_t)(c->di + 0x12));
                cmp8(c, b12, 4);
                if (b12 > 4)
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_13), 1);
            }
        }
        uint8_t f13 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_13));
        cmp8(c, f13, 0);
        if (f13 != 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX_18), 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX_18)));
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
        c->di = add16(c, c->di, c->ax);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x111)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_PARAM_14), get_al(c));
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_PARAM_14));
    if (!call_near_1B1E(m, c, 0x1635))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_MODE_17), 0);
    uint8_t f13 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_13));
    cmp8(c, f13, 0);
    if (f13 != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_MODE_17), 1);

    push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_near_2574(m, c, 0x1653))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_MODE_17), 2);
    return true;
}

static bool run_attack_loop(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 4)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_START_16), get_al(c));

    cmp8(c, get_al(c), 1);
    if (get_al(c) < 1)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), get_al(c));
    for (;;) {
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
            c->di = add16(c, c->di, c->ax);
            uint8_t cnt = rd8(m, c->es, (uint16_t)(c->di + 0x112));
            cmp8(c, cnt, 0);
            if (cnt == 0)
                break;

            uint8_t stop = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP));
            cmp8(c, stop, 0);
            if (stop != 0)
                break;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
            c->di = add16(c, c->di, c->ax);
            wr8(m, c->es, (uint16_t)(c->di + 0x112),
                dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x112))));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            uint16_t g = (uint16_t)(c->di + DS_6E2C);
            wr8(m, c->ds, g, inc8(c, rd8(m, c->ds, g)));

            push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
            push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PARAM_14)));
            if (!call_00B0_003E(m, c, 0x16D8))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            bool hit = (get_al(c) != 0);
            if (!hit) {
                push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
                if (!call_00BA_0B73(m, c, 0x16E7))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                hit = (get_al(c) != 0);
            }
            if (!hit)
                continue;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            g = (uint16_t)(c->di + DS_6822);
            wr8(m, c->ds, g, inc8(c, rd8(m, c->ds, g)));

            push16(m, c, rd16(m, c->ds, DS_2622));
            if (!call_08AE_00DC(m, c, 0x16FF))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_HIT), 1);

            push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
            push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
            if (!call_near_0191(m, c, 0x1717))
                return false;

            push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
            push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_MODE_17)));
            push_byte_arg(m, c, rd8(m, c->ds, PR_PENDING_DAMAGE));
            push_byte_arg(m, c, rd8(m, c->ds, PR_PENDING_DAMAGE));
            push_byte_arg(m, c, 1);
            if (!call_near_02F9(m, c, 0x1736))
                return false;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
            uint8_t alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, alive, 0);
            if (alive != 0) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
                if (!call_00B0_002F(m, c, 0x1753))
                    return false;
            }
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_TGT));
            alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, alive, 0);
            if (alive == 0)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 1);
        }

        uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT));
        cmp8(c, s, 1);
        if (s == 1)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), dec8(c, s));
    }
    return true;
}

static bool post_attack(machine *m, cpu *c)
{
    uint8_t hit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIT));
    cmp8(c, hit, 0);
    if (hit == 0) {
        push16(m, c, rd16(m, c->ds, DS_2626));
        if (!call_08AE_00DC(m, c, 0x177D))
            return false;
        push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
        push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_MODE_17)));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        if (!call_near_02F9(m, c, 0x179A))
            return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
        c->di = add16(c, c->di, c->ax);
        uint8_t cnt = rd8(m, c->es, (uint16_t)(c->di + 0x112));
        cmp8(c, cnt, 0);
        if (cnt > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
            wr8(m, c->es, c->di, 0);
        }
        uint8_t s = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT));
        cmp8(c, s, 2);
        if (s == 2)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), inc8(c, s));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 5), 0);
    return true;
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0A)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_13), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 0);
    wr8(m, c->ds, DS_6823, 0);
    wr8(m, c->ds, DS_6824, 0);
    wr8(m, c->ds, DS_6E2D, 0);
    wr8(m, c->ds, DS_6E2E, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HIT), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 0);
    wr8(m, c->ds, PR_PENDING_DAMAGE, 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 8), 1);

    push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
    if (!call_00BA_0B73(m, c, 0x1452))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        if (!handle_special_target(m, c))
            return false;
    } else {
        if (!maybe_copy_weapon(m, c))
            return false;
        push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
        if (!call_00BA_0BB8(m, c, 0x158E))
            return false;
        push_byte_arg(m, c, 0x0B);
        push_fp(m, c, (uint16_t)(c->bp + ARG_TGT));
        if (!call_00B0_002F(m, c, 0x159C))
            return false;
        if (!choose_param_14(m, c))
            return false;
        if (!run_attack_loop(m, c))
            return false;
        if (!post_attack(m, c))
            return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    uint8_t out = rd8(m, c->es, c->di);
    cmp8(c, out, 0);
    if (out != 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_SRC));
        if (!call_00BA_2637(m, c, 0x17EA))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
        wr8(m, c->es, c->di, get_al(c));
    }
    return true;
}

static void ovl_005e_1406(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0E);
}

DOS16_HANDLER(pr_resolve_attack_hits_and_report_outcome, 0x1406u, ovl_005e_1406)
