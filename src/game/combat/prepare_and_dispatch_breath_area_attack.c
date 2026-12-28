/* OVL_0086_30D9, GAME.OVR unit 86h [30D9h,323Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03DB, 0025)
DOS16_CALL_FAR(00B0, 005C)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_NEAR(28BC)
DOS16_CALL_NEAR(295B)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(00BA, 2637)
static bool call_ind_313F(machine *m, cpu *c, uint16_t ret_ip, uint16_t seg, uint16_t off)
{
    return dos16_enter(m, c, seg, off, ret_ip, seg);
}

static void push_frame_pair(machine *m, cpu *c, uint16_t hi_off, uint16_t lo_off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + hi_off)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + lo_off)));
}

static bool adjust_coord(machine *m, cpu *c, uint16_t base_off, uint16_t ds_addr,
                         uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - base_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, ds_addr));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    if (!call_03DB_0025(m, c, ret_ip))
        return false;
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - base_off)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ds, ds_addr, get_al(c));
    return true;
}

static void bump_if_next(machine *m, cpu *c, uint16_t base_off, uint16_t ds_addr)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - base_off)));
    cbw(c);
    c->ax = inc16(c, c->ax);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, ds_addr));
    cbw(c);
    cmp16(c, c->ax, c->dx);
    if (c->ax == c->dx)
        wr8(m, c->ds, ds_addr, inc8(c, rd8(m, c->ds, ds_addr)));
}

static void ovl_0086_30d9(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0Eu);

    /* Optional gate on ds:[6DE3h] and 00B0:0048(1, 0x64) > 0x32. */
    cmp8(c, rd8(m, c->ds, 0x6DE3u), 0u);
    if (rd8(m, c->ds, 0x6DE3u) != 0u) {
        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, 0x64u);
        if (!call_00B0_0048(m, c, 0x30F1u))
            return;
        cmp8(c, get_al(c), 0x32u);
        if (get_al(c) <= 0x32u)
            goto done;
    }

    push_frame_pair(m, c, 0x0Eu, 0x0Cu);
    if (!call_03E0_005C(m, c, 0x3103u))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - 2u), get_al(c));

    push_frame_pair(m, c, 0x0Eu, 0x0Cu);
    if (!call_03E0_0061(m, c, 0x3111u))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - 3u), get_al(c));

    push_frame_pair(m, c, 0x0Eu, 0x0Cu);
    c->di = (uint16_t)(c->bp - 0x0Du);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x30CFu;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x3129u))
        return;

    push_byte_arg(m, c, 0x0Au);
    push_byte_arg(m, c, 1u);
    if (!call_00BA_16EC(m, c, 0x3134u))
        return;

    push_byte_arg(m, c, 0x33u);
    push_byte_arg(m, c, 1u);
    c->di = 0x70C6u;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_ind_313F(m, c, 0x3143u,
                       rd16(m, c->ds, 0x6B86u), rd16(m, c->ds, 0x6B84u)))
        return;

    if (!adjust_coord(m, c, 2u, 0x6DB9u, 0x3155u))
        return;
    if (!adjust_coord(m, c, 3u, 0x6DBAu, 0x3172u))
        return;

    bump_if_next(m, c, 2u, 0x6DB9u);
    bump_if_next(m, c, 3u, 0x6DBAu);

    push_frame_pair(m, c, 0x0Eu, 0x0Cu);
    if (!call_00B0_005C(m, c, 0x31AEu))
        return;

    push_byte_arg(m, c, 0x13u);
    if (!call_00BA_19DE(m, c, 0x31B6u))
        return;

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2u)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3u)));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9u));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBAu));
    push_byte_arg(m, c, 4u);
    push_byte_arg(m, c, 0x32u);
    if (!call_00BA_1A29(m, c, 0x31D1u))
        return;

    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9u));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBAu));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0Cu));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x32u)));
    push_byte_arg(m, c, 3u);
    c->di = (uint16_t)(c->bp - 1u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_28BC(m, c, 0x31EDu))
        return;

    push_byte_arg(m, c, 0x0Au);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0Cu));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x32u)));
    push_byte_arg(m, c, 3u);
    push_byte_arg(m, c, 0u);
    if (!call_near_295B(m, c, 0x3202u))
        return;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 8u));
    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 3u)), 0xFDu);
    if (rd8(m, c->es, (uint16_t)(c->di + 3u)) > 0xFDu) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 3u),
            dec8(c, rd8(m, c->es, (uint16_t)(c->di + 3u))));
    } else {
        push_frame_pair(m, c, 0x0Eu, 0x0Cu);
        push_byte_arg(m, c, 0x58u);
        push_frame_pair(m, c, 0x0Au, 0x08u);
        if (!call_00B0_002A(m, c, 0x3229u))
            return;
    }

    push_frame_pair(m, c, 0x0Eu, 0x0Cu);
    if (!call_00BA_2637(m, c, 0x3234u))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - 1u), get_al(c));

done:
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10u);
}

DOS16_HANDLER(pr_prepare_and_dispatch_breath_area_attack, 0x30D9u, ovl_0086_30d9)
