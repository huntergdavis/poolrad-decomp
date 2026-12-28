/* OVL_0016_0042, GAME.OVR unit 16h [0042h,00ACh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(007C, 004D)
DOS16_CALL_FAR(0899, 0000)

enum {
    BP_MINUS_3 = 0x0003u
};

static bool push_args_and_call_0af8_0709(
    machine *m, cpu *c,
    uint16_t ss_off, uint16_t cs_off,
    uint16_t ret_0af8, uint16_t ret_0709)
{
    /* Push AX (with AL set to 0x0E), SS:ss_off, and CS:cs_off; 0AF8:0B0B pops 4 bytes and 0709:0BF5 pops 6 bytes. */
    set_al(c, 0x0Eu);
    push16(m, c, c->ax);
    c->di = ss_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_0af8)) return false;
    return call_0709_0BF5(m, c, ret_0709);
}

static void ovl_0016_0042(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0028u);

    /* Skip the loop and 0899:0000 when word [bp + 6] is 0. */
    uint16_t arg_w = rd16(m, c->ss, (uint16_t)(c->bp + 6u));
    cmp16(c, arg_w, 0u);
    if (arg_w > 0u) {
        wr8(m, c->ss, (uint16_t)(c->bp - BP_MINUS_3), 0u);
        uint8_t bp_m3;
        do {
            /* Call 0AF8:0B0B and 0709:0BF5 with SS:[bp - 0x20] and CS:0x0000. */
            if (!push_args_and_call_0af8_0709(
                    m, c, (uint16_t)(c->bp - 0x20u), 0x0000u, 0x0064u, 0x0069u)) {
                return;
            }

            /* If byte [0x49D0] is nonzero, call 007C:004D and copy [0x557D] to [bp - 3];
             * otherwise store 1 at [bp - 3] and call 0AF8:0B0B / 0709:0BF5 with SS:[bp - 0x28] and CS:0x001D. */
            uint8_t ds_49d0 = rd8(m, c->ds, 0x49D0u);
            cmp8(c, ds_49d0, 0u);
            if (ds_49d0 != 0u) {
                if (!call_007C_004D(m, c, 0x0075u)) return;
                set_al(c, rd8(m, c->ds, 0x557Du));
                wr8(m, c->ss, (uint16_t)(c->bp - BP_MINUS_3), get_al(c));
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - BP_MINUS_3), 1u);
                if (!push_args_and_call_0af8_0709(
                        m, c, (uint16_t)(c->bp - 0x28u), 0x001Du, 0x0093u, 0x0098u)) {
                    return;
                }
            }

            /* Repeat while byte [bp - 3] is still 0. */
            bp_m3 = rd8(m, c->ss, (uint16_t)(c->bp - BP_MINUS_3));
            cmp8(c, bp_m3, 0u);
        } while (bp_m3 == 0u);

        if (!call_0899_0000(m, c, 0x00A3u)) return;
    }

    /* Load word [bp - 2] into AX, restore frame, and return popping 2 bytes. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 2u));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_heap_error_hook, 0x0042u, ovl_0016_0042)
