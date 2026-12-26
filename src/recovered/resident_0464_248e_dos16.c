#include "dos16.h"
#define DOS16_SEG_24C3 0x2345u
#define DOS16_SEG_24E4 0x2345u
#define DOS16_SEG_2534 0x2345u
#define DOS16_SEG_255E 0x2345u
#define DOS16_SEG_2568 0x2345u
#define DOS16_SEG_258D 0x2345u
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)

/* DS address and frame offsets used more than once. */
enum {
    DS_MODE_FLAG  = 0x4A1Eu,
    FRAME_SIZE    = 4u,
    FRAME_ROW     = 2u,
    FRAME_OUT_PTR = 6u,
    FRAME_FLAG    = 0x0Au,
    FRAME_BYTE    = 0x0Cu,
    FRAME_WORD_E  = 0x0Eu,
    FRAME_WORD_10 = 0x10u
};

/* Loads ES:DI from the far pointer pointed to by [bp+6]. */
static void load_target_ptr(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + FRAME_OUT_PTR));
    c->di = les(m, c, c->es, c->di);
}

static void res_0464_248e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4u);

    /* Compute row = ([bp+10h] * [bp+0Eh]) << 1; shift left again if DS:4A1Eh != 0. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + FRAME_WORD_10));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp + FRAME_WORD_E)));
    c->ax = shl16(c, c->ax, 1u);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_ROW), c->ax);

    cmp8(c, rd8(m, c->ds, DS_MODE_FLAG), 0u);
    if (rd8(m, c->ds, DS_MODE_FLAG) != 0u) {
        c->ax = shl16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)), 1u);
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_ROW), c->ax);
    }

    /* Compute size = (uint8_t)[bp+0Ch] * row. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + FRAME_BYTE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_ROW)));
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE), c->ax);

    /* Call 0AF8:023F with size + 17h and store DX:AX into *[bp+6]. */
    c->ax = add16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)), 0x17u);
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x24C5u))
        return;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + FRAME_OUT_PTR));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->dx);

    /* Call 0AF8:16A8 with *[bp+6], size + 17h, and AX with AL cleared (AH retained). */
    load_target_ptr(m, c);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = add16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)), 0x17u);
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x24E6u))
        return;

    /* Fill header fields in the block pointed to by *[bp+6]. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + FRAME_WORD_10));
    load_target_ptr(m, c);
    wr16(m, c->es, c->di, c->ax);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + FRAME_WORD_E));
    load_target_ptr(m, c);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->ax);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_ROW));
    load_target_ptr(m, c);
    wr16(m, c->es, (uint16_t)(c->di + 0x11u), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + FRAME_BYTE)));
    load_target_ptr(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 8u), get_al(c));

    /* When bit 0 of [bp+0Ah] is set, call 0AF8:023F and 0AF8:16A8 for the far pair at offset 13h (effects UNKNOWN here). */
    set_al(c, and8(c, rd8(m, c->ss, (uint16_t)(c->bp + FRAME_FLAG)), 1u));
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) > 0u) {
        cmp8(c, rd8(m, c->ds, DS_MODE_FLAG), 1u);
        if (rd8(m, c->ds, DS_MODE_FLAG) == 1u) {
            c->ax = shr16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)), 1u);
            c->ax = shr16(c, c->ax, 1u);
            push16(m, c, c->ax);
            if (!call_0AF8_023F(m, c, 0x2536u))
                return;

            load_target_ptr(m, c);
            wr16(m, c->es, (uint16_t)(c->di + 0x13u), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x15u), c->dx);

            load_target_ptr(m, c);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13u));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = shr16(c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)), 1u);
            c->ax = shr16(c, c->ax, 1u);
            push16(m, c, c->ax);
            set_al(c, 0u);
            push16(m, c, c->ax);
            if (!call_0AF8_16A8(m, c, 0x2560u))
                return;
        } else {
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)));
            if (!call_0AF8_023F(m, c, 0x256Au))
                return;

            load_target_ptr(m, c);
            wr16(m, c->es, (uint16_t)(c->di + 0x13u), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x15u), c->dx);

            load_target_ptr(m, c);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13u));
            push16(m, c, c->es);
            push16(m, c, c->di);
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_SIZE)));
            set_al(c, 0u);
            push16(m, c, c->ax);
            if (!call_0AF8_16A8(m, c, 0x258Fu))
                return;
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0Cu);
}

DOS16_HANDLER(pr_res_0464_248e, 0x248Eu, res_0464_248e)
