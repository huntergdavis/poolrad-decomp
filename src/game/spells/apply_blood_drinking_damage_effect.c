/* OVL_0038_176F, GAME.OVR unit 38h [176Fh,18B5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_FAR(00BA, 2637)

/* Offsets in this routine's stack frame. */
enum {
    ARG_FLAG  = 0x06,    /* bp + 0x06: byte flag */
    ARG_ITEM  = 0x08,    /* bp + 0x08: far pointer to item */
    ARG_ACTOR = 0x0C,    /* bp + 0x0C: far pointer to actor */
};

/* Push a far pointer stored at seg:off (segment first, then offset). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* MOV AL, value; PUSH AX (preserving whatever AH currently holds). */
static bool can_affect(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0)
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    uint8_t actor_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, actor_10d, 0);
    if (actor_10d == 0)
        return false;

    c->di = les(m, c, c->ds, 0x6826);
    uint8_t target_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, target_10d, 0);
    return target_10d != 0;
}

static bool body(machine *m, cpu *c)
{
    /* 1775-178F: look up target far pointer in table at ds:0x65B9 using item->[3] */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    /* 1793-17AE: branch on flag and both actors' [0x10D] flags */
    if (!can_affect(m, c)) {
        /* 17B0-17C1 */
        push_far_ptr(m, c, c->ds, 0x6826);
        push_byte_arg(m, c, 0x3A);
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_00B0_002A(m, c, 0x17C6))
            return false;

        /* 17C6-17E3 */
        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
        cmp8(c, flag, 0);
        if (flag == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
            wr8(m, c->es, (uint16_t)(c->di + 4), 0);
            push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
            push_byte_arg(m, c, 0x4B);
            push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
            if (!call_00B0_002A(m, c, 0x17E8))
                return false;
        }

        /* 17E8-180C */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
        uint8_t actor_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, actor_10d, 0);
        if (actor_10d != 0) {
            c->di = les(m, c, c->ds, 0x6826);
            uint8_t target_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, target_10d, 0);
            if (target_10d != 0) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
                c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
                wr8(m, c->es, (uint16_t)(c->di + 0x10), 1);
            }
        }
        return true;
    }

    /* 180F-182F: format string at cs:0x175E into [bp-0x13] and display */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    c->di = (uint16_t)(c->bp - 0x13);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x175E;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1824))
        return false;
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x182F))
        return false;

    /* 182F-183A: 00B0:004D with 1 and 4, AL into [bp-2] */
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    if (!call_00B0_004D(m, c, 0x183A))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

    /* 183D-1859: apply to target */
    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    push_far_ptr(m, c, c->ds, 0x6826);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_00B0_007F(m, c, 0x1859))
        return false;

    /* 1859-1864: store result in [bp-1] */
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    if (!call_00BA_2637(m, c, 0x1864))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    /* 1867-18AA: reduce item->[1] if target still has [0x10D] and enough charge */
    c->di = les(m, c, c->ds, 0x6826);
    uint8_t target_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, target_10d, 0);
    if (target_10d != 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = c->ax;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 1));
        set_cl(c, 4);
        c->ax = shr16(c, c->ax, get_cl(c));
        cmp16(c, c->ax, c->dx);
        if (c->ax > c->dx) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            set_cl(c, 4);
            c->ax = shl16(c, c->ax, get_cl(c));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
            uint16_t cur = rd16(m, c->es, (uint16_t)(c->di + 1));
            wr16(m, c->es, (uint16_t)(c->di + 1), sub16(c, cur, c->ax));
            return true;
        }
    }

    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ACTOR));
    push_byte_arg(m, c, 0x4B);
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    return call_00B0_002A(m, c, 0x18AF);
}

static void ovl_0038_176f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_apply_blood_drinking_damage_effect, 0x176Fu, ovl_0038_176f)
