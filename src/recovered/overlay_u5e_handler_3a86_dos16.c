/* OVL_005E_3A86, GAME.OVR unit 5Eh [3A86h,3B79h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_NEAR(1884)
DOS16_CALL_FAR(00BA, 2637)

/* Stack frame offsets and DS addresses referenced more than once. */
enum {
    ARG_B6 = 0x06,
    ARG_P8 = 0x08,
    ARG_PC = 0x0C,
    LOC_M1 = 0x01,
    DS_6826 = 0x6826,
    DS_6828 = 0x6828,
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_frame_ptr(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static void push_ds_6826(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, DS_6828));
    push16(m, c, rd16(m, c->ds, DS_6826));
}

static bool call_b0_2a_4a(machine *m, cpu *c, uint16_t ret_ip)
{
    push_frame_ptr(m, c, ARG_PC);
    push_al(m, c, 0x4A);
    push_frame_ptr(m, c, ARG_P8);
    return call_00B0_002A(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    /* Load pointer from DS:[0x65B9 + 4 * es:[di+3]] into DS:0x6826. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_P8));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
    wr16(m, c->ds, DS_6826, c->ax);
    wr16(m, c->ds, DS_6828, c->dx);

    /* Take the second branch only when [bp+6]==0 and both +0x10D bytes are nonzero. */
    bool second = false;
    uint8_t b6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
    cmp8(c, b6, 0);
    if (b6 == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PC));
        uint8_t pc_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, pc_10d, 0);
        if (pc_10d != 0) {
            c->di = les(m, c, c->ds, DS_6826);
            uint8_t p6826_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, p6826_10d, 0);
            if (p6826_10d != 0)
                second = true;
        }
    }

    if (!second) {
        push_ds_6826(m, c);
        push_al(m, c, 0x3A);
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_00B0_002A(m, c, 0x3ADD))
            return false;

        uint8_t b6_after = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
        cmp8(c, b6_after, 0);
        if (b6_after == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_P8));
            wr8(m, c->es, (uint16_t)(c->di + 4), 0);
            return call_b0_2a_4a(m, c, 0x3AFF);
        }
        return true;
    }

    /* Second branch: update bytes on [bp+0xC], call near_1884 and 00BA:2637. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PC));
    wr8(m, c->es, (uint16_t)(c->di + 0x113), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PC));
    wr8(m, c->es, (uint16_t)(c->di + 0x114), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PC));
    wr8(m, c->es, (uint16_t)(c->di + 0x115), 3);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PC));
    wr8(m, c->es, (uint16_t)(c->di + 0x117), 4);

    push_frame_ptr(m, c, ARG_PC);
    push_ds_6826(m, c);
    push_al(m, c, 1);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - LOC_M1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_1884(m, c, 0x3B45))
        return false;

    push_frame_ptr(m, c, ARG_PC);
    if (!call_00BA_2637(m, c, 0x3B50))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_M1), get_al(c));

    c->di = les(m, c, c->ds, DS_6826);
    uint8_t p6826_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, p6826_10d, 0);
    if (p6826_10d == 0)
        return call_b0_2a_4a(m, c, 0x3B73);

    return true;
}

static void ovl_005e_3a86(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_005e_3a86, 0x3A86u, ovl_005e_3a86)
