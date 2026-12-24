/* RES_00BA_234A, START.EXE segment BAh [234Ah,23B7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(16EC)
DOS16_CALL_NEAR(0767)

/* Positive offsets in this routine's stack frame. */
enum { ARG_RECORD = 0x06 };

/* Record field offsets. */
enum {
    REC_STAT_A = 0x32,
    REC_STAT_B = 0x11B
};

/* Code-segment string addresses and data-segment globals. */
enum {
    CS_STR_EQ   = 0x2326,
    CS_STR_NE   = 0x2336,
    DS_MODE     = 0x49F3,
    DS_WIN_OFF  = 0x5D92,
    DS_WIN_SEG  = 0x5D94,
    FRAME_SZ    = 0x2A,
    STR_MAX_LEN = 0x28
};

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy a Pascal string from CS:src_off into the local buffer at [bp - 0x29]. */
static bool copy_cs_string(machine *m, cpu *c, uint16_t src_off, uint16_t ret_ip)
{
    c->di = src_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = STR_MAX_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RECORD));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_STAT_B)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RECORD));
    uint8_t other = rd8(m, c->es, (uint16_t)(c->di + REC_STAT_A));
    cmp8(c, get_al(c), other);

    if (get_al(c) == other) {
        if (!copy_cs_string(m, c, CS_STR_EQ, 0x2374))
            return false;
    } else {
        if (!copy_cs_string(m, c, CS_STR_NE, 0x2389))
            return false;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_near_16EC(m, c, 0x239E))
        return false;

    uint8_t mode = rd8(m, c->ds, DS_MODE);
    cmp8(c, mode, 5);
    if (mode == 5)
        return true;

    push16(m, c, rd16(m, c->ds, DS_WIN_SEG));
    push16(m, c, rd16(m, c->ds, DS_WIN_OFF));
    return call_near_0767(m, c, 0x23B1);
}

static void res_00ba_234a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_res_00ba_234a, 0x234Au, res_00ba_234a)
