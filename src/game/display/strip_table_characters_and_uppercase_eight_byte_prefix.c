/* RES_0802_0425, START.EXE segment 802h [0425h,050Fh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_NEAR(0356)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0AF8, 182A)

/* Frame slots below the base pointer. */
enum {
    DST = -0x301,           /* only its address is pushed */
    SRC = -0x201,           /* only its address is pushed */
    OUT = -0x100,           /* its address is pushed; copy_loop also reads and writes its bytes */
    CNT = -0x101,           /* byte counter */
    LIMIT = -0x102          /* byte upper bound */
};

/* LEA the frame slot into DI. */
static void frame_to_di(cpu *c, int slot)
{
    c->di = (uint16_t)(c->bp + slot);
}

/* Push SS,DI: a far pointer whose segment word is SS. */
static void push_ss_di(machine *m, cpu *c)
{
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AX,v; PUSH AX (the whole word is pushed). */
static void push_ax(machine *m, cpu *c, uint16_t v)
{
    c->ax = v;
    push16(m, c, c->ax);
}

/* The byte in [bp-101h]. */
static uint8_t counter(machine *m, cpu *c)
{
    return rd8(m, c->ss, (uint16_t)(c->bp + CNT));
}

/* MOV AL,byte [bp-101h]; XOR AH,AH; MOV DI,AX: DI becomes the counter byte. */
static void counter_to_di(machine *m, cpu *c)
{
    set_al(c, counter(m, c));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
}

/* The final block at 04F5h: push SS,DI, then the far pointer in [bp+0Ah],
 * then AX=28h and the 0B25h call. */
static bool run_tail(machine *m, cpu *c)
{
    frame_to_di(c, OUT);
    push_ss_di(m, c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xA));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ax(m, c, 0x28);
    return call_0AF8_0B25(m, c, 0x0509);
}

/* The 044Bh..0487h repetition: push the addresses of [bp-301h], [bp-100h]
 * and [bp-201h], take one byte through the 0C3Bh and 0356h helpers, then write
 * 0FFh through 0B25h. It repeats while the counter byte is not 0Ah,
 * incrementing on the way back. */
static bool fill_loop(machine *m, cpu *c)
{
    for (;;) {
        frame_to_di(c, DST);
        push_ss_di(m, c);
        frame_to_di(c, OUT);
        push_ss_di(m, c);
        frame_to_di(c, SRC);
        push_ss_di(m, c);

        counter_to_di(m, c);
        /* [di + 0D19h] has no segment override, so it reads DS:DI. */
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0xD19)));
        push16(m, c, c->ax);
        if (!call_0AF8_0C3B(m, c, 0x046F))
            return false;
        if (!call_near_0356(m, c, 0x0473))
            return false;

        frame_to_di(c, OUT);
        push_ss_di(m, c);
        push_ax(m, c, 0xFF);
        if (!call_0AF8_0B25(m, c, 0x0482))
            return false;

        /* CMP byte [bp-101h],0Ah; JNE leaves through the increment. */
        cmp8(c, counter(m, c), 0x0A);
        if (counter(m, c) != 0x0A) {
            wr8(m, c->ss, (uint16_t)(c->bp + CNT), inc8(c, counter(m, c)));
            continue;
        }
        return true;
    }
}

/* The 04CBh..04F3h repetition: read one byte at [bp+DI-100h] through the
 * 182Ah helper and write the value it leaves back at the same place. It repeats
 * while the counter byte differs from the byte in [bp-102h], incrementing the
 * counter on the way back at 04C7h. */
static bool copy_loop(machine *m, cpu *c)
{
    for (;;) {
        counter_to_di(m, c);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di + OUT)));
        push16(m, c, c->ax);
        if (!call_0AF8_182A(m, c, 0x04DD))
            return false;

        set_dl(c, get_al(c));
        counter_to_di(m, c);
        wr8(m, c->ss, (uint16_t)(c->bp + c->di + OUT), get_dl(c));

        /* MOV AL,byte [bp-101h]; CMP AL,byte [bp-102h]; JNE leaves through the
         * increment at 04C7h. */
        set_al(c, counter(m, c));
        cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + LIMIT)));
        if (get_al(c) != rd8(m, c->ss, (uint16_t)(c->bp + LIMIT))) {
            wr8(m, c->ss, (uint16_t)(c->bp + CNT), inc8(c, counter(m, c)));
            continue;
        }
        return true;
    }
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    /* Read the far pointer in [bp+6] and push it as ES,DI. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);

    /* Push SS,DI of [bp-100h] and 0FFh, then the 0B25h call; start the counter at 1. */
    frame_to_di(c, OUT);
    push_ss_di(m, c);
    push_ax(m, c, 0xFF);
    if (!call_0AF8_0B25(m, c, 0x0440))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + CNT), 1);

    if (!fill_loop(m, c))
        return false;

    /* Push SS,DI of [bp-201h] and of [bp-100h], then 1 and 8, for the 0B57h call. */
    frame_to_di(c, SRC);
    push_ss_di(m, c);
    frame_to_di(c, OUT);
    push_ss_di(m, c);
    push_ax(m, c, 1);
    push_ax(m, c, 8);
    if (!call_0AF8_0B57(m, c, 0x04A2))
        return false;

    /* Push SS,DI of [bp-100h] and 0FFh, then the 0B25h call again. */
    frame_to_di(c, OUT);
    push_ss_di(m, c);
    push_ax(m, c, 0xFF);
    if (!call_0AF8_0B25(m, c, 0x04B1))
        return false;

    /* Copy the low byte of [bp-100h] into [bp-102h]; AL=1, then
     * CMP AL,byte [bp-102h]: JA skips the repetition when AL is above it. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + OUT)));
    wr8(m, c->ss, (uint16_t)(c->bp + LIMIT), get_al(c));
    set_al(c, 1);
    cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + LIMIT)));
    if ((uint16_t)get_al(c) > (uint16_t)rd8(m, c->ss, (uint16_t)(c->bp + LIMIT)))
        return run_tail(m, c);

    /* JA not taken: store AL in the counter byte, then jump to the loop head. */
    wr8(m, c->ss, (uint16_t)(c->bp + CNT), get_al(c));
    if (!copy_loop(m, c))
        return false;
    return run_tail(m, c);
}

static void res_0802_0425(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    /* SUB SP,302h sets FLAGS, and those FLAGS reach the first call. */
    c->sp = sub16(c, c->sp, 0x302);

    if (!body(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_strip_table_characters_and_uppercase_eight_byte_prefix, 0x0425u, res_0802_0425)
