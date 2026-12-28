/* OVL_006F_01B8, GAME.OVR unit 6Fh [01B8h,029Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(02AE)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 04F7)
DOS16_CALL_FAR(0AF8, 056C)
DOS16_CALL_FAR(0AF8, 04A2)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0AF8, 05C1)

enum {
    DS_537A = 0x537Au,
    DS_537B = 0x537Bu,
    ARG_PTR_OFF = 0x0006u,
    ARG_PTR_SEG = 0x0008u,
    FRAME_NODE_OFF = 0x0004u,
    FRAME_NODE_SEG = 0x0002u,
    FRAME_BUF1 = 0x0104u,
    FRAME_STATUS = 0x0106u,
    FRAME_BUF2 = 0x0206u,
    FRAME_BUF3 = 0x0306u
};

static bool show_status_message(machine *m, cpu *c)
{
    /* Pushes 0x0E, ss:FRAME_BUF3, and cs:0x01A4 for 0AF8:0B0B. */
    set_al(c, 0x0Eu);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - FRAME_BUF3);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x01A4u;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0216u))
        return false;

    /* Pushes ss:FRAME_BUF2 and DS:0x537B byte for 0AF8:0C3B, then calls 0AF8:0B98. */
    c->di = (uint16_t)(c->bp - FRAME_BUF2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, rd8(m, c->ds, DS_537B));
    push16(m, c, c->ax);
    if (!call_0AF8_0C3B(m, c, 0x0225u))
        return false;
    if (!call_0AF8_0B98(m, c, 0x022Au))
        return false;

    /* Pushes cs:0x01B6 for 0AF8:0B98, then calls 0709:0BF5. */
    c->di = 0x01B6u;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x0234u))
        return false;
    return call_0709_0BF5(m, c, 0x0239u);
}

static uint16_t load_node_ptr(machine *m, cpu *c)
{
    return les(m, c, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF));
}

static void ovl_006f_01b8(machine *m, cpu *c)
{
    uint16_t status;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_BUF3);

    if (!call_near_02AE(m, c, 0x01C3u))
        return;

    do {
        /* Pushes ss:FRAME_BUF1, ss:FRAME_BUF2, and ds:0x537A for 0AF8:0B0B. */
        c->di = (uint16_t)(c->bp - FRAME_BUF1);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - FRAME_BUF2);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = DS_537A;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x01D9u))
            return;

        /* Pushes cs:0x0197 for 0AF8:0B98, then calls 0AF8:04F7. */
        c->di = 0x0197u;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B98(m, c, 0x01E3u))
            return;
        if (!call_0AF8_04F7(m, c, 0x01E8u))
            return;

        /* Pushes ss:FRAME_BUF1 for 0AF8:056C, then calls 0AF8:04A2. */
        c->di = (uint16_t)(c->bp - FRAME_BUF1);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0AF8_056C(m, c, 0x01F3u))
            return;
        if (!call_0AF8_04A2(m, c, 0x01F8u))
            return;

        status = c->ax;
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_STATUS), status);
        cmp16(c, status, 0u);
        if (status != 0u && !show_status_message(m, c))
            return;

        /* Re-reads [bp - 0x106] after calls; repeats while non-zero. */
        status = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_STATUS));
        cmp16(c, status, 0u);
    } while (status != 0u);

    /* Copies far pointer from [bp + 6]:[bp + 8] into [bp - 4]:[bp - 2]. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_OFF));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_SEG));
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_SEG)));
        if (c->ax == 0u)
            break;

        c->di = load_node_ptr(m, c);
        {
            uint8_t tag = rd8(m, c->es, (uint16_t)(c->di + 1u));
            cmp8(c, tag, 0x2Au);
            if (tag != 0x2Au) {
                /* Pushes ss:FRAME_BUF1, current far pointer, and 0 for 0AF8:0919, then calls 0AF8:084A. */
                c->di = (uint16_t)(c->bp - FRAME_BUF1);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = load_node_ptr(m, c);
                push16(m, c, c->es);
                push16(m, c, c->di);
                c->ax = xor16(c, c->ax, c->ax);
                push16(m, c, c->ax);
                if (!call_0AF8_0919(m, c, 0x0271u))
                    return;
                if (!call_0AF8_084A(m, c, 0x0276u))
                    return;
            }
        }

        /* Advances node pointer from [es:di + 0x2A]:[es:di + 0x2C]. */
        c->di = load_node_ptr(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2Au));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2Cu));
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_NODE_SEG), c->dx);
    }

    /* Pushes ss:FRAME_BUF1 for 0AF8:05C1. */
    c->di = (uint16_t)(c->bp - FRAME_BUF1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_05C1(m, c, 0x0294u))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_write_roster_text_file, 0x01B8u, ovl_006f_01b8)
