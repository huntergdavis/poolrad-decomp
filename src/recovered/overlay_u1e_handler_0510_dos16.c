/* OVL_001E_0510, GAME.OVR unit 1Eh [0510h,072Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_5D92  = 0x5D92,
    DS_BYTE_681F = 0x681F,
    CS_STR_04F8  = 0x04F8,
    CS_STR_0505  = 0x0505,
    FRAME_SZ     = 0x11A,
    ANSWER_YES   = 0x59
};

/* Push the address of local buffer ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Copy a CS string into local buffer ss:(bp - disp). */
static bool copy_cs_str(machine *m, cpu *c, uint16_t disp, uint16_t cs_off, uint16_t ret_ip)
{
    push_local_addr(m, c, disp);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

/* Call 00B0:002A with local pointer [bp - 0x10D], the given key byte, and zero dword. */
static bool call_002a(machine *m, cpu *c, uint8_t key, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x10B)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x10D)));
    set_al(c, key);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, ret_ip);
}

/* Check byte 0x10C in {6, 1} and run the two confirmation prompts. */
static bool confirm_prompts(machine *m, cpu *c, bool *ok)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, b10c, 6);
    bool match = (b10c == 6);
    if (!match) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, b10c, 1);
        match = (b10c == 1);
    }
    if (match)
        wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 1);

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 0x106));
    cmp8(c, flag, 0);
    if (flag == 0) {
        if (!copy_cs_str(m, c, 0x11A, CS_STR_04F8, 0x0569)) {
            *ok = false;
            return false;
        }
        if (!call_near_0013(m, c, 0x056D)) {
            *ok = false;
            return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));
    }

    uint8_t ans = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, ans, ANSWER_YES);
    if (ans != ANSWER_YES) {
        *ok = true;
        return false;
    }

    if (!copy_cs_str(m, c, 0x118, CS_STR_0505, 0x058B)) {
        *ok = false;
        return false;
    }
    c->ax = 0x157C;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x0593)) {
        *ok = false;
        return false;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));

    *ok = true;
    ans = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, ans, ANSWER_YES);
    if (ans != ANSWER_YES)
        return false;
    flag = rd8(m, c->ss, (uint16_t)(c->bp - 0x106));
    cmp8(c, flag, 0);
    return flag != 0;
}

/* Sum weighted signed bytes at offset 0x96[0..7] into [bp - 0x108]. */
static void compute_weight_sum(machine *m, cpu *c)
{
    for (uint8_t i = 0; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x109)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x109), i);
        set_al(c, i);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        c->di = add16(c, c->di, c->ax);
        int8_t val = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x96));
        cmp8(c, (uint8_t)val, 0);
        if (val > 0) {
            uint8_t cur_i = rd8(m, c->ss, (uint16_t)(c->bp - 0x109));
            cmp8(c, cur_i, 2);
            if (cur_i == 2) {
                set_al(c, cur_i);
                cbw(c);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
                c->di = add16(c, c->di, c->ax);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                cbw(c);
                c->dx = c->ax;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x14)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = sub16(c, c->ax, 0x0E);
                mul16(c, c->dx);
                wr8(m, c->ss, (uint16_t)(c->bp - 0x108),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x108)), get_al(c)));
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
                uint8_t b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
                cmp8(c, b14, 0x0F);
                set_al(c, cur_i);
                cbw(c);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
                c->di = add16(c, c->di, c->ax);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
                if (b14 > 0x0F) {
                    cbw(c);
                    c->ax = shl16(c, c->ax, 1);
                }
                wr8(m, c->ss, (uint16_t)(c->bp - 0x108),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x108)), get_al(c)));
            }
        }

        uint8_t cur_i = rd8(m, c->ss, (uint16_t)(c->bp - 0x109));
        cmp8(c, cur_i, 7);
        if (cur_i == 7)
            break;
    }
}

/* Update record bytes and apply the weighted adjustment to byte 0x32 when byte 0x14 >= 0x0E. */
static void apply_adjustments(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    uint8_t b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0);
    if (b14 > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        uint16_t off14 = (uint16_t)(c->di + 0x14);
        wr8(m, c->es, off14, dec8(c, rd8(m, c->es, off14)));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    uint8_t bb1 = rd8(m, c->es, (uint16_t)(c->di + 0xB1));
    cmp8(c, get_al(c), bb1);
    if (get_al(c) > bb1) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xB1)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = c->ax;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = sub16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x107), get_al(c));
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x107), 0);
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 0x108), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0x0E);
    if (b14 < 0x0E)
        return;

    compute_weight_sum(m, c);

    uint8_t denom = rd8(m, c->ss, (uint16_t)(c->bp - 0x108));
    cmp8(c, denom, 0);
    if (denom > 0) {
        set_al(c, denom);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->cx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x107)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cwd(c);
        idiv16(c, c->cx);
        wr8(m, c->ss, (uint16_t)(c->bp - 0x107), get_al(c));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    b14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, b14, 0x11);
    if (b14 >= 0x11) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
        int8_t b98 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x98));
        cmp8(c, (uint8_t)b98, 0);
        if (b98 <= 0)
            return;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x107)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10D));
    uint16_t off32 = (uint16_t)(c->di + 0x32);
    wr8(m, c->es, off32, sub8(c, rd8(m, c->es, off32), get_al(c)));
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    c->ax = rd16(m, c->ds, DS_PTR_5D92);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10D), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10B), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x104), 0); /* written here, not read here */
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), ANSWER_YES);

    bool ok = true;
    if (!confirm_prompts(m, c, &ok))
        return ok;

    wr8(m, c->ds, DS_BYTE_681F, 1);
    if (!call_002a(m, c, 0x20, 0x05C6))
        return false;
    if (!call_002a(m, c, 0x37, 0x05DC))
        return false;
    wr8(m, c->ds, DS_BYTE_681F, 0);

    apply_adjustments(m, c);
    return true;
}

static void ovl_001e_0510(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_0510, 0x0510u, ovl_001e_0510)
