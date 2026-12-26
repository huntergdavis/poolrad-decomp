/* OVL_001C_02E0, GAME.OVR unit 1Ch [02E0h,03B4h).
 * Written by Gemini Helium from the disassembly; structured rewrite by Poolrad Researcher.
 * Checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0078, 002A)
DOS16_CALL_FAR(00BA, 0767)

enum {
    DS_REFRESH_PENDING = 0x4430,
    DS_REFRESH_CHAR = 0x4436,
    DS_REFRESH_CHAR_SEG = 0x4438,
    DS_SELECTED_CHAR = 0x5D92,
    DS_SELECTED_CHAR_SEG = 0x5D94,
    DS_PARTY_HEAD = 0x5D96,
    DS_PARTY_HEAD_SEG = 0x5D98,
    DS_REFRESH_GATE_A = 0x84D2,
    DS_REFRESH_GATE_B = 0x84D3,
    CHAR_NEXT = 0x104,
    CHAR_NEXT_SEG = 0x106
};

static void push_byte_arg(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* OR sets AX and FLAGS even when the link is nil. */
static bool party_link_present(machine *m, cpu *c, uint16_t link_lo, uint16_t link_hi)
{
    c->ax = rd16(m, c->ss, link_lo);
    c->ax = or16(c, c->ax, rd16(m, c->ss, link_hi));
    return c->ax != 0;
}

static void advance_party_link(machine *m, cpu *c, uint16_t link_lo, uint16_t link_hi,
                               uint16_t index_at, uint16_t count_at)
{
    uint8_t count = rd8(m, c->ss, count_at);
    cmp8(c, count, 0);
    if (count == 0)
        return;

    for (;;) {
        uint8_t index = rd8(m, c->ss, index_at);
        set_al(c, index);
        count = rd8(m, c->ss, count_at);
        cmp8(c, index, count);
        if (index >= count)
            break;
        if (!party_link_present(m, c, link_lo, link_hi))
            break;

        c->di = les(m, c, c->ss, link_lo);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + CHAR_NEXT));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + CHAR_NEXT_SEG));
        wr16(m, c->ss, link_lo, c->ax);
        wr16(m, c->ss, link_hi, c->dx);
        /* Match the original INC read after the two link stores. */
        index = rd8(m, c->ss, index_at);
        index = inc8(c, index);
        wr8(m, c->ss, index_at, index);
    }
}

static bool refresh_selection(machine *m, cpu *c, uint16_t option_at)
{
    uint8_t option = rd8(m, c->ss, option_at);
    cmp8(c, option, 0);
    if (option == 0)
        return true;

    uint8_t enabled = rd8(m, c->ds, DS_REFRESH_GATE_A);
    cmp8(c, enabled, 0);
    if (enabled == 0)
        return true;

    enabled = rd8(m, c->ds, DS_REFRESH_GATE_B);
    cmp8(c, enabled, 0);
    if (enabled == 0)
        return true;

    c->ax = rd16(m, c->ds, DS_REFRESH_CHAR);
    c->dx = rd16(m, c->ds, DS_REFRESH_CHAR_SEG);
    uint16_t selected_segment = rd16(m, c->ds, DS_SELECTED_CHAR_SEG);
    cmp16(c, c->dx, selected_segment);
    if (c->dx == selected_segment) {
        uint16_t selected_offset = rd16(m, c->ds, DS_SELECTED_CHAR);
        cmp16(c, c->ax, selected_offset);
        if (c->ax == selected_offset)
            wr8(m, c->ds, DS_REFRESH_PENDING, 0);
    }

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 1);
    if (!call_0078_002A(m, c, 0x0399))
        return false;

    push16(m, c, rd16(m, c->ds, DS_SELECTED_CHAR_SEG));
    push16(m, c, rd16(m, c->ds, DS_SELECTED_CHAR));
    if (!call_00BA_0767(m, c, 0x03A6))
        return false;

    wr8(m, c->ds, DS_REFRESH_GATE_A, 0);
    wr8(m, c->ds, DS_REFRESH_GATE_B, 0);
    return true;
}

static bool load_character(machine *m, cpu *c)
{
    const uint16_t link_hi = (uint16_t)(c->bp - 2);
    const uint16_t link_lo = (uint16_t)(c->bp - 4);
    const uint16_t count_at = (uint16_t)(c->bp - 6);
    const uint16_t index_at = (uint16_t)(c->bp - 7);
    const uint16_t option_at = (uint16_t)(c->bp - 8);

    wr8(m, c->ds, DS_REFRESH_PENDING, 1);
    push_byte_arg(m, c, 1);
    if (!call_002B_002A(m, c, 0x02F3))
        return false;

    wr8(m, c->ss, index_at, 0);
    push_byte_arg(m, c, 1);
    if (!call_002B_0025(m, c, 0x02FF))
        return false;

    wr8(m, c->ss, count_at, get_al(c));
    c->ax = rd16(m, c->ds, DS_PARTY_HEAD);
    c->dx = rd16(m, c->ds, DS_PARTY_HEAD_SEG);
    wr16(m, c->ss, link_lo, c->ax);
    wr16(m, c->ss, link_hi, c->dx);

    set_al(c, rd8(m, c->ss, count_at));
    set_al(c, and8(c, get_al(c), 0x80));
    wr8(m, c->ss, option_at, get_al(c));

    set_al(c, rd8(m, c->ss, count_at));
    set_al(c, and8(c, get_al(c), 0x7F));
    wr8(m, c->ss, count_at, get_al(c));

    advance_party_link(m, c, link_lo, link_hi, index_at, count_at);
    if (party_link_present(m, c, link_lo, link_hi)) {
        c->ax = rd16(m, c->ss, link_lo);
        c->dx = rd16(m, c->ss, link_hi);
        wr16(m, c->ds, DS_SELECTED_CHAR, c->ax);
        wr16(m, c->ds, DS_SELECTED_CHAR_SEG, c->dx);
    }
    return refresh_selection(m, c, option_at);
}

static void ovl_001c_02e0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!load_character(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_02e0, 0x02E0u, ovl_001c_02e0)
