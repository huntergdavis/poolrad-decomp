/* OVL_009E_0E2E: GAME.OVR 9Eh [0E2Eh,0E52h). Count, range and roll latch:
 * docs/re/U9E_ENTRY9_ROLL_LATCH_0E2E.md. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_NEAR(0DE3)

enum { ARG_RANGE = 6, ARG_COUNT = 8 };

static void roll_and_latch(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp + ARG_COUNT));
    wr8(m, c->ds, PR_DAMAGE_DICE_COUNT, count);

    /* Both arguments retain the incoming AH. The latch may alias the range. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COUNT)));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_RANGE)));
    push16(m, c, c->ax);
    if (!call_near_0DE3(m, c, 0x0E46))
        return;

    /* The local copy remains visible in stack memory after the return. */
    const uint16_t local_result = (uint16_t)(c->bp - 1);
    wr8(m, c->ss, local_result, get_al(c));
    set_al(c, rd8(m, c->ss, local_result));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_latch_dice_count_and_roll, 0x0E2E, roll_and_latch)
