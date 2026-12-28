/* OVL_03C6_0127, GAME.OVR unit 3C6h [0127h,02D5h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(06E9)
DOS16_CALL_FAR(03E9, 002A)
DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_NEAR(04BE)
DOS16_CALL_NEAR(071A)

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
/* The byte at bp - 3 widened to a word, plus the byte at bp - 1 widened. */
static uint16_t col_pos(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x03));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, -0x01));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return c->ax;
}

/* The byte at bp - 4 widened to a word, plus the byte at bp - 2 widened. */
static uint16_t row_pos(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x04));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, -0x02));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return c->ax;
}

/* SI keeps the value, and AX becomes that value doubled plus SI. */
static uint16_t triple(cpu *c, uint16_t v)
{
    c->si = v;
    c->ax = shl16(c, v, 1);
    c->ax = add16(c, c->ax, c->si);
    return c->ax;
}

/* The byte at bp - 3 widened, plus the byte at bp + 8 (or bp + 6) widened. */
static uint16_t col_wide(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x03));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, 0x08));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return c->ax;
}

static uint16_t row_wide(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x04));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, 0x06));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return c->ax;
}

/* AL = the byte at bp - 6, AH = 0, DI = AL. */
static void byte6_to_di(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x06));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
}

/* One turn of the pass that starts at 015eh. Returns false only when a callee
 * did not come back; the pass stops early where a jump reaches the loop test. */
static bool one_pass(machine *m, cpu *c)
{
    /* The call at 0176h takes the byte read from the record, the byte at bp - 5,
     * and the two addresses bp - 3 and bp - 4. */
    c->di = les(m, c, c->ds, 0x6716);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 5)));
    push_byte_arg(m, c, local8(m, c, -0x05));
    c->di = frame(c, -0x03);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = frame(c, -0x04);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0000(m, c, 0x0179))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    /* The call at 019bh takes those two positions. */
    push16(m, c, col_pos(m, c));
    push16(m, c, row_pos(m, c));
    if (!call_near_06E9(m, c, 0x019E))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push16(m, c, triple(c, col_pos(m, c)));
    push16(m, c, triple(c, row_pos(m, c)));

    c->cx = col_wide(m, c);
    c->ax = row_wide(m, c);
    c->dx = 0x32;
    mul16(c, c->dx);

    c->di = les(m, c, c->ds, 0x6716);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 7)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);

    /* The call at 0206h takes that byte and a zero. */
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_TILE_CODE)));
    push_byte_arg(m, c, 0);
    if (!call_03E9_002A(m, c, 0x020B))
        return false;

    c->di = les(m, c, c->ds, 0x6716);
    uint8_t marker = rd8(m, c->es, (uint16_t)(c->di + 4));
    cmp8(c, marker, 0);
    if (marker != 0) {
        /* The call at 0239h takes the two positions, then three more words. */
        push16(m, c, col_pos(m, c));
        push16(m, c, row_pos(m, c));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x19);
        if (!call_03E9_0039(m, c, 0x023E))
            return false;
    }
    return true;
}

/* The block from 0247h down. It stops where 02cfh is jumped to. */
static bool tail_block(machine *m, cpu *c)
{
    /* The call at 025ah takes the two argument bytes as words, then the addresses
     * bp - 6 and bp - 7. */
    push_byte_arg(m, c, local8(m, c, 0x08));
    push_byte_arg(m, c, local8(m, c, 0x06));
    c->di = frame(c, -0x06);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = frame(c, -0x07);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_04BE(m, c, 0x025D))
        return false;

    uint8_t found = local8(m, c, -0x06);
    cmp8(c, found, 0);
    if (found == 0)
        return true;

    byte6_to_di(m, c);
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);

    /* The call at 027ah takes the two words read from that doubled address, then a zero. */
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x65bb)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x65b9)));
    push_byte_arg(m, c, 0);
    if (!call_near_071A(m, c, 0x027D))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    /* The call at 02cah takes the two bytes at 0x604a and 0x6092, then the two
     * bytes read through the address kept at 0x65b9. */
    byte6_to_di(m, c);
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x604a)));
    byte6_to_di(m, c);
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x6092)));

    byte6_to_di(m, c);
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x65b9));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    push_byte_arg(m, c, 0);

    byte6_to_di(m, c);
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x65b9));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0xbf)));
    if (!call_03E9_0039(m, c, 0x02CF))
        return false;
    return true;
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    /* The byte at bp - 1 and the byte at bp - 2: the record's byte 2 or 3 widened,
     * taken away from the matching argument byte widened. */
    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, 0x08));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    store8(m, c, -0x01, get_al(c));

    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, local8(m, c, 0x06));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    store8(m, c, -0x02, get_al(c));

    /* The byte at bp - 5 counts the turns; it reaches 3. */
    store8(m, c, -0x05, 0);
    for (int first_turn = 1; ; ) {
        if (!first_turn)
            store8(m, c, -0x05, inc8(c, local8(m, c, -0x05)));
        first_turn = 0;
        if (!one_pass(m, c))
            return false;
        uint8_t turn = local8(m, c, -0x05);
        cmp8(c, turn, 3);
        if (turn == 3)
            break;
    }
    return tail_block(m, c);
}

static void ovl_03c6_0127(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_redraw_placed_shape_and_underlying_cells, 0x0127u, ovl_03c6_0127)
