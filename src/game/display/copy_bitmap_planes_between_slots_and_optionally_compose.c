/* OVL_006C_35BE, GAME.OVR unit 6Ch [35BEh,37C8h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0464, 1E5C)

/* Frame slots used by this routine. */
enum { L1 = 0x01, NEG24 = 0x24, NEG26 = 0x26, NEG28 = 0x28, NEG22 = 0x22, NEG12 = 0x12, ARG8 = 0x08, FRAME = 0x28 };

/* MOV AL,byte ptr [bp+slot]; XOR AH,AH; MOV DI,AX; MOV CL,3; SHL DI,CL */
static void widen_to_di(machine *m, cpu *c, uint16_t slot)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + slot)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
}

/* widen_to_di, then LES DI,ptr [DI+base] : a DI-addressed operand uses DS. */
static void widen_and_les(machine *m, cpu *c, uint16_t slot, uint16_t base)
{
    widen_to_di(m, c, slot);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + base));
}

/* PUSH ES; PUSH DI : the two words of the address held in ES:DI. */
static void push_es_di(machine *m, cpu *c)
{
    push16(m, c, c->es);
    push16(m, c, c->di);
}

/* 36EFh..3709h: two writes into the frame, addressed by the byte at bp-1. */
static void stage_a(machine *m, cpu *c)
{
    set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    wr8(m, c->ss, (uint16_t)(c->bp + c->di - NEG12), get_dl(c));

    set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    wr8(m, c->ss, (uint16_t)(c->bp + c->di - NEG22), get_dl(c));
}

/* 3718h..3769h: the byte at ES:DI+C0h split into two halves, written into the frame. */
static void stage_b(machine *m, cpu *c)
{
    /* Low half: AND AL,0Fh. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - NEG28));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)));
    set_al(c, and8(c, get_al(c), 0x0F));
    set_dl(c, get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    wr8(m, c->ss, (uint16_t)(c->bp + c->di - NEG22), get_dl(c));

    /* High half: AND AL,0F0h then SHR AX,4. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - NEG28));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)));
    set_al(c, and8(c, get_al(c), 0xF0));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shr16(c, c->ax, get_cl(c));
    set_dl(c, get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - L1)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 8);
    c->di = c->ax;
    wr8(m, c->ss, (uint16_t)(c->bp + c->di - NEG22), get_dl(c));
}

/* The three PUSH ES / PUSH DI / PUSH word groups before each call to 0AF8h:1685h. */
static bool call_group(machine *m, cpu *c, uint16_t base1, uint16_t base2,
                       uint16_t ret_ip)
{
    widen_and_les(m, c, 0x0C, base1);
    c->di = add16(c, c->di, 0x17);
    push_es_di(m, c);

    widen_and_les(m, c, 0x0A, base2);
    c->di = add16(c, c->di, 0x17);
    push_es_di(m, c);

    widen_and_les(m, c, 0x0A, base2);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x11)));
    return call_0AF8_1685(m, c, ret_ip);
}

/* 366Fh and 36A1h: the same groups, but the address comes from a second LES. */
static bool call_group_les(machine *m, cpu *c, uint16_t base1, uint16_t base2,
                           uint16_t ret_ip)
{
    widen_and_les(m, c, 0x0C, base1);
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13));
    push_es_di(m, c);

    widen_and_les(m, c, 0x0A, base2);
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13));
    push_es_di(m, c);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - NEG24)));
    return call_0AF8_1685(m, c, ret_ip);
}

/* 3772h and 379Ah: eight argument words each for the call to 0464h:1E5Ch. */
static bool pair_of_calls(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - NEG12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - NEG22);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    widen_to_di(m, c, 0x0A);
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x5E5C)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x5E5A)));
    if (!call_0464_1E5C(m, c, 0x379A))
        return false;

    c->di = (uint16_t)(c->bp - NEG12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - NEG22);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    widen_to_di(m, c, 0x0A);
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x5E60)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x5E5E)));
    return call_0464_1E5C(m, c, 0x37C2);
}

/* Everything between the prologue and the epilogue. */
static bool body(machine *m, cpu *c)
{
    /* 35C4h: store the word at ES:DI+11h in the frame slot bp-24h. */
    widen_and_les(m, c, 0x0A, 0x5E5A);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11));
    wr16(m, c->ss, (uint16_t)(c->bp - NEG24), c->ax);

    /* 35DAh: CMP byte ptr [4A1Eh],1 ; JNE 35EBh */
    uint8_t selector = rd8(m, c->ds, 0x4A1E);
    cmp8(c, selector, 1);
    if (selector == 1) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - NEG24));
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
        wr16(m, c->ss, (uint16_t)(c->bp - NEG24), c->ax);
    }

    /* Three arguments, then the call at 3628h. */
    if (!call_group(m, c, 0x5E5A, 0x5E5A, 0x362D))
        return false;
    /* Same shape with 5E5Eh, call at 366Ah. */
    if (!call_group(m, c, 0x5E5E, 0x5E5E, 0x366F))
        return false;
    /* Second LES shape, call at 369Ch. */
    if (!call_group_les(m, c, 0x5E5A, 0x5E5A, 0x36A1))
        return false;
    /* Second LES shape with 5E5Eh, call at 36CEh. */
    if (!call_group_les(m, c, 0x5E5E, 0x5E5E, 0x36D3))
        return false;

    /* 36D3h: CMP byte ptr [bp+8],0 ; JNE 36DCh. When the byte is 0, JMP 37C2h. */
    uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + ARG8));
    cmp8(c, arg, 0);
    if (arg == 0)
        return true;

    /* 36DCh: keep the ES:DI pair that LES of [5D92h] produced. */
    c->di = les(m, c, c->ds, 0x5D92);
    wr16(m, c->ss, (uint16_t)(c->bp - NEG28), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - NEG26), c->es);
    wr8(m, c->ss, (uint16_t)(c->bp - L1), 0); /* then JMP 36EFh */

    /* 36EFh, looped by INC at 36ECh until the byte at bp-1 is 0Fh. */
    for (;;) {
        stage_a(m, c);
        uint8_t counter = rd8(m, c->ss, (uint16_t)(c->bp - L1));
        cmp8(c, counter, 0x0F);
        if (counter != 0x0F) { /* JNE 36ECh */
            wr8(m, c->ss, (uint16_t)(c->bp - L1), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - L1))));
            continue;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - L1), 1); /* 370Fh, then JMP 3718h */
        break;
    }

    /* 3718h, looped by INC at 3715h until the byte at bp-1 is 6. */
    for (;;) {
        stage_b(m, c);
        uint8_t counter = rd8(m, c->ss, (uint16_t)(c->bp - L1));
        cmp8(c, counter, 6);
        if (counter != 6) { /* JNE 3715h */
            wr8(m, c->ss, (uint16_t)(c->bp - L1), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - L1))));
            continue;
        }
        break;
    }

    return pair_of_calls(m, c);
}

static void ovl_006c_35be(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME);

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;  /* MOV SP,BP at 37C2h */
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_copy_bitmap_planes_between_slots_and_optionally_compose, 0x35BEu, ovl_006c_35be)
