/* OVL_005E_08B2, GAME.OVR unit 5Eh [08B2h,0C4Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(00BA, 0B73)
DOS16_CALL_NEAR(1085)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03DB, 0034)
DOS16_CALL_NEAR(1884)
DOS16_CALL_FAR(00BA, 09E3)

/* Frame offsets relative to BP. */
enum {
    ARG_BYTE  = 0x06,
    ARG_PTR   = 0x08,
    LOC_BUF   = 0x0C,   /* bp - 0x0C */
    LOC_ARR   = 0x0D,   /* bp - 0x0D, indexed 1..N */
    LOC_STR   = 0x10,   /* bp - 0x10 */
    LOC_MATCH = 0x11,   /* bp - 0x11 */
    LOC_DONE  = 0x12,   /* bp - 0x12 */
    LOC_KEY   = 0x13,   /* bp - 0x13 */
    LOC_CNT1  = 0x15,   /* bp - 0x15 */
    LOC_CNT2  = 0x16,   /* bp - 0x16 */
    LOC_J     = 0x17,   /* bp - 0x17 */
    LOC_I     = 0x18,   /* bp - 0x18 */
    LOC_K     = 0x19,   /* bp - 0x19 */
    LOC_PICK  = 0x1A,   /* bp - 0x1A */
    LOC_STEP  = 0x1B,   /* bp - 0x1B */
    LOC_CUR   = 0x1F,   /* bp - 0x1F (off), bp - 0x1D (seg) */
    LOC_SAVE  = 0x23,   /* bp - 0x23 (lo), bp - 0x21 (hi) */
    LOC_LIM1  = 0x24,   /* bp - 0x24 */
    LOC_LIM2  = 0x25    /* bp - 0x25 */
};

static uint16_t bp_pos(cpu *c, uint16_t off) { return (uint16_t)(c->bp + off); }
/* Push a far pointer from the stack frame: segment word first, then offset. */
static void push_bp_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* MOV AL, value; PUSH AX (preserving AH). */
/* Zero-extend byte into AX and copy to DI. */
static void load_di_u8(cpu *c, uint8_t val)
{
    set_al(c, val);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
}

/* LES DI, [bp - LOC_CUR]; LES DI, ES:[DI + 0x108]. */
static void load_cur_sub(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

/* Add or subtract DS:[idx+0x2736/0x273F] into DS:[key*4+0x5F27/0x5F28]. */
static void adjust_pair(machine *m, cpu *c, bool sub)
{
    static const uint16_t src_base[2] = { 0x2736, 0x273F };
    static const uint16_t dst_base[2] = { PR_COMBAT_SLOT_X, PR_COMBAT_SLOT_Y };

    for (int k = 0; k < 2; k++) {
        load_di_u8(c, rd8(m, c->ss, bp_pos(c, ARG_BYTE)));
        set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + src_base[k])));
        load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_KEY)));
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        uint16_t addr = (uint16_t)(c->di + dst_base[k]);
        uint8_t cur = rd8(m, c->ds, addr);
        uint8_t res = sub ? sub8(c, cur, get_dl(c)) : add8(c, cur, get_dl(c));
        wr8(m, c->ds, addr, res);
    }
}

/* Call 00BA_2199 with LOC_CUR, tag byte, and SS:[bp-LOC_STR]. */
static bool call_2199(machine *m, cpu *c, uint8_t tag, uint16_t ret_ip)
{
    push_bp_ptr(m, c, frame_below(c, LOC_CUR));
    push_byte_arg(m, c, tag);
    c->di = frame_below(c, LOC_STR);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_00BA_2199(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    /* Clear 12-byte buffer at [bp-0x0C], then query key and initial count. */
    c->di = frame_below(c, LOC_BUF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x000C;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x08C9))
        return false;

    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
    if (!call_03E0_006B(m, c, 0x08D4))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_KEY), get_al(c));

    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
    push_byte_arg(m, c, 1);
    if (!call_00BA_2433(m, c, 0x08E5))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_CNT1), get_al(c));

    cmp8(c, rd8(m, c->ss, frame_below(c, LOC_CNT1)), 0);
    if (rd8(m, c->ss, frame_below(c, LOC_CNT1)) == 0)
        return true;

    /* Copy DS:[0x6DE4+i] into [bp-0x0D+i] for i = 1..LOC_CNT1. */
    uint8_t lim1 = rd8(m, c->ss, frame_below(c, LOC_CNT1));
    wr8(m, c->ss, frame_below(c, LOC_LIM1), lim1);
    set_al(c, 1);
    cmp8(c, 1, lim1);
    if (1 <= lim1) {
        wr8(m, c->ss, frame_below(c, LOC_I), 1);
        for (;;) {
            load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
            set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4)));
            load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
            wr8(m, c->ss, (uint16_t)(frame_below(c, LOC_ARR) + c->di), get_dl(c));
            uint8_t i = rd8(m, c->ss, frame_below(c, LOC_I));
            set_al(c, i);
            cmp8(c, i, rd8(m, c->ss, frame_below(c, LOC_LIM1)));
            if (i == rd8(m, c->ss, frame_below(c, LOC_LIM1)))
                break;
            wr8(m, c->ss, frame_below(c, LOC_I), inc8(c, i));
        }
    }

    /* Temporarily offset DS pair, call 00BA_2433, then restore. */
    adjust_pair(m, c, false);
    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
    push_byte_arg(m, c, 1);
    if (!call_00BA_2433(m, c, 0x0965))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_CNT2), get_al(c));
    adjust_pair(m, c, true);

    /* Zero out entries in [bp-0x0D+i] that appear in DS:[0x6DE4+1..LOC_CNT2]. */
    lim1 = rd8(m, c->ss, frame_below(c, LOC_CNT1));
    wr8(m, c->ss, frame_below(c, LOC_LIM1), lim1);
    set_al(c, 1);
    cmp8(c, 1, lim1);
    if (1 <= lim1) {
        wr8(m, c->ss, frame_below(c, LOC_I), 1);
        for (;;) {
            wr8(m, c->ss, frame_below(c, LOC_MATCH), 0);
            uint8_t lim2 = rd8(m, c->ss, frame_below(c, LOC_CNT2));
            wr8(m, c->ss, frame_below(c, LOC_LIM2), lim2);
            set_al(c, 1);
            cmp8(c, 1, lim2);
            if (1 <= lim2) {
                wr8(m, c->ss, frame_below(c, LOC_J), 1);
                for (;;) {
                    load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
                    set_dl(c, rd8(m, c->ss, (uint16_t)(frame_below(c, LOC_ARR) + c->di)));
                    load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_J)));
                    uint8_t v = rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4));
                    set_al(c, v);
                    cmp8(c, v, get_dl(c));
                    if (v == get_dl(c))
                        wr8(m, c->ss, frame_below(c, LOC_MATCH), 1);
                    uint8_t j = rd8(m, c->ss, frame_below(c, LOC_J));
                    set_al(c, j);
                    cmp8(c, j, rd8(m, c->ss, frame_below(c, LOC_LIM2)));
                    if (j == rd8(m, c->ss, frame_below(c, LOC_LIM2)))
                        break;
                    wr8(m, c->ss, frame_below(c, LOC_J), inc8(c, j));
                }
            }
            cmp8(c, rd8(m, c->ss, frame_below(c, LOC_MATCH)), 0);
            if (rd8(m, c->ss, frame_below(c, LOC_MATCH)) != 0) {
                load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
                wr8(m, c->ss, (uint16_t)(frame_below(c, LOC_ARR) + c->di), 0);
            }
            uint8_t i = rd8(m, c->ss, frame_below(c, LOC_I));
            set_al(c, i);
            cmp8(c, i, rd8(m, c->ss, frame_below(c, LOC_LIM1)));
            if (i == rd8(m, c->ss, frame_below(c, LOC_LIM1)))
                break;
            wr8(m, c->ss, frame_below(c, LOC_I), inc8(c, i));
        }
    }

    /* Main loop over remaining non-zero entries in [bp-0x0D+i]. */
    lim1 = rd8(m, c->ss, frame_below(c, LOC_CNT1));
    wr8(m, c->ss, frame_below(c, LOC_LIM1), lim1);
    set_al(c, 1);
    cmp8(c, 1, lim1);
    if (1 > lim1)
        return true;

    wr8(m, c->ss, frame_below(c, LOC_I), 1);
    for (;;) {
        load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
        uint8_t entry = rd8(m, c->ss, (uint16_t)(frame_below(c, LOC_ARR) + c->di));
        cmp8(c, entry, 0);
        if (entry > 0) {
            c->di = les(m, c, c->ss, bp_pos(c, ARG_PTR));
            uint8_t arg_flag = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, arg_flag, 0);
            if (arg_flag != 0) {
                wr8(m, c->ss, frame_below(c, LOC_DONE), 0);
                load_di_u8(c, rd8(m, c->ss, frame_below(c, LOC_I)));
                load_di_u8(c, rd8(m, c->ss, (uint16_t)(frame_below(c, LOC_ARR) + c->di)));
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
                c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
                wr16(m, c->ss, frame_below(c, LOC_CUR), c->ax);
                wr16(m, c->ss, (uint16_t)(frame_below(c, LOC_CUR) + 2), c->dx);

                push_bp_ptr(m, c, frame_below(c, LOC_CUR));
                if (!call_00BA_0B73(m, c, 0x0A6D))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) == 0) {
                    push_bp_ptr(m, c, frame_below(c, LOC_CUR));
                    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
                    if (!call_near_1085(m, c, 0x0A84))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) != 0) {
                        if (!call_2199(m, c, 0x4B, 0x0A9E))
                            return false;
                        set_al(c, or8(c, get_al(c), get_al(c)));
                        if (get_al(c) == 0) {
                            if (!call_2199(m, c, 0x4A, 0x0AB8))
                                return false;
                            set_al(c, or8(c, get_al(c), get_al(c)));
                            if (get_al(c) == 0) {
                                /* Step from (sub[9]+6) to (sub[9]+10). */
                                load_cur_sub(m, c);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 9)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, 0x000A);
                                wr8(m, c->ss, frame_below(c, LOC_LIM2), get_al(c));

                                load_cur_sub(m, c);
                                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 9)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->ax = add16(c, c->ax, 0x0006);
                                cmp8(c, get_al(c), rd8(m, c->ss, frame_below(c, LOC_LIM2)));
                                if (get_al(c) <= rd8(m, c->ss, frame_below(c, LOC_LIM2))) {
                                    wr8(m, c->ss, frame_below(c, LOC_STEP), get_al(c));
                                    for (;;) {
                                        cmp8(c, rd8(m, c->ss, frame_below(c, LOC_DONE)), 0);
                                        if (rd8(m, c->ss, frame_below(c, LOC_DONE)) == 0) {
                                            bool proceed = true;
                                            load_cur_sub(m, c);
                                            int8_t s3 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
                                            cmp8(c, (uint8_t)s3, 0);
                                            if (s3 <= 0) {
                                                load_cur_sub(m, c);
                                                uint8_t b15 = rd8(m, c->es, (uint16_t)(c->di + 0x0F));
                                                cmp8(c, b15, 0);
                                                if (b15 != 0) {
                                                    push_bp_ptr(m, c, frame_below(c, LOC_CUR));
                                                    if (!call_03E0_005C(m, c, 0x0B26))
                                                        return false;
                                                    push16(m, c, c->ax);
                                                    push_bp_ptr(m, c, frame_below(c, LOC_CUR));
                                                    if (!call_03E0_0061(m, c, 0x0B32))
                                                        return false;
                                                    push16(m, c, c->ax);
                                                    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
                                                    if (!call_03E0_005C(m, c, 0x0B3E))
                                                        return false;
                                                    push16(m, c, c->ax);
                                                    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
                                                    if (!call_03E0_0061(m, c, 0x0B4A))
                                                        return false;
                                                    push16(m, c, c->ax);
                                                    set_al(c, rd8(m, c->ss, frame_below(c, LOC_STEP)));
                                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                                    cwd(c);
                                                    c->cx = 8;
                                                    idiv16(c, c->cx);
                                                    uint16_t tmp = c->dx;
                                                    c->dx = c->ax;
                                                    c->ax = tmp;
                                                    push16(m, c, c->ax);
                                                    if (!call_03DB_0034(m, c, 0x0B5D))
                                                        return false;
                                                    set_al(c, or8(c, get_al(c), get_al(c)));
                                                    if (get_al(c) == 0)
                                                        proceed = false;
                                                }
                                            }
                                            if (proceed) {
                                                /* Choose pick slot 1 or 2 from cur[0xA1] and cur[0x112+k]. */
                                                wr8(m, c->ss, frame_below(c, LOC_PICK), 1);
                                                c->di = les(m, c, c->ss, frame_below(c, LOC_CUR));
                                                uint8_t a1 = rd8(m, c->es, (uint16_t)(c->di + 0xA1));
                                                cmp8(c, a1, 0);
                                                if (a1 == 0)
                                                    wr8(m, c->ss, frame_below(c, LOC_PICK), 2);
                                                wr8(m, c->ss, frame_below(c, LOC_K), 1);
                                                for (;;) {
                                                    set_al(c, rd8(m, c->ss, frame_below(c, LOC_K)));
                                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                                    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR));
                                                    c->di = add16(c, c->di, c->ax);
                                                    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x112));
                                                    cmp8(c, v, 0);
                                                    if (v > 0)
                                                        wr8(m, c->ss, frame_below(c, LOC_PICK), rd8(m, c->ss, frame_below(c, LOC_K)));
                                                    uint8_t k = rd8(m, c->ss, frame_below(c, LOC_K));
                                                    cmp8(c, k, 2);
                                                    if (k == 2)
                                                        break;
                                                    wr8(m, c->ss, frame_below(c, LOC_K), inc8(c, k));
                                                }
                                                set_al(c, rd8(m, c->ss, frame_below(c, LOC_PICK)));
                                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                                c->di = les(m, c, c->ss, frame_below(c, LOC_CUR));
                                                c->di = add16(c, c->di, c->ax);
                                                uint8_t pv = rd8(m, c->es, (uint16_t)(c->di + 0x112));
                                                cmp8(c, pv, 0);
                                                if (pv == 0) {
                                                    set_al(c, rd8(m, c->ss, frame_below(c, LOC_PICK)));
                                                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                                    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR));
                                                    c->di = add16(c, c->di, c->ax);
                                                    wr8(m, c->es, (uint16_t)(c->di + 0x112), 1);
                                                }
                                                set_al(c, rd8(m, c->ss, frame_below(c, LOC_PICK)));
                                                load_cur_sub(m, c);
                                                wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));

                                                /* Save sub[0x0A..0x0D], invoke call_near_1884, then restore. */
                                                load_cur_sub(m, c);
                                                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
                                                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
                                                wr16(m, c->ss, frame_below(c, LOC_SAVE), c->ax);
                                                wr16(m, c->ss, (uint16_t)(frame_below(c, LOC_SAVE) + 2), c->dx);

                                                push_bp_ptr(m, c, frame_below(c, LOC_CUR));
                                                push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
                                                push_byte_arg(m, c, 1);
                                                c->ax = xor16(c, c->ax, c->ax);
                                                c->dx = xor16(c, c->dx, c->dx);
                                                push16(m, c, c->dx);
                                                push16(m, c, c->ax);
                                                c->di = 0x6E31;
                                                push16(m, c, c->ds);
                                                push16(m, c, c->di);
                                                if (!call_near_1884(m, c, 0x0C03))
                                                    return false;
                                                wr8(m, c->ss, frame_below(c, LOC_DONE), 1);

                                                c->ax = rd16(m, c->ss, frame_below(c, LOC_SAVE));
                                                c->dx = rd16(m, c->ss, (uint16_t)(frame_below(c, LOC_SAVE) + 2));
                                                load_cur_sub(m, c);
                                                wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
                                                wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);

                                                c->di = les(m, c, c->ss, bp_pos(c, ARG_PTR));
                                                uint8_t af2 = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
                                                cmp8(c, af2, 0);
                                                if (af2 != 0) {
                                                    push_bp_ptr(m, c, bp_pos(c, ARG_PTR));
                                                    if (!call_00BA_09E3(m, c, 0x0C33))
                                                        return false;
                                                }
                                            }
                                        }
                                        uint8_t step = rd8(m, c->ss, frame_below(c, LOC_STEP));
                                        set_al(c, step);
                                        cmp8(c, step, rd8(m, c->ss, frame_below(c, LOC_LIM2)));
                                        if (step == rd8(m, c->ss, frame_below(c, LOC_LIM2)))
                                            break;
                                        wr8(m, c->ss, frame_below(c, LOC_STEP), inc8(c, step));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        uint8_t i = rd8(m, c->ss, frame_below(c, LOC_I));
        set_al(c, i);
        cmp8(c, i, rd8(m, c->ss, frame_below(c, LOC_LIM1)));
        if (i == rd8(m, c->ss, frame_below(c, LOC_LIM1)))
            break;
        wr8(m, c->ss, frame_below(c, LOC_I), inc8(c, i));
    }
    return true;
}

static void ovl_005e_08b2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x26);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_probe_combat_step_candidates, 0x08B2u, ovl_005e_08b2)
