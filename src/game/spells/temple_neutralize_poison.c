/* OVL_001E_0751, GAME.OVR unit 1Eh [0751h,081Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

/* Data-segment and code-segment addresses used by this routine. */
enum {
    DS_PTR_5D92  = 0x5D92,
    DS_BYTE_681F = 0x681F,
    CS_TEXT_072E = 0x072E,
    CS_TEXT_073F = 0x073F,
    FRAME_SZ     = 0x118,
    KEY_0037     = 0x37,
    KEY_0016     = 0x16,
    KEY_000F     = 0x0F,
    ANSWER_YES   = 0x59
};

/* Push the far pointer stored at DS:5D92 (segment word first, then offset word). */
static void push_ds_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2)));
    push16(m, c, rd16(m, c->ds, DS_PTR_5D92));
}

/* Copy a CS text string into local buffer [bp - disp]. */
static bool copy_cs_text(machine *m, cpu *c, uint16_t disp, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

/* Call 00B0:002A with DS:5D92, the given key byte, and a zero dword. */
static bool call_002a(machine *m, cpu *c, uint8_t key, uint16_t ret_ip)
{
    push_ds_ptr(m, c);
    set_al(c, key);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, ret_ip);
}

/* If 00BA:2199 returns 0 for key 0x37, show the text at CS:072E. True if the answer is 0x59, which it also is if nothing was asked. */
static bool confirm_first_step(machine *m, cpu *c, bool *ok)
{
    push_ds_ptr(m, c);
    set_al(c, KEY_0037);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x077C)) {
        *ok = false;
        return false;
    }

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 1);

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 0x106));
    cmp8(c, found, 0);
    if (found == 0) {
        if (!copy_cs_text(m, c, 0x117, CS_TEXT_072E, 0x079C)) {
            *ok = false;
            return false;
        }
        if (!call_near_0013(m, c, 0x07A0)) {
            *ok = false;
            return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));
    }

    *ok = true;
    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, answer, ANSWER_YES);
    return answer == ANSWER_YES;
}

/* Ask the second prompt at CS:073F with word argument 0x3E8. */
static bool confirm_second_step(machine *m, cpu *c, bool *ok)
{
    if (!copy_cs_text(m, c, 0x118, CS_TEXT_073F, 0x07BB)) {
        *ok = false;
        return false;
    }
    c->ax = 0x03E8;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x07C3)) {
        *ok = false;
        return false;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));

    *ok = true;
    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, answer, ANSWER_YES);
    return answer == ANSWER_YES;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x106), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x104), 0); /* written here, not read here */
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), ANSWER_YES);

    bool ok = true;
    if (!confirm_first_step(m, c, &ok))
        return ok;
    if (!confirm_second_step(m, c, &ok))
        return ok;

    wr8(m, c->ds, DS_BYTE_681F, 1);
    if (!call_002a(m, c, KEY_0037, 0x07E9))
        return false;
    if (!call_002a(m, c, KEY_0016, 0x07FF))
        return false;
    if (!call_002a(m, c, KEY_000F, 0x0815))
        return false;
    wr8(m, c->ds, DS_BYTE_681F, 0);
    return true;
}

static void ovl_001e_0751(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_temple_neutralize_poison, 0x0751u, ovl_001e_0751)
