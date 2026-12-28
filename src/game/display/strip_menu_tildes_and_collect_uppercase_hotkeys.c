/* OVL_0025_156D, GAME.OVR unit 25h [156Dh,1664h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0CBC)
DOS16_CALL_FAR(0AF8, 182A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)

/* Positive stack-frame argument offsets. */
enum {
    ARG_DST_STR = 0x06,
    ARG_SRC_STR = 0x0A
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_IDX = 0x01,
    LOC_LEN = 0x02,
    LOC_STR_102 = 0x102,
    LOC_STR_202 = 0x202
};

static void src_char_di(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC_STR));
    c->di = add16(c, c->di, c->ax);
}

static bool process_char(machine *m, cpu *c)
{
    src_char_di(m, c);
    set_al(c, rd8(m, c->es, c->di));
    push16(m, c, c->ax);
    c->di = 0x154D;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, 0x15AE))
        return false;

    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
        src_char_di(m, c);
        set_al(c, rd8(m, c->es, c->di));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x20);
        set_dl(c, get_al(c));
        src_char_di(m, c);
        wr8(m, c->es, c->di, get_dl(c));
    }

    src_char_di(m, c);
    uint8_t ch = rd8(m, c->es, c->di);
    cmp8(c, ch, 0x7E);
    if (ch != 0x7E)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC_STR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_0CBC(m, c, 0x15F5))
        return false;

    src_char_di(m, c);
    set_al(c, rd8(m, c->es, c->di));
    push16(m, c, c->ax);
    if (!call_0AF8_182A(m, c, 0x1608))
        return false;

    set_dl(c, get_al(c));
    src_char_di(m, c);
    wr8(m, c->es, c->di, get_dl(c));

    c->di = frame_below(c, LOC_STR_202);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DST_STR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1627))
        return false;

    c->di = frame_below(c, LOC_STR_102);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    src_char_di(m, c);
    set_al(c, rd8(m, c->es, c->di));
    push16(m, c, c->ax);
    if (!call_0AF8_0C3B(m, c, 0x1640))
        return false;
    if (!call_0AF8_0B98(m, c, 0x1645))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DST_STR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x1653);
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_DST_STR));
    wr8(m, c->es, c->di, 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC_STR));
    set_al(c, rd8(m, c->es, c->di));
    wr8(m, c->ss, frame_below(c, LOC_LEN), get_al(c));

    set_al(c, 1);
    uint8_t len = rd8(m, c->ss, frame_below(c, LOC_LEN));
    cmp8(c, get_al(c), len);
    if (get_al(c) > len)
        return true;

    wr8(m, c->ss, frame_below(c, LOC_IDX), get_al(c));
    for (;;) {
        if (!process_char(m, c))
            return false;

        uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
        set_al(c, idx);
        len = rd8(m, c->ss, frame_below(c, LOC_LEN));
        cmp8(c, idx, len);
        if (idx == len)
            break;
        wr8(m, c->ss, frame_below(c, LOC_IDX), inc8(c, idx));
    }
    return true;
}

static void ovl_0025_156d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0202);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_strip_menu_tildes_and_collect_uppercase_hotkeys, 0x156Du, ovl_0025_156d)
