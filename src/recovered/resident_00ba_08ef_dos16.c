/* RES_00BA_08EF, START.EXE segment BAh [08EFh,0973h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1037)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_Y      = 0x06,
    ARG_X      = 0x08,
    ARG_RECORD = 0x0A
};

/* Record offsets, CS strings, and constants. */
enum {
    REC_VALUE  = 0x111,
    CS_PREFIX  = 0x08ED,
    BASE_VAL   = 0x3C,
    FRAME_SZ   = 0x202,
    MAX_STRLEN = 0xFF,
    TEXT_ATTR  = 0x0A
};

/* Push SS:(bp - disp) using DI as in the original code. */
static void push_local_ptr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Format |record[0x111] - 60| into the local string buffer [bp - 0x100]. */
static bool format_delta(machine *m, cpu *c)
{
    push_local_ptr(m, c, 0x201);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RECORD));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_VALUE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, BASE_VAL);
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    if (!call_near_1037(m, c, 0x0913))
        return false;

    push_local_ptr(m, c, 0x100);
    c->ax = MAX_STRLEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x0922);
}

/* Prepend prefix string at CS:08ED when record[0x111] > 60. */
static bool prepend_prefix(machine *m, cpu *c)
{
    push_local_ptr(m, c, 0x201);
    c->di = CS_PREFIX;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x093D))
        return false;

    push_local_ptr(m, c, 0x100);
    if (!call_0AF8_0B98(m, c, 0x0948))
        return false;

    push_local_ptr(m, c, 0x100);
    c->ax = MAX_STRLEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x0957);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!format_delta(m, c))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RECORD));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + REC_VALUE));
    cmp8(c, value, BASE_VAL);
    if (value > BASE_VAL) {
        if (!prepend_prefix(m, c))
            return false;
    }

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    push_al(m, c, TEXT_ATTR);
    push_local_ptr(m, c, 0x100);
    return call_0709_0626(m, c, 0x096D);
}

static void res_00ba_08ef(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_res_00ba_08ef, 0x08EFu, res_00ba_08ef)
