/* OVL_001E_00BF, GAME.OVR unit 1Eh [00BFh,022Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0085, 0057)
DOS16_CALL_FAR(008F, 0052)
DOS16_CALL_FAR(008F, 005C)
DOS16_CALL_FAR(008F, 0057)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00BA, 16EC)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_AMOUNT  = 0x06,
    ARG_STR_PTR = 0x08
};

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_5D92 = 0x5D92,
    DS_BUF_67F4 = 0x67F4,
    CS_STR_0076 = 0x0076,
    CS_STR_0087 = 0x0087,
    CS_STR_0095 = 0x0095,
    CS_STR_00A3 = 0x00A3,
    CS_STR_00B5 = 0x00B5,
    FRAME_SZ    = 0x308,
    MAX_STRLEN  = 0xFF,
    ANSWER_YES  = 0x59,
    ANSWER_NO   = 0x4E
};

/* Push a far pointer stored at seg:off (segment word first, then offset word). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the address of a CS string at cs:off. */
static void push_cs_addr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Build the prompt string in [bp - 0x101], display it, and read confirmation into [bp - 0x102]. */
static bool prompt_user(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_STR_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_addr(m, c, 0x101);
    c->ax = MAX_STRLEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x00DA))
        return false;

    push_local_addr(m, c, 0x208);
    push_local_addr(m, c, 0x101);
    if (!call_0AF8_0B0B(m, c, 0x00EB))
        return false;

    push_cs_addr(m, c, CS_STR_0076);
    if (!call_0AF8_0B98(m, c, 0x00F5))
        return false;

    push_local_addr(m, c, 0x308);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    if (!call_00BA_1073(m, c, 0x0103))
        return false;
    if (!call_0AF8_0B98(m, c, 0x0108))
        return false;

    push_cs_addr(m, c, CS_STR_0087);
    if (!call_0AF8_0B98(m, c, 0x0112))
        return false;

    push_local_addr(m, c, 0x101);
    c->ax = MAX_STRLEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0121))
        return false;

    push_al(m, c, 0x01);
    push_al(m, c, 0x11);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x01);
    push_local_addr(m, c, 0x101);
    if (!call_0709_0768(m, c, 0x013E))
        return false;

    push_local_addr(m, c, 0x116);
    push_cs_addr(m, c, CS_STR_0095);
    if (!call_0AF8_0B0B(m, c, 0x014E))
        return false;

    push_al(m, c, 0x0D);
    push_al(m, c, 0x0F);
    push_al(m, c, 0x0A);
    if (!call_03C5_0039(m, c, 0x015C))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x102), get_al(c));
    return true;
}

/* Try to deduct ARG_AMOUNT via 008F:0052 or, if insufficient, from DS:67F4 via 008F:0057. */
static bool try_deduct_amount(machine *m, cpu *c)
{
    push_far_ptr(m, c, c->ds, DS_PTR_5D92);
    if (!call_0085_0057(m, c, 0x0177))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 0x104), c->ax);

    uint16_t amount = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
    uint16_t avail = rd16(m, c->ss, (uint16_t)(c->bp - 0x104));
    c->ax = amount;
    cmp16(c, amount, avail);
    if (amount <= avail) {
        c->ax = amount;
        wr16(m, c->ss, (uint16_t)(c->bp - 0x104), sub16(c, avail, amount));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x104)));
        return call_008F_0052(m, c, 0x0194);
    }

    c->di = DS_BUF_67F4;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_008F_005C(m, c, 0x01A0))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 0x108), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x106), c->dx);

    uint16_t lo = rd16(m, c->ss, (uint16_t)(c->bp - 0x108));
    uint16_t hi = rd16(m, c->ss, (uint16_t)(c->bp - 0x106));
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
    c->dx = xor16(c, c->dx, c->dx);
    cmp16(c, c->dx, hi);

    bool enough = false;
    if ((int16_t)c->dx < (int16_t)hi) {
        enough = true;
    } else if ((int16_t)c->dx == (int16_t)hi) {
        cmp16(c, c->ax, lo);
        enough = (c->ax <= lo);
    }

    if (enough) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
        c->dx = xor16(c, c->dx, c->dx);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x108), sub16(c, lo, c->ax));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x106), sbb16(c, hi, c->dx));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x108)));
        return call_008F_0057(m, c, 0x01D1);
    }

    push_local_addr(m, c, 0x11A);
    push_cs_addr(m, c, CS_STR_00A3);
    if (!call_0AF8_0B0B(m, c, 0x01E3))
        return false;
    if (!call_00BA_1693(m, c, 0x01E8))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x102), ANSWER_NO);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!prompt_user(m, c))
        return false;

    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x102));
    cmp8(c, answer, ANSWER_YES);
    if (answer == ANSWER_YES) {
        if (!try_deduct_amount(m, c))
            return false;
    }

    answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x102));
    cmp8(c, answer, ANSWER_YES);
    if (answer == ANSWER_YES) {
        if (!call_00BA_17E3(m, c, 0x01F9))
            return false;
        push_far_ptr(m, c, c->ds, DS_PTR_5D92);
        push_local_addr(m, c, 0x112);
        push_cs_addr(m, c, CS_STR_00B5);
        if (!call_0AF8_0B0B(m, c, 0x0211))
            return false;
        push_al(m, c, 0);
        push_al(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x021C))
            return false;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x102)));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_001e_00bf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_001e_00bf, 0x00BFu, ovl_001e_00bf)
