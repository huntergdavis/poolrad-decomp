/* OVL_0020_0000, GAME.OVR unit 20h [0000h,0355h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0A76)
DOS16_CALL_FAR(0AF8, 0A5B)

/* Stack frame offsets. */
enum {
    ARG_OUT_32  = 0x006,
    LOC_PTR     = 0x004,
    LOC_IDX     = 0x005,
    LOC_TOTAL   = 0x009,
    LOC_SAVED   = 0x00D,
    LOC_ITEM    = 0x011,
    LOC_COUNT   = 0x012,
    FRAME_SIZE  = 0x012
};

/* Global addresses in DS. */
enum {
    DS_443A = 0x443A,
    DS_49D6 = 0x49D6,
    DS_5D92 = 0x5D92,
    DS_5D96 = 0x5D96,
    DS_5D98 = 0x5D98,
    DS_5D9A = 0x5D9A,
    DS_5D9C = 0x5D9C,
    DS_67F4 = 0x67F4,
    DS_67F8 = 0x67F8,
    DS_67FC = 0x67FC,
    DS_6800 = 0x6800,
    DS_6804 = 0x6804,
    DS_6808 = 0x6808,
    DS_680C = 0x680C,
    DS_6810 = 0x6810,
    DS_6812 = 0x6812,
    DS_84D4 = 0x84D4,
    DS_84D5 = 0x84D5
};

static void push_fp(machine *m, cpu *c, uint16_t disp)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - disp + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - disp)));
}

static void add_total(machine *m, cpu *c, uint16_t lo, uint16_t hi)
{
    uint16_t t_lo = add16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL)), lo);
    uint16_t t_hi = adc16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2)), hi);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL), t_lo);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2), t_hi);
}

static bool div_and_add(machine *m, cpu *c, uint16_t ds_off, uint16_t divisor, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ds, ds_off);
    c->dx = rd16(m, c->ds, (uint16_t)(ds_off + 2));
    c->cx = divisor;
    c->bx = xor16(c, c->bx, c->bx);
    if (!call_0AF8_0A76(m, c, ret_ip))
        return false;
    add_total(m, c, c->ax, c->dx);
    return true;
}

static bool mul_and_add(machine *m, cpu *c, uint16_t ds_off, uint16_t factor, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ds, ds_off);
    c->dx = rd16(m, c->ds, (uint16_t)(ds_off + 2));
    c->cx = factor;
    c->bx = xor16(c, c->bx, c->bx);
    if (!call_0AF8_0A5B(m, c, ret_ip))
        return false;
    add_total(m, c, c->ax, c->dx);
    return true;
}

static bool clone_item(machine *m, cpu *c, bool has_prev,
                       uint16_t r_alloc, uint16_t r_442, uint16_t r_copy)
{
    if (has_prev) {
        c->ax = rd16(m, c->ds, DS_6810);
        c->dx = rd16(m, c->ds, DS_6812);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2), c->dx);
    }

    c->ax = 0x3F; push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, r_alloc)) return false;
    wr16(m, c->ds, DS_6810, c->ax);
    wr16(m, c->ds, DS_6812, c->dx);

    push_fp(m, c, LOC_PTR);
    push_fp(m, c, LOC_ITEM);
    push_byte_arg(m, c, 0); push_byte_arg(m, c, 0); push_byte_arg(m, c, 0); push_byte_arg(m, c, 0);
    if (!call_00BA_0442(m, c, r_442)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_ITEM));
    push16(m, c, c->es); push16(m, c, c->di);
    c->di = les(m, c, c->ds, DS_6810);
    push16(m, c, c->es); push16(m, c, c->di);
    c->ax = 0x3F; push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, r_copy)) return false;

    c->di = les(m, c, c->ds, DS_6810);
    wr8(m, c->es, (uint16_t)(c->di + 0x34), 0);

    if (has_prev) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2));
    } else {
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = c->ax;
    }
    c->di = les(m, c, c->ds, DS_6810);
    wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
    return true;
}

static bool collect_from_party(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2), c->ax);
    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2)));
        if (c->ax == 0)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM + 2), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
        bool valid = (cmp8(c, b10e, 1), b10e == 1);
        if (valid) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, b10c, 3);
            valid = (b10c != 3);
        }

        if (valid) {
            wr8(m, c->ds, DS_443A, 1);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
            for (;;) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                c->di = add16(c, c->di, c->ax);
                c->cx = rd16(m, c->es, (uint16_t)(c->di + 0x88));
                c->bx = xor16(c, c->bx, c->bx);
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                cbw(c);
                c->di = shl16(c, c->ax, 1);
                c->di = shl16(c, c->di, 1);
                uint16_t g = (uint16_t)(c->di + DS_67F4);
                wr16(m, c->ds, g, add16(c, rd16(m, c->ds, g), c->cx));
                wr16(m, c->ds, (uint16_t)(g + 2), adc16(c, rd16(m, c->ds, (uint16_t)(g + 2)), c->bx));
                uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
                cmp8(c, idx, 6);
                if (idx == 6) break;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = c->ax;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBA)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            mul16(c, c->dx);
            cwd(c);
            c->cx = c->ax;
            c->bx = c->dx;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xB8));
            c->dx = xor16(c, c->dx, c->dx);
            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL)));
            c->dx = adc16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2)));
            c->ax = add16(c, c->ax, c->cx);
            c->dx = adc16(c, c->dx, c->bx);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2), c->dx);

            c->di = les(m, c, c->ds, DS_49D6);
            if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x5C6)), 1),
                rd16(m, c->es, (uint16_t)(c->di + 0x5C6)) != 1) {
                for (;;) {
                    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM));
                    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM + 2)));
                    if (c->ax == 0)
                        break;

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_ITEM));
                    bool take = (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x3A)), 0),
                                 rd16(m, c->es, (uint16_t)(c->di + 0x3A)) > 0);
                    if (!take) {
                        uint8_t cnt = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
                        cmp8(c, cnt, 8);
                        if (cnt < 8) {
                            push_byte_arg(m, c, 1); push_byte_arg(m, c, 0x0A);
                            if (!call_00B0_0048(m, c, 0x0133)) return false;
                            cmp8(c, get_al(c), 3);
                            take = (get_al(c) <= 3);
                        }
                    }

                    if (take) {
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT),
                            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT))));
                        c->ax = rd16(m, c->ds, DS_6810);
                        c->ax = or16(c, c->ax, rd16(m, c->ds, DS_6812));
                        if (c->ax == 0) {
                            if (!clone_item(m, c, false, 0x014F, 0x0173, 0x0187)) return false;
                        } else {
                            if (!clone_item(m, c, true, 0x01B6, 0x01DA, 0x01EE)) return false;
                        }
                    }

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_ITEM));
                    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
                    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
                    wr16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM), c->ax);
                    wr16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM + 2), c->dx);
                }
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    uint8_t b84d4 = rd8(m, c->ds, DS_84D4);
    cmp8(c, b84d4, 0);
    if (b84d4 != 0) {
        c->di = les(m, c, c->ds, DS_49D6);
        if (cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x5CC)), 0),
            rd16(m, c->es, (uint16_t)(c->di + 0x5CC)) != 0) {
            c->di = les(m, c, c->ds, DS_5D92);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x73)));
            cbw(c);
            c->dx = 0x64;
            mul16(c, c->dx);
            cwd(c);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_32));
            wr16(m, c->es, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
            return true;
        }
    }

    if (!collect_from_party(m, c))
        return false;

    if (!div_and_add(m, c, DS_67F4, 0x00C8, 0x0244)) return false;
    if (!div_and_add(m, c, DS_67F8, 0x0014, 0x025B)) return false;
    if (!div_and_add(m, c, DS_67FC, 0x0002, 0x0272)) return false;
    add_total(m, c, rd16(m, c->ds, DS_6800), rd16(m, c->ds, DS_6800 + 2));
    if (!mul_and_add(m, c, DS_6804, 0x0005, 0x0296)) return false;
    if (!mul_and_add(m, c, DS_6808, 0x00FA, 0x02AD)) return false;
    if (!mul_and_add(m, c, DS_680C, 0x0898, 0x02C4)) return false;

    c->ax = rd16(m, c->ds, DS_6810);
    c->dx = rd16(m, c->ds, DS_6812);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2)));
        if (c->ax == 0)
            break;

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2));
        bool same = false;
        cmp16(c, c->dx, rd16(m, c->ds, DS_5D9C));
        if (c->dx == rd16(m, c->ds, DS_5D9C)) {
            cmp16(c, c->ax, rd16(m, c->ds, DS_5D9A));
            same = (c->ax == rd16(m, c->ds, DS_5D9A));
        }
        if (same)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SAVED));
        int8_t b32 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x32));
        cmp8(c, (uint8_t)b32, 0);
        if (b32 > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SAVED));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
            cbw(c);
            c->dx = 0x190;
            mul16(c, c->dx);
            cwd(c);
            add_total(m, c, c->ax, c->dx);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_SAVED));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED + 2), c->dx);
    }

    set_al(c, rd8(m, c->ds, DS_84D5));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ds, DS_49D6);
    c->ax = sub16(c, rd16(m, c->es, (uint16_t)(c->di + 0x67C)), c->dx);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_TOTAL + 2));
    if (!call_0AF8_0A76(m, c, 0x0345)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_32));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
    return true;
}

static void ovl_0020_0000(machine *m, cpu *c)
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

DOS16_HANDLER(pr_collect_treasure_and_compute_post_combat_value, 0x0000u, ovl_0020_0000)
