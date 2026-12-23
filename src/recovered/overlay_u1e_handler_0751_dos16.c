/* OVL_001E_0751, GAME.OVR unit 1Eh [0751h,081Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_global_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
}

static bool call_b0_002a_zero(machine *m, cpu *c, uint8_t tag, uint16_t ret_ip)
{
    push_global_ptr(m, c);
    push_al(m, c, tag);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, ret_ip);
}

static void push_str_copy_args(machine *m, cpu *c, uint16_t dst_off, uint16_t src_cs_off)
{
    c->di = dst_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = src_cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_out = (uint16_t)(c->bp - 4);
    uint16_t loc_unused = (uint16_t)(c->bp - 0x104);
    uint16_t loc_ans = (uint16_t)(c->bp - 0x105);
    uint16_t loc_found = (uint16_t)(c->bp - 0x106);
    uint16_t loc_str1 = (uint16_t)(c->bp - 0x117);
    uint16_t loc_str2 = (uint16_t)(c->bp - 0x118);

    wr8(m, c->ss, loc_found, 0);
    wr8(m, c->ss, loc_unused, 0);
    wr8(m, c->ss, loc_ans, 0x59); /* 'Y' */

    push_global_ptr(m, c);
    push_al(m, c, 0x37);
    c->di = loc_out;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x077C)) /* 0777 */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (!flag_z(c)) /* 077E: je 0785 */
        wr8(m, c->ss, loc_found, 1);

    cmp8(c, rd8(m, c->ss, loc_found), 0);
    if (flag_z(c)) { /* 078A: jne 07A4 */
        push_str_copy_args(m, c, loc_str1, 0x072E);
        if (!call_0AF8_0B0B(m, c, 0x079C)) /* 0797 */
            return false;
        if (!call_near_0013(m, c, 0x07A0)) /* 079D */
            return false;
        wr8(m, c->ss, loc_ans, get_al(c));
    }

    cmp8(c, rd8(m, c->ss, loc_ans), 0x59);
    if (!flag_z(c)) /* 07A9: jne 081A */
        return true;

    push_str_copy_args(m, c, loc_str2, 0x073F);
    if (!call_0AF8_0B0B(m, c, 0x07BB)) /* 07B6 */
        return false;
    c->ax = 0x03E8;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x07C3)) /* 07C0 */
        return false;
    wr8(m, c->ss, loc_ans, get_al(c));

    cmp8(c, rd8(m, c->ss, loc_ans), 0x59);
    if (!flag_z(c)) /* 07CC: jne 081A */
        return true;

    wr8(m, c->ds, 0x681F, 1);
    if (!call_b0_002a_zero(m, c, 0x37, 0x07E9)) /* 07E4 */
        return false;
    if (!call_b0_002a_zero(m, c, 0x16, 0x07FF)) /* 07FA */
        return false;
    if (!call_b0_002a_zero(m, c, 0x0F, 0x0815)) /* 0810 */
        return false;
    wr8(m, c->ds, 0x681F, 0);
    return true;
}

static void ovl_001e_0751(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0118);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_0751, 0x0751u, ovl_001e_0751)
