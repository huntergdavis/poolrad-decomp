/* OVL_0086_1658, GAME.OVR unit 86h [1658h,17D7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0084)

/* Negative frame offsets subtracted from BP. */
enum {
    SLOT_PTR_SEG = 0x02,
    SLOT_PTR_OFF = 0x04,
    SLOT_RES     = 0x05,
    SLOT_IDX     = 0x06,
    SLOT_KIND    = 0x07,
    SLOT_BUF     = 0x0F
};

/* DS offsets referenced more than once. */
enum {
    DS_TAB_OFF  = 0x6C91,
    DS_TAB_SEG  = 0x6C93,
    DS_COUNT    = 0x6C94,
    DS_PAIR_OFF = 0x5D92,
    DS_PAIR_SEG = 0x5D94,
    DS_BASE     = 0x3200
};

/* MOV AL, value; PUSH AX (preserving AH). */
/* Push the far pointer in [BP-SLOT_PTR_OFF]: segment first, then offset. */
static void push_local_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - SLOT_PTR_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - SLOT_PTR_OFF)));
}

/* Load AL from [DS_SEL], zero-extend into DI, and shift left by 4. */
static void load_sel_shifted(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
}

/* Everything between the prologue and the epilogue. Returns false if a callee did not return. */
static bool body(machine *m, cpu *c)
{
    /* Pick the byte written to [BP-7] from [DS_COUNT] (and [DS_SEL] when 1). */
    set_al(c, rd8(m, c->ds, DS_COUNT));
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1) {
        uint8_t sel = rd8(m, c->ds, PR_CURRENT_SPELL_ID);
        cmp8(c, sel, 0x17);
        wr8(m, c->ss, (uint16_t)(c->bp - SLOT_KIND), (sel == 0x17) ? 0xFE : 0xFD);
    } else {
        cmp8(c, get_al(c), 2);
        if (get_al(c) == 2) {
            wr8(m, c->ss, (uint16_t)(c->bp - SLOT_KIND), 0xFF);
        } else {
            cmp8(c, get_al(c), 3);
            if (get_al(c) == 3) {
                wr8(m, c->ss, (uint16_t)(c->bp - SLOT_KIND), 0);
            } else {
                cmp8(c, get_al(c), 4);
                if (get_al(c) == 4)
                    wr8(m, c->ss, (uint16_t)(c->bp - SLOT_KIND), 0);
            }
        }
    }

    /* Exit immediately when [DS_COUNT] < 1. */
    set_al(c, rd8(m, c->ds, DS_COUNT));
    cmp8(c, get_al(c), 1);
    if (get_al(c) < 1)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX), get_al(c));

    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_TAB_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + DS_TAB_SEG)));

        if (c->ax != 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_TAB_OFF));
            c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_TAB_SEG));
            wr16(m, c->ss, (uint16_t)(c->bp - SLOT_PTR_OFF), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - SLOT_PTR_SEG), c->dx);

            /* When [BP-6] < [DS_COUNT], run the sequence of calls 08AE:01A5..08AE:01A5. */
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX)));
            uint8_t count = rd8(m, c->ds, DS_COUNT);
            cmp8(c, get_al(c), count);
            if (get_al(c) < count) {
                c->ax = xor16(c, c->ax, c->ax);
                push16(m, c, c->ax);
                if (!call_08AE_01A5(m, c, 0x16E2))
                    return false;

                push16(m, c, rd16(m, c->ds, 0x2618));
                if (!call_08AE_00DC(m, c, 0x16EB))
                    return false;

                push_byte_arg(m, c, 0x12);
                if (!call_00BA_19DE(m, c, 0x16F3))
                    return false;

                push16(m, c, rd16(m, c->ds, DS_PAIR_SEG));
                push16(m, c, rd16(m, c->ds, DS_PAIR_OFF));
                if (!call_03E0_005C(m, c, 0x1700))
                    return false;
                push16(m, c, c->ax);

                push16(m, c, rd16(m, c->ds, DS_PAIR_SEG));
                push16(m, c, rd16(m, c->ds, DS_PAIR_OFF));
                if (!call_03E0_0061(m, c, 0x170E))
                    return false;
                push16(m, c, c->ax);

                push_local_ptr(m, c);
                if (!call_03E0_005C(m, c, 0x171A))
                    return false;
                push16(m, c, c->ax);

                push_local_ptr(m, c);
                if (!call_03E0_0061(m, c, 0x1726))
                    return false;
                push16(m, c, c->ax);

                push_byte_arg(m, c, 4);
                push_byte_arg(m, c, 0x1E);
                if (!call_00BA_1A29(m, c, 0x1732))
                    return false;

                c->ax = 0x000A;
                push16(m, c, c->ax);
                if (!call_08AE_01A5(m, c, 0x173B))
                    return false;
            }

            /* Call 00B0:0043 with local ptr, [DI+3203], and [BP-7]. */
            push_local_ptr(m, c);
            load_sel_shifted(m, c);
            push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_BASE + 3)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - SLOT_KIND)));
            if (!call_00B0_0043(m, c, 0x175A))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - SLOT_RES), get_al(c));

            /* Override [BP-5] to 1 if es:[di+0x9F] > 1 or es:[di+0x6C] > 1. */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - SLOT_PTR_OFF));
            uint8_t b9f = rd8(m, c->es, (uint16_t)(c->di + 0x9F));
            cmp8(c, b9f, 1);
            if (b9f > 1) {
                wr8(m, c->ss, (uint16_t)(c->bp - SLOT_RES), 1);
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp - SLOT_PTR_OFF));
                uint8_t b6c = rd8(m, c->es, (uint16_t)(c->di + 0x6C));
                cmp8(c, b6c, 1);
                if (b6c > 1)
                    wr8(m, c->ss, (uint16_t)(c->bp - SLOT_RES), 1);
            }

            /* Build arguments for 00B0:0084 using near 07D6, 00BA:26C2, and 0AF8:0B0B. */
            push_local_ptr(m, c);
            load_sel_shifted(m, c);
            push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_BASE + 4)));
            push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
            if (!call_near_07D6(m, c, 0x1794))
                return false;
            push16(m, c, c->ax);

            push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
            if (!call_00BA_26C2(m, c, 0x179E))
                return false;
            push16(m, c, c->ax);

            push_byte_arg(m, c, 0);
            load_sel_shifted(m, c);
            push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_BASE + 2)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - SLOT_RES)));

            c->di = (uint16_t)(c->bp - SLOT_BUF);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x1650;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x17C5))
                return false;

            if (!call_00B0_0084(m, c, 0x17CA))
                return false;
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX));
        cmp8(c, cur, 1);
        if (cur == 1)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - SLOT_IDX), dec8(c, cur));
    }

    return true;
}

static void ovl_0086_1658(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x10);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_apply_hold_effect_to_eligible_targets, 0x1658u, ovl_0086_1658)
