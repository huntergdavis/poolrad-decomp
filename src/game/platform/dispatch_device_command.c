/* RES_08AE_00DC, START.EXE segment 8AEh [00DCh,017Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(137C)
DOS16_CALL_NEAR(17AE)
DOS16_CALL_NEAR(1742)
DOS16_CALL_NEAR(181A)
DOS16_CALL_NEAR(006C)
DOS16_CALL_NEAR(13B1)

/* DS word and byte addresses tested across calls. */
enum {
    DS_MODE = 0x5372u,
    DS_ACTIVE = 0x5374u,
    ARG_CMD = 6u
};

/* Push AX = 0 and call 17AE, then push AX = 0 and call 1742. */
static bool stop_pair(machine *m, cpu *c, uint16_t ret_17ae, uint16_t ret_1742)
{
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_near_17AE(m, c, ret_17ae))
        return false;
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    return call_near_1742(m, c, ret_1742);
}

static void res_08ae_00dc(machine *m, cpu *c)
{
    uint16_t mode_arg;
    uint16_t active;
    uint16_t cmd;

    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Exit immediately when byte [DS:5372] equals 2. */
    cmp8(c, rd8(m, c->ds, DS_MODE), 2u);
    if (rd8(m, c->ds, DS_MODE) != 2u) {
        /* Call 137C when word [DS:5374] is greater than 0. */
        active = rd16(m, c->ds, DS_ACTIVE);
        cmp16(c, active, 0u);
        if (active > 0u) {
            if (!call_near_137C(m, c, 0x00F4u))
                return;
        }

        /* Dispatch on word [BP+6]. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_CMD));
        cmd = c->ax;
        cmp16(c, cmd, 0u);
        if (cmd == 0u) {
            if (!stop_pair(m, c, 0x0103u, 0x010Au))
                return;
            c->ax = xor16(c, c->ax, c->ax);
            push16(m, c, c->ax);
            if (!call_near_181A(m, c, 0x0111u))
                return;
        } else {
            cmp16(c, cmd, 1u);
            if (cmd == 1u) {
                c->ax = 1u;
                push16(m, c, c->ax);
                if (!call_near_181A(m, c, 0x0120u))
                    return;
            } else {
                cmp16(c, cmd, 0x00FFu);
                if (cmd == 0x00FFu) {
                    if (!stop_pair(m, c, 0x012Eu, 0x0135u))
                        return;
                } else {
                    /* Otherwise re-read byte [DS:5372] into AL. */
                    set_al(c, rd8(m, c->ds, DS_MODE));
                    mode_arg = get_al(c);
                    cmp8(c, (uint8_t)mode_arg, 1u);
                    if ((uint8_t)mode_arg == 1u) {
                        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_CMD));
                        c->ax = dec16(c, c->ax);
                        push16(m, c, c->ax);
                        if (!call_near_1742(m, c, 0x0147u))
                            return;
                    } else {
                        cmp8(c, (uint8_t)mode_arg, 0u);
                        if ((uint8_t)mode_arg == 0u) {
                            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_CMD));
                            c->ax = dec16(c, c->ax);
                            push16(m, c, c->ax);
                            if (!call_near_17AE(m, c, 0x0156u))
                                return;
                        }
                    }
                }
            }
        }

        /* Re-read word [DS:5374]; if > 0, call 006C(10), 17AE(0), 1742(0), 13B1(). */
        active = rd16(m, c->ds, DS_ACTIVE);
        cmp16(c, active, 0u);
        if (active > 0u) {
            c->ax = 0x000Au;
            push16(m, c, c->ax);
            if (!call_near_006C(m, c, 0x0165u))
                return;
            if (!stop_pair(m, c, 0x016Cu, 0x0173u))
                return;
            if (!call_near_13B1(m, c, 0x0177u))
                return;
        }
    }

    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_dispatch_device_command, 0x00DCu, res_08ae_00dc)
