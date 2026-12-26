/* RES_0802_0356, START.EXE segment 802h [0356h,0425h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0CBC)

/* Positive argument offsets from BP. */
enum {
    ARG_PAT = 0x06,
    ARG_SRC = 0x0A,
    ARG_DST = 0x0E
};

/* Negative local offsets subtracted from BP. */
enum {
    LOC_BUF1 = 0x100,
    LOC_BUF2 = 0x200,
    LOC_DIFF = 0x201,
    LOC_LEN2 = 0x202,
    LOC_IDX  = 0x203,
    LOC_END  = 0x204,
    LOC_BUF3 = 0x304
};

/* Push SS:(BP - off). */
static void push_local_addr(machine *m, cpu *c, uint16_t off)
{
    c->di = (uint16_t)(c->bp - off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the byte at SS:(BP - off) zero-extended to a word. */
static void push_local_u8(machine *m, cpu *c, uint16_t off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - off)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
}

/* Everything between the prologue and the epilogue. Returns false if a callee did not return. */
static bool body(machine *m, cpu *c)
{
    /* Copy ARG_SRC into LOC_BUF1 and ARG_PAT into LOC_BUF2 (max 0xFF). */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_addr(m, c, LOC_BUF1);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0371))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PAT));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_addr(m, c, LOC_BUF2);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0385))
        return false;

    /* Compute LOC_LEN2 = buf2[0], LOC_DIFF = LOC_END = buf1[0] - buf2[0] + 1. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BUF2)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEN2), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BUF1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIFF), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIFF)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_END), get_al(c));

    /* Scan index 1..LOC_END; if substring matches LOC_BUF2, remove it with 0AF8:0CBC. */
    set_al(c, 1);
    uint8_t end = rd8(m, c->ss, (uint16_t)(c->bp - LOC_END));
    cmp8(c, get_al(c), end);
    if (get_al(c) <= end) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), get_al(c));
        for (;;) {
            push_local_addr(m, c, LOC_BUF3);
            push_local_addr(m, c, LOC_BUF1);
            push_local_u8(m, c, LOC_IDX);
            push_local_u8(m, c, LOC_LEN2);
            if (!call_0AF8_0B57(m, c, 0x03DB))
                return false;

            push_local_addr(m, c, LOC_BUF2);
            if (!call_0AF8_0C10(m, c, 0x03E6))
                return false;

            if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
                push_local_addr(m, c, LOC_BUF1);
                push_local_u8(m, c, LOC_IDX);
                push_local_u8(m, c, LOC_LEN2);
                if (!call_0AF8_0CBC(m, c, 0x0401))
                    return false;
            }

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            end = rd8(m, c->ss, (uint16_t)(c->bp - LOC_END));
            cmp8(c, get_al(c), end);
            if (get_al(c) == end)
                break;

            uint8_t next = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), next);
        }
    }

    /* Copy LOC_BUF1 into ARG_DST (max 0xFF). */
    push_local_addr(m, c, LOC_BUF1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DST));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x041F);
}

static void res_0802_0356(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x304);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_res_0802_0356, 0x0356u, res_0802_0356)
