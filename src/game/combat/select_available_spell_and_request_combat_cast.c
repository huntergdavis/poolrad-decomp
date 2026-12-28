/* OVL_0031_0545, GAME.OVR unit 31h [0545h,0675h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_NEAR(02EB)
DOS16_CALL_FAR(0068, 006B)

/* Offsets inside this routine's own frame. The frame is in the SS segment,
 * and every offset is 16 bits wide, so a negative one wraps. */
static uint16_t frame(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

/* One byte of the routine's own local variables. */
static uint8_t local8(machine *m, cpu *c, int off)
{
    return rd8(m, c->ss, frame(c, off));
}

static void store8(machine *m, cpu *c, int off, uint8_t v)
{
    wr8(m, c->ss, frame(c, off), v);
}

/* MOV AL,value; PUSH AX - the high half pushed is whatever AH already holds. */
/* AL = the byte at bp - 0x21, AH = 0, then DI = AL + the word stored at bp + 6,
 * which is where the byte at DI + 0x17 was read from. */
static uint16_t cell8(machine *m, cpu *c)
{
    set_al(c, local8(m, c, -0x21));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, frame(c, 0x06));
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + 0x17);
}

/* The byte at bp - 0x21 runs from 0 to 0x14. For each value where the byte at
 * DI + 0x17 is not 0, that byte is copied to bp + DI - 0x16 and the byte at
 * bp - 0x20 is raised by one. */
static void count_pass(machine *m, cpu *c)
{
    store8(m, c, -0x21, 0);
    bool first_pass = true;
    for (;;) {
        if (!first_pass)
            store8(m, c, -0x21, inc8(c, local8(m, c, -0x21)));
        first_pass = false;

        cell8(m, c);
        uint8_t found = rd8(m, c->es, (uint16_t)(c->di + 0x17));
        cmp8(c, found, 0);
        if (found != 0) {
            cell8(m, c);
            set_dl(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
            set_al(c, local8(m, c, -0x20));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x16), get_dl(c));
            store8(m, c, -0x20, inc8(c, local8(m, c, -0x20)));
        }

        uint8_t n = local8(m, c, -0x21);
        cmp8(c, n, 0x14);
        if (n == 0x14)
            break;
    }
}

/* After the call at 0660h: the word at bp - 0x1d is written only when the byte
 * there was already 0. The byte at bp - 1 then takes that word's low byte. */
static bool finish(machine *m, cpu *c)
{
    uint8_t left = local8(m, c, -0x23);
    cmp8(c, left, 0);
    if (left != 0) {
        push_byte_arg(m, c, left);
        push_byte_arg(m, c, 1);
        c->di = frame(c, -0x1d);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0068_006B(m, c, 0x0660))
            return false;
    } else {
        store8(m, c, -0x1d, 0);
    }
    set_al(c, local8(m, c, -0x1d));
    wr8(m, c->ss, frame(c, -0x01), get_al(c));
    set_al(c, local8(m, c, -0x01));
    return true;
}

/* The two nested passes from 05e3h down. The outer one repeats while the byte at
 * bp - 0x1e stays at or below the byte at bp - 0x1c and the byte at bp - 0x23
 * stays 0; the inner one repeats while the byte at bp - 0x1f stays below 4 and
 * that byte at bp - 0x23 stays 0. Leaving either test early reaches finish. */
static bool passes(machine *m, cpu *c)
{
    for (;;) {
        set_al(c, local8(m, c, -0x1e));
        uint8_t limit = local8(m, c, -0x1c);
        cmp8(c, get_al(c), limit);
        if (get_al(c) > limit)
            return finish(m, c);

        uint8_t done = local8(m, c, -0x23);
        cmp8(c, done, 0);
        if (done != 0)
            return finish(m, c);

        store8(m, c, -0x1f, 1);
        for (;;) {
            uint8_t step = local8(m, c, -0x1f);
            cmp8(c, step, 4);
            if (step >= 4)
                break;
            uint8_t stop = local8(m, c, -0x23);
            cmp8(c, stop, 0);
            if (stop != 0)
                break;

            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, local8(m, c, -0x20));
            if (!call_00B0_0048(m, c, 0x060D))
                return false;

            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = dec16(c, c->ax);
            store8(m, c, -0x21, get_al(c));
            set_al(c, local8(m, c, -0x21));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x16)));
            store8(m, c, -0x22, get_al(c));

            /* The call at 062fh takes the two words stored at bp + 8 and bp + 6,
             * then the bytes kept at bp - 0x22 and bp - 0x1b. */
            push16(m, c, rd16(m, c->ss, frame(c, 0x08)));
            push16(m, c, rd16(m, c->ss, frame(c, 0x06)));
            push_byte_arg(m, c, local8(m, c, -0x22));
            push_byte_arg(m, c, local8(m, c, -0x1b));
            if (!call_near_02EB(m, c, 0x0632))
                return false;

            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                set_al(c, local8(m, c, -0x22));
                store8(m, c, -0x23, get_al(c));
            }
            store8(m, c, -0x1f, inc8(c, local8(m, c, -0x1f)));
        }

        store8(m, c, -0x1b, dec8(c, local8(m, c, -0x1b)));
        store8(m, c, -0x1e, inc8(c, local8(m, c, -0x1e)));
    }
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    store8(m, c, -0x20, 0);

    c->di = les(m, c, c->ss, frame(c, 0x06));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t head = rd8(m, c->es, (uint16_t)(c->di + 1));
    cmp8(c, head, 0);
    if (head != 0)
        count_pass(m, c);                 /* this pass ends where the jump target is */

    store8(m, c, -0x23, 0);
    store8(m, c, -0x1b, 7);

    /* The call at 05a7h takes the two words pushed as 1 and 7. */
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 7);
    if (!call_00B0_0048(m, c, 0x05AC))
        return false;

    store8(m, c, -0x1c, get_al(c));
    store8(m, c, -0x1e, 1);

    uint8_t copied = local8(m, c, -0x20);
    cmp8(c, copied, 0);
    if (copied == 0)
        return finish(m, c);

    c->di = les(m, c, c->ss, frame(c, 0x06));
    uint8_t wide = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, wide, 0x7f);
    if (wide <= 0x7f) {
        uint8_t flag = rd8(m, c->ds, 0x6e30);
        cmp8(c, flag, 0);
        if (flag == 0)
            return finish(m, c);
    }

    /* The call at 05d4h takes the two words stored at bp + 8 and bp + 6. */
    push16(m, c, rd16(m, c->ss, frame(c, 0x08)));
    push16(m, c, rd16(m, c->ss, frame(c, 0x06)));
    if (!call_00BA_23B7(m, c, 0x05D9))
        return false;

    cbw(c);
    c->di = c->ax;
    uint8_t stop = rd8(m, c->ds, (uint16_t)(c->di + PR_SIDE_ACTIVE_CHARACTER_COUNT));
    cmp8(c, stop, 0);
    if (stop == 0)
        return finish(m, c);

    if (!passes(m, c))
        return false;
    return true;
}

static void ovl_0031_0545(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x24);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_select_available_spell_and_request_combat_cast, 0x0545u, ovl_0031_0545)
