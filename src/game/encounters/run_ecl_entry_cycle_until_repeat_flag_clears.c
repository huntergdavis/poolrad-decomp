/* OVL_001C_31B4, GAME.OVR unit 1Ch [31B4h,32F8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D5, 0034)
DOS16_CALL_NEAR(3171)
DOS16_CALL_FAR(0082, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(00BA, 0767)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_SAVED_5D92 = 0x04,
    LOC_SAVED_5D94 = 0x02,
    LOC_STR_5 = 0x05
};

static bool set_mode_from_84dc(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D2);
    uint16_t flag = rd16(m, c->es, (uint16_t)(c->di + 0x01CC));
    cmp16(c, flag, 0);
    if (flag != 0)
        return true;

    set_al(c, rd8(m, c->ds, 0x84DC));
    uint8_t val = get_al(c);
    cmp8(c, val, 0x19);
    if (val == 0x19) {
        wr8(m, c->ds, 0x49FA, 2);
        wr8(m, c->ds, PR_GAME_MODE, 3);
        return true;
    }

    cmp8(c, val, 0x1A);
    if (val == 0x1A) {
        wr8(m, c->ds, 0x49FA, 3);
        wr8(m, c->ds, PR_GAME_MODE, 3);
        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t w366 = rd16(m, c->es, (uint16_t)(c->di + 0x0366));
        cmp16(c, w366, 0x00FE);
        if (w366 == 0x00FE) {
            c->di = les(m, c, c->ds, 0x49D2);
            uint16_t w344 = rd16(m, c->es, (uint16_t)(c->di + 0x0344));
            cmp16(c, w344, 0);
            if (w344 == 0) {
                push_byte_arg(m, c, 1);
                return call_0082_002A(m, c, 0x3248);
            }
        }
        return true;
    }

    cmp8(c, val, 0x1B);
    if (val == 0x1B) {
        wr8(m, c->ds, 0x49FA, 4);
        wr8(m, c->ds, PR_GAME_MODE, 3);
    }
    return true;
}

static bool one_step(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    if (!call_03D5_0034(m, c, 0x31C7))
        return false;
    wr8(m, c->ds, PR_PARTY_MAP_CELL_BYTE, get_al(c));

    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x05AA), c->ax);

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, frame_below(c, LOC_SAVED_5D92), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_SAVED_5D94), c->dx);

    set_al(c, rd8(m, c->ds, 0x49FA));
    wr8(m, c->ds, 0x49F9, get_al(c));
    wr8(m, c->ds, 0x49FA, 1);

    push16(m, c, rd16(m, c->ds, 0x49EB));
    if (!call_near_3171(m, c, 0x31F5))
        return false;
    wr8(m, c->ds, PR_GAME_MODE, 4);

    if (!set_mode_from_84dc(m, c))
        return false;

    uint8_t prev = rd8(m, c->ds, 0x49F9);
    cmp8(c, prev, 1);
    if (prev > 1) {
        uint8_t cur = rd8(m, c->ds, 0x49FA);
        cmp8(c, cur, 1);
        if (cur == 1) {
            push_byte_arg(m, c, 3);
            push_byte_arg(m, c, 3);
            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x0A);
            c->di = frame_below(c, LOC_STR_5);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x31B3;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x3287))
                return false;
            if (!call_03F1_02E8(m, c, 0x328C))
                return false;
        }
    }

    bool call_3ca = false;
    prev = rd8(m, c->ds, 0x49F9);
    cmp8(c, prev, 1);
    if (prev > 1) {
        uint8_t flag = rd8(m, c->ds, 0x4431);
        cmp8(c, flag, 0);
        if (flag != 0)
            call_3ca = true;
    } else {
        uint8_t cur = rd8(m, c->ds, 0x49FA);
        cmp8(c, cur, 1);
        if (cur == 1) {
            uint8_t flag = rd8(m, c->ds, 0x4431);
            cmp8(c, flag, 0);
            if (flag != 0)
                call_3ca = true;
        }
    }
    if (!call_3ca) {
        prev = rd8(m, c->ds, 0x49F9);
        cmp8(c, prev, 1);
        if (prev == 1) {
            uint8_t cur = rd8(m, c->ds, 0x49FA);
            cmp8(c, cur, 1);
            if (cur == 1)
                call_3ca = true;
        }
    }
    if (call_3ca) {
        if (!call_03CA_0025(m, c, 0x32B4))
            return false;
    }

    wr8(m, c->ds, 0x442F, 0);
    push16(m, c, rd16(m, c->ds, 0x49E3));
    if (!call_near_3171(m, c, 0x32C1))
        return false;

    uint8_t repeat = rd8(m, c->ds, 0x442F);
    cmp8(c, repeat, 0);
    if (repeat == 0) {
        push16(m, c, rd16(m, c->ds, 0x49E5));
        if (!call_near_3171(m, c, 0x32D0))
            return false;
        c->ax = rd16(m, c->ss, frame_below(c, LOC_SAVED_5D92));
        c->dx = rd16(m, c->ss, frame_below(c, LOC_SAVED_5D94));
        wr16(m, c->ds, 0x5D92, c->ax);
        wr16(m, c->ds, 0x5D94, c->dx);
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        if (!call_00BA_0767(m, c, 0x32EA))
            return false;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    for (;;) {
        if (!one_step(m, c))
            return false;
        uint8_t repeat = rd8(m, c->ds, 0x442F);
        cmp8(c, repeat, 0);
        if (repeat == 0)
            break;
    }
    return true;
}

static void ovl_001c_31b4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_ecl_entry_cycle_until_repeat_flag_clears, 0x31B4u, ovl_001c_31b4)
