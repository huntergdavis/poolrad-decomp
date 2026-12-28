/* OVL_007F_19B2, GAME.OVR unit 7Fh [19B2h,2256h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0054)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(0203)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(0AF8, 119A)
DOS16_CALL_FAR(0AF8, 119E)
DOS16_CALL_FAR(00BA, 0BB8)

/* Stack frame offsets. */
enum {
    ARG_OUT_OK    = 0x006,
    LOC_STR_A     = 0x029,
    LOC_STR_B     = 0x052,
    LOC_KEY       = 0x053,
    LOC_MENU_BUF  = 0x07C,
    LOC_ASK_BUF   = 0x0A5,
    LOC_ROLL      = 0x0A6,
    LOC_VALUE     = 0x0A8,
    LOC_TMP_AA    = 0x0AA,
    LOC_TAIL_PTR  = 0x0AE,
    LOC_NEW_PTR   = 0x0B2,
    LOC_DONE      = 0x0B3,
    LOC_CANCEL    = 0x0B4,
    LOC_FULL      = 0x0B5,
    LOC_HDR_C0    = 0x0C0,
    LOC_HDR_C1    = 0x0C1,
    LOC_ERR_C8    = 0x0C8,
    LOC_TITLE_D4  = 0x0D4,
    LOC_LONG_BUF  = 0x1B5,
    FRAME_SIZE    = 0x1B6
};

/* Global addresses in DS. */
enum {
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool format_value(machine *m, cpu *c, uint16_t val, uint16_t dst_off, uint16_t ret_ip)
{
    c->ax = val;
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - dst_off));
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_1366(m, c, ret_ip);
}

static bool format_count_label(machine *m, cpu *c, uint16_t field_off, uint16_t dst_off,
                               uint16_t cs_one, uint16_t cs_many,
                               uint16_t r1, uint16_t r2, uint16_t r3,
                               uint16_t r4, uint16_t r5, uint16_t r6)
{
    c->di = les(m, c, c->ds, DS_5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
    cmp16(c, c->ax, 0);
    if (c->ax == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - dst_off), 0);
        return true;
    }
    bool one = (cmp16(c, c->ax, 1), c->ax == 1);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - dst_off));
    if (!call_0AF8_0B0B(m, c, one ? r1 : r4)) return false;
    push_ptr(m, c, c->cs, one ? cs_one : cs_many);
    if (!call_0AF8_0B98(m, c, one ? r2 : r5)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - dst_off));
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, one ? r3 : r6);
}

static bool draw_and_prompt(machine *m, cpu *c)
{
    if (!format_value(m, c, (c->di = les(m, c, c->ds, DS_5D92), rd16(m, c->es, (uint16_t)(c->di + 0x92))),
                      LOC_STR_A, 0x1A3A)) return false;
    if (!format_value(m, c, (c->di = les(m, c, c->ds, DS_5D92), rd16(m, c->es, (uint16_t)(c->di + 0x94))),
                      LOC_STR_B, 0x1A58)) return false;

    if (!format_count_label(m, c, 0x92, LOC_STR_A, 0x18F3, 0x18F8,
                            0x1A81, 0x1A8B, 0x1A99, 0x1AAB, 0x1AB5, 0x1AC3)) return false;
    if (!format_count_label(m, c, 0x94, LOC_STR_B, 0x18FE, 0x1910,
                            0x1AEC, 0x1AF6, 0x1B04, 0x1B16, 0x1B20, 0x1B2E)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x26); push_byte_arg(m, c, 0x16);
    if (!call_0709_0DD3(m, c, 0x1B3F)) return false;

    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    push_byte_arg(m, c, 1); push_byte_arg(m, c, 1); push_byte_arg(m, c, 0);
    if (!call_00BA_1816(m, c, 0x1B55)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 7); push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TITLE_D4));
    push_ptr(m, c, c->cs, 0x1923);
    if (!call_0AF8_0B0B(m, c, 0x1B6E)) return false;
    if (!call_0709_0626(m, c, 0x1B73)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 9); push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    if (!call_0709_0626(m, c, 0x1B86)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x0A); push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_B));
    if (!call_0709_0626(m, c, 0x1B99)) return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF), 0);
    c->di = les(m, c, c->ds, DS_5D92);
    if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x92)), 0),
        rd16(m, c->es, (uint16_t)(c->di + 0x92)) != 0) {
        push_ptr(m, c, c->cs, 0x1942);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        c->ax = 0x28; push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1BBC)) return false;
    }

    c->di = les(m, c, c->ds, DS_5D92);
    if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x94)), 0),
        rd16(m, c->es, (uint16_t)(c->di + 0x94)) != 0) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        if (!call_0AF8_0B0B(m, c, 0x1BD8)) return false;
        push_ptr(m, c, c->cs, 0x1949);
        if (!call_0AF8_0B98(m, c, 0x1BE2)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        c->ax = 0x28; push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1BF0)) return false;
    }

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    if (!call_0AF8_0B0B(m, c, 0x1C00)) return false;
    push_ptr(m, c, c->cs, 0x1953);
    if (!call_0AF8_0B98(m, c, 0x1C0A)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    c->ax = 0x28; push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x1C18)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_C1));
    push_ptr(m, c, c->cs, 0x1959);
    if (!call_0AF8_0B0B(m, c, 0x1C28)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    push_byte_arg(m, c, 0x0D); push_byte_arg(m, c, 0x0A); push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CANCEL));
    if (!call_03C5_002A(m, c, 0x1C47)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
    return true;
}

static bool keep_or_sell(machine *m, cpu *c, uint8_t item_byte_31,
                         uint16_t r_0054, uint16_t r_b25_1, uint16_t r_b25_2,
                         uint16_t r_b0b, uint16_t r_3c5, uint16_t r_23f,
                         uint16_t r_16a8, uint16_t r_203)
{
    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    c->ax = 1; push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_AA));
    if (!call_near_0054(m, c, r_0054)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    bool full = (get_al(c) != 0);
    if (!full) {
        c->di = les(m, c, c->ds, DS_5D92);
        uint8_t cnt = rd8(m, c->es, (uint16_t)(c->di + 0xC7));
        cmp8(c, cnt, 0x10);
        full = (cnt >= 0x10);
    }

    push_ptr(m, c, c->cs, full ? 0x1980 : 0x1985);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ASK_BUF));
    c->ax = 0x28; push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, full ? r_b25_1 : r_b25_2)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FULL), full ? 1 : 0);

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_C0));
    push_ptr(m, c, c->cs, 0x198F);
    if (!call_0AF8_0B0B(m, c, r_b0b)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ASK_BUF));
    push_byte_arg(m, c, 0x0D); push_byte_arg(m, c, 0x0A); push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CANCEL));
    if (!call_03C5_002A(m, c, r_3c5)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

    uint8_t k = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
    cmp8(c, k, 0x4B);
    if (k == 0x4B && (cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FULL)), 0),
                      rd8(m, c->ss, (uint16_t)(c->bp - LOC_FULL)) == 0)) {
        c->ax = 0x3F; push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, r_23f)) return false;
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR + 2), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        push16(m, c, c->es); push16(m, c, c->di);
        c->ax = 0x3F; push16(m, c, c->ax);
        push_byte_arg(m, c, 0);
        if (!call_0AF8_16A8(m, c, r_16a8)) return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x34), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x31), item_byte_31);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x30), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x2F), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x2E), 0x46);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr16(m, c->es, (uint16_t)(c->di + 0x3A), c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr16(m, c->es, (uint16_t)(c->di + 0x37), 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0x35), 0);

        c->di = les(m, c, c->ds, DS_5D92);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR + 2), c->dx);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR + 2)));
        if (c->ax == 0) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR + 2));
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR + 2), c->dx);
        } else {
            for (;;) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
                c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x2C)));
                if (c->ax == 0)
                    break;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
                c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR + 2), c->dx);
            }
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NEW_PTR + 2));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL_PTR));
            wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
        }
        return true;
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 5;
    div16(c, c->cx);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), c->ax);
    push16(m, c, c->ax);
    return call_near_0203(m, c, r_203);
}

static bool handle_gem(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_5D92);
    if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x92)), 0),
        rd16(m, c->es, (uint16_t)(c->di + 0x92)) == 0)
        return true;

    c->di = les(m, c, c->ds, DS_5D92);
    wr16(m, c->es, (uint16_t)(c->di + 0x92), dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x92))));
    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x1C77)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROLL), get_al(c));

    uint8_t r = get_al(c);
    if (cmp8(c, r, 1), r >= 1 && (cmp8(c, r, 0x19), r <= 0x19))
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x000A);
    else if (cmp8(c, r, 0x1A), r >= 0x1A && (cmp8(c, r, 0x32), r <= 0x32))
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x0032);
    else if (cmp8(c, r, 0x33), r >= 0x33 && (cmp8(c, r, 0x46), r <= 0x46))
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x0064);
    else if (cmp8(c, r, 0x47), r >= 0x47 && (cmp8(c, r, 0x5A), r <= 0x5A))
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x01F4);
    else if (cmp8(c, r, 0x5B), r >= 0x5B && (cmp8(c, r, 0x63), r <= 0x63))
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x03E8);
    else if (cmp8(c, r, 0x64), r == 0x64)
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), 0x1388);

    if (!format_value(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE)), LOC_STR_A, 0x1CF2))
        return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->cs, 0x1965);
    if (!call_0AF8_0B0B(m, c, 0x1D02)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    if (!call_0AF8_0B98(m, c, 0x1D0C)) return false;
    push_ptr(m, c, c->cs, 0x197B);
    if (!call_0AF8_0B98(m, c, 0x1D16)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    c->ax = 0x28; push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x1D24)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x0C); push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    if (!call_0709_0626(m, c, 0x1D37)) return false;

    return keep_or_sell(m, c, 0x65, 0x1D4D, 0x1D71, 0x1D8C, 0x1DA1,
                        0x1DC1, 0x1DE0, 0x1DFA, 0x1ED7);
}

static bool roll_jewelry_range(machine *m, cpu *c, uint16_t span, uint16_t base,
                               uint16_t r1, uint16_t r2, uint16_t r3)
{
    c->ax = span; push16(m, c, c->ax);
    if (!call_0AF8_11C0(m, c, r1)) return false;
    c->dx = xor16(c, c->dx, c->dx);
    if (!call_0AF8_119A(m, c, r2)) return false;
    if (!call_0AF8_119E(m, c, r3)) return false;
    c->ax = add16(c, c->ax, base);
    c->dx = adc16(c, c->dx, 0);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE), c->ax);
    return true;
}

static bool handle_jewelry(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_5D92);
    if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x94)), 0),
        rd16(m, c->es, (uint16_t)(c->di + 0x94)) == 0)
        return true;

    c->di = les(m, c, c->ds, DS_5D92);
    wr16(m, c->es, (uint16_t)(c->di + 0x94), dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x94))));
    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x1F04)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROLL), get_al(c));

    uint8_t r = get_al(c);
    if (cmp8(c, r, 1), r >= 1 && (cmp8(c, r, 0x0A), r <= 0x0A)) {
        if (!roll_jewelry_range(m, c, 0x0384, 0x0064, 0x1F1D, 0x1F24, 0x1F29)) return false;
    } else if (cmp8(c, r, 0x0B), r >= 0x0B && (cmp8(c, r, 0x14), r <= 0x14)) {
        if (!roll_jewelry_range(m, c, 0x03E8, 0x00C8, 0x1F47, 0x1F4E, 0x1F53)) return false;
    } else if (cmp8(c, r, 0x15), r >= 0x15 && (cmp8(c, r, 0x28), r <= 0x28)) {
        if (!roll_jewelry_range(m, c, 0x05DC, 0x012C, 0x1F71, 0x1F78, 0x1F7D)) return false;
    } else if (cmp8(c, r, 0x29), r >= 0x29 && (cmp8(c, r, 0x32), r <= 0x32)) {
        if (!roll_jewelry_range(m, c, 0x09C4, 0x01F4, 0x1F9B, 0x1FA2, 0x1FA7)) return false;
    } else if (cmp8(c, r, 0x33), r >= 0x33 && (cmp8(c, r, 0x46), r <= 0x46)) {
        if (!roll_jewelry_range(m, c, 0x1388, 0x03E8, 0x1FC4, 0x1FCB, 0x1FD0)) return false;
    } else if (cmp8(c, r, 0x47), r >= 0x47 && (cmp8(c, r, 0x5A), r <= 0x5A)) {
        if (!roll_jewelry_range(m, c, 0x1770, 0x07D0, 0x1FED, 0x1FF4, 0x1FF9)) return false;
    } else if (cmp8(c, r, 0x5B), r >= 0x5B && (cmp8(c, r, 0x64), r <= 0x64)) {
        if (!roll_jewelry_range(m, c, 0x2710, 0x07D0, 0x2016, 0x201D, 0x2022)) return false;
    }

    if (!format_value(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_VALUE)), LOC_STR_B, 0x2045))
        return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->cs, 0x199A);
    if (!call_0AF8_0B0B(m, c, 0x2055)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_B));
    if (!call_0AF8_0B98(m, c, 0x205F)) return false;
    push_ptr(m, c, c->cs, 0x197B);
    if (!call_0AF8_0B98(m, c, 0x2069)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    c->ax = 0x28; push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x2077)) return false;

    push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x0C); push_byte_arg(m, c, 0x0F);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_STR_A));
    if (!call_0709_0626(m, c, 0x208A)) return false;

    return keep_or_sell(m, c, 0xD6, 0x20A0, 0x20C4, 0x20DF, 0x20F4,
                        0x2114, 0x2133, 0x214D, 0x222A);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
    wr8(m, c->es, c->di, 1);

    c->di = les(m, c, c->ds, DS_5D92);
    if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x92)), 0),
        rd16(m, c->es, (uint16_t)(c->di + 0x92)) == 0) {
        c->di = les(m, c, c->ds, DS_5D92);
        if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x94)), 0),
            rd16(m, c->es, (uint16_t)(c->di + 0x94)) == 0) {
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_ERR_C8));
            push_ptr(m, c, c->cs, 0x18E0);
            if (!call_0AF8_0B0B(m, c, 0x19E8)) return false;
            if (!call_00BA_1693(m, c, 0x19ED)) return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
            wr8(m, c->es, c->di, 0);
            return true;
        }
    }

    for (;;) {
        c->di = les(m, c, c->ds, DS_5D92);
        if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x92)), 0),
            rd16(m, c->es, (uint16_t)(c->di + 0x92)) == 0) {
            c->di = les(m, c, c->ds, DS_5D92);
            if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x94)), 0),
                rd16(m, c->es, (uint16_t)(c->di + 0x94)) == 0) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
                break;
            }
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);

        if (!draw_and_prompt(m, c))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        cmp8(c, get_al(c), 0x47);
        if (get_al(c) == 0x47) {
            if (!handle_gem(m, c)) return false;
        } else {
            cmp8(c, get_al(c), 0x4A);
            if (get_al(c) == 0x4A) {
                if (!handle_jewelry(m, c)) return false;
            } else {
                cmp8(c, get_al(c), 0x45);
                if (get_al(c) != 0x45)
                    cmp8(c, get_al(c), 0);
                if (get_al(c) == 0x45 || get_al(c) == 0)
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
            }
        }

        push16(m, c, rd16(m, c->ds, DS_5D94));
        push16(m, c, rd16(m, c->ds, DS_5D92));
        if (!call_00BA_0BB8(m, c, 0x2246)) return false;

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE)), 0);
    return true;
}

static void ovl_007f_19b2(machine *m, cpu *c)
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

DOS16_HANDLER(pr_appraise_gems_and_jewelry, 0x19B2u, ovl_007f_19b2)
