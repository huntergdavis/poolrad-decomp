/* OVL_005E_0000, GAME.OVR unit 5Eh [0000h,0123h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0D23)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_NEAR(0E52)
DOS16_CALL_FAR(00BA, 1168)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0123)

/* Offsets in this routine's stack frame. */
enum {
    ARG_ACTOR = 0x06,    /* bp + 0x06: far pointer to actor record */
};

/* Push a far pointer stored at seg:off (segment first, then offset). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* MOV AL, value; PUSH AX (preserving whatever AH currently holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint16_t state_slot = (uint16_t)(c->bp - 5);

    /* 0006-0036: load actor->[0x108] into local [bp-5] and initialize fields */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr16(m, c->ss, state_slot, c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->es);

    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, c->di, 0);
    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, (uint16_t)(c->di + 1), 1);
    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, (uint16_t)(c->di + 2), 1);
    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, (uint16_t)(c->di + 8), 0);
    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, (uint16_t)(c->di + 4), 2);

    /* 003B-0042 */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_near_0D23(m, c, 0x0045))
        return false;

    /* 0045-005E */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xA2)));
    wr8(m, c->ds, 0x681A, get_al(c));
    wr8(m, c->ds, 0x681D, 0);
    push_al(m, c, 0x12);
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_00B0_002F(m, c, 0x0063))
        return false;

    /* 0063-006E */
    push_al(m, c, rd8(m, c->ds, 0x681A));
    if (!call_near_0E52(m, c, 0x006B))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    wr8(m, c->es, (uint16_t)(c->di + 0x114), get_al(c));

    /* 0073-007D: copy actor->[0x6B] to state->[5] */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x6B)));
    c->di = les(m, c, c->ss, state_slot);
    wr8(m, c->es, (uint16_t)(c->di + 5), get_al(c));

    /* 0081-0102: compute state->[3] if actor->[0x10D] != 0 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    uint8_t flag_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, flag_10d, 0);
    if (flag_10d != 0) {
        push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
        if (!call_00BA_1168(m, c, 0x0097))
            return false;
        cbw(c);
        push16(m, c, c->ax);
        push_al(m, c, 1);
        push_al(m, c, 6);
        if (!call_00B0_0048(m, c, 0x00A4))
            return false;
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = pop16(m, c);
        c->ax = add16(c, c->ax, c->dx);
        c->di = les(m, c, c->ss, state_slot);
        wr8(m, c->es, (uint16_t)(c->di + 3), get_al(c));

        /* 00B0-00BD: clamp >= 1 (signed) */
        c->di = les(m, c, c->ss, state_slot);
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, v, 1);
        if ((int8_t)v < 1) {
            c->di = les(m, c, c->ss, state_slot);
            wr8(m, c->es, (uint16_t)(c->di + 3), 1);
        }

        /* 00C2-00DC: subtract 6 if mask bit set */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
        cbw(c);
        c->ax = inc16(c, c->ax);
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = and16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x596)));
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            c->di = les(m, c, c->ss, state_slot);
            uint8_t cur = rd8(m, c->es, (uint16_t)(c->di + 3));
            wr8(m, c->es, (uint16_t)(c->di + 3), sub8(c, cur, 6));
        }

        /* 00E1-00F8: clamp to [0, 20] (signed), else set to 0 */
        c->di = les(m, c, c->ss, state_slot);
        v = rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, v, 0);
        if ((int8_t)v < 0) {
            c->di = les(m, c, c->ss, state_slot);
            wr8(m, c->es, (uint16_t)(c->di + 3), 0);
        } else {
            c->di = les(m, c, c->ss, state_slot);
            v = rd8(m, c->es, (uint16_t)(c->di + 3));
            cmp8(c, v, 0x14);
            if ((int8_t)v > 0x14) {
                c->di = les(m, c, c->ss, state_slot);
                wr8(m, c->es, (uint16_t)(c->di + 3), 0);
            }
        }
    } else {
        c->di = les(m, c, c->ss, state_slot);
        wr8(m, c->es, (uint16_t)(c->di + 3), 0);
    }

    /* 0107-0119: final call and store result in actor->[0x108]->[6] */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_near_0123(m, c, 0x0111))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 6), get_al(c));
    return true;
}

static void ovl_005e_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0000, 0x0000u, ovl_005e_0000)
