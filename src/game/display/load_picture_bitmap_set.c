/* OVL_03B9_00A2, GAME.OVR unit 3B9h [00A2h,048Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_NEAR(048F)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 02B8)
DOS16_CALL_FAR(0464, 248E)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0464, 02A5)
DOS16_CALL_FAR(0464, 1E5C)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0899, 0104)

enum {
    BP_P_06 = 0x06,
    BP_P_0A = 0x0A,
    BP_P_0C = 0x0C,
    BP_P_0E = 0x0E,
    BP_M_09 = 0x09,
    BP_M_0B = 0x0B,
    BP_M_0D = 0x0D,
    BP_M_0F = 0x0F,
    BP_M_11 = 0x11,
    BP_M_12 = 0x12,
    BP_M_14 = 0x14,
    BP_M_16 = 0x16,
    BP_M_18 = 0x18,
    BP_M_1A = 0x1A,
    BP_M_1C = 0x1C,
    BP_M_1E = 0x1E,
    BP_M_20 = 0x20,
    BP_M_21 = 0x21,
    BP_M_22 = 0x22,
    BP_M_23 = 0x23,
    BP_M_25 = 0x25,
    BP_M_27 = 0x27,
    BP_M_28 = 0x28,
    BP_M_2A = 0x2A,
    BP_M_2C = 0x2C,
    BP_M_123 = 0x123,
    BP_M_128 = 0x128,

    DS_0C6C = 0x0C6C,
    DS_0C7C = 0x0C7C,
    DS_4A1E = 0x4A1E,
    DS_6B0A = 0x6B0A,
    DS_6B1C = 0x6B1C
};

static uint16_t bp_p(const cpu *c, uint16_t off) { return (uint16_t)(c->bp + off); }
static uint16_t bp_m(const cpu *c, uint16_t off) { return (uint16_t)(c->bp - off); }

static void push_far(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

static uint16_t entry_off(cpu *c, uint8_t idx)
{
    c->ax = (uint16_t)idx;
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    return c->ax;
}

static uint16_t load_entry_ptr(machine *m, cpu *c, uint8_t idx)
{
    uint16_t off = entry_off(c, idx);
    c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
    c->di = add16(c, c->di, off);
    return c->di;
}

static bool call_cmp_ss_cs(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = bp_m(c, BP_M_09);
    push_far(m, c, c->ss, c->di);
    c->di = cs_off;
    push_far(m, c, c->cs, c->di);
    return call_0AF8_0C10(m, c, ret_ip);
}

static bool copy_from_m0f(machine *m, cpu *c, uint16_t dst_seg, uint16_t dst_off, uint16_t delta, bool add_delta, uint16_t len, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ss, bp_m(c, BP_M_11));
    c->di = les(m, c, c->ss, bp_m(c, BP_M_0F));
    c->di = add16(c, c->di, c->ax);
    push_far(m, c, c->es, c->di);
    if (add_delta) {
        c->es = dst_seg;
        c->di = add16(c, dst_off, delta);
    } else {
        c->di = dst_off;
    }
    push_far(m, c, dst_seg, c->di);
    c->ax = len;
    push16(m, c, c->ax);
    return call_0AF8_1685(m, c, ret_ip);
}

static void ovl_03b9_00a2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0128);

    /* Copy 8 bytes from [bp+0Eh] to [bp-9] and compare with DS:6B0Ah */
    c->di = les(m, c, c->ss, bp_p(c, BP_P_0E));
    push_far(m, c, c->es, c->di);
    c->di = bp_m(c, BP_M_09);
    push_far(m, c, c->ss, c->di);
    c->ax = 8;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x00BC)) return;

    c->di = bp_m(c, BP_M_09);
    push_far(m, c, c->ss, c->di);
    c->di = DS_6B0A;
    push_far(m, c, c->ds, c->di);
    if (!call_0AF8_0C10(m, c, 0x00CB)) return;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        uint8_t b0c = rd8(m, c->ss, bp_p(c, BP_P_0C));
        uint8_t b6b1c = rd8(m, c->ds, DS_6B1C);
        set_al(c, b0c);
        cmp8(c, b0c, b6b1c);
        if (b0c == b6b1c) {
            c->sp = c->bp;
            c->bp = pop16(m, c);
            retf(m, c, 0x0C);
            return;
        }
    }

    /* Call near 048Fh with [bp+6], update DS:6B0Ah and DS:6B1Ch */
    c->di = les(m, c, c->ss, bp_p(c, BP_P_06));
    push_far(m, c, c->es, c->di);
    if (!call_near_048F(m, c, 0x00E2)) return;

    c->di = bp_m(c, BP_M_09);
    push_far(m, c, c->ss, c->di);
    c->di = DS_6B0A;
    push_far(m, c, c->ds, c->di);
    c->ax = 8;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x00F5)) return;

    set_al(c, rd8(m, c->ss, bp_p(c, BP_P_0C)));
    wr8(m, c->ds, DS_6B1C, get_al(c));

    /* Set [bp-21h] = 1 if [bp-9] matches CS:93h or CS:97h, else 0 */
    if (!call_cmp_ss_cs(m, c, 0x0093, 0x010A)) return;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        set_al(c, 1);
    } else {
        if (!call_cmp_ss_cs(m, c, 0x0097, 0x011B)) return;
        set_al(c, /* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c) ? 1 : 0);
    }
    wr8(m, c->ss, bp_m(c, BP_M_21), get_al(c));

    /* Format DS:5376h and build local buffers at [bp-123h] and [bp-128h] */
    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    set_ah(c, 0);
    c->dx = xor16(c, c->dx, c->dx);
    push_far(m, c, c->dx, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = bp_m(c, BP_M_18);
    push_far(m, c, c->ss, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x0140)) return;

    c->di = bp_m(c, BP_M_123);
    push_far(m, c, c->ss, c->di);
    c->di = bp_m(c, BP_M_09);
    push_far(m, c, c->ss, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0150)) return;

    c->di = bp_m(c, BP_M_18);
    push_far(m, c, c->ss, c->di);
    if (!call_0AF8_0B98(m, c, 0x015A)) return;

    c->di = bp_m(c, BP_M_128);
    push_far(m, c, c->ss, c->di);
    c->di = 0x009D;
    push_far(m, c, c->cs, c->di);
    if (!call_0AF8_0B0B(m, c, 0x016A)) return;

    /* Call 0802:0716 with [bp+0Ch], &[bp-0Bh], &[bp-0Fh]; return if [bp-0Bh] == 0 */
    set_al(c, rd8(m, c->ss, bp_p(c, BP_P_0C)));
    push16(m, c, c->ax);
    c->di = bp_m(c, BP_M_0B);
    push_far(m, c, c->ss, c->di);
    c->di = bp_m(c, BP_M_0F);
    push_far(m, c, c->ss, c->di);
    if (!call_0802_0716(m, c, 0x017D)) return;

    {
        uint16_t wm0b = rd16(m, c->ss, bp_m(c, BP_M_0B));
        cmp16(c, wm0b, 0);
        if (wm0b == 0) {
            c->sp = c->bp;
            c->bp = pop16(m, c);
            retf(m, c, 0x0C);
            return;
        }
    }

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, bp_m(c, BP_M_11), c->ax);
    wr8(m, c->ss, bp_m(c, BP_M_22), 0);

    c->di = les(m, c, c->ss, bp_p(c, BP_P_06));
    wr16(m, c->ss, bp_m(c, BP_M_27), c->di);
    wr16(m, c->ss, bp_m(c, BP_M_25), c->es);

    c->ax = rd16(m, c->ss, bp_m(c, BP_M_11));
    c->di = les(m, c, c->ss, bp_m(c, BP_M_0F));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, c->di));
    c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
    wr8(m, c->es, c->di, get_al(c));

    /* Clamp count byte at [bp-27h] to 4 when [bp-9] matches CS:93h and [bp+0Ch] == 1 */
    if (!call_cmp_ss_cs(m, c, 0x0093, 0x01B8)) return;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        uint8_t b0c = rd8(m, c->ss, bp_p(c, BP_P_0C));
        cmp8(c, b0c, 1);
        if (b0c == 1) {
            c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
            uint8_t cnt = rd8(m, c->es, c->di);
            cmp8(c, cnt, 4);
            if (cnt > 4) {
                c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
                wr8(m, c->es, c->di, 4);
            }
        }
    }

    wr16(m, c->ss, bp_m(c, BP_M_11), inc16(c, rd16(m, c->ss, bp_m(c, BP_M_11))));
    c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
    wr8(m, c->es, (uint16_t)(c->di + 1u), 1);
    wr8(m, c->ss, bp_m(c, BP_M_23), 0);

    c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
    set_al(c, rd8(m, c->es, c->di));
    wr8(m, c->ss, bp_m(c, BP_M_28), get_al(c));

    set_al(c, 1);
    cmp8(c, 1, rd8(m, c->ss, bp_m(c, BP_M_28)));
    if (1u <= rd8(m, c->ss, bp_m(c, BP_M_28))) {
        wr8(m, c->ss, bp_m(c, BP_M_12), 1);
        for (;;) {
            uint8_t idx = rd8(m, c->ss, bp_m(c, BP_M_12));
            c->di = load_entry_ptr(m, c, idx);
            if (!copy_from_m0f(m, c, c->es, c->di, 0xFFFA, true, 4, 0x0221)) return;
            wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 4));

            if (!copy_from_m0f(m, c, c->ss, bp_m(c, BP_M_14), 0, false, 2, 0x023D)) return;
            wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 2));

            if (!copy_from_m0f(m, c, c->ss, bp_m(c, BP_M_16), 0, false, 2, 0x0259)) return;
            wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 2));

            if (!call_0AF8_02B8(m, c, 0x0262)) return;
            cmp16(c, c->dx, 0);
            bool ok = ((int16_t)c->dx > 0);
            if (!ok && (int16_t)c->dx >= 0) {
                cmp16(c, c->ax, 0x0F3C);
                ok = (c->ax >= 0x0F3C);
            }

            if (ok) {
                wr8(m, c->ss, bp_m(c, BP_M_23), inc8(c, rd8(m, c->ss, bp_m(c, BP_M_23))));

                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_14)));
                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_16)));
                set_al(c, 1);
                push16(m, c, c->ax);
                set_al(c, rd8(m, c->ss, bp_p(c, BP_P_0A)));
                push16(m, c, c->ax);
                c->di = load_entry_ptr(m, c, rd8(m, c->ss, bp_m(c, BP_M_12)));
                c->di = add16(c, c->di, 0xFFFE);
                push_far(m, c, c->es, c->di);
                if (!call_0464_248E(m, c, 0x029D)) return;

                c->di = load_entry_ptr(m, c, rd8(m, c->ss, bp_m(c, BP_M_12)));
                c->di = les(m, c, c->es, (uint16_t)(c->di - 2u));
                wr16(m, c->ss, bp_m(c, BP_M_2C), c->di);
                wr16(m, c->ss, bp_m(c, BP_M_2A), c->es);

                c->di = les(m, c, c->ss, bp_m(c, BP_M_2C));
                if (!copy_from_m0f(m, c, c->es, c->di, 4, true, 2, 0x02D1)) return;
                wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 2));

                c->di = les(m, c, c->ss, bp_m(c, BP_M_2C));
                if (!copy_from_m0f(m, c, c->es, c->di, 6, true, 2, 0x02F1)) return;
                wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 3));

                c->di = les(m, c, c->ss, bp_m(c, BP_M_2C));
                if (!copy_from_m0f(m, c, c->es, c->di, 9, true, 8, 0x0311)) return;
                wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), 8));

                uint8_t b4a1e = rd8(m, c->ds, DS_4A1E);
                cmp8(c, b4a1e, 0);
                c->di = load_entry_ptr(m, c, rd8(m, c->ss, bp_m(c, BP_M_12)));
                c->di = les(m, c, c->es, (uint16_t)(c->di - 2u));
                c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11u));
                if (b4a1e == 0) {
                    c->ax = shl16(c, c->ax, 1);
                }
                c->ax = dec16(c, c->ax);
                wr16(m, c->ss, bp_m(c, BP_M_20), c->ax);

                uint8_t bm21 = rd8(m, c->ss, bp_m(c, BP_M_21));
                cmp8(c, bm21, 0);
                if (bm21 != 0) {
                    uint8_t bm12 = rd8(m, c->ss, bp_m(c, BP_M_12));
                    cmp8(c, bm12, 1);
                    if (bm12 == 1) {
                        c->ax = rd16(m, c->ss, bp_m(c, BP_M_20));
                        c->ax = inc16(c, c->ax);
                        push16(m, c, c->ax);
                        if (!call_0AF8_023F(m, c, 0x036D)) return;
                        wr16(m, c->ss, bp_m(c, BP_M_1C), c->ax);
                        wr16(m, c->ss, bp_m(c, BP_M_1A), c->dx);

                        c->ax = rd16(m, c->ss, bp_m(c, BP_M_11));
                        c->di = les(m, c, c->ss, bp_m(c, BP_M_0F));
                        c->di = add16(c, c->di, c->ax);
                        push_far(m, c, c->es, c->di);
                        c->di = les(m, c, c->ss, bp_m(c, BP_M_1C));
                        push_far(m, c, c->es, c->di);
                        c->ax = rd16(m, c->ss, bp_m(c, BP_M_20));
                        c->ax = inc16(c, c->ax);
                        push16(m, c, c->ax);
                        if (!call_0AF8_1685(m, c, 0x038C)) return;
                        wr8(m, c->ss, bp_m(c, BP_M_22), 1);
                    } else {
                        c->ax = rd16(m, c->ss, bp_m(c, BP_M_11));
                        c->ax = add16(c, c->ax, rd16(m, c->ss, bp_m(c, BP_M_20)));
                        wr16(m, c->ss, bp_m(c, BP_M_2A), c->ax);
                        c->ax = rd16(m, c->ss, bp_m(c, BP_M_11));
                        uint16_t end_off = rd16(m, c->ss, bp_m(c, BP_M_2A));
                        cmp16(c, c->ax, end_off);
                        if (c->ax <= end_off) {
                            wr16(m, c->ss, bp_m(c, BP_M_1E), c->ax);
                            for (;;) {
                                uint16_t cur = rd16(m, c->ss, bp_m(c, BP_M_1E));
                                c->ax = sub16(c, cur, rd16(m, c->ss, bp_m(c, BP_M_11)));
                                c->di = les(m, c, c->ss, bp_m(c, BP_M_1C));
                                c->di = add16(c, c->di, c->ax);
                                set_dl(c, rd8(m, c->es, c->di));

                                c->ax = rd16(m, c->ss, bp_m(c, BP_M_1E));
                                c->di = les(m, c, c->ss, bp_m(c, BP_M_0F));
                                c->di = add16(c, c->di, c->ax);
                                set_al(c, rd8(m, c->es, c->di));
                                set_al(c, xor8(c, get_al(c), get_dl(c)));
                                set_dl(c, get_al(c));

                                c->ax = rd16(m, c->ss, bp_m(c, BP_M_1E));
                                c->di = les(m, c, c->ss, bp_m(c, BP_M_0F));
                                c->di = add16(c, c->di, c->ax);
                                wr8(m, c->es, c->di, get_dl(c));

                                c->ax = rd16(m, c->ss, bp_m(c, BP_M_1E));
                                uint16_t stop = rd16(m, c->ss, bp_m(c, BP_M_2A));
                                cmp16(c, c->ax, stop);
                                if (c->ax == stop) break;
                                wr16(m, c->ss, bp_m(c, BP_M_1E), inc16(c, c->ax));
                            }
                        }
                    }
                }

                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_0D)));
                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_0F)));
                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_11)));
                set_al(c, rd8(m, c->ss, bp_p(c, BP_P_0A)));
                push16(m, c, c->ax);
                set_al(c, 0);
                push16(m, c, c->ax);
                c->di = load_entry_ptr(m, c, rd8(m, c->ss, bp_m(c, BP_M_12)));
                push16(m, c, rd16(m, c->es, c->di));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di - 2u)));
                if (!call_0464_02A5(m, c, 0x0405)) return;

                set_al(c, rd8(m, c->ss, bp_p(c, BP_P_0A)));
                set_al(c, and8(c, get_al(c), 1));
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) > 0) {
                    uint8_t b4a1e_2 = rd8(m, c->ds, DS_4A1E);
                    cmp8(c, b4a1e_2, 0);
                    if (b4a1e_2 != 0) {
                        c->di = DS_0C6C;
                        push_far(m, c, c->ds, c->di);
                        c->di = DS_0C7C;
                        push_far(m, c, c->ds, c->di);
                        c->ax = xor16(c, c->ax, c->ax);
                        push16(m, c, c->ax);
                        set_al(c, 0);
                        push16(m, c, c->ax);
                        c->di = load_entry_ptr(m, c, rd8(m, c->ss, bp_m(c, BP_M_12)));
                        push16(m, c, rd16(m, c->es, c->di));
                        push16(m, c, rd16(m, c->es, (uint16_t)(c->di - 2u)));
                        if (!call_0464_1E5C(m, c, 0x043F)) return;
                    }
                }

                c->ax = rd16(m, c->ss, bp_m(c, BP_M_20));
                c->ax = inc16(c, c->ax);
                wr16(m, c->ss, bp_m(c, BP_M_11), add16(c, rd16(m, c->ss, bp_m(c, BP_M_11)), c->ax));
            }

            {
                uint8_t bm12 = rd8(m, c->ss, bp_m(c, BP_M_12));
                uint8_t bm28 = rd8(m, c->ss, bp_m(c, BP_M_28));
                set_al(c, bm12);
                cmp8(c, bm12, bm28);
                if (bm12 == bm28) break;
                wr8(m, c->ss, bp_m(c, BP_M_12), inc8(c, bm12));
            }
        }
    }

    set_al(c, rd8(m, c->ss, bp_m(c, BP_M_23)));
    c->di = les(m, c, c->ss, bp_m(c, BP_M_27));
    wr8(m, c->es, c->di, get_al(c));

    {
        uint8_t bm21 = rd8(m, c->ss, bp_m(c, BP_M_21));
        cmp8(c, bm21, 0);
        if (bm21 != 0) {
            uint8_t bm22 = rd8(m, c->ss, bp_m(c, BP_M_22));
            cmp8(c, bm22, 0);
            if (bm22 != 0) {
                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_1A)));
                push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_1C)));
                c->ax = rd16(m, c->ss, bp_m(c, BP_M_20));
                c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                if (!call_0AF8_0254(m, c, 0x0476)) return;
            }
        }
    }

    push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_0D)));
    push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_0F)));
    push16(m, c, rd16(m, c->ss, bp_m(c, BP_M_0B)));
    if (!call_0AF8_0254(m, c, 0x0484)) return;

    if (!call_0899_0104(m, c, 0x0489)) return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_load_picture_bitmap_set, 0x00A2u, ovl_03b9_00a2)
