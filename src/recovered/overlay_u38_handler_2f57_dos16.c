/* OVL_0038_2F57, GAME.OVR unit 38h [2F57h,30A5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0075)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(00B0, 007A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 0052)

static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + 0x06));
    cmp8(c, flag, 0);
    if (flag != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 5), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x7F));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x81));
        wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        uint8_t a = rd8(m, c->es, (uint16_t)(c->di + 0x10));
        cmp8(c, a, 0x12);
        bool match = false;
        if (a == 0x12) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
            uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x16));
            cmp8(c, b, 0x64);
            match = (b == 0x64);
        }
        wr8(m, c->ss, (uint16_t)(c->bp - 4), match ? 1 : 0);

        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 9));
            c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
            if (c->ax == 0)
                break;

            uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 5));
            cmp8(c, done, 0);
            if (done != 0)
                break;

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
            uint8_t kind = rd8(m, c->es, c->di);
            cmp8(c, kind, 0x26);
            if (kind == 0x26) {
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 9)));
                c->di = (uint16_t)(c->bp - 2);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = (uint16_t)(c->bp - 3);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                if (!call_00B0_0075(m, c, 0x2FC6))
                    return false;

                bool do_remove = false;
                uint8_t is_match = rd8(m, c->ss, (uint16_t)(c->bp - 4));
                cmp8(c, is_match, 0);
                if (is_match != 0) {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
                    uint8_t id = rd8(m, c->es, c->di);
                    cmp8(c, id, 0x80);
                    if (id < 0x80)
                        do_remove = true;
                }
                if (!do_remove) {
                    uint8_t v2 = rd8(m, c->ss, (uint16_t)(c->bp - 2));
                    cmp8(c, v2, 0x12);
                    if (v2 == 0x12) {
                        uint8_t v3 = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                        cmp8(c, v3, 0x64);
                        if (v3 == 0x64) {
                            uint8_t m4 = rd8(m, c->ss, (uint16_t)(c->bp - 4));
                            cmp8(c, m4, 0);
                            if (m4 == 0)
                                do_remove = true;
                        }
                    }
                }
                if (do_remove) {
                    push_frame_pointer(m, c, 0x0C);
                    push_al(m, c, 0x26);
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 9)));
                    if (!call_00B0_002A(m, c, 0x2FFB))
                        return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - 5), 1);
                }
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 5));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 7));
            wr16(m, c->ss, (uint16_t)(c->bp - 9), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 7), c->dx);
        }
        return true;
    }

    push_frame_pointer(m, c, 0x0C);
    push_al(m, c, 0x12);
    push_al(m, c, 0x64);
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00B0_007A(m, c, 0x302B))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        uint8_t mode = rd8(m, c->ds, 0x49F3);
        cmp8(c, mode, 5);
        if (mode == 5) {
            wr8(m, c->ds, 0x49F3, 2);
            push_frame_pointer(m, c, 0x0C);
            c->di = (uint16_t)(c->bp - 0x15);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x2F4B;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x3050))
                return false;
            push_al(m, c, 0x0A);
            push_al(m, c, 1);
            if (!call_00BA_16EC(m, c, 0x305B))
                return false;
            wr8(m, c->ds, 0x49F3, 5);
        } else {
            push_frame_pointer(m, c, 0x0C);
            c->di = (uint16_t)(c->bp - 0x15);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x2F4B;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x3077))
                return false;
            push_al(m, c, 0x0A);
            push_al(m, c, 1);
            if (!call_00BA_16EC(m, c, 0x3082))
                return false;
        }
    }

    wr8(m, c->ds, 0x6821, 1);
    push_frame_pointer(m, c, 0x0C);
    push_al(m, c, 0x26);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push_al(m, c, 1);
    return call_00B0_0052(m, c, 0x309F);
}

static void ovl_0038_2f57(machine *m, cpu *c)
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

DOS16_HANDLER(pr_ovl_0038_2f57, 0x2F57u, ovl_0038_2f57)
