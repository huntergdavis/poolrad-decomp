/* OVL_0077_1F52, GAME.OVR unit 77h [1F52h,211Ah).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_NEAR(28BE)
DOS16_CALL_FAR(008F, 0052)
DOS16_CALL_FAR(008F, 005C)
DOS16_CALL_FAR(008F, 0057)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(03F1, 0137)

/* The eight words that the calls at 1f59h and 20a1h take: two words read from
 * 0x4716, two words read from the frame, then four zeros. */
static void push_record(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x4718));
    push16(m, c, rd16(m, c->ds, 0x4716));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xc)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xa)));
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
}

/* The six words 1, 0x15, 0x26, 0x16, 0e and 1 that the calls at 1f7eh,
 * 2066h and 20c2h take. MOV AL,value; PUSH AX - the high byte pushed is whatever
 * AH holds. */
static void push_six(machine *m, cpu *c)
{
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x15);
    push16(m, c, c->ax);
    set_al(c, 0x26);
    push16(m, c, c->ax);
    set_al(c, 0x16);
    push16(m, c, c->ax);
    set_al(c, 0xe);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
}

/* PUSH SS, PUSH DI for the frame address at bp - off, then PUSH CS, PUSH DI for
 * that code offset; the pair the calls at 1f99h, 1fb7h, 2049h, 2083h and 20ddh take. */
static void push_pair(machine *m, cpu *c, int off, uint16_t code)
{
    c->di = frame_address(c, off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = code;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* LES DI, PTR [bp + 0xa]; PUSH ES; PUSH DI - the far pointer the calls at
 * 1fa3h, 208dh and 20e7h take. */
static void push_far(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

/* The block from 1ff2h: set the byte at bp - 9, take 0c8h from the word at
 * bp - 4, borrow-subtract 0 from the word at bp - 2, and hand that word to the
 * call at 2002h. */
static bool first_flag(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_address(c, -9), 1);
    wr16(m, c->ss, frame_address(c, -4),
         sub16(c, rd16(m, c->ss, frame_address(c, -4)), 0xc8));
    wr16(m, c->ss, frame_address(c, -2),
         sbb16(c, rd16(m, c->ss, frame_address(c, -2)), 0));
    push16(m, c, rd16(m, c->ss, frame_address(c, -4)));
    if (!call_008F_0052(m, c, 0x2007))
        return false;
    return true;
}

/* The block from 2009h: that address goes to the call at 200eh, and the two words
 * it leaves are stored at bp - 8 and bp - 6. */
static bool second_block(machine *m, cpu *c);
static bool second_flag(machine *m, cpu *c);

static bool second_pair(machine *m, cpu *c)
{
    push_pair(m, c, -0x29, 0x1eff);
    if (!call_0AF8_0B0B(m, c, 0x204E))
        return false;
    if (!call_00BA_1693(m, c, 0x2053))
        return false;
    return true;
}

static bool second_block(machine *m, cpu *c)
{
    c->di = 0x67f4;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_008F_005C(m, c, 0x2013))
        return false;
    wr16(m, c->ss, frame_address(c, -8), c->ax);
    wr16(m, c->ss, frame_address(c, -6), c->dx);

    uint16_t dy = rd16(m, c->ss, frame_address(c, -6));
    cmp16(c, dy, 0);
    if ((int16_t)dy > 0)
        return second_flag(m, c);
    if ((int16_t)dy < 0)
        return second_pair(m, c);
    uint16_t dx = rd16(m, c->ss, frame_address(c, -8));
    cmp16(c, dx, 0xc8);
    if (dx >= 0xc8)
        return second_flag(m, c);
    return second_pair(m, c);
}

/* The block from 2028h, the same shape as the one at 1ff2h but for bp - 8 and
 * bp - 6, and handing that word to the call at 2038h. */
static bool second_flag(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_address(c, -9), 1);
    wr16(m, c->ss, frame_address(c, -8),
         sub16(c, rd16(m, c->ss, frame_address(c, -8)), 0xc8));
    wr16(m, c->ss, frame_address(c, -6),
         sbb16(c, rd16(m, c->ss, frame_address(c, -6)), 0));
    push16(m, c, rd16(m, c->ss, frame_address(c, -8)));
    if (!call_008F_0057(m, c, 0x203D))
        return false;
    return true;
}

static bool last_block(machine *m, cpu *c);

/* The block from 2099h: clear that byte at 0x35, then the same three calls again
 * with 0x1f36 as the code offset, and leave 1 in the byte at the record. */
static bool tail_block(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
    wr8(m, c->es, (uint16_t)(c->di + 0x35), 0);

    push_record(m, c);
    if (!call_00BA_0442(m, c, 0x20C0))
        return false;
    push_six(m, c);
    push_pair(m, c, -0x109, 0x1f36);
    if (!call_0AF8_0B0B(m, c, 0x20E2))
        return false;
    push_far(m, c);
    if (!call_0AF8_0B98(m, c, 0x20EC))
        return false;
    if (!call_0709_0768(m, c, 0x20F1))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, (uint16_t)(c->di), 1);
    return last_block(m, c);
}

/* The block from 20f8h: the call at 20feh only happens when that byte at bp - 9
 * is not zero, and then 1, 0x15, 0x26 and 0x16 go to the call at 210fh. */
static bool last_block(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, frame_address(c, -9));
    cmp8(c, flag, 0);
    if (flag != 0) {
        if (!call_0709_0DBE(m, c, 0x2103))
            return false;
    }
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x15);
    push16(m, c, c->ax);
    set_al(c, 0x26);
    push16(m, c, c->ax);
    set_al(c, 0x16);
    push16(m, c, c->ax);
    if (!call_03F1_0137(m, c, 0x2114))
        return false;
    return true;
}

/* The block from 2053h. */
static bool middle_block(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, frame_address(c, -9));
    cmp8(c, flag, 0);
    if (flag != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xa));
        uint8_t marked = rd8(m, c->es, (uint16_t)(c->di + 0x35));
        cmp8(c, marked, 0);
        if (marked != 0)
            return tail_block(m, c);

        push_six(m, c);
        push_pair(m, c, -0x109, 0x1f10);
        if (!call_0AF8_0B0B(m, c, 0x2088))
            return false;
        push_far(m, c);
        if (!call_0AF8_0B98(m, c, 0x2092))
            return false;
        if (!call_0709_0768(m, c, 0x2097))
            return false;
    }
    return last_block(m, c);
}

/* The block from 1fd1h: that near call leaves two words, and the sign of the
 * second one and the size of the first one say which of the two blocks runs. */
static bool first_call_block(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5d94));
    push16(m, c, rd16(m, c->ds, 0x5d92));
    if (!call_near_28BE(m, c, 0x1FDD))
        return false;
    wr16(m, c->ss, frame_address(c, -4), c->ax);
    wr16(m, c->ss, frame_address(c, -2), c->dx);

    uint16_t dy = rd16(m, c->ss, frame_address(c, -2));
    cmp16(c, dy, 0);
    if ((int16_t)dy > 0)
        return first_flag(m, c);
    if ((int16_t)dy < 0)
        return second_block(m, c);
    uint16_t dx = rd16(m, c->ss, frame_address(c, -4));
    cmp16(c, dx, 0xc8);
    if (dx >= 0xc8)
        return first_flag(m, c);
    return second_block(m, c);
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_address(c, -9), 0);

    push_record(m, c);
    if (!call_00BA_0442(m, c, 0x1F7C))
        return false;
    push_six(m, c);
    push_pair(m, c, -0x109, 0x1ec8);
    if (!call_0AF8_0B0B(m, c, 0x1F9E))
        return false;
    push_far(m, c);
    if (!call_0AF8_0B98(m, c, 0x1FA8))
        return false;
    if (!call_0709_0768(m, c, 0x1FAD))
        return false;
    push_pair(m, c, -0x18, 0x1ef0);
    if (!call_0AF8_0B0B(m, c, 0x1FBC))
        return false;
    set_al(c, 0xd);
    push16(m, c, c->ax);
    set_al(c, 0xa);
    push16(m, c, c->ax);
    set_al(c, 0xf);
    push16(m, c, c->ax);
    if (!call_03C5_0039(m, c, 0x1FCA))
        return false;

    cmp8(c, get_al(c), 0x59);
    if (get_al(c) != 0x59)
        return middle_block(m, c);          /* the jmp at 1fceh reaches 2053h */
    if (!first_call_block(m, c))
        return false;
    return middle_block(m, c);
}

static void ovl_0077_1f52(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x10a);
    if (!body(m, c))
        return;                                   /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_0077_1f52, 0x1F52u, ovl_0077_1f52)
