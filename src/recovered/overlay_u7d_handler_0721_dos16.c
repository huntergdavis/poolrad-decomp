/* OVL_007D_0721, GAME.OVR unit 7Dh [0721h,0857h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(05F0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(03A3)
DOS16_CALL_NEAR(047A)
DOS16_CALL_FAR(0AF8, 0DC0)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_EXTENDED = 0x02,
    LOC_KEY = 0x03,
    LOC_SEL = 0x04,
    LOC_STR_5 = 0x05,
    LOC_STR_2D = 0x2D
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

static void translate_extended_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);
    if (cmp8(c, key, 'H'), key == 'H') {
        wr8(m, c->ss, frame_off(c, LOC_KEY), 'I');
    } else if (cmp8(c, key, 'P'), key == 'P') {
        wr8(m, c->ss, frame_off(c, LOC_KEY), 'D');
    } else if (cmp8(c, key, 'K'), key == 'K') {
        wr8(m, c->ss, frame_off(c, LOC_SEL), inc8(c, rd8(m, c->ss, frame_off(c, LOC_SEL))));
        int8_t sel = (int8_t)rd8(m, c->ss, frame_off(c, LOC_SEL));
        cmp8(c, (uint8_t)sel, 4);
        if (sel > 4)
            wr8(m, c->ss, frame_off(c, LOC_SEL), 2);
        wr8(m, c->ss, frame_off(c, LOC_KEY), 'X');
    } else if (cmp8(c, key, 'M'), key == 'M') {
        wr8(m, c->ss, frame_off(c, LOC_SEL), dec8(c, rd8(m, c->ss, frame_off(c, LOC_SEL))));
        int8_t sel = (int8_t)rd8(m, c->ss, frame_off(c, LOC_SEL));
        cmp8(c, (uint8_t)sel, 2);
        if (sel < 2)
            wr8(m, c->ss, frame_off(c, LOC_SEL), 4);
        wr8(m, c->ss, frame_off(c, LOC_KEY), 'X');
    } else {
        wr8(m, c->ss, frame_off(c, LOC_KEY), 'X');
    }
}

static bool handle_command(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
    set_al(c, key);
    if (cmp8(c, key, 'R'), key == 'R') {
        wr8(m, c->ss, frame_off(c, LOC_RESULT), 1);
    } else if (cmp8(c, key, 'Y'), key == 'Y') {
        wr8(m, c->ss, frame_off(c, LOC_SEL), 4);
    } else if (cmp8(c, key, 'H'), key == 'H') {
        wr8(m, c->ss, frame_off(c, LOC_SEL), 3);
    } else if (cmp8(c, key, 'M'), key == 'M') {
        wr8(m, c->ss, frame_off(c, LOC_SEL), 2);
    } else if (cmp8(c, key, 'I'), key == 'I') {
        uint8_t sel = rd8(m, c->ss, frame_off(c, LOC_SEL));
        cmp8(c, sel, 2);
        if (sel == 2) {
            wr16(m, c->ds, 0x6DC4, add16(c, rd16(m, c->ds, 0x6DC4), 5));
        } else {
            set_al(c, sel);
            cbw(c);
            c->di = shl16(c, c->ax, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6DC2),
                 inc16(c, rd16(m, c->ds, (uint16_t)(c->di + 0x6DC2))));
        }
        return call_near_03A3(m, c, 0x0816);
    } else if (cmp8(c, key, 'D'), key == 'D') {
        uint8_t sel = rd8(m, c->ss, frame_off(c, LOC_SEL));
        cmp8(c, sel, 2);
        if (sel == 2) {
            push_al(m, c, 5);
            push_al(m, c, 1);
            if (!call_near_047A(m, c, 0x082C))
                return false;
        } else {
            push_al(m, c, 1);
            push_al(m, c, sel);
            if (!call_near_047A(m, c, 0x0839))
                return false;
        }
        return call_near_03A3(m, c, 0x083D);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_off(c, LOC_RESULT), 0);
    wr8(m, c->ss, frame_off(c, LOC_SEL), 2);

    for (;;) {
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_SEL)));
        if (!call_near_05F0(m, c, 0x0737))
            return false;

        push_ss_local(m, c, LOC_STR_5);
        push_cs_off(m, c, 0x06D8);
        if (!call_0AF8_0B0B(m, c, 0x0746))
            return false;
        push_ss_local(m, c, LOC_STR_2D);
        push_cs_off(m, c, 0x06D9);
        if (!call_0AF8_0B0B(m, c, 0x0755))
            return false;

        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 1);
        push_al(m, c, 0);
        push_ss_local(m, c, LOC_EXTENDED);
        if (!call_03C5_002A(m, c, 0x076E))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c));

        uint8_t ext = rd8(m, c->ss, frame_off(c, LOC_EXTENDED));
        cmp8(c, ext, 0);
        if (ext != 0)
            translate_extended_key(m, c);

        uint8_t key = rd8(m, c->ss, frame_off(c, LOC_KEY));
        cmp8(c, key, 0x0D);
        if (key == 0x0D)
            wr8(m, c->ss, frame_off(c, LOC_KEY), 'R');

        if (!handle_command(m, c))
            return false;

        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_KEY)));
        push_cs_off(m, c, 0x0701);
        if (!call_0AF8_0DC0(m, c, 0x084B))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;
    }

    set_al(c, rd8(m, c->ss, frame_off(c, LOC_RESULT)));
    return true;
}

static void ovl_007d_0721(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_007d_0721, 0x0721u, ovl_007d_0721)
