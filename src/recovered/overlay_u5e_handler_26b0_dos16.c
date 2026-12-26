/* OVL_005E_26B0, GAME.OVR unit 5Eh [26B0h,2879h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(263D)
DOS16_CALL_FAR(00BA, 1892)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 1A29)

/* Push the far pointer stored in the frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL, value; PUSH AX (preserves AH). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 6);

    push_frame_pointer(m, c, 0x0E);
    push_frame_pointer(m, c, 0x0A);
    if (!call_near_263D(m, c, 0x26C6))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 4), 0x0A);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0x0D);

    c->di = les(m, c, c->ds, 0x6E36);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11));
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);

    uint8_t mode = rd8(m, c->ds, 0x4A1E);
    cmp8(c, mode, 1);
    if (mode == 1) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 6));
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
        wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x06));
    uint8_t kind = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    set_al(c, kind);

    bool is_group1 = false;
    cmp8(c, kind, 0x09);
    if (kind == 0x09) {
        is_group1 = true;
    } else {
        cmp8(c, kind, 0x15);
        if (kind == 0x15) {
            is_group1 = true;
        } else {
            cmp8(c, kind, 0x1C);
            if (kind == 0x1C) {
                is_group1 = true;
            } else {
                cmp8(c, kind, 0x1F);
                if (kind == 0x1F) {
                    is_group1 = true;
                } else {
                    cmp8(c, kind, 0x49);
                    if (kind == 0x49)
                        is_group1 = true;
                }
            }
        }
    }

    if (is_group1) {
        uint8_t v = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        set_al(c, v);
        set_al(c, shr8(c, get_al(c), 1));
        if ((v & 1) != 0) {
            bool is_3_or_5 = false;
            v = rd8(m, c->ss, (uint16_t)(c->bp - 3));
            cmp8(c, v, 3);
            if (v == 3) {
                is_3_or_5 = true;
            } else {
                v = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                cmp8(c, v, 5);
                if (v == 5)
                    is_3_or_5 = true;
            }
            if (is_3_or_5) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                push_al(m, c, 1);
                push_al(m, c, 0);
                v = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                cmp8(c, v, 5);
                set_al(c, 0);
                if (v == 5)
                    c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                if (!call_00BA_1892(m, c, 0x273E))
                    return false;
            } else {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                push_al(m, c, 0);
                push_al(m, c, 0);
                v = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                cmp8(c, v, 7);
                set_al(c, 0);
                if (v == 7)
                    c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                if (!call_00BA_1892(m, c, 0x275C))
                    return false;
            }
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            cwd(c);
            c->cx = 4;
            idiv16(c, c->cx);
            uint16_t tmp = c->dx;
            c->dx = c->ax;
            c->ax = tmp;
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, c->dx);
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = shr16(c, c->ax, 1);
            c->ax = shr16(c, c->ax, 1);
            push16(m, c, c->ax);
            push_al(m, c, 0);
            push_al(m, c, 0);
            if (!call_00BA_1892(m, c, 0x2789))
                return false;
        }
    } else {
        bool is_group2 = false;
        cmp8(c, kind, 0x02);
        if (kind == 0x02) {
            is_group2 = true;
        } else {
            cmp8(c, kind, 0x07);
            if (kind == 0x07) {
                is_group2 = true;
            } else {
                cmp8(c, kind, 0x14);
                if (kind == 0x14)
                    is_group2 = true;
            }
        }
        if (is_group2) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 3);
            push16(m, c, c->ax);
            if (!call_00BA_19DE(m, c, 0x27A6))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 4);
            wr8(m, c->ss, (uint16_t)(c->bp - 4), 0x32);
        } else {
            bool is_group3 = false;
            cmp8(c, kind, 0x55);
            if (kind == 0x55) {
                is_group3 = true;
            } else {
                cmp8(c, kind, 0x56);
                if (kind == 0x56)
                    is_group3 = true;
            }
            if (is_group3) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, 4);
                push16(m, c, c->ax);
                if (!call_00BA_19DE(m, c, 0x27C6))
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - 2), 4);
                wr8(m, c->ss, (uint16_t)(c->bp - 4), 0x32);
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x06));
                uint8_t k2 = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
                cmp8(c, k2, 0x2F);
                if (k2 == 0x2F)
                    wr8(m, c->ss, (uint16_t)(c->bp - 1),
                        inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1))));

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, 7);
                push16(m, c, c->ax);
                push_al(m, c, 0);
                push_al(m, c, 0);
                push_al(m, c, 0);
                if (!call_00BA_1892(m, c, 0x27F4))
                    return false;

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, 7);
                push16(m, c, c->ax);
                push_al(m, c, 1);
                push_al(m, c, 1);
                push_al(m, c, 0);
                if (!call_00BA_1892(m, c, 0x280B))
                    return false;

                wr8(m, c->ss, (uint16_t)(c->bp - 2), 2);
                wr8(m, c->ss, (uint16_t)(c->bp - 4), 0x14);
            }
        }
    }

    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_08AE_01A5(m, c, 0x281B))
        return false;

    push16(m, c, rd16(m, c->ds, 0x2620));
    if (!call_08AE_00DC(m, c, 0x2824))
        return false;

    push_frame_pointer(m, c, 0x0E);
    if (!call_03E0_005C(m, c, 0x282F))
        return false;
    push16(m, c, c->ax);

    push_frame_pointer(m, c, 0x0E);
    if (!call_03E0_0061(m, c, 0x283B))
        return false;
    push16(m, c, c->ax);

    push_frame_pointer(m, c, 0x0A);
    if (!call_03E0_005C(m, c, 0x2847))
        return false;
    push16(m, c, c->ax);

    push_frame_pointer(m, c, 0x0A);
    if (!call_03E0_0061(m, c, 0x2853))
        return false;
    push16(m, c, c->ax);

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    if (!call_00BA_1A29(m, c, 0x2861))
        return false;

    push16(m, c, rd16(m, c->ds, 0x262C));
    if (!call_08AE_00DC(m, c, 0x286A))
        return false;

    c->ax = 0x000A;
    push16(m, c, c->ax);
    return call_08AE_01A5(m, c, 0x2873);
}

static void ovl_005e_26b0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_ovl_005e_26b0, 0x26B0u, ovl_005e_26b0)
