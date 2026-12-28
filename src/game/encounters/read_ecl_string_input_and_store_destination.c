/* OVL_001C_0994, GAME.OVR unit 1Ch [0994h,0A09h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(0709, 09E3)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(002B, 005C)

/* Frame offsets relative to BP. */
static const uint16_t LOCAL_FLAG   = (uint16_t)(-0x0002);
static const uint16_t LOCAL_HANDLE = (uint16_t)(-0x0004);
static const uint16_t LOCAL_STR    = (uint16_t)(-0x0104);
static const uint16_t LOCAL_TMP    = (uint16_t)(-0x0204);

static bool body(machine *m, cpu *c)
{
    push_byte_arg(m, c, 2);
    if (!call_002B_002A(m, c, 0x09A3))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_FLAG), 0);

    push_byte_arg(m, c, rd8(m, c->ds, 0x7087));
    push_byte_arg(m, c, rd8(m, c->ds, 0x7047));
    if (!call_002B_004D(m, c, 0x09B4))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_HANDLE), c->ax);

    c->di = (uint16_t)(c->bp + LOCAL_TMP);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp + LOCAL_FLAG);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x28);
    if (!call_0709_09E3(m, c, 0x09CD))
        return false;

    c->di = (uint16_t)(c->bp + LOCAL_STR);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x09DC))
        return false;

    uint8_t length = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_STR));
    cmp8(c, length, 0);
    if (length == 0) {
        c->di = 0x0992;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp + LOCAL_STR);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->ax = 0x00FF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x09F7))
            return false;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_HANDLE)));
    c->di = (uint16_t)(c->bp + LOCAL_STR);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_002B_005C(m, c, 0x0A05);
}

static void ovl_001c_0994(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0204);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_read_ecl_string_input_and_store_destination, 0x0994u, ovl_001c_0994)
