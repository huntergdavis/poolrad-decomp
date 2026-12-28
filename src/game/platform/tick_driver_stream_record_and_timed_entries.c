/* RES_08AE_157A, START.EXE segment 8AEh [157Ah,160Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR_RET(160B)

/* Offsets relative to SI used in more than one place. */
enum {
    SI_04 = 0x04u,
    SI_0A = 0x0Au,
    SI_0C = 0x0Cu,
    SI_14 = 0x14u,
    SI_18 = 0x18u,
    SI_1A = 0x1Au,
    SI_1E = 0x1Eu,
    SI_24 = 0x24u
};

/* Arithmetic right shift (16-bit); CF = last shifted-out bit, OF = 0. */
static uint16_t sar16_op(cpu *c, uint16_t a, unsigned n)
{
    uint32_t before, r;
    n &= 31u;
    if (n == 0u)
        return a;
    if (n >= 16u) {
        r = (a & 0x8000u) ? 0xFFFFu : 0u;
        dos16_flags(c, r, 0x8000u, (a & 0x8000u) != 0u, DOS16_SHIFT_AF, false);
        return (uint16_t)r;
    }
    before = (uint32_t)(uint16_t)((int16_t)a >> (n - 1u));
    r = (uint32_t)(uint16_t)((int16_t)a >> n);
    dos16_flags(c, r, 0x8000u, (before & 1u) != 0u, DOS16_SHIFT_AF, false);
    return (uint16_t)r;
}

/* Signed 16-bit IMUL: DX:AX = AX * v; CF and OF report whether r does not fit in int16_t. */
static void imul16_op(cpu *c, uint16_t v)
{
    int32_t r = (int32_t)(int16_t)c->ax * (int32_t)(int16_t)v;
    bool ov = r != (int32_t)(int16_t)(uint16_t)r;
    c->ax = (uint16_t)r;
    c->dx = (uint16_t)((uint32_t)r >> 16);
    dos16_flags(c, c->ax, 0x8000u, ov, false, ov);
}

/* If word ds:[si+off] is non-zero, decrement it and return true when it reaches 0. */
static bool dec_nonzero_to_zero(machine *m, cpu *c, uint16_t off)
{
    uint16_t addr = (uint16_t)(c->si + off);
    uint16_t val = rd16(m, c->ds, addr);
    cmp16(c, val, 0u);
    if (val != 0u) {
        uint16_t next = dec16(c, rd16(m, c->ds, addr));
        wr16(m, c->ds, addr, next);
        return next == 0u;
    }
    return false;
}

/* Update words relative to ds:si, call 160B when [si] reaches 0, and advance ds:[si+16]+[si+18] when [si+1A] reaches 0. */
static void res_08ae_157a(machine *m, cpu *c)
{
    push16(m, c, c->cx);
    push16(m, c, c->di);

    c->ax = rd16(m, c->ds, (uint16_t)(c->si + SI_0C));
    wr16(m, c->ds, (uint16_t)(c->si + SI_0A),
         add16(c, rd16(m, c->ds, (uint16_t)(c->si + SI_0A)), c->ax));

    c->ax = rd16(m, c->ds, (uint16_t)(c->si + 0x06u));
    wr16(m, c->ds, (uint16_t)(c->si + SI_04),
         add16(c, rd16(m, c->ds, (uint16_t)(c->si + SI_04)), c->ax));

    /* Compute DX from ([si+1E]+[si+20]) mod [si+24] lookup when the sum is non-zero; otherwise DX stays 0. */
    c->dx = sub16(c, c->dx, c->dx);
    c->ax = add16(c, rd16(m, c->ds, (uint16_t)(c->si + SI_1E)),
                  rd16(m, c->ds, (uint16_t)(c->si + 0x20u)));
    if (c->ax != 0u) {
        uint16_t limit = rd16(m, c->ds, (uint16_t)(c->si + SI_24));
        cmp16(c, c->ax, limit);
        if (c->ax >= limit)
            c->ax = sub16(c, c->ax, limit);
        wr16(m, c->ds, (uint16_t)(c->si + SI_1E), c->ax);
        set_cl(c, 4u);
        c->ax = sar16_op(c, c->ax, get_cl(c));
        c->ax = add16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->si + 0x1Cu)));
        c->di = c->ax;
        set_ah(c, rd8(m, c->ds, c->di));
        set_al(c, 0u);
        imul16_op(c, rd16(m, c->ds, (uint16_t)(c->si + 0x22u)));
    }

    c->dx = add16(c, c->dx, rd16(m, c->ds, (uint16_t)(c->si + SI_04)));
    wr16(m, c->ds, (uint16_t)(c->si + 0x08u), c->dx);

    /* When [si+14] decrements from 1 to 0, set [si+18] = 10h and [si+1A] = 1. */
    if (dec_nonzero_to_zero(m, c, SI_14)) {
        wr16(m, c->ds, (uint16_t)(c->si + SI_18), 0x10u);
        wr16(m, c->ds, (uint16_t)(c->si + SI_1A), 1u);
    }

    /* Decrement [si] and call near 160B when it reaches 0. */
    {
        uint16_t ticks = dec16(c, rd16(m, c->ds, c->si));
        wr16(m, c->ds, c->si, ticks);
        if (ticks == 0u) {
            if (!call_near_160B(m, c, 0x15CFu))
                return;
        }
    }

    /* Re-read [si+1A] (160B may have changed it); when it decrements to 0, walk 4-byte entries at [si+16]+[si+18]. */
    if (dec_nonzero_to_zero(m, c, SI_1A)) {
        for (;;) {
            uint16_t tag;
            c->bx = add16(c, rd16(m, c->ds, (uint16_t)(c->si + 0x16u)),
                          rd16(m, c->ds, (uint16_t)(c->si + SI_18)));
            tag = rd16(m, c->ds, (uint16_t)(c->bx + 2u));
            cmp16(c, tag, 0xFFFFu);
            if (tag != 0xFFFFu)
                break;
            c->ax = rd16(m, c->ds, c->bx);
            wr16(m, c->ds, (uint16_t)(c->si + SI_0A), c->ax);
            cmp16(c, c->ax, 0u);
            if (c->ax == 0u)
                wr16(m, c->ds, (uint16_t)(c->si + SI_0C), c->ax);
            wr16(m, c->ds, (uint16_t)(c->si + SI_18),
                 add16(c, rd16(m, c->ds, (uint16_t)(c->si + SI_18)), 4u));
        }
        c->ax = rd16(m, c->ds, c->bx);
        wr16(m, c->ds, (uint16_t)(c->si + SI_0C), c->ax);
        c->ax = rd16(m, c->ds, (uint16_t)(c->bx + 2u));
        wr16(m, c->ds, (uint16_t)(c->si + SI_1A), c->ax);
        wr16(m, c->ds, (uint16_t)(c->si + SI_18),
             add16(c, rd16(m, c->ds, (uint16_t)(c->si + SI_18)), 4u));
    }

    c->di = pop16(m, c);
    c->cx = pop16(m, c);
    retn(m, c, 0u);
}

DOS16_HANDLER(pr_tick_driver_stream_record_and_timed_entries, 0x157Au, res_08ae_157a)
