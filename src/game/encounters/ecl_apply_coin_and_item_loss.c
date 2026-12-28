/* OVL_001C_1DB1, GAME.OVR unit 1Ch [1DB1h,1E9Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 119A)
DOS16_CALL_FAR(0AF8, 118C)
DOS16_CALL_FAR(002B, 0084)
DOS16_CALL_FAR(002B, 0089)

/* Frame slots (below BP) and the data-segment words this routine reads. */
enum {
    S_ANS1 = -0x11,   /* word slot */
    S_ANS2 = -0xf,    /* word slot */
    S_ANS3 = -0xd,    /* word slot */
    S_PTR1 = -7,      /* word slot holding a far pointer's offset */
    S_PTR2 = -5,      /* word slot holding that pointer's segment */
    S_BUF1 = -0xb,
    S_BUF2 = -9,
    B_RES1 = -1,      /* byte slots, named by their offset below BP */
    B_RES2 = -2,
    B_RES3 = -3,
    D_PTR_SEG = 0x5d94, /* data-segment word: segment of the routine's far pointer */
    D_PTR_OFF = 0x5d92, /* data-segment word: offset of that pointer */
    D_WORD1 = 0x5d96,   /* data-segment word read into AX */
    D_WORD2 = 0x5d98    /* data-segment word read into DX */
};

/* PUSH word ptr [bp + slot]: a frame slot, read from SS. */
static void push_frame_word(machine *m, cpu *c, int slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* PUSH word ptr [off]: a data-segment word. */
static void push_ds_word(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ds, off));
}

/* MOV AL,v; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* The three one-byte results, each asked for with a 0025h or 002Ah helper.
 * Returns false if a callee did not come back. */
static bool ask_three_bytes(machine *m, cpu *c)
{
    push_al(m, c, 3);
    if (!call_002B_002A(m, c, 0x1DBF))
        return false;

    push_al(m, c, 1);
    if (!call_002B_0025(m, c, 0x1DC7))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + B_RES1), get_al(c));

    push_al(m, c, 2);
    if (!call_002B_0025(m, c, 0x1DD2))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + B_RES2), get_al(c));
    return true;
}

/* The byte count in [bp-2] as DX, subtracted from 100 decimal and sign-extended
 * with CWD, is handed to the two runtime calls in CX/SI/DI. */
static bool ask_two_values(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + B_RES2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH clears the high byte */
    c->dx = c->ax;
    c->ax = 0x64;
    c->ax = sub16(c, c->ax, c->dx);              /* SUB AX,DX sets FLAGS */
    cwd(c);                                     /* DX = sign extension of AX */
    if (!call_0AF8_119A(m, c, 0x1DE7))
        return false;

    c->cx = 0x87;
    c->si = xor16(c, c->si, c->si);             /* XOR SI,SI clears SI and sets FLAGS */
    c->di = 0x4800;
    if (!call_0AF8_118C(m, c, 0x1DF4))
        return false;

    wr16(m, c->ss, (uint16_t)(c->bp + S_ANS1), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + S_ANS2), c->bx);
    wr16(m, c->ss, (uint16_t)(c->bp + S_ANS3), c->dx);

    push_al(m, c, 2);
    if (!call_002B_0025(m, c, 0x1E05))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + B_RES3), get_al(c));
    return true;
}

/* The first answer call: the three stored answers plus the far pointer kept
 * in the data segment, then the one-byte answer from 0089h. */
static bool ask_first_answer(machine *m, cpu *c)
{
    push_frame_word(m, c, S_ANS3);
    push_frame_word(m, c, S_ANS2);
    push_frame_word(m, c, S_ANS1);
    push_ds_word(m, c, D_PTR_SEG);
    push_ds_word(m, c, D_PTR_OFF);
    if (!call_002B_0084(m, c, 0x1E24))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + B_RES3)));
    push16(m, c, c->ax);
    push_ds_word(m, c, D_PTR_SEG);
    push_ds_word(m, c, D_PTR_OFF);
    return call_002B_0089(m, c, 0x1E35);
}

/* The repeating part from 1E44h: stop when the two words in [bp-7] and [bp-5]
 * are both zero; otherwise ask for the next pair through 0084h and 0089h. */
static bool answer_loop(machine *m, cpu *c)
{
    for (;;) {
        /* MOV AX,[bp-7]; OR AX,[bp-5]; JE leaves when the result is zero. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + S_PTR1));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + S_PTR2)));
        if (c->ax == 0)
            return true;

        /* The far pointer in [bp-7] (offset) and [bp-5] (segment). */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xc8));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xca));
        wr16(m, c->ss, (uint16_t)(c->bp + S_BUF1), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + S_BUF2), c->dx);

        push_frame_word(m, c, S_ANS3);
        push_frame_word(m, c, S_ANS2);
        push_frame_word(m, c, S_ANS1);
        push_frame_word(m, c, S_PTR2);
        push_frame_word(m, c, S_PTR1);
        if (!call_002B_0084(m, c, 0x1E73))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + B_RES3)));
        push16(m, c, c->ax);
        push_frame_word(m, c, S_PTR2);
        push_frame_word(m, c, S_PTR1);
        if (!call_002B_0089(m, c, 0x1E82))
            return false;

        /* Read the pair the answer left in the record. */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp + S_PTR1), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + S_PTR2), c->dx);
    }
}

static void ovl_001c_1db1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);   /* SUB SP,12h sets FLAGS seen by the first call */

    if (!ask_three_bytes(m, c))
        return;
    if (!ask_two_values(m, c))
        return;

    /* CMP byte [bp-1h],0; JNE leaves the two answer calls behind and enters
     * the record loop instead. */
    sub8(c, rd8(m, c->ss, (uint16_t)(c->bp + B_RES1)), 0);
    if (rd8(m, c->ss, (uint16_t)(c->bp + B_RES1)) != 0) {
        /* The two words the program keeps for the current record. */
        c->ax = rd16(m, c->ds, D_WORD1);
        c->dx = rd16(m, c->ds, D_WORD2);
        wr16(m, c->ss, (uint16_t)(c->bp + S_PTR1), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + S_PTR2), c->dx);
        if (!answer_loop(m, c))
            return;
    } else {
        if (!ask_first_answer(m, c))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_apply_coin_and_item_loss, 0x1DB1u, ovl_001c_1db1)
