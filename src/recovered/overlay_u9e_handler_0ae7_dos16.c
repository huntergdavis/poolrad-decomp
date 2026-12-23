/* OVL_009E_0AE7, GAME.OVR unit 9Eh [0AE7h,0C4Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 0070)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0D63)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(1656)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(0DE3)

static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t off)
{
    c->di = (uint16_t)(c->bp - off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool check_2199(machine *m, cpu *c, uint8_t code, uint16_t ret_ip, bool *stop)
{
    push_frame_ptr(m, c, 0x06);
    push_al(m, c, code);
    push_ss_local(m, c, 0x06);
    if (!call_00BA_2199(m, c, ret_ip))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    *stop = (get_al(c) != 0);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x06));
    uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + 0x010D));
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    push_frame_ptr(m, c, 0x06);
    push_al(m, c, 0x08);
    push_ss_local(m, c, 0x02);
    push_ss_local(m, c, 0x01);
    if (!call_03E0_0070(m, c, 0x0B13))
        return false;

    uint8_t local1 = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, local1, 0x1E);
    if (local1 != 0x1E)
        return true;

    static const uint8_t codes[5] = { 0x1E, 0x1F, 0x20, 0x6F, 0x7D };
    static const uint16_t rets[5] = { 0x0B2F, 0x0B49, 0x0B63, 0x0B7D, 0x0B97 };
    for (int i = 0; i < 5; i++) {
        bool stop = false;
        if (!check_2199(m, c, codes[i], rets[i], &stop))
            return false;
        if (stop)
            return true;
    }

    push_frame_ptr(m, c, 0x06);
    push_al(m, c, 0x00);
    push_al(m, c, 0x00);
    if (!call_near_0D63(m, c, 0x0BAE))
        return false;

    uint8_t local7 = get_al(c);
    wr8(m, c->ss, (uint16_t)(c->bp - 7), local7);
    cmp8(c, local7, 0);
    if (local7 != 0) {
        push_frame_ptr(m, c, 0x06);
        push_al(m, c, 0x1E);
        c->ax = 1;
        push16(m, c, c->ax);
        push_al(m, c, 0xFF);
        push_al(m, c, 0x00);
        push_al(m, c, 0x00);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
        push_ss_local(m, c, 0x17);
        c->di = 0x0ABB;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0BE0))
            return false;
        if (!call_near_1656(m, c, 0x0BE4))
            return false;

        push_al(m, c, 0x1E);
        push_frame_ptr(m, c, 0x06);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
        push_al(m, c, 0x00);
        return call_near_0000(m, c, 0x0BFA);
    }

    push_frame_ptr(m, c, 0x06);
    push_al(m, c, 0x1F);
    push_al(m, c, 0x01);
    push_al(m, c, 0x04);
    if (!call_near_0DE3(m, c, 0x0C0F))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0x00);
    push_al(m, c, 0x00);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
    push_ss_local(m, c, 0x23);
    c->di = 0x0ACB;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0C2F))
        return false;
    if (!call_near_1656(m, c, 0x0C33))
        return false;

    push_al(m, c, 0x1F);
    push_frame_ptr(m, c, 0x06);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push_al(m, c, 0x00);
    return call_near_0000(m, c, 0x0C49);
}

static void ovl_009e_0ae7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x24);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_009e_0ae7, 0x0AE7u, ovl_009e_0ae7)
