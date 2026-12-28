/* OVL_0086_08C3, GAME.OVR unit 86h [08C3h,0A7Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(00B0, 003E)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00B0, 0084)

/* Positive stack-frame argument offsets. */
enum {
    ARG_STR_6 = 0x06,
    ARG_BYTE_A = 0x0A,
    ARG_BYTE_C = 0x0C,
    ARG_BYTE_E = 0x0E,
    ARG_BYTE_10 = 0x10,
    ARG_IDX_12 = 0x12
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_STR_29 = 0x29,
    LOC_VAL_2A = 0x2A,
    LOC_IDX = 0x2B,
    LOC_NODE_OFF = 0x2F,
    LOC_NODE_SEG = 0x2D,
    LOC_FLAG_30 = 0x30,
    LOC_LIMIT = 0x31
};

static uint16_t shift4_di(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

static void push_node(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_NODE_OFF)));
}

static bool process_target(machine *m, cpu *c)
{
    uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x6C91));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + 0x6C93)));
    if (c->ax == 0)
        return true;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = shl16(c, c->ax, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x6C91));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x6C93));
    wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);

    uint16_t di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
    uint8_t b3202 = rd8(m, c->ds, (uint16_t)(di12 + 0x3202));
    cmp8(c, b3202, 0);
    if (b3202 == 0) {
        wr8(m, c->ss, frame_below(c, LOC_FLAG_30), 0);
    } else {
        push_node(m, c);
        di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(di12 + 0x3203)));
        push_byte_arg(m, c, 0);
        if (!call_00B0_0043(m, c, 0x0992))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_FLAG_30), get_al(c));
    }

    uint16_t di_681b = shift4_di(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    uint8_t b31fc = rd8(m, c->ds, (uint16_t)(di_681b + PR_SPELL_BASE_RANGE_TILES));
    cmp8(c, b31fc, 0xFF);
    if (b31fc == 0xFF) {
        push_node(m, c);
        if (!call_00BA_0BB8(m, c, 0x09B2))
            return false;
        push_byte_arg(m, c, 0x0B);
        push_node(m, c);
        if (!call_00B0_002F(m, c, 0x09C0))
            return false;
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        push_node(m, c);
        c->di = les(m, c, c->ss, frame_below(c, LOC_NODE_OFF));
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x0111)));
        if (!call_00B0_003E(m, c, 0x09DC))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            wr8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_C), 0);
            wr8(m, c->ss, frame_below(c, LOC_FLAG_30), 1);
        }
    }

    uint8_t bc = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_C));
    cmp8(c, bc, 0);
    if (bc > 0) {
        push_node(m, c);
        push_byte_arg(m, c, bc);
        di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(di12 + 0x3202)));
        push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_FLAG_30)));
        if (!call_00B0_007F(m, c, 0x0A11))
            return false;
    }

    di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
    uint8_t b3204 = rd8(m, c->ds, (uint16_t)(di12 + 0x3204));
    cmp8(c, b3204, 0);
    if (b3204 > 0) {
        push_node(m, c);
        di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(di12 + 0x3204)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        if (!call_near_07D6(m, c, 0x0A41))
            return false;
        push16(m, c, c->ax);
        push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_VAL_2A)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E)));
        di12 = shift4_di(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(di12 + 0x3202)));
        push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_FLAG_30)));
        c->di = frame_below(c, LOC_STR_29);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00B0_0084(m, c, 0x0A68))
            return false;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_STR_6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = frame_below(c, LOC_STR_29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x08DC))
        return false;

    uint8_t bc = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_C));
    cmp8(c, bc, 0);
    if (bc == 0) {
        wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    } else {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A)));
        wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, get_al(c));
    }

    uint8_t count = rd8(m, c->ds, 0x6C94);
    cmp8(c, count, 0);
    if (count == 0)
        return true;

    uint8_t b10 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10));
    cmp8(c, b10, 0);
    if (b10 == 0) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX_12)));
        if (!call_00BA_26C2(m, c, 0x0908))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_VAL_2A), get_al(c));
    } else {
        set_al(c, b10);
        wr8(m, c->ss, frame_below(c, LOC_VAL_2A), b10);
    }

    set_al(c, rd8(m, c->ds, 0x6C94));
    wr8(m, c->ss, frame_below(c, LOC_LIMIT), get_al(c));
    set_al(c, 1);
    uint8_t lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
    cmp8(c, get_al(c), lim);
    if (get_al(c) <= lim) {
        wr8(m, c->ss, frame_below(c, LOC_IDX), get_al(c));
        for (;;) {
            if (!process_target(m, c))
                return false;

            uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
            set_al(c, idx);
            lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
            cmp8(c, idx, lim);
            if (idx == lim)
                break;
            wr8(m, c->ss, frame_below(c, LOC_IDX), inc8(c, idx));
        }
    }

    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    return true;
}

static void ovl_0086_08c3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x32);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0E);
}

DOS16_HANDLER(pr_apply_spell_to_target_list, 0x08C3u, ovl_0086_08c3)
