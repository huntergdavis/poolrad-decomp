/* OVL_0086_0C20, GAME.OVR unit 86h [0C20h,0F4Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 148B)
DOS16_CALL_NEAR(331A)
DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03DB, 0034)
DOS16_CALL_FAR(03E0, 0057)
DOS16_CALL_FAR(08AE, 01A5)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_FAR(03E0, 004D)
DOS16_CALL_FAR(00B0, 005C)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(03F1, 0137)
static bool call_ind_0D70(machine *m, cpu *c, uint16_t ret_ip, uint16_t seg, uint16_t off)
{
    return dos16_enter(m, c, seg, off, ret_ip, seg);
}
static bool call_ind_0EBD(machine *m, cpu *c, uint16_t ret_ip, uint16_t seg, uint16_t off)
{
    return dos16_enter(m, c, seg, off, ret_ip, seg);
}

static bool copy_str(machine *m, cpu *c, uint16_t bp_sub, uint16_t cs_off,
                     uint16_t ret_ip)
{
    push_local_address(m, c, bp_sub);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static void push_saved_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7u)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 9u)));
}

static bool call_3e0_57_from_field(machine *m, cpu *c, uint8_t a, uint8_t b,
                                   uint16_t ret_ip)
{
    push_saved_ptr(m, c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 9u));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9u)));
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    return call_03E0_0057(m, c, ret_ip);
}

static bool handle_yes_no_prompt(machine *m, cpu *c)
{
    if (rd8(m, c->ds, 0x6DBFu) == 0u) {
        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, 0x13u);
        push_byte_arg(m, c, 0x0Au);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = 0x29u;
        mul16(c, c->dx);
        c->di = add16(c, c->ax, 0x28E9u);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0709_0626(m, c, 0x0C7Du))
            return false;

        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, 0x14u);
        push_byte_arg(m, c, 0x0Au);
        if (!copy_str(m, c, 0x23u, 0x0BAEu, 0x0C95u))
            return false;
        if (!call_0709_0626(m, c, 0x0C9Au))
            return false;
        if (!copy_str(m, c, 0x13u, 0x0BC8u, 0x0CA9u))
            return false;

        push_byte_arg(m, c, 0x0Du);
        push_byte_arg(m, c, 0x0Fu);
        push_byte_arg(m, c, 0x0Au);
        if (!call_03C5_0039(m, c, 0x0CB7u))
            return false;
        cmp8(c, get_al(c), 0x59u);
        if (get_al(c) == 0x59u) {
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
            if (!call_00BA_148B(m, c, 0x0CC4u))
                return false;
        }
    } else {
        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, 0x13u);
        push_byte_arg(m, c, 0x0Au);
        if (!copy_str(m, c, 0x13u, 0x0BD2u, 0x0CDEu))
            return false;
        if (!call_0709_0626(m, c, 0x0CE3u))
            return false;

        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, 0x14u);
        push_byte_arg(m, c, 0x0Au);
        if (!copy_str(m, c, 0x22u, 0x0BDCu, 0x0CFBu))
            return false;
        if (!call_0709_0626(m, c, 0x0D00u))
            return false;
        if (!copy_str(m, c, 0x12u, 0x0BF5u, 0x0D0Fu))
            return false;

        push_byte_arg(m, c, 0x0Du);
        push_byte_arg(m, c, 0x0Fu);
        push_byte_arg(m, c, 0x0Au);
        if (!call_03C5_0039(m, c, 0x0D1Du))
            return false;
        cmp8(c, get_al(c), 0x59u);
        if (get_al(c) == 0x59u) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6u));
            wr8(m, c->es, c->di, 1u);
        }
    }

    wr8(m, c->ss, (uint16_t)(c->bp + 0x0Au), 0u);
    wr8(m, c->ss, (uint16_t)(c->bp - 1u), 0u);
    return true;
}

static void ovl_0086_0c20(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x26u);

    c->ax = rd16(m, c->ds, 0x5D92u);
    c->dx = rd16(m, c->ds, 0x5D94u);
    wr16(m, c->ss, (uint16_t)(c->bp - 9u), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 7u), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 1u), 1u);

    cmp8(c, rd8(m, c->ds, PR_GAME_MODE), 5u);
    if (rd8(m, c->ds, PR_GAME_MODE) != 5u) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 4u);
        c->di = shl16(c, c->di, get_cl(c));
        cmp8(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3201u)), 0u);
        if (rd8(m, c->ds, (uint16_t)(c->di + 0x3201u)) == 0u) {
            cmp8(c, rd8(m, c->ds, 0x6DBFu), 0u);
            if (!handle_yes_no_prompt(m, c))
                return;
        }
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)), 0u);
    if (rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)) != 0u) {
        cmp8(c, rd8(m, c->ds, 0x6DBFu), 0u);
        if (rd8(m, c->ds, 0x6DBFu) == 0u) {
            push_saved_ptr(m, c);
            if (!copy_str(m, c, 0x0Fu, 0x0BFEu, 0x0D52u))
                return;
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
            if (!call_near_331A(m, c, 0x0D5Au))
                return;
        }
    }

    /* Main loop: call ds:[6B84h] until [bp-1] becomes 0. */
    for (;;) {
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1u)), 0u);
        if (rd8(m, c->ss, (uint16_t)(c->bp - 1u)) == 0u)
            break;

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6u));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_ind_0D70(m, c, 0x0D74u,
                           rd16(m, c->ds, 0x6B86u), rd16(m, c->ds, 0x6B84u)))
            return;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6u));
        cmp8(c, rd8(m, c->es, c->di), 0u);
        if (rd8(m, c->es, c->di) != 0u) {
            wr8(m, c->ss, (uint16_t)(c->bp - 1u), 0u);
            cmp8(c, rd8(m, c->ds, PR_GAME_MODE), 5u);
            if (rd8(m, c->ds, PR_GAME_MODE) == 5u) {
                push_byte_arg(m, c, 0x12u);
                if (!call_00BA_19DE(m, c, 0x0D96u))
                    return;
                push_saved_ptr(m, c);
                if (!call_03E0_005C(m, c, 0x0DA1u))
                    return;
                wr8(m, c->ss, (uint16_t)(c->bp - 3u), get_al(c));
                push_saved_ptr(m, c);
                if (!call_03E0_0061(m, c, 0x0DAFu))
                    return;
                wr8(m, c->ss, (uint16_t)(c->bp - 4u), get_al(c));
                wr8(m, c->ss, (uint16_t)(c->bp - 5u), 0u);

                for (;;) {
                    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3u)));
                    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4u)));
                    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9u));
                    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBAu));
                    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 5u)));
                    if (!call_03DB_0034(m, c, 0x0DCFu))
                        return;
                    if (or8(c, get_al(c), get_al(c)) != 0u)
                        break;
                    wr8(m, c->ss, (uint16_t)(c->bp - 5u),
                        inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5u))));
                }

                push_saved_ptr(m, c);
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 5u)));
                push_byte_arg(m, c, 1u);
                push_byte_arg(m, c, 0u);
                if (!call_03E0_0057(m, c, 0x0DEDu))
                    return;

                c->ax = xor16(c, c->ax, c->ax);
                push16(m, c, c->ax);
                if (!call_08AE_01A5(m, c, 0x0DF5u))
                    return;

                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
                cmp8(c, get_al(c), 0x2Fu);
                if (get_al(c) == 0x2Fu) {
                    push16(m, c, rd16(m, c->ds, 0x262Au));
                    if (!call_08AE_00DC(m, c, 0x0E05u))
                        return;
                } else {
                    cmp8(c, get_al(c), 0x33u);
                    if (get_al(c) == 0x33u) {
                        push16(m, c, rd16(m, c->ds, 0x2624u));
                        if (!call_08AE_00DC(m, c, 0x0E14u))
                            return;
                    } else {
                        push16(m, c, rd16(m, c->ds, 0x2618u));
                        if (!call_08AE_00DC(m, c, 0x0E1Fu))
                            return;
                    }
                }

                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3u)));
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4u)));
                push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9u));
                push_byte_arg(m, c, rd8(m, c->ds, 0x6DBAu));
                push_byte_arg(m, c, 4u);
                push_byte_arg(m, c, 0x1Eu);
                if (!call_00BA_1A29(m, c, 0x0E3Au))
                    return;

                c->ax = 0x0Au;
                push16(m, c, c->ax);
                if (!call_08AE_01A5(m, c, 0x0E43u))
                    return;

                push_saved_ptr(m, c);
                push_byte_arg(m, c, 0u);
                if (!call_03E0_004D(m, c, 0x0E51u))
                    return;
                if (or8(c, get_al(c), get_al(c)) != 0u) {
                    if (!call_3e0_57_from_field(m, c, 1u, 1u, 0x0E73u))
                        return;
                    if (!call_3e0_57_from_field(m, c, 0u, 0u, 0x0E91u))
                        return;
                }
            }

            push_saved_ptr(m, c);
            if (!call_00B0_005C(m, c, 0x0E9Cu))
                return;
            cmp8(c, rd8(m, c->ds, 0x6DBFu), 0u);
            if (rd8(m, c->ds, 0x6DBFu) == 0u) {
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
                if (!call_00BA_148B(m, c, 0x0EACu))
                    return;
            }
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
            wr8(m, c->ds, PR_CURRENT_SPELL_ID, get_al(c));
            set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1u);
            c->di = shl16(c, c->di, 1u);
            if (!call_ind_0EBD(m, c, 0x0EC1u,
                               rd16(m, c->ds, (uint16_t)(c->di + 0x6B86u)),
                               rd16(m, c->ds, (uint16_t)(c->di + 0x6B84u))))
                return;
            wr8(m, c->ds, PR_CURRENT_SPELL_ID, 0u);
            wr8(m, c->ds, 0x6820u, 0u);
        } else {
            cmp8(c, rd8(m, c->ds, PR_GAME_MODE), 5u);
            if (rd8(m, c->ds, PR_GAME_MODE) != 5u) {
                wr8(m, c->ss, (uint16_t)(c->bp - 1u), 0u);
            } else {
                cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)), 0u);
                if (rd8(m, c->ss, (uint16_t)(c->bp + 0x0Cu)) == 0u) {
                    if (!copy_str(m, c, 0x17u, 0x0C04u, 0x0EEFu))
                        return;
                    push_byte_arg(m, c, 0x0Eu);
                    push_byte_arg(m, c, 0x0Au);
                    push_byte_arg(m, c, 0x0Fu);
                    if (!call_03C5_0039(m, c, 0x0EFDu))
                        return;
                    cmp8(c, get_al(c), 0x59u);
                    if (get_al(c) != 0x59u)
                        continue;
                }
                if (!copy_str(m, c, 0x25u, 0x0C12u, 0x0F10u))
                    return;
                if (!call_00BA_1693(m, c, 0x0F15u))
                    return;
                cmp8(c, rd8(m, c->ds, 0x6DBFu), 0u);
                if (rd8(m, c->ds, 0x6DBFu) == 0u) {
                    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
                    if (!call_00BA_148B(m, c, 0x0F25u))
                        return;
                }
                wr8(m, c->ss, (uint16_t)(c->bp - 1u), 0u);
            }
        }
    }

    if (!call_00BA_17E3(m, c, 0x0F31u))
        return;
    cmp8(c, rd8(m, c->ds, PR_GAME_MODE), 5u);
    if (rd8(m, c->ds, PR_GAME_MODE) == 5u) {
        push_byte_arg(m, c, 0u);
        push_byte_arg(m, c, 0x17u);
        push_byte_arg(m, c, 0x27u);
        push_byte_arg(m, c, 0x17u);
        if (!call_03F1_0137(m, c, 0x0F49u))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10u);
}

DOS16_HANDLER(pr_dispatch_selected_spell, 0x0C20u, ovl_0086_0c20)
