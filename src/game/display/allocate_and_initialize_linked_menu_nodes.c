/* OVL_03B0_1140, GAME.OVR unit 3B0h [1140h,11F3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)

/* Positive stack-frame argument offsets. */
enum {
    ARG_OUT_PTR = 0x06,
    ARG_COUNT = 0x0A
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_CUR_OFF = 0x04,
    LOC_CUR_SEG = 0x02,
    LOC_IDX = 0x06,
    LOC_COUNT = 0x08
};

static void init_node_fields(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    c->es = seg;
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
}

static bool alloc_head(machine *m, cpu *c)
{
    c->ax = 0x002E;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x114F))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    c->di = les(m, c, c->es, c->di);
    init_node_fields(m, c, c->es, c->di);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    c->di = les(m, c, c->es, c->di);
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    c->di = les(m, c, c->es, c->di);
    wr8(m, c->es, c->di, 0);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
    wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!alloc_head(m, c))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_COUNT));
    wr16(m, c->ss, frame_below(c, LOC_COUNT), c->ax);
    c->ax = 2;
    int16_t limit = (int16_t)rd16(m, c->ss, frame_below(c, LOC_COUNT));
    cmp16(c, c->ax, (uint16_t)limit);
    if ((int16_t)c->ax > limit)
        return true;

    wr16(m, c->ss, frame_below(c, LOC_IDX), c->ax);
    for (;;) {
        c->ax = 0x002E;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x11AD))
            return false;

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        init_node_fields(m, c, c->es, c->di);

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);

        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        wr8(m, c->es, c->di, 0);

        c->ax = rd16(m, c->ss, frame_below(c, LOC_IDX));
        uint16_t target = rd16(m, c->ss, frame_below(c, LOC_COUNT));
        cmp16(c, c->ax, target);
        if (c->ax == target)
            break;
        wr16(m, c->ss, frame_below(c, LOC_IDX), inc16(c, c->ax));
    }
    return true;
}

static void ovl_03b0_1140(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_allocate_and_initialize_linked_menu_nodes, 0x1140u, ovl_03b0_1140)
