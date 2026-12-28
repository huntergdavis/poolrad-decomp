/* OVL_006C_33E7, GAME.OVR unit 6Ch [33E7h,34DFh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D0, 0034)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(03C5, 002F)

/* DS address and field offsets. */
enum {
    DS_5D92 = 0x5D92,
    OFF_BB  = 0xBB,
    OFF_BC  = 0xBC
};

#define LOC_B1(bp) ((uint16_t)((bp) - 0x01))
#define LOC_B2(bp) ((uint16_t)((bp) - 0x02))
#define LOC_B3(bp) ((uint16_t)((bp) - 0x03))
#define LOC_B4(bp) ((uint16_t)((bp) - 0x04))
#define LOC_PTR(bp) ((uint16_t)((bp) - 0x08))
#define LOC_PTR_HI(bp) ((uint16_t)((bp) - 0x06))
#define LOC_09(bp) ((uint16_t)((bp) - 0x09))
#define LOC_18(bp) ((uint16_t)((bp) - 0x18))

static bool call_b0b(machine *m, cpu *c, uint16_t loc_off, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = loc_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static void bump_or_wrap(machine *m, cpu *c, uint16_t field_off, uint8_t limit)
{
    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    uint8_t v = rd8(m, c->es, (uint16_t)(c->di + field_off));
    cmp8(c, v, limit);
    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    if (v < limit) {
        wr8(m, c->es, (uint16_t)(c->di + field_off),
            inc8(c, rd8(m, c->es, (uint16_t)(c->di + field_off))));
    } else {
        wr8(m, c->es, (uint16_t)(c->di + field_off), 1);
    }
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, 0x18);

    c->di = les(m, c, c->ds, DS_5D92);
    wr16(m, c->ss, LOC_PTR(c->bp), c->di);
    wr16(m, c->ss, LOC_PTR_HI(c->bp), c->es);

    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OFF_BB)));
    wr8(m, c->ss, LOC_B3(c->bp), get_al(c));

    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OFF_BC)));
    wr8(m, c->ss, LOC_B4(c->bp), get_al(c));

    for (;;) {
        if (!call_03D0_0034(m, c, 0x3412))
            return false;
        if (!call_b0b(m, c, LOC_09(c->bp), 0x33D7, 0x3421))
            return false;
        if (!call_b0b(m, c, LOC_18(c->bp), 0x33D8, 0x3430))
            return false;

        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        c->di = LOC_B2(c->bp);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x3449))
            return false;

        wr8(m, c->ss, LOC_B1(c->bp), get_al(c));
        uint8_t b2 = rd8(m, c->ss, LOC_B2(c->bp));
        cmp8(c, b2, 0);
        if (b2 == 0) {
            uint8_t al = rd8(m, c->ss, LOC_B1(c->bp));
            set_al(c, al);
            cmp8(c, al, 0x48);
            if (al == 0x48) {
                bump_or_wrap(m, c, OFF_BB, 0x0E);
            } else {
                cmp8(c, al, 0x42);
                if (al == 0x42) {
                    bump_or_wrap(m, c, OFF_BC, 0x0C);
                } else {
                    cmp8(c, al, 0x4B);
                    if (al == 0x4B) {
                        c->di = les(m, c, c->ss, LOC_PTR(c->bp));
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + OFF_BB)));
                        wr8(m, c->ss, LOC_B3(c->bp), get_al(c));
                        c->di = les(m, c, c->ss, LOC_PTR(c->bp));
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + OFF_BC)));
                        wr8(m, c->ss, LOC_B4(c->bp), get_al(c));
                    }
                }
            }
        }

        uint8_t done = rd8(m, c->ss, LOC_B1(c->bp));
        cmp8(c, done, 0x4B);
        if (done == 0x4B)
            break;
    }

    set_al(c, rd8(m, c->ss, LOC_B3(c->bp)));
    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    wr8(m, c->es, (uint16_t)(c->di + OFF_BB), get_al(c));

    set_al(c, rd8(m, c->ss, LOC_B4(c->bp)));
    c->di = les(m, c, c->ss, LOC_PTR(c->bp));
    wr8(m, c->es, (uint16_t)(c->di + OFF_BC), get_al(c));

    return call_03C5_002F(m, c, 0x34DB);
}

static void ovl_006c_33e7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_cycle_and_keep_active_character_icon_head_and_body, 0x33E7u, ovl_006c_33e7)
