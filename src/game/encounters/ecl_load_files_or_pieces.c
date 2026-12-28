/* OVL_001C_0C74, GAME.OVR unit 1Ch [0C74h,0DEFh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(03D5, 0043)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03E9, 0025)
DOS16_CALL_FAR(03D5, 003E)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(00BA, 0767)

/* Offsets inside this routine's own frame; the frame lives in SS and offsets wrap. */
static uint16_t frame(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

static uint8_t local8(machine *m, cpu *c, int off)
{
    return rd8(m, c->ss, frame(c, off));
}

static void store8(machine *m, cpu *c, int off, uint8_t v)
{
    wr8(m, c->ss, frame(c, off), v);
}

/* MOV AL,value; PUSH AX - the high half pushed is whatever AH already holds. */
/* AL = the byte at bp - 4, AH = 0, and DI = AL, which is where the byte at
 * bp + DI - 4 was read from. */
static uint16_t index_di(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x04));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    return c->di;
}

/* The byte at bp - 4 counts 1, 2, 3. Each pass takes a slot that is not 0ffh to
 * the call at 0d90h, then writes 0ffffh to the two words at that doubled slot. */
static bool byte_loop(machine *m, cpu *c)
{
    store8(m, c, -0x04, 1);
    for (int first_pass = 1; ; ) {
        if (!first_pass)
            store8(m, c, -0x04, inc8(c, local8(m, c, -0x04)));
        first_pass = 0;

        uint8_t slot = rd8(m, c->ss, (uint16_t)(c->bp + index_di(m, c) - 4));
        cmp8(c, slot, 0xff);
        if (slot == 0xff) {
            /* A slot that is 0ffh gets 0ffffh written to the two words at that
             * doubled slot. */
            c->di = shl16(c, index_di(m, c), 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6aae), 0xffff);

            c->di = shl16(c, index_di(m, c), 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6ab0), 0xffff);
        } else {
            /* The call at 0d90h takes that slot's byte, then the byte at bp - 4. */
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + index_di(m, c) - 4)));
            push_byte_arg(m, c, local8(m, c, -0x04));
            if (!call_03D5_003E(m, c, 0x0D95))
                return false;
        }

        uint8_t n = local8(m, c, -0x04);
        cmp8(c, n, 3);
        if (n == 3)
            break;
    }
    return true;
}

/* Either empty word leads to that byte loop; with both words not empty, two
 * calls take the byte at bp - 3 with 1, then the byte at bp - 1 with 3. */
static bool mark_cells(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49d2);
    uint16_t first = rd16(m, c->es, (uint16_t)(c->di + 0x1ce));
    cmp16(c, first, 0);
    if (first != 0) {
        c->di = les(m, c, c->ds, 0x49d2);
        uint16_t second = rd16(m, c->es, (uint16_t)(c->di + 0x1d0));
        cmp16(c, second, 0);
        if (second != 0) {
            push_byte_arg(m, c, local8(m, c, -0x03));
            push_byte_arg(m, c, 1);
            if (!call_03D5_003E(m, c, 0x0D5D))
                return false;
            push_byte_arg(m, c, local8(m, c, -0x01));
            push_byte_arg(m, c, 3);
            if (!call_03D5_003E(m, c, 0x0D69))
                return false;
            return true;
        }
    }
    return byte_loop(m, c);
}

/* All three of those bytes must be set before the calls at 0dd4h and 0de1h. */
static bool flag_check(machine *m, cpu *c)
{
    uint8_t a = rd8(m, c->ds, 0x4432);
    cmp8(c, a, 0);
    if (a == 0)
        return true;
    uint8_t b = rd8(m, c->ds, 0x4433);
    cmp8(c, b, 0);
    if (b == 0)
        return true;
    uint8_t d = rd8(m, c->ds, 0x4434);
    cmp8(c, d, 0);
    if (d == 0)
        return true;

    if (!call_00BA_27D9(m, c, 0x0DD9))
        return false;
    push16(m, c, rd16(m, c->ds, 0x5d94));
    push16(m, c, rd16(m, c->ds, 0x5d92));
    if (!call_00BA_0767(m, c, 0x0DE6))
        return false;
    wr8(m, c->ds, 0x4432, 0);
    return true;
}

/* Unless the byte at bp - 1 is 0ffh, or that word at 0x1cc is not empty, the
 * address bp - 0xb and CS with 0c6dh go to the call at 0d0dh, then 0 and 0x28h
 * go to the call at 0d18h. */
static bool copy_cell(machine *m, cpu *c)
{
    uint8_t first = local8(m, c, -0x01);
    cmp8(c, first, 0xff);
    if (first != 0xff) {
        c->di = les(m, c, c->ds, 0x49d2);
        uint16_t word = rd16(m, c->es, (uint16_t)(c->di + 0x1cc));
        cmp16(c, word, 0);
        if (word == 0) {
            c->di = frame(c, -0x0b);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0xc6d;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0D12))
                return false;

            /* The call at 0d18h takes 0 and 0x28h. */
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x28);
            if (!call_03E9_0025(m, c, 0x0D1D))
                return false;
        }
    }
    return flag_check(m, c);
}

/* The byte at bp - 4 counts 1, 2, 3; each pass stores what the call at 0c94h
 * left in AL to the slot for that pass. */
static bool first_loop(machine *m, cpu *c)
{
    store8(m, c, -0x04, 1);
    for (int first_pass = 1; ; ) {
        if (!first_pass)
            store8(m, c, -0x04, inc8(c, local8(m, c, -0x04)));
        first_pass = 0;

        push_byte_arg(m, c, local8(m, c, -0x04));
        if (!call_002B_0025(m, c, 0x0C99))
            return false;

        set_dl(c, get_al(c));
        c->di = index_di(m, c);
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - 4), get_dl(c));

        uint8_t n = local8(m, c, -0x04);
        cmp8(c, n, 3);
        if (n == 3)
            break;
    }
    return true;
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    /* The call at 0c7dh takes 3. */
    push_byte_arg(m, c, 3);
    if (!call_002B_002A(m, c, 0x0C82))
        return false;
    wr8(m, c->ds, 0x4431, 1);

    if (!first_loop(m, c))
        return false;

    uint8_t head = rd8(m, c->ds, 0x6f7f);
    cmp8(c, head, 0x21);
    if (head != 0x21) {
        wr8(m, c->ds, 0x4433, 1);
        uint8_t third = local8(m, c, -0x03);
        cmp8(c, third, 0x7f);
        if (third == 0x7f) {
            /* The call at 0d31h takes 0 and 1. */
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 1);
            if (!call_03D5_003E(m, c, 0x0D36))
                return false;
        } else if (!mark_cells(m, c))
            return false;
        return flag_check(m, c);
    }

    wr8(m, c->ds, 0x4434, 1);

    uint8_t third = local8(m, c, -0x03);
    cmp8(c, third, 0xff);
    if (third != 0xff) {
        cmp8(c, third, 0x7f);
        if (third != 0x7f) {
            c->di = les(m, c, c->ds, 0x49d2);
            uint16_t word = rd16(m, c->es, (uint16_t)(c->di + 0x1cc));
            cmp16(c, word, 0);
            if (word != 0) {
                set_al(c, third);
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = les(m, c, c->ds, 0x49d2);
                wr16(m, c->es, (uint16_t)(c->di + 0x18a), c->ax);

                /* The call at 0ce1h takes the byte at bp - 3. */
                push_byte_arg(m, c, local8(m, c, -0x03));
                if (!call_03D5_0043(m, c, 0x0CE6))
                    return false;

                c->di = les(m, c, c->ds, 0x49d6);
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x592), c->ax);
            }
        }
    }
    return copy_cell(m, c);
}

static void ovl_001c_0c74(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0xc);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_load_files_or_pieces, 0x0C74u, ovl_001c_0c74)
