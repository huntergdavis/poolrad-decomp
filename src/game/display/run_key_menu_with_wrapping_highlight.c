/* OVL_03B0_03BD, GAME.OVR unit 3B0h [03BDh,06FBh).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(00CB)
DOS16_CALL_FAR(0709, 0C3F)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_NEAR(01DA)
DOS16_CALL_FAR(03D0, 0025)
DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0AF8, 182A)
DOS16_CALL_FAR(0AF8, 0DC0)

/* Stack frame offsets. */
enum {
    ARG_OUT_FLAG  = 0x006,
    ARG_FLAG_0A   = 0x00A,
    ARG_FLAG_0C   = 0x00C,
    ARG_FLAG_0E   = 0x00E,
    ARG_FLAG_10   = 0x010,
    ARG_COLOR_12  = 0x012,
    ARG_KEYS_PTR  = 0x014,
    ARG_PROMPT_PR = 0x018,
    LOC_RET       = 0x001,
    LOC_PROMPT    = 0x02A,
    LOC_KEYS      = 0x053,
    LOC_T0        = 0x057,
    LOC_T1        = 0x05B,
    LOC_T2        = 0x05F,
    LOC_KEY       = 0x060,
    LOC_SCAN      = 0x061,
    LOC_IDX       = 0x062,
    LOC_DONE      = 0x063,
    LOC_LEN       = 0x064,
    LOC_PROMPT_L  = 0x065,
    LOC_COUNT     = 0x08E,
    LOC_ALLOW_CR  = 0x08F,
    LOC_MAX_IDX   = 0x090,
    FRAME_SIZE    = 0x090
};

/* Global addresses in DS. */
enum {
    DS_288C = 0x288C,
    DS_49D2 = 0x49D2,
    DS_6AB8 = 0x6AB8,
    DS_6ABA = 0x6ABA,
    DS_6ABC = 0x6ABC,
    DS_6ABE = 0x6ABE,
    DS_6ABF = 0x6ABF,
    DS_6B2B = 0x6B2B,
    DS_6B2C = 0x6B2C,
    DS_6B2E = 0x6B2E,
    DS_6B30 = 0x6B30,
    DS_6B32 = 0x6B32
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool call_01da(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, DS_6B2B));
    push16(m, c, c->bp);
    return call_near_01DA(m, c, ret_ip);
}

static bool init_menu(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PROMPT_PR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_PROMPT));
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x03D7))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_KEYS_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_KEYS));
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x03EA))
        return false;

    wr8(m, c->ds, DS_6B2C, 0);
    uint8_t f10 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_10));
    cmp8(c, f10, 0);
    if (f10 == 0) {
        uint8_t f0e = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0E));
        cmp8(c, f0e, 0);
        set_al(c, f0e == 0 ? 0 : 1);
    } else {
        set_al(c, 1);
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ALLOW_CR), get_al(c));

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_KEYS));
    push16(m, c, c->bp);
    if (!call_near_00CB(m, c, 0x040F))
        return false;

    set_al(c, rd8(m, c->ds, DS_6B2B));
    uint8_t cnt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
    cmp8(c, get_al(c), cnt);
    if (get_al(c) > cnt)
        wr8(m, c->ds, DS_6B2B, 1);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEYS)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEN), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);

    if (!call_0709_0C3F(m, c, 0x0437))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T0), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T0 + 2), c->dx);

    if (!call_0709_0C3F(m, c, 0x0442))
        return false;
    c->ax = add16(c, c->ax, 0x1E);
    c->dx = adc16(c, c->dx, 0);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T1), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T1 + 2), c->dx);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_T1));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_T1 + 2));
    c->ax = add16(c, c->ax, 0x32);
    c->dx = adc16(c, c->dx, 0);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T2), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T2 + 2), c->dx);

    uint8_t plen = rd8(m, c->ss, (uint16_t)(c->bp - LOC_PROMPT));
    cmp8(c, plen, 0);
    if (plen != 0) {
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x18);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COLOR_12)));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_PROMPT));
        if (!call_0709_0626(m, c, 0x047A))
            return false;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PROMPT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PROMPT_L), get_al(c));
    return call_01da(m, c, 0x048E);
}

static bool step_animation(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_49D2);
    uint16_t w3fe = rd16(m, c->es, (uint16_t)(c->di + 0x3FE));
    cmp16(c, w3fe, 0);
    if (w3fe == 0) {
        uint8_t f0a = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0A));
        cmp8(c, f0a, 0);
        if (f0a == 0)
            return true;
    }

    uint8_t idx = rd8(m, c->ds, DS_6ABF);
    cmp8(c, idx, 0);
    if (idx == 0)
        return true;

    c->ax = 3; push16(m, c, c->ax);
    c->ax = 3; push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0A)));
    set_al(c, rd8(m, c->ds, DS_6ABF));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_6ABE)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_6ABC)));
    if (!call_03D0_0025(m, c, 0x04D1))
        return false;

    set_al(c, rd8(m, c->ds, DS_6ABF));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_6AB8));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_6ABA));
    c->cx = 0x000A;
    c->bx = xor16(c, c->bx, c->bx);
    if (!call_0AF8_0A5B(m, c, 0x04EE))
        return false;

    push16(m, c, c->dx);
    push16(m, c, c->ax);
    if (!call_0709_0C3F(m, c, 0x04F5))
        return false;
    c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_T0)));
    c->dx = sbb16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_T0 + 2)));
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);
    cmp16(c, c->dx, c->bx);
    bool advance = false;
    if ((int16_t)c->dx > (int16_t)c->bx) {
        advance = true;
    } else if (c->dx == c->bx) {
        cmp16(c, c->ax, c->cx);
        if (c->ax >= c->cx)
            advance = true;
    }
    if (!advance) {
        c->di = les(m, c, c->ds, DS_49D2);
        uint16_t f = rd16(m, c->es, (uint16_t)(c->di + 0x3FE));
        cmp16(c, f, 0);
        if (f == 0)
            return true;
    }

    uint8_t next = inc8(c, rd8(m, c->ds, DS_6ABF));
    wr8(m, c->ds, DS_6ABF, next);
    set_al(c, next);
    uint8_t max = rd8(m, c->ds, DS_6ABE);
    cmp8(c, get_al(c), max);
    if (get_al(c) > max)
        wr8(m, c->ds, DS_6ABF, 1);

    if (!call_0709_0C3F(m, c, 0x052A))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T0), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_T0 + 2), c->dx);
    return true;
}

static bool handle_key(machine *m, cpu *c)
{
    if (!call_0899_0059(m, c, 0x0577))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

    uint8_t k = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
    cmp8(c, k, 0);
    if (k == 0) {
        if (!call_0899_0059(m, c, 0x0585))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
        uint8_t f0c = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0C));
        cmp8(c, f0c, 0);
        if (f0c != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
            wr8(m, c->es, c->di, 1);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        }
        return true;
    }

    set_al(c, k);
    cmp8(c, get_al(c), 0x1B);
    if (get_al(c) == 0x1B) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0);
        return true;
    }

    cmp8(c, get_al(c), 0x0D);
    if (get_al(c) == 0x0D) {
        uint8_t cr = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ALLOW_CR));
        cmp8(c, cr, 0);
        if (cr != 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x0D);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        }
        return true;
    }

    cmp8(c, get_al(c), 0x2C);
    if (get_al(c) == 0x2C) {
        uint8_t cur = rd8(m, c->ds, DS_6B2B);
        cmp8(c, cur, 1);
        if (cur == 1)
            wr8(m, c->ds, DS_6B2B, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT)));
        else
            wr8(m, c->ds, DS_6B2B, dec8(c, cur));
        return call_01da(m, c, 0x05E5);
    }

    cmp8(c, get_al(c), 0x2E);
    if (get_al(c) == 0x2E) {
        uint8_t cur = rd8(m, c->ds, DS_6B2B);
        uint8_t cnt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
        cmp8(c, cur, cnt);
        if (cur == cnt)
            wr8(m, c->ds, DS_6B2B, 1);
        else
            wr8(m, c->ds, DS_6B2B, inc8(c, cur));
        return call_01da(m, c, 0x0609);
    }

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    if (!call_0AF8_182A(m, c, 0x0615))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    push_ptr(m, c, c->cs, 0x037D);
    if (!call_0AF8_0DC0(m, c, 0x0626))
        return false;

    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
        k = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
        cmp8(c, k, 0x20);
        if (k == 0x20) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_MAX_IDX), get_al(c));
            set_al(c, 1);
            uint8_t mx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_MAX_IDX));
            cmp8(c, get_al(c), mx);
            if (get_al(c) <= mx) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), get_al(c));
                for (;;) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->di = c->ax;
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_KEYS)));
                    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
                    cmp8(c, get_al(c), key);
                    if (get_al(c) == key) {
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), 1);
                        for (;;) {
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = shl16(c, c->ax, 1);
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_ALLOW_CR)));
                            uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
                            cmp8(c, get_al(c), idx);
                            if (get_al(c) == idx)
                                break;
                            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN),
                                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN))));
                        }
                        wr8(m, c->ds, DS_6B2B, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
                        if (!call_01da(m, c, 0x0688))
                            return false;
                    }
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                    mx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_MAX_IDX));
                    cmp8(c, get_al(c), mx);
                    if (get_al(c) == mx)
                        break;
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, get_al(c)));
                }
            }
        }
    }

    uint8_t f0c = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0C));
    cmp8(c, f0c, 0);
    if (f0c == 0)
        return true;

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    push_ptr(m, c, c->cs, 0x039D);
    if (!call_0AF8_0DC0(m, c, 0x06A5))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c))
        return true;

    k = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
    cmp8(c, k, 0x5C);
    if (k == 0x5C) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x37);
    } else {
        set_al(c, k);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = sub16(c, c->ax, 0x31);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), rd8(m, c->ds, (uint16_t)(c->di + DS_288C)));
    }
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->es, c->di, 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!init_menu(m, c))
        return false;

    for (;;) {
        if (!step_animation(m, c))
            return false;

        int16_t hi = (int16_t)rd16(m, c->ds, DS_6B30);
        uint16_t lo = rd16(m, c->ds, DS_6B2E);
        cmp16(c, (uint16_t)hi, 0);
        bool has_timeout = (hi > 0) || (hi == 0 && (cmp16(c, lo, 0), lo > 0));
        if (has_timeout) {
            if (!call_0709_0C3F(m, c, 0x0545))
                return false;
            c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_T0)));
            c->dx = sbb16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_T0 + 2)));
            hi = (int16_t)rd16(m, c->ds, DS_6B30);
            lo = rd16(m, c->ds, DS_6B2E);
            cmp16(c, c->dx, (uint16_t)hi);
            bool expired = ((int16_t)c->dx > hi) || (c->dx == (uint16_t)hi && (cmp16(c, c->ax, lo), c->ax >= lo));
            if (expired) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), rd8(m, c->ds, DS_6B32));
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
                break;
            }
        }

        if (!call_0A40_02FD(m, c, 0x056B))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!handle_key(m, c))
                return false;
        }

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }

    c->di = les(m, c, c->ds, DS_49D2);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x3FE), c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_FLAG));
    wr8(m, c->ds, DS_6B2C, rd8(m, c->es, c->di));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RET)));
    return true;
}

static void ovl_03b0_03bd(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x16);
}

DOS16_HANDLER(pr_run_key_menu_with_wrapping_highlight, 0x03BDu, ovl_03b0_03bd)
