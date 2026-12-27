/* OVL_0068_0D6D, GAME.OVR unit 68h [0D6Dh,10A7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D5, 002F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0236)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(05EE)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(0294)
#define call_near_bash_door call_near_0294
DOS16_CALL_NEAR(04DF)
DOS16_CALL_NEAR(0648)
DOS16_CALL_NEAR(073B)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(00BA, 290B)
DOS16_CALL_NEAR(0818)
DOS16_CALL_FAR(03D0, 002F)
DOS16_CALL_FAR(0464, 2595)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_EXTENDED = 0x02,
    LOC_STR_2B = 0x2B,
    LOC_KEY = 0x2C,
    LOC_STR_35 = 0x35,
    LOC_STR_12C = 0x12C
};

static bool append_cs_to_menu(machine *m, cpu *c, uint16_t cs_off,
                              uint16_t r_b0b, uint16_t r_b98, uint16_t r_b25)
{
    push_local_address_below(m, c, LOC_STR_12C);
    push_local_address_below(m, c, LOC_STR_2B);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_cs_pointer(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool init_menu_prefix(machine *m, cpu *c, uint16_t r_b25)
{
    wr8(m, c->ss, frame_below(c, LOC_STR_2B), 0);
    uint8_t flag = rd8(m, c->ds, PR_IS_BASH_MENU_OPTION_ENABLED);
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    push_cs_pointer(m, c, 0x0D4C);
    push_local_address_below(m, c, LOC_STR_2B);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool prompt_key(machine *m, cpu *c, uint16_t r_b0b, uint16_t r_2a)
{
    push_local_address_below(m, c, LOC_STR_35);
    push_cs_pointer(m, c, 0x0D64);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_local_address_below(m, c, LOC_EXTENDED);
    if (!call_03C5_002A(m, c, r_2a))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_KEY), get_al(c));
    return true;
}

static bool handle_case_2(machine *m, cpu *c)
{
    if (!init_menu_prefix(m, c, 0x0DD3))
        return false;

    uint8_t flag = rd8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 6);
        if (!call_near_0236(m, c, 0x0DE1))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D51, 0x0DF5, 0x0DFF, 0x0E0D))
                return false;
        }
    }

    flag = rd8(m, c->ds, 0x6DE0);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 0x1F);
        if (!call_near_05EE(m, c, 0x0E1B))
            return false;
        c->ax = or16(c, c->ax, c->dx);
        if (c->ax != 0) {
            if (!append_cs_to_menu(m, c, 0x0D57, 0x0E2F, 0x0E39, 0x0E47))
                return false;
        }
    }

    if (!append_cs_to_menu(m, c, 0x0D5E, 0x0E57, 0x0E61, 0x0E6F))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_cs_pointer(m, c, 0x0D5E);
    if (!call_0AF8_0C10(m, c, 0x0E7E))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        return call_near_0000(m, c, 0x0E90);
    }

    if (!prompt_key(m, c, 0x0EA1, 0x0EBF))
        return false;
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 'B');
    if (key == 'B') {
        if (!call_near_bash_door(m, c, 0x0ECD))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'P'), key == 'P') {
        if (!call_near_04DF(m, c, 0x0EDA))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'K'), key == 'K') {
        if (!call_near_0648(m, c, 0x0EE7))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    }
    return true;
}

static bool handle_case_3(machine *m, cpu *c)
{
    if (!init_menu_prefix(m, c, 0x0F12))
        return false;

    uint8_t flag = rd8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 6);
        if (!call_near_0236(m, c, 0x0F20))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D51, 0x0F34, 0x0F3E, 0x0F4C))
                return false;
        }
    }

    flag = rd8(m, c->ds, 0x6DE0);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 5);
        if (!call_near_0236(m, c, 0x0F5A))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D57, 0x0F6E, 0x0F78, 0x0F86))
                return false;
        }
    }

    if (!append_cs_to_menu(m, c, 0x0D5E, 0x0F96, 0x0FA0, 0x0FAE))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_cs_pointer(m, c, 0x0D5E);
    if (!call_0AF8_0C10(m, c, 0x0FBD))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        return call_near_0000(m, c, 0x0FCF);
    }

    if (!prompt_key(m, c, 0x0FE0, 0x0FFE))
        return false;
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 'B');
    if (key == 'B') {
        if (!call_near_bash_door(m, c, 0x100C))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'P'), key == 'P') {
        wr8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE, 0);
    } else if (cmp8(c, key, 'K'), key == 'K') {
        if (!call_near_0648(m, c, 0x1024))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    }
    return true;
}

static bool handle_mode_1(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t cnt = rd16(m, c->es, (uint16_t)(c->di + 0x0592));
    cmp16(c, cnt, 0x00FF);
    if (cnt >= 0x00FF) {
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0592), c->ax);
        return true;
    }

    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_map_effective_door_state(m, c, 0x0DA3))
        return false;

    uint8_t res = get_al(c);
    cmp8(c, res, 1);
    if (res == 1) {
        wr8(m, c->ss, frame_below(c, LOC_RESULT), 1);
    } else {
        cmp8(c, res, 2);
        if (res == 2) {
            if (!handle_case_2(m, c))
                return false;
        } else {
            cmp8(c, res, 3);
            if (res == 3) {
                if (!handle_case_3(m, c))
                    return false;
            }
        }
    }

    uint8_t done = rd8(m, c->ss, frame_below(c, LOC_RESULT));
    cmp8(c, done, 0);
    if (done != 0) {
        if (!call_near_073B(m, c, 0x1031))
            return false;
    } else {
        push16(m, c, rd16(m, c->ds, 0x2622));
        if (!call_08AE_00DC(m, c, 0x103C))
            return false;
    }
    return call_00BA_290B(m, c, 0x1041);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_RESULT), 0);
    set_al(c, rd8(m, c->ds, 0x49FA));
    uint8_t mode = get_al(c);
    cmp8(c, mode, 1);
    if (mode == 1) {
        if (!handle_mode_1(m, c))
            return false;
    } else {
        cmp8(c, mode, 2);
        if (mode >= 2) {
            cmp8(c, mode, 4);
            if (mode <= 4) {
                c->di = les(m, c, c->ds, 0x49D6);
                uint16_t cnt = rd16(m, c->es, (uint16_t)(c->di + 0x0592));
                cmp16(c, cnt, 0x00FF);
                if (cnt < 0x00FF) {
                    if (!call_near_0818(m, c, 0x1069))
                        return false;
                    if (!call_00BA_290B(m, c, 0x106E))
                        return false;
                } else {
                    c->di = les(m, c, c->ds, 0x49D6);
                    c->ax = xor16(c, c->ax, c->ax);
                    wr16(m, c->es, (uint16_t)(c->di + 0x0592), c->ax);
                }
            }
        }
    }

    c->di = 0x6ABE;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_03D0_002F(m, c, 0x1085))
        return false;
    c->di = 0x6B01;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_2595(m, c, 0x108F))
        return false;
    c->di = 0x6B06;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_2595(m, c, 0x1099))
        return false;

    wr8(m, c->ds, 0x6B00, 0xFF);
    wr8(m, c->ds, 0x6B05, 0xFF);
    return true;
}

static void ovl_0068_0d6d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x012C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_0d6d, 0x0D6Du, ovl_0068_0d6d)
