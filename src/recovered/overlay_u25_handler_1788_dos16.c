/* OVL_0025_1788, GAME.OVR unit 25h [1788h,1815h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(156D)
DOS16_CALL_FAR(03C5, 0034)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_STR_29 = 0x29,
    LOC_STR_129 = 0x129,
    LOC_RESULT = 0x12A,
    LOC_BUF_153 = 0x153
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_les_arg(machine *m, cpu *c, uint16_t arg_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_off));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static void push_arg_byte(machine *m, cpu *c, uint16_t arg_off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    push16(m, c, c->ax);
}

static bool copy_arg_str(machine *m, cpu *c, uint16_t arg_off, uint16_t dst_neg,
                         uint16_t len, uint16_t ret_ip)
{
    push_les_arg(m, c, arg_off);
    push_ss_local(m, c, dst_neg);
    c->ax = len;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    if (!copy_arg_str(m, c, 0x2A, LOC_STR_29, 0x28, 0x17A2))
        return false;
    if (!copy_arg_str(m, c, 0x26, LOC_STR_129, 0xFF, 0x17B6))
        return false;

    push_ss_local(m, c, LOC_STR_129);
    push_ss_local(m, c, LOC_BUF_153);
    if (!call_near_156D(m, c, 0x17C6))
        return false;

    push_ss_local(m, c, LOC_STR_29);
    push_ss_local(m, c, LOC_STR_129);
    push_arg_byte(m, c, 0x24);
    push_arg_byte(m, c, 0x22);
    push_arg_byte(m, c, 0x20);
    push_arg_byte(m, c, 0x1E);
    push_arg_byte(m, c, 0x1C);
    push_arg_byte(m, c, 0x1A);
    push_arg_byte(m, c, 0x18);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x16)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x14)));
    push_arg_byte(m, c, 0x12);
    push_les_arg(m, c, 0x0E);
    push_les_arg(m, c, 0x0A);
    push_les_arg(m, c, 0x06);
    if (!call_03C5_0034(m, c, 0x180B))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_RESULT), get_al(c));
    return true;
}

static void ovl_0025_1788(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0154);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x28);
}

DOS16_HANDLER(pr_ovl_0025_1788, 0x1788u, ovl_0025_1788)
