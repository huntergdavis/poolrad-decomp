/* OVL_001C_25CB, GAME.OVR unit 1Ch [25CBh,266Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

/* Helper for MOV AL, value; PUSH AX (preserves AH). */
static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 0x012E);

    push_byte_arg(m, c, 6);
    if (!call_002B_002A(m, c, 0x25DA))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x0B), 0x20);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x03), 0);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x03));
        set_al(c, idx);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        if (!call_002B_0025(m, c, 0x25F3))
            return false;

        set_dl(c, get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x03)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x08), get_dl(c));

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 0x03));
        cmp8(c, cur, 4);
        if (cur == 4)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x03), inc8(c, cur));
    }

    c->di = (uint16_t)(c->bp - 0x010B);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0B)));
    if (!call_0AF8_0C3B(m, c, 0x2614))
        return false;

    c->di = (uint16_t)(c->bp - 0x012E);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x25A8;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2624))
        return false;

    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0x00);
    push_byte_arg(m, c, 0x00);
    if (!call_002B_0061(m, c, 0x2638))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x01), get_al(c));

    push_byte_arg(m, c, rd8(m, c->ds, 0x708B));
    push_byte_arg(m, c, rd8(m, c->ds, 0x704B));
    if (!call_002B_004D(m, c, 0x2648))
        return false;

    wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x01)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x08)));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x02), get_al(c));

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0A)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x02)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    return call_002B_0052(m, c, 0x2666);
}

static void ovl_001c_25cb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_parlay_option_value, 0x25CBu, ovl_001c_25cb)
