/* OVL_007D_0BB2, GAME.OVR unit 7Dh [0BB2h,0C6Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(09E7)
DOS16_CALL_NEAR(0925)

/* Stack frame offsets relative to BP. */
enum {
    ARG_COUNTER = 0x06,
    LOCAL_SIZE = 0x08,
    LOCAL_INDEX = 0x01,
    LOCAL_VAL = 0x02,
    LOCAL_NODE_SEG = 0x04,
    LOCAL_NODE_OFF = 0x06,
    LOCAL_FLAG = 0x07
};

static bool call_node_helper(machine *m, cpu *c, uint16_t ret_ip, bool use_second)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF)));
    c->di = (uint16_t)(c->bp - LOCAL_FLAG);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (use_second)
        return call_near_0925(m, c, ret_ip);
    return call_near_09E7(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, LOCAL_SIZE);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_COUNTER));
    wr8(m, c->es, c->di, inc8(c, rd8(m, c->es, c->di)));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_COUNTER));
    uint8_t counter = rd8(m, c->es, c->di);
    cmp8(c, counter, 0x0C);
    if (counter < 0x0C) /* 0BC5 JAE 0BCA; 0BC7 JMP 0C64 */
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_COUNTER));
    wr8(m, c->es, c->di, 0);

    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX), 1);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);

    for (;;) { /* 0BE2..0C61 */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
        if (c->ax == 0) /* 0BE8 JE 0C64 */
            return true;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        uint8_t remaining = rd8(m, c->es, (uint16_t)(c->di + 0x2C));
        cmp8(c, remaining, 0);
        if ((int8_t)remaining > 0) { /* 0BF2 JLE 0C4B */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            wr8(m, c->es, (uint16_t)(c->di + 0x2C),
                dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x2C))));

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            remaining = rd8(m, c->es, (uint16_t)(c->di + 0x2C));
            cmp8(c, remaining, 0);
            if (remaining == 0) { /* 0C03 JNE 0C4B */
                wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_FLAG), 1);
                if (!call_node_helper(m, c, 0x0C18, false)) /* 0C14 PUSH CS; 0C15 CALL 09E7 */
                    return false;
                wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), get_al(c));

                uint8_t value = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL));
                cmp8(c, value, 0);
                if (value == 0) { /* 0C1F JNE 0C33 */
                    if (!call_node_helper(m, c, 0x0C30, true)) /* 0C2C PUSH CS; 0C2D CALL 0925 */
                        return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), get_al(c));
                }

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->si = c->ax;
                c->ax = shl16(c, c->ax, 1);
                c->ax = add16(c, c->ax, c->si);
                set_dl(c, get_al(c));

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                wr8(m, c->ds, (uint16_t)(c->di + 0x6DCF), get_dl(c));
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX))));
    }
}

static void ovl_007d_0bb2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_step_party_spell_countdowns_at_tick_threshold, 0x0BB2u, ovl_007d_0bb2)
