/* OVL_03BD_0000, GAME.OVR unit 3BDh [0000h,0155h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(047B)
DOS16_CALL_FAR(0428, 002A)
DOS16_CALL_NEAR(05F3)

enum { ARG_Z = 0x06, ARG_Y = 0x08, ARG_X = 0x0A };

/* MOV AL, value; PUSH AX (preserves AH). */
/* Sign-extend byte at SS:off, add 3, decrement, and push. */
static void push_coord(machine *m, cpu *c, uint16_t off)
{
    set_al(c, rd8(m, c->ss, off));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
}

/* Clamp byte at dst to [0, 5] after subtracting 5 from signed byte at src,
 * and store (src - dst) as a byte at diff_dst. */
static void clamp_origin(machine *m, cpu *c, uint16_t src, uint16_t dst, uint16_t diff_dst)
{
    set_al(c, rd8(m, c->ss, src));
    cbw(c);
    c->ax = sub16(c, c->ax, 5);
    wr8(m, c->ss, dst, get_al(c));

    uint8_t v = rd8(m, c->ss, dst);
    cmp8(c, v, 0);
    if ((int8_t)v < 0)
        wr8(m, c->ss, dst, 0);

    v = rd8(m, c->ss, dst);
    cmp8(c, v, 5);
    if ((int8_t)v > 5)
        wr8(m, c->ss, dst, 5);

    set_al(c, rd8(m, c->ss, dst));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, src));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, diff_dst, get_al(c));
}

/* Call near_047B with ([bp-7], [bp-8], kind); if AL > 0, add weight to [bp-0x0A]. */
static bool check_bit(machine *m, cpu *c, uint8_t kind, uint16_t weight, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
    push_byte_arg(m, c, kind);
    if (!call_near_047B(m, c, ret_ip))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) > 0) {
        uint16_t bp_val = (uint16_t)(c->bp - 0x0A);
        uint16_t cur = rd16(m, c->ss, bp_val);
        if (weight == 1)
            wr16(m, c->ss, bp_val, inc16(c, cur));
        else
            wr16(m, c->ss, bp_val, add16(c, cur, weight));
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    uint16_t bp_rel_x = (uint16_t)(c->bp - 1);
    uint16_t bp_rel_y = (uint16_t)(c->bp - 2);
    uint16_t bp_dx = (uint16_t)(c->bp - 3);
    uint16_t bp_dy = (uint16_t)(c->bp - 4);
    uint16_t bp_ox = (uint16_t)(c->bp - 5);
    uint16_t bp_oy = (uint16_t)(c->bp - 6);
    uint16_t bp_tx = (uint16_t)(c->bp - 7);
    uint16_t bp_ty = (uint16_t)(c->bp - 8);
    uint16_t bp_val = (uint16_t)(c->bp - 0x0A);

    clamp_origin(m, c, (uint16_t)(c->bp + ARG_X), bp_ox, bp_rel_x);
    clamp_origin(m, c, (uint16_t)(c->bp + ARG_Y), bp_oy, bp_rel_y);

    wr8(m, c->ss, bp_dy, 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, bp_oy));
        cbw(c);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, bp_dy));
        cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        wr8(m, c->ss, bp_ty, get_al(c));

        wr8(m, c->ss, bp_dx, 0);
        for (;;) {
            set_al(c, rd8(m, c->ss, bp_ox));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, bp_dx));
            cbw(c);
            c->ax = add16(c, c->ax, c->dx);
            wr8(m, c->ss, bp_tx, get_al(c));

            wr16(m, c->ss, bp_val, 0x0104);
            if (!check_bit(m, c, 0, 1, 0x00A5))
                return false;
            if (!check_bit(m, c, 2, 2, 0x00BB))
                return false;
            if (!check_bit(m, c, 4, 4, 0x00D2))
                return false;
            if (!check_bit(m, c, 6, 8, 0x00E9))
                return false;

            push_coord(m, c, bp_dx);
            push_coord(m, c, bp_dy);
            push16(m, c, rd16(m, c->ss, bp_val));
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 0);
            if (!call_0428_002A(m, c, 0x0111))
                return false;

            uint8_t dx_val = rd8(m, c->ss, bp_dx);
            cmp8(c, dx_val, 0x0A);
            if (dx_val == 0x0A)
                break;
            wr8(m, c->ss, bp_dx, inc8(c, dx_val));
        }

        uint8_t dy_val = rd8(m, c->ss, bp_dy);
        cmp8(c, dy_val, 0x0A);
        if (dy_val == 0x0A)
            break;
        wr8(m, c->ss, bp_dy, inc8(c, dy_val));
    }

    push_coord(m, c, bp_rel_x);
    push_coord(m, c, bp_rel_y);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Z)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->ax = add16(c, c->ax, 0x0100);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    if (!call_0428_002A(m, c, 0x014B))
        return false;

    return call_near_05F3(m, c, 0x014F);
}

static void ovl_03bd_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x010A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_draw_eleven_by_eleven_map_section_and_marker, 0x0000u, ovl_03bd_0000)
