/* OVL_0031_0FC1, GAME.OVR unit 31h [0FC1h,10BAh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0068, 0098)
DOS16_CALL_FAR(0899, 0104)

/* Stack frame offsets relative to BP. */
enum {
    ARG_PTR = 0x06,
    LOCAL_RESULT = 0x01,
    LOCAL_NODE_SEG = 0x03,
    LOCAL_NODE_OFF = 0x05,
    LOCAL_KEY = 0x06,
    LOCAL_BUF_F = 0x0F,
    LOCAL_BUF_10 = 0x10
};

static bool finish(machine *m, cpu *c)
{
    /* 10AC..10B1 */
    if (!call_0899_0104(m, c, 0x10B1)) /* 10AC LCALL 0899:0104 */
        return false;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT)));
    return true;
}

static bool body(machine *m, cpu *c)
{
    /* 0FC7..0FD4 */
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 0);
    if (!call_0A40_02FD(m, c, 0x0FD0)) /* 0FCB LCALL 0A40:02FD */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) /* 0FD2 JNE 0FD7; 0FD4 JMP 10AC */
        return finish(m, c);

    /* 0FD7..0FED */
    if (!call_0899_0059(m, c, 0x0FDC)) /* 0FD7 LCALL 0899:0059 */
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_KEY), get_al(c));
    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_KEY));
    cmp8(c, key, 0);
    if (key == 0) { /* 0FE3 JNE 0FED */
        if (!call_0899_0059(m, c, 0x0FEA)) /* 0FE5 LCALL 0899:0059 */
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_KEY), get_al(c));
    }

    /* 0FED..0FF2 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_KEY)));
    cmp8(c, get_al(c), 0x32);
    if (get_al(c) == 0x32) { /* 0FF2 JNE 1034 */
        uint8_t toggle = rd8(m, c->ds, 0x6E30);
        cmp8(c, toggle, 0);
        set_al(c, 0);
        if (toggle == 0) /* 0FFB JNE 0FFE */
            c->ax = inc16(c, c->ax);
        wr8(m, c->ds, 0x6E30, get_al(c));

        toggle = rd8(m, c->ds, 0x6E30);
        cmp8(c, toggle, 0);
        if (toggle != 0) { /* 1006 JE 101E */
            c->di = (uint16_t)(c->bp - LOCAL_BUF_F);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x0FAE;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x1017)) /* 1012 LCALL 0AF8:0B0B */
                return false;
            if (!call_00BA_1693(m, c, 0x101C)) /* 1017 LCALL 00BA:1693 */
                return false;
        } else {
            c->di = (uint16_t)(c->bp - LOCAL_BUF_10);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x0FB7;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x102D)) /* 1028 LCALL 0AF8:0B0B */
                return false;
            if (!call_00BA_1693(m, c, 0x1032)) /* 102D LCALL 00BA:1693 */
                return false;
        }
        return finish(m, c); /* 1032 JMP 10AC */
    }

    /* 1034..1036 */
    cmp8(c, get_al(c), 0x20);
    if (get_al(c) == 0x20) { /* 1036 JNE 109F */
        c->ax = rd16(m, c->ds, 0x5D96);
        c->dx = rd16(m, c->ds, 0x5D98);
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);

        for (;;) { /* 1045..107F */
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
            if (c->ax == 0) /* 104B JE 1081 */
                break;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            uint8_t field_84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
            cmp8(c, field_84, 0x80);
            if (field_84 < 0x80) { /* 1056 JAE 106C */
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
                uint8_t field_10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
                cmp8(c, field_10c, 1);
                if (field_10c != 1) { /* 1061 JE 106C */
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
                    wr8(m, c->es, (uint16_t)(c->di + 0x10F), 0);
                }
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
            wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        uint8_t field_10f = rd8(m, c->es, (uint16_t)(c->di + 0x10F));
        cmp8(c, field_10f, 0);
        if (field_10f == 0) { /* 108A JNE 109D */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            wr8(m, c->es, (uint16_t)(c->di + 3), 0x14);
            wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 1);
        }
        return finish(m, c); /* 109D JMP 10AC */
    }

    /* 109F..10AA */
    cmp8(c, get_al(c), 0x2D);
    if (get_al(c) == 0x2D) { /* 10A1 JNE 10AC */
        if (!call_0068_0098(m, c, 0x10A8)) /* 10A3 LCALL 0068:0098 */
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
    }

    return finish(m, c);
}

static void ovl_0031_0fc1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x10);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_handle_combat_turn_toggle_clear_and_intervention_keys, 0x0FC1u, ovl_0031_0fc1)
