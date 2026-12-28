/* RES_0464_0000, START.EXE segment 464h [0000h,007Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"


/* Bytes below bp that this routine keeps, and the caller's word above bp that it reads. */
enum {
    BELOW_1 = 1, BELOW_2 = 2, BELOW_3 = 3, BELOW_4 = 4, BELOW_5 = 5,
    ABOVE_6 = 6, ABOVE_A = 0xa
};

static uint16_t below(cpu *c, unsigned n) { return (uint16_t)(c->bp - n); }
static uint16_t above(cpu *c, unsigned n) { return (uint16_t)(c->bp + n); }

/* The byte at bp - nh, read and written through SS. */
static uint8_t get_slot(machine *m, cpu *c, unsigned n)
{
    return rd8(m, c->ss, below(c, n));
}

static void put_slot(machine *m, cpu *c, unsigned n, uint8_t value)
{
    wr8(m, c->ss, below(c, n), value);
}

/* XOR AH, AH: AH becomes 0 and FLAGS change with it. */
static void clear_ah(cpu *c)
{
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
}

/* MOV AL, BYTE [bp - 5h]; XOR AH, AH; MOV DI, AX. DI becomes that byte. */
static uint16_t put_counter_in_di(machine *m, cpu *c)
{
    set_al(c, get_slot(m, c, BELOW_5));
    clear_ah(c);
    c->di = c->ax;
    return c->di;
}

/* MOV AL, BYTE [bp + DI + 6h]; AND AL, mask. The masked byte is what the caller compares. */
static uint8_t masked_byte(machine *m, cpu *c, uint8_t mask)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di + ABOVE_6)));
    return and8(c, get_al(c), mask);
}

/* MOV AL, BYTE [bp - 4h]; ADD BYTE [bp - 2h], AL. */
static void add_slot_4_to_slot_2(machine *m, cpu *c)
{
    set_al(c, get_slot(m, c, BELOW_4));
    put_slot(m, c, BELOW_2, add8(c, get_slot(m, c, BELOW_2), get_al(c)));
}

/* MOV AL, BYTE [bp - 4h]; XOR AH, AH; SHR AX, 1; MOV BYTE [bp - 4h], AL. */
static void shift_slot_4_right(machine *m, cpu *c)
{
    set_al(c, get_slot(m, c, BELOW_4));
    clear_ah(c);
    c->ax = shr16(c, c->ax, 1);
    put_slot(m, c, BELOW_4, get_al(c));
}

/* One pass, 0024h to 0063h: the high nibble of the byte at bp + DI + 6h is compared with the byte
 * at bp - 3h, the low nibble with the byte at bp + 0Ah; each match adds the byte at bp - 4h into
 * the byte at bp - 2h. Both halves then shift the byte at bp - 4h right once. */
static void one_pass(machine *m, cpu *c)
{
    put_counter_in_di(m, c);
    uint8_t high = masked_byte(m, c, 0xf0);
    uint8_t stored_high = get_slot(m, c, BELOW_3);
    cmp8(c, high, stored_high);
    if (high == stored_high)
        add_slot_4_to_slot_2(m, c);
    shift_slot_4_right(m, c);

    put_counter_in_di(m, c);
    uint8_t low = masked_byte(m, c, 0x0f);
    uint8_t arg_byte = rd8(m, c->ss, above(c, ABOVE_A));
    cmp8(c, low, arg_byte);
    if (low == arg_byte)
        add_slot_4_to_slot_2(m, c);
    shift_slot_4_right(m, c);
}

static void res_0464_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);

    /* The byte at bp - 3h is the byte at bp + 0Ah shifted left by CL; the other slots are 0,
     * 0x80 and 0 for the loop to start from. */
    put_slot(m, c, BELOW_2, 0);
    set_al(c, rd8(m, c->ss, above(c, ABOVE_A)));
    clear_ah(c);
    c->cx = 4;
    c->ax = shl16(c, c->ax, get_cl(c));
    put_slot(m, c, BELOW_3, get_al(c));
    put_slot(m, c, BELOW_4, 0x80);
    put_slot(m, c, BELOW_5, 0);

    /* The pass is entered at 0024h the first time, so the counter is only raised before later
     * passes; the byte at bp - 5h holds it until it reaches 3. */
    for (;;) {
        one_pass(m, c);
        uint8_t counter = get_slot(m, c, BELOW_5);
        cmp8(c, counter, 3);
        if (counter == 3)
            break;
        put_slot(m, c, BELOW_5, inc8(c, counter));
    }

    /* The byte at bp - 2h is copied to bp - 1h and read back into AL. */
    set_al(c, get_slot(m, c, BELOW_2));
    put_slot(m, c, BELOW_1, get_al(c));
    set_al(c, get_slot(m, c, BELOW_1));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_build_eight_nibble_match_mask, 0x0000u, res_0464_0000)
