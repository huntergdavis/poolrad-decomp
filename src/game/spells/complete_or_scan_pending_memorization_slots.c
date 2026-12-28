/* OVL_007D_0925, GAME.OVR unit 7Dh [0925h,09DBh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(05F0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0096, 0048)

/* Stack slots this routine uses in its own frame. */
enum { PTR_A = 0x0A, PTR_B = 0x06, ARG_C = 0x0C, LOCAL_2 = 0x02, LOCAL_3 = 0x03, LOCAL_1 = 0x01, FRAME = 0x12 };

/* MOV AL,byte ptr [bp-3]; XOR AH,AH : AL becomes the byte at bp-3, AH becomes 0. */
static void al_from_local3(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
}

/* LES DI,ptr [bp+0xa] then ADD DI,AX : DI is the offset of that stored pointer, plus AL. */
static void target_from_local3(machine *m, cpu *c)
{
    al_from_local3(m, c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + PTR_A));
    c->di = add16(c, c->di, c->ax);
}

/* 095Fh: byte at bp-2 = byte at DS:( (AX<<4) after masking )+31FBh */
static void byte_via_shift(machine *m, cpu *c)
{
    target_from_local3(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
    set_al(c, and8(c, get_al(c), 0x7F));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x31FB)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_2), get_al(c));
}

/* 0980h: subtract 80h from the byte at ES:DI+17h, then make the three calls. */
static bool call_chain(machine *m, cpu *c)
{
    target_from_local3(m, c);
    uint16_t off = (uint16_t)(c->di + 0x17);
    uint8_t subbed = sub8(c, rd8(m, c->es, off), 0x80);
    wr8(m, c->es, off, subbed);

    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_near_05F0(m, c, 0x0996))
        return false;

    /* Two words taken from the frame, then the SS:offset pair of bp-11h. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + PTR_A)));
    c->di = (uint16_t)(c->bp - 0x11);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    /* CS:offset pair for the word 917h. */
    c->di = 0x917;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x09AB))
        return false;

    /* PUSH AX holding the byte at ES:DI+17h, then the call that takes it. */
    target_from_local3(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x17)));
    push16(m, c, c->ax);
    if (!call_0096_0048(m, c, 0x09BF))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + PTR_B));
    wr8(m, c->es, c->di, 1);
    return true;
}

/* 0945h up to 09C6h: the body of the loop when the two tests pass.
 * Returns false if a callee did not come back. */
static bool loop_body(machine *m, cpu *c)
{
    target_from_local3(m, c);
    uint8_t high = rd8(m, c->es, (uint16_t)(c->di + 0x17));
    cmp8(c, high, 0x7F);
    if (high <= 0x7F)
        return true; /* JBE 09C6h: straight to the INC */

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + PTR_B));
    uint8_t at_di = rd8(m, c->es, c->di);
    cmp8(c, at_di, 0);
    if (at_di == 0)
        return call_chain(m, c); /* JE 0980h */
    byte_via_shift(m, c);
    return true;
}

static void ovl_007d_0925(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME);

    /* The two frame bytes start at 0. */
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_2), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_3), 0);

    for (;;) {
        uint8_t b3 = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_3));
        cmp8(c, b3, 0x14);
        if (b3 > 0x14)
            break; /* JBE 093Ch failed: JMP 09CCh */

        uint8_t b2 = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_2));
        cmp8(c, b2, 0);
        if (b2 != 0)
            break; /* JE 0945h failed: JMP 09CCh */

        if (!loop_body(m, c))
            return;

        /* INC byte ptr [bp-3] at 09C6h. */
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_3), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_3))));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_2)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_1)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_complete_or_scan_pending_memorization_slots, 0x0925u, ovl_007d_0925)
