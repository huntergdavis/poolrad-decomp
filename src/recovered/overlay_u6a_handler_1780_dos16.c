/* OVL_006A_1780, GAME.OVR unit 6Ah [1780h,1877h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_NEAR(14A9)
DOS16_CALL_NEAR(1601)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 17E3)

/* Data-segment and code-segment addresses. */
enum {
    DS_TBL_0584 = 0x0584,
    DS_PTR_5D92 = 0x5D92,
    CS_SET_1720 = 0x1720,
    CS_STR_1740 = 0x1740,
    CS_SET_174E = 0x174E,
    CS_STR_176E = 0x176E,
    FRAME_SZ    = 0x16,
    ENTRY_SIZE  = 0x29
};

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the far pointer stored at DS:5D92 (segment word first, then offset word). */
static void push_ds_5d92(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2)));
    push16(m, c, rd16(m, c->ds, DS_PTR_5D92));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Call 0AF8:0DC0 with byte ch and CS:cs_off; returns true when ZF is set. */
static bool matches_cs_set(machine *m, cpu *c, uint8_t ch, uint16_t cs_off,
                           uint16_t ret_ip, bool *ok)
{
    push_al(m, c, ch);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, ret_ip)) {
        *ok = false;
        return false;
    }
    *ok = true;
    return /* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c);
}

/* Handle selection when [bp - 2] != 0: dispatch by mode [bp - 1] and call 00BA:0767. */
static bool handle_selected(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, mode, 0);
    if (mode == 0) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
        if (!call_0085_0052(m, c, 0x17F2))
            return false;
    } else {
        uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        set_al(c, ch);
        cmp8(c, ch, 0x47);
        if (ch == 0x47) {
            if (!call_near_14A9(m, c, 0x180C))
                return false;
        } else {
            cmp8(c, ch, 0x4F);
            if (ch == 0x4F) {
                if (!call_near_1601(m, c, 0x1816))
                    return false;
            }
        }
    }

    push_ds_5d92(m, c);
    return call_00BA_0767(m, c, mode == 0 ? 0x17FF : 0x1823);
}

/* Toggle mode [bp - 1] when [bp - 3] is not in CS:174E, then show CS:176E or call 00BA:17E3. */
static bool handle_unselected(machine *m, cpu *c)
{
    bool ok = true;
    if (matches_cs_set(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)), CS_SET_174E, 0x1833, &ok))
        return true;
    if (!ok)
        return false;

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, mode, 0);
    set_al(c, 0);
    if (mode == 0)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    mode = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, mode, 0);
    if (mode != 0) {
        push_ds_5d92(m, c);
        push_local_addr(m, c, 0x15);
        c->di = CS_STR_176E;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x185E))
            return false;
        push_al(m, c, 0x0A);
        push_al(m, c, 0);
        return call_00BA_16EC(m, c, 0x1869);
    }
    return call_00BA_17E3(m, c, 0x1870);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 3), 0x20);

    bool ok = true;
    while (matches_cs_set(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)), CS_SET_1720, 0x179C, &ok)) {
        push_local_addr(m, c, 0x11);
        c->di = CS_STR_1740;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x17B0))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        cbw(c);
        c->dx = ENTRY_SIZE;
        mul16(c, c->dx);
        c->di = c->ax;
        c->di = add16(c, c->di, DS_TBL_0584);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 1);
        push_al(m, c, 1);
        push_local_addr(m, c, 2);
        if (!call_03C5_002A(m, c, 0x17DA))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));

        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, flag, 0);
        if (flag != 0) {
            if (!handle_selected(m, c))
                return false;
        } else {
            if (!handle_unselected(m, c))
                return false;
        }
    }
    return ok;
}

static void ovl_006a_1780(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_1780, 0x1780u, ovl_006a_1780)
