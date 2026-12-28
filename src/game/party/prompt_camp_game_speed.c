/* OVL_006A_1A97, GAME.OVR unit 6Ah [1A97h,1BF0h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(00BA, 17E3)

enum {
    DS_VALUE_49E2 = 0x49E2,
    STR_HEADER    = 0x1A30,
    STR_SUFFIX    = 0x1A3E,
    STR_FASTER    = 0x1A55,
    STR_SLOWER    = 0x1A5D,
    STR_EXIT      = 0x1A65,
    STR_PROMPT    = 0x1A6B,
    SET_STOP      = 0x1A77,
    KEY_UP        = 0x48,
    KEY_DOWN      = 0x50,
    KEY_F         = 0x46,
    KEY_S         = 0x53,
    MIN_VAL       = 0,
    MAX_VAL       = 9,
};

static const uint16_t LOCAL_KEY    = (uint16_t)(-0x0001);
static const uint16_t LOCAL_EXT    = (uint16_t)(-0x0002);
static const uint16_t LOCAL_MENU   = (uint16_t)(-0x002B);
static const uint16_t LOCAL_PROMPT = (uint16_t)(-0x0037);
static const uint16_t LOCAL_TMP    = (uint16_t)(-0x012B);
static const uint16_t LOCAL_LINE   = (uint16_t)(-0x022B);

static bool append_menu_option(machine *m, cpu *c, uint16_t str_off,
                               uint16_t ret_b0b, uint16_t ret_b98, uint16_t ret_b25)
{
    c->di = (uint16_t)(c->bp + LOCAL_TMP);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp + LOCAL_MENU);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;
    c->di = str_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, ret_b98))
        return false;
    c->di = (uint16_t)(c->bp + LOCAL_MENU);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_b25);
}

static bool draw_status_and_menu(machine *m, cpu *c)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x12);
    push_byte_arg(m, c, 0x0A);
    c->di = (uint16_t)(c->bp + LOCAL_LINE);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = STR_HEADER;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1AB7))
        return false;
    c->di = (uint16_t)(c->bp + LOCAL_TMP);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, rd8(m, c->ds, DS_VALUE_49E2));
    if (!call_00BA_1037(m, c, 0x1AC6))
        return false;
    if (!call_0AF8_0B98(m, c, 0x1ACB))
        return false;
    c->di = STR_SUFFIX;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x1AD5))
        return false;
    if (!call_0709_0626(m, c, 0x1ADA))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_MENU), 0);
    uint8_t val = rd8(m, c->ds, DS_VALUE_49E2);
    cmp8(c, val, MIN_VAL);
    if (val > MIN_VAL) {
        if (!append_menu_option(m, c, STR_FASTER, 0x1AF5, 0x1AFF, 0x1B0D))
            return false;
    }
    val = rd8(m, c->ds, DS_VALUE_49E2);
    cmp8(c, val, MAX_VAL);
    if (val < MAX_VAL) {
        if (!append_menu_option(m, c, STR_SLOWER, 0x1B24, 0x1B2E, 0x1B3C))
            return false;
    }
    if (!append_menu_option(m, c, STR_EXIT, 0x1B4C, 0x1B56, 0x1B64))
        return false;

    c->di = (uint16_t)(c->bp + LOCAL_PROMPT);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = STR_PROMPT;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, 0x1B73);
}

static void apply_key(machine *m, cpu *c)
{
    uint8_t ext = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_EXT));
    cmp8(c, ext, 0);
    if (ext != 0) {
        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY));
        set_al(c, key);
        cmp8(c, key, KEY_DOWN);
        if (key == KEY_DOWN) {
            uint8_t val = rd8(m, c->ds, DS_VALUE_49E2);
            cmp8(c, val, MIN_VAL);
            if (val > MIN_VAL)
                wr8(m, c->ds, DS_VALUE_49E2, dec8(c, val));
        } else {
            cmp8(c, key, KEY_UP);
            if (key == KEY_UP) {
                uint8_t val = rd8(m, c->ds, DS_VALUE_49E2);
                cmp8(c, val, MAX_VAL);
                if (val < MAX_VAL)
                    wr8(m, c->ds, DS_VALUE_49E2, inc8(c, val));
            }
        }
    } else {
        uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY));
        set_al(c, key);
        cmp8(c, key, KEY_F);
        if (key == KEY_F) {
            wr8(m, c->ds, DS_VALUE_49E2, dec8(c, rd8(m, c->ds, DS_VALUE_49E2)));
        } else {
            cmp8(c, key, KEY_S);
            if (key == KEY_S)
                wr8(m, c->ds, DS_VALUE_49E2, inc8(c, rd8(m, c->ds, DS_VALUE_49E2)));
        }
    }
}

static bool body(machine *m, cpu *c)
{
    for (;;) {
        if (!draw_status_and_menu(m, c))
            return false;

        c->di = (uint16_t)(c->bp + LOCAL_MENU);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 1);
        c->di = (uint16_t)(c->bp + LOCAL_EXT);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x1B91))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY), get_al(c));
        apply_key(m, c);

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY)));
        c->di = SET_STOP;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x1BE2))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;
    }

    return call_00BA_17E3(m, c, 0x1BEC);
}

static void ovl_006a_1a97(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x022C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_prompt_camp_game_speed, 0x1A97u, ovl_006a_1a97)
