/* RES_03F1_02E8, START.EXE segment 3F1h [02E8h,0367h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0137)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0709, 0626)

enum {
    BP_P0E = 0x0E,
    BP_P10 = 0x10,
    BP_P12 = 0x12,
    BP_P14 = 0x14,
    BP_M29 = 0x29
};

static void push_bp_m29_far(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - BP_M29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_args_14_to_0e(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P14)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P12)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P10)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P0E)));
}

static void res_03f1_02e8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2A);

    /* Push far pointer [bp+6], ss:[bp-0x29], and 0x28 to call_0AF8_0B25. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_bp_m29_far(m, c);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0301))
        return;

    /* Push bytes at bp+0x14, bp+0x12, bp+0x10, bp+0x0E to call_near_0137. */
    push_args_14_to_0e(m, c);
    if (!call_near_0137(m, c, 0x0315))
        return;

    /* Push bytes at bp+0x14..bp+0x0C to call_near_0000. */
    push_args_14_to_0e(m, c);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_near_0000(m, c, 0x032D))
        return;

    /* If byte at bp-0x29 is nonzero, compute midpoint and call 0709:0626. */
    uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - BP_M29));
    cmp8(c, len, 0);
    if (len != 0) {
        set_al(c, len);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->cx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P10)));
        cbw(c);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P14)));
        cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        c->ax = sub16(c, c->ax, c->cx);
        cwd(c);
        c->cx = 2;
        idiv16(c, c->cx);
        push16(m, c, c->ax);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P12)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push_bp_m29_far(m, c);
        if (!call_0709_0626(m, c, 0x0361))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_draw_frame_with_optional_centered_caption, 0x02E8u, res_03f1_02e8)
