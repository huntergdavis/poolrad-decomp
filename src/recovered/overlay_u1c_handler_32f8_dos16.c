/* OVL_001C_32F8, GAME.OVR unit 1Ch [32F8h,3508h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 0034)
DOS16_CALL_FAR(002B, 002F)
DOS16_CALL_NEAR(3171)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(0072, 002A)
DOS16_CALL_FAR(0AF8, 182A)
DOS16_CALL_NEAR(2DD3)
DOS16_CALL_NEAR(31B4)
DOS16_CALL_FAR(0072, 0025)
DOS16_CALL_FAR(08AE, 00DC)

/* Data-segment addresses used by this routine. */
enum {
    DS_WORD_2628 = 0x2628,
    DS_BYTE_442F = 0x442F,
    DS_BYTE_4430 = 0x4430,
    DS_BYTE_4431 = 0x4431,
    DS_BYTE_4432 = 0x4432,
    DS_BYTE_4433 = 0x4433,
    DS_BYTE_4434 = 0x4434,
    DS_PTR_4436  = 0x4436,
    DS_PTR_49D2  = 0x49D2,
    DS_PTR_49D6  = 0x49D6,
    DS_WORD_49E3 = 0x49E3,
    DS_WORD_49E5 = 0x49E5,
    DS_WORD_49EB = 0x49EB,
    DS_BYTE_49F3 = 0x49F3,
    DS_BYTE_49F8 = 0x49F8,
    DS_BYTE_49FF = 0x49FF,
    DS_PTR_5D92  = 0x5D92,
    DS_BYTE_6AAD = 0x6AAD,
    DS_BYTE_6AAE = 0x6AAE,
    DS_BYTE_84DC = 0x84DC,
    DS_BYTE_84DD = 0x84DD,
    DS_BYTE_84E0 = 0x84E0,
    DS_BYTE_84E1 = 0x84E1,
    FRAME_SZ     = 2
};

/* Initialize DS bytes and set DS:49F3 to 3 when DS:84DC is 0x19..0x1B and [49D2]+0x1CC is 0. */
static void init_state(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_BYTE_4433, 0);
    wr8(m, c->ds, DS_BYTE_4434, 0);
    wr8(m, c->ds, DS_BYTE_4430, 0);
    wr8(m, c->ds, DS_BYTE_4431, 0);
    wr8(m, c->ds, DS_BYTE_4432, 1);
    wr8(m, c->ds, DS_BYTE_49F3, 4);
    wr8(m, c->ds, DS_BYTE_442F, 0);

    c->di = les(m, c, c->ds, DS_PTR_49D2);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x1E4)));
    wr8(m, c->ds, DS_BYTE_84DC, get_al(c));

    uint8_t val = rd8(m, c->ds, DS_BYTE_84DC);
    set_al(c, val);
    cmp8(c, val, 0x19);
    bool match = (val == 0x19);
    if (!match) {
        cmp8(c, val, 0x1A);
        match = (val == 0x1A);
    }
    if (!match) {
        cmp8(c, val, 0x1B);
        match = (val == 0x1B);
    }
    if (match) {
        c->di = les(m, c, c->ds, DS_PTR_49D2);
        uint16_t w = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
        cmp16(c, w, 0);
        if (w == 0)
            wr8(m, c->ds, DS_BYTE_49F3, 3);
    }
}

/* Initial setup calls before entering the main loop. */
static bool run_setup_calls(machine *m, cpu *c)
{
    uint8_t b = rd8(m, c->ds, DS_BYTE_49F8);
    cmp8(c, b, 0);
    if (b == 0) {
        set_al(c, rd8(m, c->ds, DS_BYTE_84DC));
        push16(m, c, c->ax);
        if (!call_002B_0034(m, c, 0x335D))
            return false;
    }
    if (!call_002B_002F(m, c, 0x3362))
        return false;
    push16(m, c, rd16(m, c->ds, DS_WORD_49EB));
    if (!call_near_3171(m, c, 0x336A))
        return false;

    uint8_t mode = rd8(m, c->ds, DS_BYTE_49F3);
    cmp8(c, mode, 3);
    if (mode != 3) {
        uint8_t flag = rd8(m, c->ds, DS_BYTE_4432);
        cmp8(c, flag, 1);
        if (flag == 1) {
            if (!call_00BA_27D9(m, c, 0x337D))
                return false;
            wr8(m, c->ds, DS_BYTE_4432, 0);
        }
        if (!call_03CA_0025(m, c, 0x3387))
            return false;
    }

    set_al(c, rd8(m, c->ds, DS_BYTE_84DC));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_PTR_49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1E4), c->ax);
    return true;
}

/* Call 0072:002A, store AL in [bp-1], and copy far pointer DS:5D92 to DS:4436. */
static bool poll_002a(machine *m, cpu *c, uint16_t ret_ip)
{
    if (!call_0072_002A(m, c, ret_ip))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    c->ax = rd16(m, c->ds, DS_PTR_5D92);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2));
    wr16(m, c->ds, DS_PTR_4436, c->ax);
    wr16(m, c->ds, (uint16_t)(DS_PTR_4436 + 2), c->dx);
    return true;
}

/* Check whether 0AF8:182A([bp-1]) returns 0x45 ('E'). */
static bool is_key_e(machine *m, cpu *c, uint16_t ret_ip, bool *ok)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push16(m, c, c->ax);
    if (!call_0AF8_182A(m, c, ret_ip)) {
        *ok = false;
        return false;
    }
    *ok = true;
    cmp8(c, get_al(c), 0x45);
    return get_al(c) == 0x45;
}

/* Inner loop while ([49D6]+0x594 > 1 or key == 'E') and DS:49FF == 0. */
static bool run_inner_loop(machine *m, cpu *c)
{
    bool ok = true;
    for (;;) {
        c->di = les(m, c, c->ds, DS_PTR_49D6);
        uint16_t val = rd16(m, c->es, (uint16_t)(c->di + 0x594));
        cmp16(c, val, 1);
        if (val <= 1) {
            if (!is_key_e(m, c, 0x33CE, &ok))
                return ok;
        }

        uint8_t done = rd8(m, c->ds, DS_BYTE_49FF);
        cmp8(c, done, 0);
        if (done != 0)
            return true;

        if (is_key_e(m, c, 0x33E2, &ok)) {
            if (!call_near_2DD3(m, c, 0x33EA))
                return false;
        } else {
            if (!ok)
                return false;
            c->di = les(m, c, c->ds, DS_PTR_49D6);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x594));
            c->ax = and16(c, c->ax, 1);
            wr8(m, c->ds, DS_BYTE_84DD, get_al(c));
            c->di = les(m, c, c->ds, DS_PTR_49D6);
            wr16(m, c->es, (uint16_t)(c->di + 0x594), 1);

            if (!call_03CA_0025(m, c, 0x340B))
                return false;
            push16(m, c, rd16(m, c->ds, DS_WORD_49E5));
            if (!call_near_3171(m, c, 0x3413))
                return false;

            uint8_t flag = rd8(m, c->ds, DS_BYTE_442F);
            cmp8(c, flag, 0);
            if (flag != 0) {
                if (!call_near_31B4(m, c, 0x341E))
                    return false;
            }
            set_al(c, rd8(m, c->ds, DS_BYTE_84DD));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ds, DS_PTR_49D6);
            wr16(m, c->es, (uint16_t)(c->di + 0x594), c->ax);
        }

        done = rd8(m, c->ds, DS_BYTE_49FF);
        cmp8(c, done, 0);
        if (done == 0) {
            if (!poll_002a(m, c, 0x3438))
                return false;
        }
    }
}

/* Compare zero-extended word at [49D2]+word_off with sign-extended byte at DS:byte_ds_off. */
static bool coord_matches(machine *m, cpu *c, uint16_t word_off, uint16_t byte_ds_off)
{
    c->di = les(m, c, c->ds, DS_PTR_49D2);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + word_off));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;

    set_al(c, rd8(m, c->ds, byte_ds_off));
    cbw(c);
    cwd(c);
    cmp16(c, c->dx, c->bx);
    if (c->dx != c->bx)
        return false;
    cmp16(c, c->ax, c->cx);
    return c->ax == c->cx;
}

/* Post-inner-loop actions calling near 3171, near 31B4, 0072:0025, 03CA:0025, and 08AE:00DC. */
static bool handle_post_loop(machine *m, cpu *c)
{
    uint8_t done = rd8(m, c->ds, DS_BYTE_49FF);
    cmp8(c, done, 0);
    if (done == 0) {
        push16(m, c, rd16(m, c->ds, DS_WORD_49E3));
        if (!call_near_3171(m, c, 0x345B))
            return false;
    }

    uint8_t flag = rd8(m, c->ds, DS_BYTE_442F);
    cmp8(c, flag, 0);
    if (flag != 0)
        return call_near_31B4(m, c, 0x3466);

    done = rd8(m, c->ds, DS_BYTE_49FF);
    cmp8(c, done, 0);
    if (done != 0)
        return true;

    set_al(c, rd8(m, c->ds, DS_BYTE_6AAD));
    cbw(c);
    c->di = les(m, c, c->ds, DS_PTR_49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1E0), c->ax);

    set_al(c, rd8(m, c->ds, DS_BYTE_6AAE));
    cbw(c);
    c->di = les(m, c, c->ds, DS_PTR_49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1E2), c->ax);

    if (!call_0072_0025(m, c, 0x3492))
        return false;
    if (!call_03CA_0025(m, c, 0x3497))
        return false;

    if (!coord_matches(m, c, 0x1E0, DS_BYTE_6AAD) ||
        !coord_matches(m, c, 0x1E2, DS_BYTE_6AAE)) {
        push16(m, c, rd16(m, c->ds, DS_WORD_2628));
        if (!call_08AE_00DC(m, c, 0x34D8))
            return false;
    }

    wr8(m, c->ds, DS_BYTE_84E0, 0);
    wr8(m, c->ds, DS_BYTE_84E1, 1);
    push16(m, c, rd16(m, c->ds, DS_WORD_49E5));
    if (!call_near_3171(m, c, 0x34EA))
        return false;

    flag = rd8(m, c->ds, DS_BYTE_442F);
    cmp8(c, flag, 0);
    if (flag != 0)
        return call_near_31B4(m, c, 0x34F5);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    init_state(m, c);
    if (!run_setup_calls(m, c))
        return false;

    for (;;) {
        if (!poll_002a(m, c, 0x339A))
            return false;

        set_al(c, rd8(m, c->ds, DS_BYTE_84DC));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, DS_PTR_49D2);
        wr16(m, c->es, (uint16_t)(c->di + 0x1E4), c->ax);

        if (!run_inner_loop(m, c))
            return false;
        if (!handle_post_loop(m, c))
            return false;

        uint8_t done = rd8(m, c->ds, DS_BYTE_49FF);
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }

    wr8(m, c->ds, DS_BYTE_49FF, 0);
    return true;
}

static void ovl_001c_32f8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_32f8, 0x32F8u, ovl_001c_32f8)
