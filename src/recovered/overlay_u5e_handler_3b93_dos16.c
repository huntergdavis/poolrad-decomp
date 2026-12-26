/* OVL_005E_3B93, GAME.OVR unit 5Eh [3B93h,3C6Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 16BC)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(03E0, 0052)

/* Stack frame offsets relative to BP. */
enum {
    LOCAL_SIZE = 0x106,
    LOCAL_RESULT = 0x01,
    LOCAL_VAL = 0x02,
    LOCAL_NODE_SEG = 0x04,
    LOCAL_NODE_OFF = 0x06,
    LOCAL_BUF_1A = 0x1A,
    LOCAL_BUF_106 = 0x106
};

static void push_node_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF)));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, LOCAL_SIZE);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 0);

    c->di = (uint16_t)(c->bp - LOCAL_BUF_106);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_16BC(m, c, 0x3BAD)) /* 3BA8 LCALL 0AF8:16BC */
        return false;

    c->di = 0x3B79;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x3BB7)) /* 3BB2 LCALL 0AF8:0C10 */
        return false;

    if (/* FLAGS: ZF returned by 0AF8:0C10 */ !flag_z(c)) /* 3BB7 JE 3BBC; 3BB9 JMP 3C66 */
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 1);

    c->di = (uint16_t)(c->bp - LOCAL_BUF_1A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x3B7F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x3BCF)) /* 3BCA LCALL 0AF8:0B0B */
        return false;

    if (!call_00BA_1693(m, c, 0x3BD4)) /* 3BCF LCALL 00BA:1693 */
        return false;

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);

    for (;;) { /* 3BE1..3C3F */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
        if (c->ax == 0) /* 3BE7 JE 3C41 */
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
        cmp8(c, field, 1);
        if (field == 1) { /* 3BF2 JNE 3C1E */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            wr8(m, c->es, (uint16_t)(c->di + 0x10D), 0);

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
            wr8(m, c->es, (uint16_t)(c->di + 0x10C), 6);

            push_node_ptr(m, c);
            if (!call_03E0_006B(m, c, 0x3C11)) /* 3C0C LCALL 03E0:006B */
                return false;

            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);
        }

        push_node_ptr(m, c);
        if (!call_00BA_2637(m, c, 0x3C29)) /* 3C24 LCALL 00BA:2637 */
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), get_al(c));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);
    }

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);

    push_al(m, c, 0xFF);
    push_al(m, c, 8);
    return call_03E0_0052(m, c, 0x3C66); /* 3C61 LCALL 03E0:0052 */
}

static void ovl_005e_3b93(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_005e_3b93, 0x3B93u, ovl_005e_3b93)
