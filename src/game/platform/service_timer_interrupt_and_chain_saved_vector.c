/* RES_08AE_13EA, START.EXE segment 8AEh [13EAh,1477h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR_RET(1477)
DOS16_CALL_NEAR_RET(14EC)

enum {
    DS_01D7 = 0x01D7u,
    DS_01D8 = 0x01D8u,
    DS_01DB = 0x01DBu,
    DS_01DD = 0x01DDu,
    BUF_01DD_LEN = 0x0021u
};

static void pop_saved_regs(machine *m, cpu *c)
{
    c->si = pop16(m, c);
    c->ds = pop16(m, c);
    c->dx = pop16(m, c);
    c->bx = pop16(m, c);
    c->ax = pop16(m, c);
}

/* Calls int 10h (AH=0Fh, 00h), masks 0x21 bytes at ES:01DDh with 0x7Fh, calls int 10h AH=13h, then int 21h AH=4Ch. */
static bool run_01dd_int10_exit(machine *m, cpu *c)
{
    set_ah(c, 0x0Fu);
    if (!dos16_int(m, c, 0x10u, 0x1404u, 0x1406u))
        return false;
    set_ah(c, 0u);
    if (!dos16_int(m, c, 0x10u, 0x1408u, 0x140Au))
        return false;

    set_bl(c, 7u);
    set_ah(c, 0x7Fu);
    c->cx = BUF_01DD_LEN;
    c->bx = dos16_seg(m, c, 0x1412u);
    c->es = c->bx;
    c->bx = DS_01DD;
    do {
        uint8_t masked = and8(c, rd8(m, c->es, c->bx), get_ah(c));
        set_al(c, masked);
        wr8(m, c->es, c->bx, masked);
        c->bx = inc16(c, c->bx);
        c->cx = (uint16_t)(c->cx - 1u);
    } while (c->cx != 0u);

    set_bl(c, 7u);
    set_ah(c, 0x13u);
    set_al(c, 1u);
    c->bx = (uint16_t)(c->bx & 0x00FFu); /* bh = 0 */
    c->cx = BUF_01DD_LEN;
    c->dx = xor16(c, c->dx, c->dx);
    c->bp = dos16_seg(m, c, 0x1432u);
    c->es = c->bp;
    c->bp = DS_01DD;
    if (!dos16_int(m, c, 0x10u, 0x1439u, 0x143Bu))
        return false;

    set_ah(c, 0x4Cu);
    set_al(c, 0xFFu);
    return dos16_int(m, c, 0x21u, 0x143Fu, 0x1441u);
}

static void res_08ae_13ea(machine *m, cpu *c)
{
    c->flags |= 0x0200u; /* sti */
    push16(m, c, c->ax);
    push16(m, c, c->bx);
    push16(m, c, c->dx);
    push16(m, c, c->ds);
    push16(m, c, c->si);

    c->ax = dos16_seg(m, c, 0x13F1u);
    c->ds = c->ax;

    /* Decrement word [01DBh] when nonzero; run int 10h/21h path when it reaches 0. */
    uint16_t val_01db = rd16(m, c->ds, DS_01DB);
    cmp16(c, val_01db, 0u);
    if (val_01db != 0u) {
        uint16_t next_01db = dec16(c, rd16(m, c->ds, DS_01DB));
        wr16(m, c->ds, DS_01DB, next_01db);
        if (next_01db == 0u) {
            if (!run_01dd_int10_exit(m, c))
                return;
        }
    }

    /* When byte [01D8h] is 0, set it to 1 around calls 1477h and 14ECh, then reset it to 0. */
    uint8_t val_01d8 = rd8(m, c->ds, DS_01D8);
    cmp8(c, val_01d8, 0u);
    if (val_01d8 == 0u) {
        wr8(m, c->ds, DS_01D8, 1u);
        if (!call_near_1477(m, c, 0x1450u))
            return;
        if (!call_near_14EC(m, c, 0x1453u))
            return;
        wr8(m, c->ds, DS_01D8, 0u);
    }

    /* Decrement byte [01D7h]; on 0 reload 0Dh and far-jump via cs:[1378h]. */
    uint8_t next_01d7 = dec8(c, rd8(m, c->ds, DS_01D7));
    wr8(m, c->ds, DS_01D7, next_01d7);
    if (next_01d7 == 0u) {
        wr8(m, c->ds, DS_01D7, 0x0Du);
        pop_saved_regs(m, c);
        dos16_jmp_far(m, c, c->cs, 0x1378u, 0x1468u);
        return;
    }

    /* Otherwise write 20h to port 20h, restore registers, and iret. */
    set_al(c, 0x20u);
    if (!dos16_out8(m, c, 0x20u, 0x146Fu, 0x1471u))
        return;
    pop_saved_regs(m, c);
    iret(m, c);
}

DOS16_HANDLER(pr_service_timer_interrupt_and_chain_saved_vector, 0x13EAu, res_08ae_13ea)
