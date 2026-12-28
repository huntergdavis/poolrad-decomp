/* OVL_0038_12FB, GAME.OVR unit 38h [12FBh,133Fh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(001F)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(00BA, 234A)

/* ovl_0038_12fb has 5 argument words. Three calls; a zero AL
 * after the first or the second skips ahead to the epilogue. The
 * record far pointer (bp+0xE segment, bp+0xC offset) is re-read from the
 * frame before every call. */
static void ovl_0038_12fb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Call 1 (removes 10 bytes): record, 0x32, the byte at es:[di+3],
     * and AX=0x3840. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    set_al(c, 0x32);
    push16(m, c, c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    push16(m, c, c->ax);
    c->ax = 0x3840;
    push16(m, c, c->ax);
    if (!call_near_001F(m, c, 0x1317))
        return;

    /* OR AL,AL; JE jumps to the epilogue when AL is zero. */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        /* Call 2 (removes 8 bytes): record and two words with AL=1. */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
        set_al(c, 1);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        if (!call_00B0_0089(m, c, 0x132C))
            return;

        /* OR AL,AL; JE again skips to the epilogue. */
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            /* Call 3 (removes 4 bytes): the record far pointer. */
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
            if (!call_00BA_234A(m, c, 0x133B))
                return;
        }
    }

    /* POP BP; RETF 0AH. */
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_gated_effect_node_healing_and_notice, 0x12FBu, ovl_0038_12fb)
