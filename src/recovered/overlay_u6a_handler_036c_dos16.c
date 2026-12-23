/* OVL_006A_036C, GAME.OVR unit 6Ah [036Ch,0489h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(00BA, 16EC)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool copy_cs_to_2a(machine *m, cpu *c, uint16_t str_off, uint16_t ret_ip)
{
    c->di = str_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x2A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool append_cs_to_2a(machine *m, cpu *c, uint16_t str_off,
                            uint16_t r_b0b, uint16_t r_b98, uint16_t r_b25)
{
    c->di = (uint16_t)(c->bp - 0x12A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x2A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    c->di = str_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    c->di = (uint16_t)(c->bp - 0x2A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), 0);

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + 6));
    bool handled = false;
    cmp8(c, mode, 1);
    if (mode == 1) {
        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t w1ca = rd16(m, c->es, (uint16_t)(c->di + 0x1CA));
        cmp16(c, w1ca, 0);
        if (w1ca > 0) {
            if (!copy_cs_to_2a(m, c, 0x0302, 0x039C))
                return false;
            handled = true;
        }
    }

    if (!handled) {
        bool ok = false;
        c->di = les(m, c, c->ds, 0x5D92);
        uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, b10c, 1);
        if (b10c == 1) {
            ok = true;
        } else {
            c->di = les(m, c, c->ds, 0x5D92);
            uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, b10d, 0);
            if (b10d == 0)
                ok = true;
        }

        if (ok) {
            if (!copy_cs_to_2a(m, c, 0x0322, 0x03CD))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
            if (cmp8(c, get_al(c), 1), get_al(c) == 1) {
                if (!append_cs_to_2a(m, c, 0x0339, 0x03E4, 0x03EE, 0x03FC))
                    return false;
            } else if (cmp8(c, get_al(c), 2), get_al(c) == 2) {
                if (!append_cs_to_2a(m, c, 0x0349, 0x0412, 0x041C, 0x042A))
                    return false;
            } else if (cmp8(c, get_al(c), 3), get_al(c) == 3) {
                if (!append_cs_to_2a(m, c, 0x0359, 0x0440, 0x044A, 0x0458))
                    return false;
            }
        }
    }

    uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - 0x2A));
    cmp8(c, len, 0);
    if (len == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        c->di = (uint16_t)(c->bp - 0x2A);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        push_al(m, c, 0x0A);
        push_al(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x0480))
            return false;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_006a_036c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_006a_036c, 0x036Cu, ovl_006a_036c)
