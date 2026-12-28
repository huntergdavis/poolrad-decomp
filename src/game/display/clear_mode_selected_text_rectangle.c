/* RES_00BA_17E3: Select one of two rectangle clears by testing DS:49F3.
 * No stack arguments. Pass four AX words to the clear routine, replacing
 * only AL each time. The caller does not test or change the returned AX. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:49F3 - byte selecting the first rectangle when equal to five. */

DOS16_CALL_FAR(03F1, 0137)

/* RES_00BA_CLEAR_17E3_CPU documents the clear child and rectangle checks.
 * Each argument sequence has its own return IP even though the target is the same. */
static bool clear_selected_rectangle(machine *m, cpu *c)
{
    uint8_t selector = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, selector, 5);
    if (selector == 5) {
        PUSH_BYTE_ARGS(m, c, 0x17, 0x0A, 0x26, 0x15);
        return call_03F1_0137(m, c, 0x17FE);
    }

    PUSH_BYTE_ARGS(m, c, 0x01, 0x12, 0x26, 0x16);
    return call_03F1_0137(m, c, 0x1811);
}

static void res_00ba_17e3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!clear_selected_rectangle(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_clear_mode_selected_text_rectangle, 0x17E3u, res_00ba_17e3)
