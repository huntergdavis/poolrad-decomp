/* OVL_001C_2B14: ECL clear box, no arguments. Advance the script PC
 * and clear the rectangle (1,1) to (15,15). Set DS:84DE to 1 only
 * after the resident clear routine returns successfully. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 0DD3)

enum {
    ECL_PC = 0x49ED,
    /* UNKNOWN: DS_84DE - byte set after clearing; 2E7D tests it before checking cursor Y */
    DS_84DE = 0x84DE
};

static void ovl_001c_2b14(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    wr16(m, c->ds, ECL_PC, inc16(c, rd16(m, c->ds, ECL_PC)));
    PUSH_BYTE_ARGS(m, c, 1, 1, 15, 15);
    if (!call_0709_0DD3(m, c, 0x2B2C))
        return;
    wr8(m, c->ds, DS_84DE, 1);

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_2b14, 0x2B14u, ovl_001c_2b14)
