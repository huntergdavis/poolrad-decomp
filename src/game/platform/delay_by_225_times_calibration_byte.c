/* RES_0709_0DBE calls CRT Delay with the low word of 225 times the
 * zero-extended byte at DS:49E2. No arguments or scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0A40, 029C)

enum {
    DELAY_SCALE = 0x49E2,
};

static bool delay_scaled(machine *m, cpu *c, uint16_t factor, uint16_t ret_ip)
{
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DELAY_SCALE));
    c->dx = factor;
    mul16(c, c->dx);
    push16(m, c, c->ax);
    return call_0A40_029C(m, c, ret_ip); /* CRT Delay */
}

static void res_0709_0dbe(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!delay_scaled(m, c, 225, 0x0DD1))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_delay_by_225_times_calibration_byte, 0x0DBEu, res_0709_0dbe)
