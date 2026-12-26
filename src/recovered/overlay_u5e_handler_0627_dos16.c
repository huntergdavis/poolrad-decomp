/* OVL_005E_0627, GAME.OVR unit 5Eh [0627h,0712h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(00BA, 0B73)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_NEAR(17F6)
DOS16_CALL_NEAR(1884)

/* Push a far pointer stored in the stack frame: segment first, then offset. */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* Sets AL and pushes AX (retaining whatever AH currently holds). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Runs one iteration of the loop at 0x0656..0x0701. Returns false if a callee did not return. */
static bool process_entry(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b, 0);
    if (b == 0)
        return true;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    b = rd8(m, c->es, (uint16_t)(c->di + 7));
    cmp8(c, b, 0);
    if (b == 0)
        return true;

    push_frame_ptr(m, c, (uint16_t)(c->bp - 6));
    if (!call_00BA_0B73(m, c, 0x069F))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;

    push_frame_ptr(m, c, (uint16_t)(c->bp + 6));
    if (!call_03E0_005C(m, c, 0x06AE))
        return false;
    push16(m, c, c->ax);

    push_frame_ptr(m, c, (uint16_t)(c->bp + 6));
    if (!call_03E0_0061(m, c, 0x06BA))
        return false;
    push16(m, c, c->ax);

    push_al(m, c, 2);
    push_al(m, c, 8);
    if (!call_03E0_0052(m, c, 0x06C6))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 6));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 7), 0);

    push_frame_ptr(m, c, (uint16_t)(c->bp - 6));
    push_frame_ptr(m, c, (uint16_t)(c->bp + 6));
    if (!call_near_17F6(m, c, 0x06E3))
        return false;

    push_frame_ptr(m, c, (uint16_t)(c->bp - 6));
    push_frame_ptr(m, c, (uint16_t)(c->bp + 6));
    push_al(m, c, 0);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 7);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_1884(m, c, 0x0701);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 8);

    push_frame_ptr(m, c, (uint16_t)(c->bp + 6));
    push_al(m, c, 1);
    if (!call_00BA_2433(m, c, 0x063B))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    wr8(m, c->ss, (uint16_t)(c->bp - 8), get_al(c));

    set_al(c, 1);
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - 8));
    cmp8(c, get_al(c), limit);
    if (get_al(c) <= limit) {
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        for (;;) {
            if (!process_entry(m, c))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
            limit = rd8(m, c->ss, (uint16_t)(c->bp - 8));
            cmp8(c, get_al(c), limit);
            if (get_al(c) == limit)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 2), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2))));
        }
    }
    return true;
}

static void ovl_005e_0627(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0627, 0x0627u, ovl_005e_0627)
