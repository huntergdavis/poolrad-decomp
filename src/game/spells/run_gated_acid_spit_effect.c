/* OVL_0038_2C1C, GAME.OVR unit 38h [2C1Ch,2D38h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_FAR(00B0, 002A)

/* Offsets in this routine's stack frame. */
enum {
    ARG_VAL = 0x08,      /* bp + 0x08: dword/far pointer argument */
    ARG_ACTOR = 0x0C,    /* bp + 0x0C: far pointer to actor record */
};

/* Push a far pointer stored at seg:off (segment first, then offset). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* MOV AL, value; PUSH AX (preserving whatever AH currently holds). */
static bool body(machine *m, cpu *c)
{
    /* 2C22-2C35: read target far pointer from actor->[0x108]->[0x0A] into ds:0x6826 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    /* 2C39-2C48: roll 1..100; return if > 25 */
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x2C44))
        return false;
    cmp8(c, get_al(c), 0x19);
    if (get_al(c) > 0x19)
        return true;

    /* 2C4B-2C62: check distance/range; return if >= 4 */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    push_far_ptr(m, c, c->ds, 0x6826);
    if (!call_00BA_255B(m, c, 0x2C5E))
        return false;
    cmp8(c, get_al(c), 4);
    if (get_al(c) >= 4)
        return true;

    /* 2C65-2C70: store result in local byte [bp - 1] */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_00BA_2637(m, c, 0x2C70))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    /* 2C73-2C93: copy/format string at cs:0x2C11 into [bp - 0x0C] and display */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    c->di = (uint16_t)(c->bp - 0x0C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x2C11;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2C88))
        return false;
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x2C93))
        return false;

    /* 2C93-2C9B */
    push_byte_arg(m, c, 0x17);
    if (!call_00BA_19DE(m, c, 0x2C9B))
        return false;

    /* 2C9B-2CDA: effect between actor and target */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_03E0_005C(m, c, 0x2CA6))
        return false;
    push16(m, c, c->ax);
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_03E0_0061(m, c, 0x2CB2))
        return false;
    push16(m, c, c->ax);
    push_far_ptr(m, c, c->ds, 0x6826);
    if (!call_03E0_005C(m, c, 0x2CC0))
        return false;
    push16(m, c, c->ax);
    push_far_ptr(m, c, c->ds, 0x6826);
    if (!call_03E0_0061(m, c, 0x2CCE))
        return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x1E);
    if (!call_00BA_1A29(m, c, 0x2CDA))
        return false;

    /* 2CDA-2D0A: apply to target */
    push_far_ptr(m, c, c->ds, 0x6826);
    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, 4);
    if (!call_00B0_004D(m, c, 0x2CED))
        return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 2);
    push_far_ptr(m, c, c->ds, 0x6826);
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0);
    if (!call_00B0_0043(m, c, 0x2D04))
        return false;
    push16(m, c, c->ax);
    if (!call_00B0_007F(m, c, 0x2D0A))
        return false;

    /* 2D0A-2D1E */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    push_byte_arg(m, c, 0x79);
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_VAL));
    if (!call_00B0_002A(m, c, 0x2D1E))
        return false;

    /* 2D1E-2D32 */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    push_byte_arg(m, c, 0x50);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, 0x2D32);
}

static void ovl_0038_2c1c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_run_gated_acid_spit_effect, 0x2C1Cu, ovl_0038_2c1c)
