/* OVL_006A_18E5, GAME.OVR unit 6Ah [18E5h,1A30h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(0078, 002A)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(00BA, 0767)

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_5D92 = 0x5D92,
    DS_PTR_5D96 = 0x5D96,
    CS_STR_1877 = 0x1877,
    CS_STR_1885 = 0x1885,
    CS_STR_1892 = 0x1892,
    CS_STR_18A4 = 0x18A4,
    CS_STR_18B6 = 0x18B6,
    CS_STR_18CB = 0x18CB,
    FRAME_SZ    = 0x2C,
    ANSWER_YES  = 0x59
};

/* Push the far pointer stored at DS:off (segment word first, then offset word). */
static void push_ds_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ds, off));
}

/* Push the address of local buffer ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy a CS text string into local buffer ss:(bp - disp) and call 03C5:0039(0x0E, 0x0A, 0x0F). */
static bool ask_yes_no(machine *m, cpu *c, uint16_t disp, uint16_t cs_off,
                       uint16_t ret_copy, uint16_t ret_ask, bool *ok)
{
    push_local_addr(m, c, disp);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy)) {
        *ok = false;
        return false;
    }

    push_al(m, c, 0x0E);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, ret_ask)) {
        *ok = false;
        return false;
    }
    *ok = true;
    cmp8(c, get_al(c), ANSWER_YES);
    return get_al(c) == ANSWER_YES;
}

/* Copy CS:cs_off into local buffer ss:(bp - disp) and call 00BA:16EC(DS:5D92, buf, 0x0A, mode). */
static bool show_ds_text(machine *m, cpu *c, uint16_t disp, uint16_t cs_off, uint8_t mode,
                         uint16_t ret_copy, uint16_t ret_show)
{
    push_ds_ptr(m, c, DS_PTR_5D92);
    push_local_addr(m, c, disp);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, mode);
    return call_00BA_16EC(m, c, ret_show);
}

/* Check whether far pointer DS:5D92 has zero at offset 0x104 and equals DS:5D96. */
static bool is_single_entry(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_PTR_5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106)));
    if (c->ax != 0)
        return false;

    c->ax = rd16(m, c->ds, DS_PTR_5D92);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2));
    uint16_t seg_5d96 = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    cmp16(c, c->dx, seg_5d96);
    if (c->dx != seg_5d96)
        return false;

    uint16_t off_5d96 = rd16(m, c->ds, DS_PTR_5D96);
    cmp16(c, c->ax, off_5d96);
    return c->ax == off_5d96;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    bool ok = true;

    if (is_single_entry(m, c)) {
        if (!ask_yes_no(m, c, 0x0E, CS_STR_1877, 0x191D, 0x192B, &ok))
            return ok;
        push_al(m, c, 0);
        push_al(m, c, 1);
        if (!call_0078_002A(m, c, 0x193A))
            return false;
        return call_0899_0000(m, c, 0x193F);
    }

    if (!show_ds_text(m, c, 0x0D, CS_STR_1885, 0, 0x195E, 0x1969))
        return false;

    if (!ask_yes_no(m, c, 0x12, CS_STR_1892, 0x1978, 0x1986, &ok)) {
        if (!ok)
            return false;
        return show_ds_text(m, c, 0x2C, CS_STR_18CB, 1, 0x1A21, 0x1A2C);
    }

    c->di = les(m, c, c->ds, DS_PTR_5D92);
    uint8_t byte_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, byte_10d, 0);
    if (byte_10d != 0) {
        if (!show_ds_text(m, c, 0x24, CS_STR_18A4, 1, 0x19B0, 0x19BB))
            return false;
    } else {
        if (!show_ds_text(m, c, 0x27, CS_STR_18B6, 1, 0x19D4, 0x19DF))
            return false;
    }

    push_al(m, c, 0);
    push_al(m, c, 1);
    if (!call_0078_002A(m, c, 0x19EA))
        return false;

    push_al(m, c, 0x11);
    push_al(m, c, 0x01);
    push_al(m, c, 0x26);
    push_al(m, c, 0x0B);
    if (!call_03F1_0137(m, c, 0x19FB))
        return false;

    push_ds_ptr(m, c, DS_PTR_5D92);
    return call_00BA_0767(m, c, 0x1A08);
}

static void ovl_006a_18e5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_18e5, 0x18E5u, ovl_006a_18e5)
