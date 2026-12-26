#include "dos16.h"
#define DOS16_SEG_0010 0x2345u
#define DOS16_SEG_0028 0x369Cu
#define DOS16_SEG_002F 0x49F3u
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(0A32, 000B)
DOS16_CALL_FAR(0AF8, 00E9)

static void res_0899_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Copy DS:5373 to DS:5372 and call 08AE:00DC with word at DS:2612 */
    set_al(c, rd8(m, c->ds, 0x5373u));
    wr8(m, c->ds, 0x5372u, get_al(c));
    push16(m, c, rd16(m, c->ds, 0x2612u));
    if (!call_08AE_00DC(m, c, 0x0012u))
        return;

    /* Zero DS:4A03, copy DS:4A1C to DS:4A02, call 0A32:000B with AL=10h and DS:4A02 */
    wr8(m, c->ds, 0x4A03u, 0u);
    set_al(c, rd8(m, c->ds, 0x4A1Cu));
    wr8(m, c->ds, 0x4A02u, get_al(c));
    set_al(c, 0x10u);
    push16(m, c, c->ax);
    c->di = 0x4A02u;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0A32_000B(m, c, 0x002Au))
        return;

    /* Clear AX and call 0AF8:00E9 */
    c->ax = xor16(c, c->ax, c->ax);
    if (!call_0AF8_00E9(m, c, 0x0031u))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_res_0899_0000, 0x0000u, res_0899_0000)
