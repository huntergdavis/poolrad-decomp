/* OVL_005E_2DFA, GAME.OVR unit 5Eh [2DFAh,32E6h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03E0, 003E)
DOS16_CALL_FAR(0899, 0104)
DOS16_CALL_FAR(03DB, 0039)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_NEAR(1085)
DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E8B)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(2C3D)
DOS16_CALL_FAR(03E0, 0034)

/* Stack frame offsets. */
enum {
    ARG_OUT_REC   = 0x006,
    ARG_OUT_OK    = 0x00A,
    ARG_FLAG_0E   = 0x00E,
    ARG_MODE_10   = 0x010,
    ARG_LIMIT_12  = 0x012,
    ARG_TARGET    = 0x014,
    ARG_SRC       = 0x018,
    LOC_MENU_BUF  = 0x029,
    LOC_KEY       = 0x02A,
    LOC_TMP_BUF   = 0x02E,
    LOC_DIR       = 0x02F,
    LOC_SCAN_IDX  = 0x030,
    LOC_SY        = 0x031,
    LOC_SX        = 0x032,
    LOC_Y         = 0x033,
    LOC_X         = 0x034,
    LOC_CELL_HI   = 0x035,
    LOC_CELL_LO   = 0x036,
    LOC_DIST      = 0x038,
    LOC_VALID     = 0x039,
    LOC_COUNT     = 0x03A,
    LOC_HDR_BUF   = 0x04C,
    LOC_NUM_BUF   = 0x139,
    LOC_LONG_BUF  = 0x239,
    FRAME_SIZE    = 0x23A
};

/* Global addresses in DS. */
enum {
    DS_2736 = 0x2736,
    DS_273F = 0x273F,
    DS_2744 = 0x2744,
    DS_65B9 = 0x65B9,
    DS_65BB = 0x65BB,
    DS_66DA = 0x66DA,
    DS_66DB = 0x66DB,
    DS_6715 = 0x6715,
    DS_6716 = 0x6716,
    DS_6718 = 0x6718,
    DS_6E31 = 0x6E31
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool clear_out_rec(machine *m, cpu *c, uint16_t ret_ip)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 7;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, ret_ip);
}

static bool move_and_trace(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    if (!call_03E0_0052(m, c, 0x2E76))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_2736)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_Y),
        add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)), get_al(c)));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_273F)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_X),
        add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)), get_al(c)));

    int8_t y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y));
    cmp8(c, (uint8_t)y, 0);
    if (y < 0) wr8(m, c->ss, (uint16_t)(c->bp - LOC_Y), 0);
    int8_t x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_X));
    cmp8(c, (uint8_t)x, 0);
    if (x < 0) wr8(m, c->ss, (uint16_t)(c->bp - LOC_X), 0);
    y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y));
    cmp8(c, (uint8_t)y, 0x31);
    if (y > 0x31) wr8(m, c->ss, (uint16_t)(c->bp - LOC_Y), 0x31);
    x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_X));
    cmp8(c, (uint8_t)x, 0x18);
    if (x > 0x18) wr8(m, c->ss, (uint16_t)(c->bp - LOC_X), 0x18);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_HI));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_LO));
    if (!call_03E0_003E(m, c, 0x2ED1))
        return false;
    if (!call_0899_0104(m, c, 0x2ED6))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_DIST), 0x00FF);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SY), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SX), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
    if (!call_03E0_005C(m, c, 0x2EF6))
        return false;
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
    if (!call_03E0_0061(m, c, 0x2F02))
        return false;
    push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SY));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SX));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DIST));
    push16(m, c, rd16(m, c->ds, DS_6718));
    push16(m, c, rd16(m, c->ds, DS_6716));
    if (!call_03DB_0039(m, c, 0x2F1F))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 1);
        uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_10));
        cmp8(c, mode, 0);
        if (mode != 0) {
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x17);
            push_byte_arg(m, c, 0x0A);
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
            push_ptr(m, c, c->cs, 0x2DC7);
            if (!call_0AF8_0B0B(m, c, 0x2F46)) return false;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_NUM_BUF));
            c->ax = shr16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_DIST)), 1);
            push16(m, c, c->ax);
            if (!call_00BA_1073(m, c, 0x2F57)) return false;
            if (!call_0AF8_0B98(m, c, 0x2F5C)) return false;
            push_ptr(m, c, c->cs, 0x2DD0);
            if (!call_0AF8_0B98(m, c, 0x2F66)) return false;
            if (!call_0709_0626(m, c, 0x2F6B)) return false;
        }
    } else {
        uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_10));
        cmp8(c, mode, 0);
        if (mode != 0) {
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x17);
            push_byte_arg(m, c, 0x27);
            push_byte_arg(m, c, 0x17);
            if (!call_03F1_0137(m, c, 0x2F84)) return false;
        }
    }
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_DIST),
         shr16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_DIST)), 1));
    return true;
}

static bool resolve_target(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2), c->ax);

    uint8_t valid = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VALID));
    cmp8(c, valid, 0);
    if (valid != 0) {
        uint8_t hi = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_HI));
        cmp8(c, hi, 0);
        if (hi > 0) {
            set_al(c, hi);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_65B9));
            c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_65BB));
            wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2), c->dx);
        } else {
            uint8_t lo = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_LO));
            cmp8(c, lo, 0x1F);
            if (lo == 0x1F) {
                uint8_t cnt = rd8(m, c->ds, DS_6715);
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), cnt);
                cmp8(c, 1, cnt);
                if (1 <= cnt) {
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX), 1);
                    for (;;) {
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->dx = 7;
                        mul16(c, c->dx);
                        c->di = c->ax;
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_66DA)));
                        uint8_t y = rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y));
                        cmp8(c, get_al(c), y);
                        if (get_al(c) == y) {
                            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->dx = 7;
                            mul16(c, c->dx);
                            c->di = c->ax;
                            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_66DB)));
                            uint8_t x = rd8(m, c->ss, (uint16_t)(c->bp - LOC_X));
                            cmp8(c, get_al(c), x);
                            if (get_al(c) == x) {
                                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX)));
                                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                                c->dx = 7;
                                mul16(c, c->dx);
                                c->di = c->ax;
                                c->ax = rd16(m, c->ds, (uint16_t)(c->di + PR_MARKER_CHARACTER_OFF));
                                c->dx = rd16(m, c->ds, (uint16_t)(c->di + PR_MARKER_CHARACTER_SEG));
                                wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET), c->ax);
                                wr16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2), c->dx);
                            }
                        }
                        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX));
                        uint8_t mx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
                        cmp8(c, idx, mx);
                        if (idx == mx)
                            break;
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN_IDX), inc8(c, idx));
                    }
                }
            }
        }
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
    if (c->ax != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
        if (!call_00BA_09E3(m, c, 0x3038))
            return false;
    } else {
        push_byte_arg(m, c, 0x17);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0x26);
        push_byte_arg(m, c, 0x15);
        if (!call_03F1_0137(m, c, 0x304B))
            return false;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_LIMIT_12)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    uint16_t dist = rd16(m, c->ss, (uint16_t)(c->bp - LOC_DIST));
    cmp16(c, c->ax, dist);
    bool invalid = (c->ax < dist);
    if (!invalid) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_LO)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        uint8_t b = rd8(m, c->ds, (uint16_t)(c->di + DS_2744));
        cmp8(c, b, 0xFF);
        invalid = (b == 0xFF);
    }
    if (invalid)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
    if (c->ax != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
        if (!call_near_1085(m, c, 0x3086))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);

        uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_10));
        cmp8(c, mode, 1);
        if (mode == 1) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2));
            bool same = false;
            cmp16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
            if (c->dx == rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2))) {
                cmp16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
                if (c->ax == rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)))
                    same = true;
            }
            if (!same) {
                uint8_t hi = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_HI));
                cmp8(c, hi, 0);
                if (hi == 0) {
                    uint8_t lo = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_LO));
                    cmp8(c, lo, 0x1F);
                    if (lo == 0x1F)
                        same = true;
                }
            }
            if (same) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);
            } else {
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
                if (!call_00BA_2E03(m, c, 0x30C1)) return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
                    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_BUF));
                    if (!call_00BA_2E8B(m, c, 0x30D5)) return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) == 0) {
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);
                    } else {
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
                        push_byte_arg(m, c, 1);
                        if (!call_00BA_2433(m, c, 0x30E7)) return false;
                        set_al(c, or8(c, get_al(c), get_al(c)));
                        if (get_al(c) > 0) {
                            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
                            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
                            if (!call_00BA_2E46(m, c, 0x30F6)) return false;
                            set_al(c, or8(c, get_al(c), get_al(c)));
                            if (get_al(c) == 0)
                                wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);
                        }
                    }
                }
            }
        }
    } else {
        uint8_t f0e = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_0E));
        cmp8(c, f0e, 0);
        if (f0e == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_VALID), 0);
    }
    return true;
}

static bool handle_confirm(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_6716);
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    uint8_t valid = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VALID));
    cmp8(c, valid, 0);
    if (valid != 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
        wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
        wr8(m, c->es, (uint16_t)(c->di + 5), get_al(c));

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
        if (c->ax != 0) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
            wr16(m, c->es, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 2), c->ax);
        }

        uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_10));
        cmp8(c, mode, 1);
        if (mode == 1) {
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC + 2)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SRC)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
            push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2)));
            push16(m, c, rd16(m, c->es, c->di));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_10)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_REC));
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_near_2C3D(m, c, 0x31FA))
                return false;
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
            wr8(m, c->es, c->di, 1);
        }
    }

    valid = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VALID));
    cmp8(c, valid, 0);
    bool fail = (valid == 0);
    if (!fail) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
        uint8_t ok = rd8(m, c->es, c->di);
        cmp8(c, ok, 0);
        fail = (ok == 0);
    }
    if (fail) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
        if (!call_03E0_0034(m, c, 0x321F))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
        wr8(m, c->es, c->di, 0);
        if (!clear_out_rec(m, c, 0x3237))
            return false;
    }
    return true;
}

static bool handle_key(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x0D);
    if (get_al(c) != 0x0D)
        cmp8(c, get_al(c), 0x54);
    if (get_al(c) == 0x0D || get_al(c) == 0x54)
        return handle_confirm(m, c);

    static const uint8_t dir_keys[8] = { 0x48, 0x49, 0x4D, 0x51, 0x50, 0x4F, 0x4B, 0x47 };
    for (uint8_t i = 0; i < 8; i++) {
        cmp8(c, get_al(c), dir_keys[i]);
        if (get_al(c) == dir_keys[i]) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), i);
            return true;
        }
    }

    cmp8(c, get_al(c), 0);
    if (get_al(c) != 0)
        cmp8(c, get_al(c), 0x45);
    if (get_al(c) == 0 || get_al(c) == 0x45) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
        if (!call_03E0_0034(m, c, 0x32A2)) return false;
        if (!clear_out_rec(m, c, 0x32B3)) return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
        wr8(m, c->es, c->di, 0);
        return true;
    }

    cmp8(c, get_al(c), 0x43);
    if (get_al(c) == 0x43) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_Y)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_X)));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 8);
        if (!call_03E0_0052(m, c, 0x32D3)) return false;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), 8);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!clear_out_rec(m, c, 0x2E12))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
    if (!call_03E0_005C(m, c, 0x2E1D))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_Y), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
    if (!call_03E0_0061(m, c, 0x2E2B))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_X), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), 8);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OK));
    wr8(m, c->es, c->di, 0);
    c->di = les(m, c, c->ds, DS_6716);
    wr8(m, c->es, (uint16_t)(c->di + 4), 1);
    c->di = les(m, c, c->ds, DS_6716);
    wr8(m, c->es, (uint16_t)(c->di + 5), 1);

    for (;;) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        push_ptr(m, c, c->cs, 0x2DA7);
        if (!call_0AF8_0DC0(m, c, 0x2E5D))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            return true;

        if (!move_and_trace(m, c))
            return false;
        if (!resolve_target(m, c))
            return false;

        push_ptr(m, c, c->cs, 0x2DD3);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x311D))
            return false;

        uint8_t valid = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VALID));
        cmp8(c, valid, 0);
        if (valid != 0) {
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_NUM_BUF));
            push_ptr(m, c, c->cs, 0x2DDF);
            if (!call_0AF8_0B0B(m, c, 0x3133)) return false;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
            if (!call_0AF8_0B98(m, c, 0x313D)) return false;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
            c->ax = 0x28;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x314B)) return false;
        }

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_BUF));
        push_ptr(m, c, c->cs, 0x2DE7);
        if (!call_0AF8_0B0B(m, c, 0x315A)) return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0);
        push_ptr(m, c, c->ds, DS_6E31);
        if (!call_03C5_002A(m, c, 0x3178))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

        if (!handle_key(m, c))
            return false;
    }
}

static void ovl_005e_2dfa(machine *m, cpu *c)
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

DOS16_HANDLER(pr_run_manual_aim_cursor_loop, 0x2DFAu, ovl_005e_2dfa)
