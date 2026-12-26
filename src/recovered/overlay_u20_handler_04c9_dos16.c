/* OVL_0020_04C9, GAME.OVR unit 20h [04C9h,083Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(0355)
DOS16_CALL_FAR(0078, 002A)

/* Stack frame offsets below bp. */
enum {
    LOC_PTR    = 0x004,
    LOC_STOP   = 0x005,
    FRAME_SIZE = 0x006
};

/* Global addresses in DS. */
enum {
    DS_443B = 0x443B,
    DS_49D6 = 0x49D6,
    DS_49FF = 0x49FF,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_5D96 = 0x5D96,
    DS_5D98 = 0x5D98,
    DS_84D4 = 0x84D4,
    DS_84D5 = 0x84D5,
    DS_84D6 = 0x84D6,
    DS_84D8 = 0x84D8,
    DS_84DA = 0x84DA
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void load_head(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
}

static bool ptr_is_null(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2)));
    return c->ax == 0;
}

static void advance_ptr(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
}

static bool ptr_has_flag13_eq_1(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x13));
    cmp8(c, v, 1);
    return v == 1;
}

static bool call_0000_and_0355(machine *m, cpu *c, uint16_t r1, uint16_t r2)
{
    c->di = DS_84D6;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_near_0000(m, c, r1))
        return false;
    push16(m, c, rd16(m, c->ds, DS_84D8));
    push16(m, c, rd16(m, c->ds, DS_84D6));
    return call_near_0355(m, c, r2);
}

static bool call_0078_on_cur(machine *m, cpu *c, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2));
    wr16(m, c->ds, DS_5D92, c->ax);
    wr16(m, c->ds, DS_5D94, c->dx);
    push_al(m, c, 0);
    push_al(m, c, 1);
    return call_0078_002A(m, c, ret_ip);
}

static void pass1_scan_for_3(machine *m, cpu *c)
{
    load_head(m, c);
    while (!ptr_is_null(m, c) && !ptr_has_flag13_eq_1(m, c)) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, b10c, 3);
        if (b10c == 3)
            wr8(m, c->ds, DS_443B, 1);
        advance_ptr(m, c);
    }
}

static void pass2_update_flags(machine *m, cpu *c)
{
    while (!ptr_is_null(m, c) && !ptr_has_flag13_eq_1(m, c)) {
        bool hit = false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, v, 3);
        if (v == 3) hit = true;
        if (!hit) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, v, 1);
            if (v == 1) hit = true;
        }
        if (!hit) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, v, 0);
            if (v == 0) hit = true;
        }
        if (!hit) {
            c->di = les(m, c, c->ds, DS_49D6);
            uint16_t w5cc = rd16(m, c->es, (uint16_t)(c->di + 0x5CC));
            cmp16(c, w5cc, 1);
            if (w5cc == 1) hit = true;
        }
        if (hit) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            cmp8(c, b10e, 0);
            if (b10e == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
                cmp8(c, b84, 0x80);
                if (b84 < 0x80)
                    wr8(m, c->ds, DS_49FF, 0);
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, v, 1);
        if (v != 1) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, v, 0);
        }
        if (v == 1 || v == 0) {
            wr8(m, c->ds, DS_84DA, 1);
            wr8(m, c->ds, DS_443B, 0);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, b10d, 0);
        if (b10d != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, v, 1);
            if (v == 1)
                wr8(m, c->ds, DS_84D5, inc8(c, rd8(m, c->ds, DS_84D5)));
        } else {
            wr8(m, c->ds, DS_84D5, inc8(c, rd8(m, c->ds, DS_84D5)));
        }

        advance_ptr(m, c);
    }
}

static bool handle_when_84d4_zero(machine *m, cpu *c)
{
    pass2_update_flags(m, c);

    uint8_t b84da = rd8(m, c->ds, DS_84DA);
    cmp8(c, b84da, 0);
    if (b84da != 0) {
        if (!call_0000_and_0355(m, c, 0x0614, 0x0620))
            return false;
    }

    load_head(m, c);
    uint8_t b49ff = rd8(m, c->ds, DS_49FF);
    cmp8(c, b49ff, 0);
    if (b49ff == 0) {
        while (!ptr_is_null(m, c) && !ptr_has_flag13_eq_1(m, c)) {
            uint8_t b443b = rd8(m, c->ds, DS_443B);
            cmp8(c, b443b, 0);
            if (b443b == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
                cmp8(c, get_al(c), 3);
                if (get_al(c) == 3) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                    wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
                } else {
                    cmp8(c, get_al(c), 5);
                    if (get_al(c) == 5) {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                        wr8(m, c->es, (uint16_t)(c->di + 0x10C), 4);
                    } else {
                        cmp8(c, get_al(c), 4);
                        if (get_al(c) == 4) {
                            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                            uint8_t b11b = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
                            cmp8(c, b11b, 0);
                            if (b11b > 0) {
                                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                                wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
                                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                                wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
                            }
                        }
                    }
                }
            } else {
                c->di = les(m, c, c->ds, DS_49D6);
                wr16(m, c->es, (uint16_t)(c->di + 0x58E), 0x0081);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
                cmp8(c, v, 3);
                if (v == 3) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                    wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
                } else {
                    if (!call_0078_on_cur(m, c, 0x06EF))
                        return false;
                }
            }
            advance_ptr(m, c);
        }
        return true;
    }

    load_head(m, c);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 0);
    while (!ptr_is_null(m, c)) {
        uint8_t stop = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP));
        cmp8(c, stop, 0);
        if (stop != 0)
            break;
        if (!ptr_has_flag13_eq_1(m, c)) {
            if (!call_0078_on_cur(m, c, 0x074D))
                return false;
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 1);
        }
        advance_ptr(m, c);
    }

    c->di = les(m, c, c->ds, DS_49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x67C), c->ax);
    return true;
}

static bool handle_when_84d4_nonzero(machine *m, cpu *c)
{
    load_head(m, c);
    while (!ptr_is_null(m, c)) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, b10d, 1);
        if (b10d == 1) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, b10c, 0);
            if (b10c == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
                uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
                cmp8(c, b10e, 1);
                if (b10e != 1) {
                    wr8(m, c->ds, DS_84DA, 1);
                    if (!call_0000_and_0355(m, c, 0x07BA, 0x07C6))
                        return false;
                }
            }
        }
        advance_ptr(m, c);
    }

    load_head(m, c);
    while (!ptr_is_null(m, c)) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, v, 0);
        if (v != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, v, 1);
        }
        if (v == 0 || v == 1) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        v = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, v, 5);
        if (v == 5) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
            wr8(m, c->es, (uint16_t)(c->di + 0x10C), 4);
        }
        advance_ptr(m, c);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_84D5, 0);
    wr8(m, c->ds, DS_49FF, 1);
    wr8(m, c->ds, DS_443B, 0);
    pass1_scan_for_3(m, c);

    uint8_t b84d4 = rd8(m, c->ds, DS_84D4);
    cmp8(c, b84d4, 0);
    if (b84d4 != 0)
        wr8(m, c->ds, DS_49FF, 0);

    wr8(m, c->ds, DS_84DA, 0);
    load_head(m, c);

    b84d4 = rd8(m, c->ds, DS_84D4);
    cmp8(c, b84d4, 0);
    if (b84d4 == 0)
        return handle_when_84d4_zero(m, c);
    return handle_when_84d4_nonzero(m, c);
}

static void ovl_0020_04c9(machine *m, cpu *c)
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

DOS16_HANDLER(pr_ovl_0020_04c9, 0x04C9u, ovl_0020_04c9)
