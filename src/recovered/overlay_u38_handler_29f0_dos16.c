/* UNKNOWN: purpose - OVL_0038_29F0 calls +0000 with 37h and then 34h in AL.
 * All five argument words are unused. After both calls, set DS:6816 to 100
 * only if the byte at DS:682A is zero. No separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

enum {
    DS_6816 = 0x6816,  /* UNKNOWN: DS_6816 - byte set to 100 when DS_682A is zero. */
    DS_682A = 0x682A   /* UNKNOWN: DS_682A - byte tested after the second call. */
};

static void ovl_0038_29f0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Each argument retains the AH live at that call. */
    push_byte_arg(m, c, 0x37);
    /* UNKNOWN: call_near_0000 - receives AX with AL = 37h, then AX with AL = 34h; neither result is tested. */
    if (!call_near_0000(m, c, 0x29FA))
        return;
    push_byte_arg(m, c, 0x34);
    if (!call_near_0000(m, c, 0x2A01))
        return;

    uint8_t gate = rd8(m, c->ds, DS_682A);
    cmp8(c, gate, 0);
    if (gate == 0)
        wr8(m, c->ds, DS_6816, 100);

    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_ovl_0038_29f0, 0x29F0u, ovl_0038_29f0)
