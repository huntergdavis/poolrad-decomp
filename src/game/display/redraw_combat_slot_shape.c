/* OVL_03C6_1298, GAME.OVR unit 3C6h [1298h,12FBh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(0BE7)
DOS16_CALL_NEAR(0C0F)
DOS16_CALL_NEAR(0996)

/* OVL_03C6_1298 - Turbo Pascal routine, 4 argument words, no locals.
 * The far pointer kept at DS:0x6716 addresses a record with byte fields 4 and 5. */

/* PUSH the word stored at a frame slot. */
static void push_frame_word(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value; PUSH AX (AX is pushed whole, so AL really changes). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* LES the pointer stored at DS:0x6716 into DI (helper sets ES). */
static void load_rec_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x6716);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* store argument byte [bp+6] into record field 4 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 4), get_al(c));

    /* near calls (push cs included) with the two frame words as arguments */
    push_frame_word(m, c, 0x0C);
    push_frame_word(m, c, 0x0A);
    if (!call_near_0C5F(m, c, 0x12B0))
        return false;

    /* XOR AH,AH (AH becomes 0, FLAGS set); DI = AX shl 1 shl 1;
     * the byte at DS:DI+5F2Ah becomes record field 5. */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x5F2A)));
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 5), get_al(c));

    push_frame_word(m, c, 0x0C);
    push_frame_word(m, c, 0x0A);
    if (!call_near_0BE7(m, c, 0x12CE))
        return false;
    push16(m, c, c->ax);                /* callee's AX is pushed as-is */

    push_frame_word(m, c, 0x0C);
    push_frame_word(m, c, 0x0A);
    if (!call_near_0C0F(m, c, 0x12D9))
        return false;
    push16(m, c, c->ax);                /* again the callee's AX */

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
    push_al(m, c, 8);
    if (!call_near_0996(m, c, 0x12E5))
        return false;

    /* finally field 4 = 0, field 5 = 1 */
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 5), 1);
    return true;
}

static void ovl_03c6_1298(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;                       /* a callee did not come back */
    c->bp = pop16(m, c);
    retf(m, c, 8);                    /* four argument words */
}

DOS16_HANDLER(pr_redraw_combat_slot_shape, 0x1298u, ovl_03c6_1298)
