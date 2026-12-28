/* OVL_0038_170B, GAME.OVR unit 38h [170Bh,171Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1545)

enum { ARG_REC = 0x000C, VALUE_BYTE = 0xFE };

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC)));
    set_al(c, VALUE_BYTE);
    push16(m, c, c->ax);
    return call_near_1545(m, c, 0x171B);
}

static void ovl_0038_170b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_poison_worker_wrapper_mode_feh, 0x170Bu, ovl_0038_170b)
