/* OVL_0038_1CAD, GAME.OVR unit 38h [1CADh,1E63h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_NEAR(0058)

/* Positive stack-frame argument offsets. */
enum {
    ARG_REC_C = 0x0C,
    ARG_REC_E = 0x0E
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_NODE_OFF = 0x04,
    LOC_NODE_SEG = 0x02,
    LOC_FOUND = 0x05,
    LOC_BUF_9 = 0x09,
    LOC_STR_12 = 0x12,
    LOC_STR_13 = 0x13,
    LOC_STR_16 = 0x16
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_far_arg(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_C)));
}

static void push_far_global(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
}

/* Call 03E0:005C and 03E0:0061 for the argument record and the record at DS:6826, in the order given by
 * arg_first, and pass the four results, 4 and 2Dh to 00BA:1A29. */
static bool call_1a29_between(machine *m, cpu *c, bool arg_first,
                              uint16_t r1, uint16_t r2, uint16_t r3, uint16_t r4, uint16_t r5)
{
    if (arg_first)
        push_far_arg(m, c);
    else
        push_far_global(m, c);
    if (!call_03E0_005C(m, c, r1))
        return false;
    push16(m, c, c->ax);

    if (arg_first)
        push_far_arg(m, c);
    else
        push_far_global(m, c);
    if (!call_03E0_0061(m, c, r2))
        return false;
    push16(m, c, c->ax);

    if (arg_first)
        push_far_global(m, c);
    else
        push_far_arg(m, c);
    if (!call_03E0_005C(m, c, r3))
        return false;
    push16(m, c, c->ax);

    if (arg_first)
        push_far_global(m, c);
    else
        push_far_arg(m, c);
    if (!call_03E0_0061(m, c, r4))
        return false;
    push16(m, c, c->ax);

    push_al(m, c, 4);
    push_al(m, c, 0x2D);
    return call_00BA_1A29(m, c, r5);
}

static bool search_and_reflect(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_FOUND), 0);
    c->di = les(m, c, c->ds, 0x6826);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_off(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;
        uint8_t found = rd8(m, c->ss, frame_off(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        uint8_t b34 = rd8(m, c->es, (uint16_t)(c->di + 0x34));
        cmp8(c, b34, 0);
        if (b34 != 0) {
            bool match = false;
            static const uint16_t offs[3] = { 0x2F, 0x30, 0x31 };
            for (int i = 0; i < 3; i++) {
                c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
                uint8_t b = rd8(m, c->es, (uint16_t)(c->di + offs[i]));
                cmp8(c, b, 0x76);
                if (b == 0x76) {
                    match = true;
                    break;
                }
            }
            if (match) {
                push_far_global(m, c);
                push_ss_local(m, c, LOC_STR_16);
                push_cs_off(m, c, 0x1C96);
                if (!call_0AF8_0B0B(m, c, 0x1DB9))
                    return false;
                push_al(m, c, 0x0C);
                push_al(m, c, 0);
                if (!call_00BA_16EC(m, c, 0x1DC4))
                    return false;
                if (!call_1a29_between(m, c, false, 0x1DD1, 0x1DDF, 0x1DEB, 0x1DF7, 0x1E03))
                    return false;
                wr8(m, c->ss, frame_off(c, LOC_FOUND), 1);
                c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_C));
                c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_REC_E));
                wr16(m, c->ds, 0x6826, c->ax);
                wr16(m, c->ds, 0x6828, c->dx);
            }
        }

        c->di = les(m, c, c->ss, frame_off(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_off(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_off(c, LOC_NODE_SEG), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, 0x6826, c->ax);
    wr16(m, c->ds, 0x6828, c->dx);

    push_far_arg(m, c);
    push_ss_local(m, c, LOC_STR_12);
    push_cs_off(m, c, 0x1C8D);
    if (!call_0AF8_0B0B(m, c, 0x1CDF))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x1CEA))
        return false;

    push_al(m, c, 0x12);
    if (!call_00BA_19DE(m, c, 0x1CF2))
        return false;

    if (!call_1a29_between(m, c, true, 0x1CFD, 0x1D09, 0x1D17, 0x1D25, 0x1D31))
        return false;

    push_far_arg(m, c);
    push_al(m, c, 0x7F);
    push_ss_local(m, c, LOC_BUF_9);
    if (!call_00BA_2199(m, c, 0x1D44))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        if (!search_and_reflect(m, c))
            return false;
    }

    push_far_global(m, c);
    push_al(m, c, 1);
    push_al(m, c, 0);
    if (!call_00B0_0043(m, c, 0x1E3B))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        push_far_global(m, c);
        push_al(m, c, 7);
        push_ss_local(m, c, LOC_STR_13);
        push_cs_off(m, c, 0x1CA3);
        if (!call_0AF8_0B0B(m, c, 0x1E59))
            return false;
        return call_near_0058(m, c, 0x1E5D);
    }
    return true;
}

static void ovl_0038_1cad(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_1cad, 0x1CADu, ovl_0038_1cad)
