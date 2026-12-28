/* OVL_0031_03E4, GAME.OVR unit 31h [03E4h,0545h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_NEAR(02EB)
DOS16_CALL_FAR(0085, 0048)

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

static uint16_t localw(machine *m, cpu *c, int off)
{
    return rd16(m, c->ss, frame(c, off));
}

static void storew(machine *m, cpu *c, int off, uint16_t v)
{
    wr16(m, c->ss, frame(c, off), v);
}

/* MOV AL,value; PUSH AX - the high half pushed is whatever AH already holds. */
/* The two bytes at bp - 8 and bp - 7, read from the address kept at bp - 0x10. */
static void marks(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame(c, -0x10));
    store8(m, c, -0x08, rd8(m, c->es, (uint16_t)(c->di + 0x3d)));

    c->di = les(m, c, c->ss, frame(c, -0x10));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2e)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x5582)));
    store8(m, c, -0x07, get_al(c));
}

/* The word pair at bp - 0x10 and bp - 0xe, read again from the address kept there. */
static void refresh(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame(c, -0x10));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2a));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2c));
    storew(m, c, -0x10, c->ax);
    storew(m, c, -0x0e, c->dx);
}

/* The checks run after the call at 04a8h. Each one that lets the pass go on returns
 * here, and only the call at 04ebh can stop everything (false). */
static bool choose_record(machine *m, cpu *c)
{
    if (get_al(c) != 0)                 /* AL was just OR-ed with itself */
        return true;

    c->di = les(m, c, c->ss, frame(c, -0x10));
    uint8_t high = rd8(m, c->es, (uint16_t)(c->di + 0x3e));
    cmp8(c, high, 0x80);
    if (high >= 0x80)
        return true;

    c->di = les(m, c, c->ss, frame(c, -0x10));
    uint8_t mark = rd8(m, c->es, (uint16_t)(c->di + 0x34));
    cmp8(c, mark, 0);
    if (mark == 0)
        return true;

    uint8_t kept = local8(m, c, -0x08);
    cmp8(c, kept, 0);
    if (kept == 0)
        return true;

    cmp8(c, kept, 0x38);
    if (kept > 0x38) {
        set_al(c, local8(m, c, -0x08));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = sub16(c, c->ax, 0x17);
        store8(m, c, -0x08, get_al(c));
    }

    /* The call at 04ebh takes the two words stored at bp + 8 and bp + 6,
     * then the bytes kept at bp - 8 and bp - 2. */
    push16(m, c, rd16(m, c->ss, frame(c, 0x08)));
    push16(m, c, rd16(m, c->ss, frame(c, 0x06)));
    push_byte_arg(m, c, local8(m, c, -0x08));
    push_byte_arg(m, c, local8(m, c, -0x02));
    if (!call_near_02EB(m, c, 0x04EE))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->ax = localw(m, c, -0x10);
        c->dx = localw(m, c, -0x0e);
        storew(m, c, -0x14, c->ax);
        storew(m, c, -0x12, c->dx);
    }
    return true;
}

/* Unless the word pair at bp - 0x14 and bp - 0x12 is empty, the byte at bp - 1
 * is set by the call at 0533h, which takes that pair and the address bp - 0x15. */
static bool finish(machine *m, cpu *c)
{
    c->ax = or16(c, localw(m, c, -0x14), localw(m, c, -0x12));
    if (c->ax != 0) {
        push16(m, c, localw(m, c, -0x12));
        push16(m, c, localw(m, c, -0x14));
        c->di = frame(c, -0x15);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0085_0048(m, c, 0x0538))
            return false;
        store8(m, c, -0x01, 1);
    }
    set_al(c, local8(m, c, -0x01));
    return true;
}

/* The byte at bp - 0x16 says how far the byte at bp - 4 counts. Inside, the pass
 * repeats while the word pair at bp - 0x10 / bp - 0xe and the pair at bp - 0x14 /
 * bp - 0x12 stay as described; it ends when either pair test fails. */
static bool passes(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x03));
    store8(m, c, -0x16, get_al(c));

    set_al(c, 1);
    uint8_t limit = local8(m, c, -0x16);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return finish(m, c);

    store8(m, c, -0x04, get_al(c));       /* AL still holds 1 */
    for (int first_pass = 1; ; ) {
        if (!first_pass)
            store8(m, c, -0x04, inc8(c, local8(m, c, -0x04)));
        first_pass = 0;

        c->di = les(m, c, c->ss, frame(c, 0x06));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xc8));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xca));
        storew(m, c, -0x10, c->ax);
        storew(m, c, -0x0e, c->dx);

        for (;;) {
            c->ax = or16(c, localw(m, c, -0x10), localw(m, c, -0x0e));
            if (c->ax == 0)
                break;
            c->ax = or16(c, localw(m, c, -0x14), localw(m, c, -0x12));
            if (c->ax != 0)
                break;

            marks(m, c);
            /* The call at 04a8h takes the words kept at bp - 0xe and bp - 0x10. */
            push16(m, c, localw(m, c, -0x0e));
            push16(m, c, localw(m, c, -0x10));
            if (!call_0096_003E(m, c, 0x04AD))
                return false;

            set_al(c, or8(c, get_al(c), get_al(c)));
            if (!choose_record(m, c))
                return false;
            refresh(m, c);
        }

        store8(m, c, -0x02, dec8(c, local8(m, c, -0x02)));
        set_al(c, local8(m, c, -0x04));
        uint8_t target = local8(m, c, -0x16);
        cmp8(c, get_al(c), target);
        if (get_al(c) == target)
            break;
    }
    return finish(m, c);
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    store8(m, c, -0x01, 0);
    c->ax = xor16(c, c->ax, c->ax);
    storew(m, c, -0x14, c->ax);
    storew(m, c, -0x12, c->ax);
    store8(m, c, -0x02, 7);

    /* The call at 0400h takes the two words pushed as 1 and 7. */
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 7);
    if (!call_00B0_0048(m, c, 0x0405))
        return false;
    store8(m, c, -0x03, get_al(c));

    c->di = les(m, c, c->ss, frame(c, 0x06));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t head = rd8(m, c->es, (uint16_t)(c->di + 2));
    cmp8(c, head, 0);
    if (head == 0)
        return finish(m, c);

    /* The call at 0420h takes the two words stored at bp + 8 and bp + 6. */
    push16(m, c, rd16(m, c->ss, frame(c, 0x08)));
    push16(m, c, rd16(m, c->ss, frame(c, 0x06)));
    if (!call_00BA_23B7(m, c, 0x0425))
        return false;

    cbw(c);
    c->di = c->ax;
    uint8_t stop = rd8(m, c->ds, (uint16_t)(c->di + PR_SIDE_ACTIVE_CHARACTER_COUNT));
    cmp8(c, stop, 0);
    if (stop == 0)
        return finish(m, c);

    c->di = les(m, c, c->ds, 0x49d2);
    uint16_t wide = rd16(m, c->es, (uint16_t)(c->di + 0x1ca));
    cmp16(c, wide, 0);
    if (wide != 0)
        return finish(m, c);

    return passes(m, c);
}

static void ovl_0031_03e4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_select_and_dispatch_eligible_inventory_item, 0x03E4u, ovl_0031_03e4)
