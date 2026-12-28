/* OVL_0086_266B, GAME.OVR unit 86h [266Bh,2764h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Stack frame offsets relative to BP. */
enum {
    LOCAL_VAL = 0x01,
    LOCAL_IDX = 0x02,
    LOCAL_LIMIT = 0x03
};

static bool body(machine *m, cpu *c)
{
    /* 2671..269E */
    wr8(m, c->ds, 0x6820, 1);
    uint8_t byte_681b = rd8(m, c->ds, PR_CURRENT_SPELL_ID);
    cmp8(c, byte_681b, 0x40);
    if (byte_681b == 0x40) { /* 267B JNE 2692 */
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 3);
        if (!call_00B0_0048(m, c, 0x2688)) /* 2683 LCALL 00B0:0048 */
            return false;
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shl16(c, c->ax, 1);
        c->ax = inc16(c, c->ax);
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), get_al(c));
    } else {
        push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
        if (!call_00BA_26C2(m, c, 0x269B)) /* 2696 LCALL 00BA:26C2 */
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), get_al(c));
    }

    /* 269E..26A8 */
    c->di = les(m, c, c->ds, 0x49D2);
    uint16_t field_1cc = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
    cmp16(c, field_1cc, 0);
    if (field_1cc == 0) { /* 26A8 JNE 2720 */
        /* 26AA..26C9 */
        push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9));
        push_byte_arg(m, c, rd8(m, c->ds, 0x6DBA));
        c->ax = 2;
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0xFF);
        push_byte_arg(m, c, 1);
        push16(m, c, rd16(m, c->ds, 0x6718));
        push16(m, c, rd16(m, c->ds, 0x6716));
        if (!call_03DB_003E(m, c, 0x26C9)) /* 26C4 LCALL 03DB:003E */
            return false;

        /* 26C9..271A */
        set_al(c, rd8(m, c->ds, 0x671A));
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_LIMIT), get_al(c));
        set_al(c, 1);
        uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_LIMIT));
        cmp8(c, get_al(c), limit);
        if (get_al(c) <= limit) { /* 26D4 JA 271A */
            wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX), get_al(c));
            for (;;) { /* 26DE..2718 */
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->si = c->di;
                c->di = shl16(c, c->di, 1);
                c->di = add16(c, c->di, c->si);
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6718)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                c->cx = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
                c->bx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->cx);
                wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->bx);

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX)));
                limit = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_LIMIT));
                cmp8(c, get_al(c), limit);
                if (get_al(c) == limit) /* 2718 JNE 26DB */
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX),
                    inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_IDX))));
            }
        }

        set_al(c, rd8(m, c->ds, 0x671A));
        wr8(m, c->ds, 0x6C94, get_al(c));
    }

    /* 2720..2733 */
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBA));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 8);
    if (!call_03E0_0052(m, c, 0x2733)) /* 272E LCALL 03E0:0052 */
        return false;

    /* 2733..2749 */
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL)));
    push_byte_arg(m, c, 6);
    if (!call_00B0_004D(m, c, 0x2749)) /* 2744 LCALL 00B0:004D */
        return false;

    /* 2749..2760 */
    push16(m, c, c->ax);
    push_byte_arg(m, c, 9);
    c->di = (uint16_t)(c->bp - LOCAL_LIMIT);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x266A;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x275C)) /* 2757 LCALL 0AF8:0B0B */
        return false;
    return call_near_08C3(m, c, 0x2760); /* 275C PUSH CS; 275D CALL 08C3 */
}

static void ovl_0086_266b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_fireball_associated_spell_path, 0x266Bu, ovl_0086_266b)
