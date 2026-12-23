/* OVL_0038_1399, GAME.OVR unit 38h [1399h,1452h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(001F)
DOS16_CALL_NEAR(0058)

/* Push the far pointer stored in the frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL, value; PUSH AX (preserves AH). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 0x10);

    uint8_t flag = rd8(m, c->ds, 0x681F);
    cmp8(c, flag, 0);
    if (flag != 0)
        return true;

    push_frame_pointer(m, c, 0x0C);
    c->di = (uint16_t)(c->bp - 0x08);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1382;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x13BE))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x13C9))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0x15));
    cmp8(c, v, 2);
    if (v <= 2) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        wr8(m, c->es, (uint16_t)(c->di + 0x15), 0);
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        uint8_t oldv = rd8(m, c->es, (uint16_t)(c->di + 0x15));
        wr8(m, c->es, (uint16_t)(c->di + 0x15), sub8(c, oldv, 2));
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    v = rd8(m, c->es, (uint16_t)(c->di + 0x15));
    cmp8(c, v, 3);
    if (v < 3) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        wr8(m, c->es, (uint16_t)(c->di + 0x15), 3);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    set_cl(c, 4);
    c->ax = shr16(c, c->ax, 4);
    cmp16(c, c->ax, 1);
    if ((int16_t)c->ax > 1) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
        uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 3));
        wr8(m, c->es, (uint16_t)(c->di + 3), sub8(c, b, 0x10));

        push_frame_pointer(m, c, 0x0C);
        push_al(m, c, 0x39);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
        push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 3)));
        c->ax = 0xA8C0;
        push16(m, c, c->ax);
        if (!call_near_001F(m, c, 0x142A))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        /* Both je 0x142e and jmp 0x144c land at the epilogue. */
        return true;
    }

    push_frame_pointer(m, c, 0x0C);
    push_al(m, c, 8);
    c->di = (uint16_t)(c->bp - 0x0F);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x138A;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1448))
        return false;

    return call_near_0058(m, c, 0x144C);
}

static void ovl_0038_1399(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_1399, 0x1399u, ovl_0038_1399)
