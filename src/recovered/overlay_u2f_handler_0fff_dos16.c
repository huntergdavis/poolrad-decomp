/* OVL_002F_0FFF, GAME.OVR unit 2Fh [0FFFh,10AFh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/* PUSH word [off + 2] ; PUSH word [off] -- far pointer, segment word first. */
static void push_far(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* MOV AL,value ; PUSH AX (AH keeps whatever it held). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* The loop 1016..109D over the records linked at +104h. False = a callee never returned. */
static bool scan(machine *m, cpu *c)
{
    for (;;) {
        /* 1016: stop when the pointer in the frame is null */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
        if (c->ax == 0)
            return true;

        /* 1021 / 1030 / 103B / 104A: each failing test jumps to 108A */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t byte13 = rd8(m, c->es, (uint16_t)(c->di + 0x13));
        cmp8(c, byte13, 0);
        if (byte13 == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
            uint8_t byte10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            cmp8(c, byte10e, 0);
            if (byte10e == 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
                uint8_t state = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
                cmp8(c, state, 5);
                if (state == 5) {
                    wr8(m, c->ss, (uint16_t)(c->bp - 6), 1);
                    uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + 6));
                    cmp8(c, arg, 0);
                    if (arg != 0) {
                        /* 1050: record byte +10Ch becomes 4, byte +0Eh behind +108h becomes 0; load the text at 0FF3h, call 00BA:16EC */
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
                        wr8(m, c->es, (uint16_t)(c->di + 0x10C), 4);
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
                        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
                        wr8(m, c->es, (uint16_t)(c->di + 0x0E), 0);

                        push_far(m, c, (uint16_t)(c->bp - 5));
                        c->di = (uint16_t)(c->bp - 0x12);
                        push16(m, c, c->ss);
                        push16(m, c, c->di);
                        c->di = 0x0FF3;
                        push16(m, c, c->cs);
                        push16(m, c, c->di);
                        if (!call_0AF8_0B0B(m, c, 0x107B))
                            return false;
                        push_al(m, c, 0x0A);
                        push_al(m, c, 0x01);
                        if (!call_00BA_16EC(m, c, 0x1086))
                            return false;

                        /* 1086: the byte argument becomes 0, so this happens at most once */
                        wr8(m, c->ss, (uint16_t)(c->bp + 6), 0);
                    }
                }
            }
        }

        /* 108A: take the next pointer from +104h */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);
    }
}

static void ovl_002f_0fff(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);   /* SUB SP,18 sets FLAGS that survive to the first call */

    wr8(m, c->ss, (uint16_t)(c->bp - 6), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);

    if (!scan(m, c))
        return;

    /* 10A0 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_002f_0fff, 0x0FFFu, ovl_002f_0fff)
