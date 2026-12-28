/* RES_0709_0B66, START.EXE segment 709h [0B66h,0BF5h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(09E3)
DOS16_CALL_FAR(0AF8, 13B1)

/* Frame slots are read and written through SS; the offset wraps at 16 bits. */
static uint16_t frame_word(machine *m, cpu *c, int off)
{
    return rd16(m, c->ss, (uint16_t)(c->bp + off));
}

static uint8_t frame_byte(machine *m, cpu *c, int off)
{
    return rd8(m, c->ss, (uint16_t)(c->bp + off));
}

static void frame_store(machine *m, cpu *c, int off, uint16_t v)
{
    wr16(m, c->ss, (uint16_t)(c->bp + off), v);
}

/* LEA DI,[bp+N]; PUSH SS; PUSH DI - pushes the address of one frame slot. */
static void push_frame_address(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AX,value; PUSH AX */
static void push_ax(machine *m, cpu *c, uint16_t v)
{
    c->ax = v;
    push16(m, c, c->ax);
}

/* MOV AL,value; PUSH AX - the high byte pushed is whatever AH already holds. */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Whether to store 1 at bp-0x5a: the words at bp-0x2d and bp-0x2f. */
static bool wants_clearance(machine *m, cpu *c)
{
    uint16_t first = frame_word(m, c, -0x2d);
    cmp16(c, first, 1);
    if ((int16_t)first > 1)
        return true;                      /* JG taken */
    if ((int16_t)first < 1)
        return (int16_t)first < 0;        /* JL taken: only a negative first word stores 1 */

    uint16_t second = frame_word(m, c, -0x2f);
    cmp16(c, second, 0);
    if (second != 0)
        return true;                      /* JA taken: unsigned compare with 0 */
    return false;                         /* first is 1, so the later JG leaves the store out */
}

/* One trip from the address pushes back to the test that repeats them. */
static bool pass(machine *m, cpu *c)
{
    for (;;) {
        push_frame_address(m, c, -0x15a);
        push_frame_address(m, c, -0x2b);
        push_al(m, c, frame_byte(m, c, 6));
        push_al(m, c, 6);
        if (!call_near_09E3(m, c, 0x0b96))
            return false;

        push_frame_address(m, c, -0x58);
        push_ax(m, c, 0x28);
        if (!call_0AF8_0B25(m, c, 0x0ba4))
            return false;

        push_frame_address(m, c, -0x58);
        push_frame_address(m, c, -0x5a);
        if (!call_0AF8_13B1(m, c, 0x0bb3))
            return false;

        /* The words the call left in AX and DX are stored in the two frame slots. */
        frame_store(m, c, -0x2f, c->ax);
        frame_store(m, c, -0x2d, c->dx);

        uint16_t marker = frame_word(m, c, -0x5a);
        cmp16(c, marker, 0);
        if (marker == 0 && wants_clearance(m, c))
            frame_store(m, c, -0x5a, 1);

        marker = frame_word(m, c, -0x5a);
        cmp16(c, marker, 0);
        if (marker != 0)
            continue;                     /* JNE back to 0b80 */
        return true;                      /* its FLAGS are what the routine returns with */
    }
}

static void res_0709_0b66(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x15a);

    /* The far pointer held at bp+8: ES gets its segment, DI the offset. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 8));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_frame_address(m, c, -0x2b);
    push_ax(m, c, 0x28);
    if (!call_0AF8_0B25(m, c, 0x0b80))
        return;

    if (!pass(m, c))
        return;

    c->ax = frame_word(m, c, -0x2f);
    frame_store(m, c, -2, c->ax);
    c->ax = frame_word(m, c, -2);
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_read_numeric_text_until_parse_and_range_accept, 0x0B66u, res_0709_0b66)
