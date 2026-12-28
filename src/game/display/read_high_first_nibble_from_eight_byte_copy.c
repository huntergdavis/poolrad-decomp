/* RES_0464_007B, START.EXE segment 464h [007Bh,00CFh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0A3F)

enum {
    BP_P06 = 0x06,
    BP_P0A = 0x0A,
    BP_M01 = 0x01,
    BP_M09 = 0x09
};

enum {
    COPY_LEN = 8,
    FRAME_SZ = 0x0A
};

static uint8_t load_packed_byte(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + BP_P0A)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->di = c->ax;
    return rd8(m, c->ss, (uint16_t)(c->bp + c->di - BP_M09));
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    /* Push far pointer [bp+6], ss:[bp-9], and 8 to call_0AF8_0A3F. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + BP_P06));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - BP_M09);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = COPY_LEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, 0x0094))
        return false;

    /* Select low 4 bits when byte at bp+0x0A is odd, high 4 bits when even. */
    uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp + BP_P0A));
    set_al(c, idx);
    set_al(c, shr8(c, get_al(c), 1));
    if ((idx & 1) != 0) {
        set_al(c, load_packed_byte(m, c));
        set_al(c, and8(c, get_al(c), 0x0F));
        wr8(m, c->ss, (uint16_t)(c->bp - BP_M01), get_al(c));
    } else {
        set_al(c, load_packed_byte(m, c));
        set_al(c, and8(c, get_al(c), 0xF0));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->cx = 4;
        c->ax = shr16(c, c->ax, get_cl(c));
        wr8(m, c->ss, (uint16_t)(c->bp - BP_M01), get_al(c));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - BP_M01)));
    return true;
}

static void res_0464_007b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_read_high_first_nibble_from_eight_byte_copy, 0x007Bu, res_0464_007b)
