/* OVL_001E_083A, GAME.OVR unit 1Eh [083Ah,090Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(0096, 004D)

/* Data-segment and code-segment addresses used by this routine. */
enum {
    DS_PTR_5D92  = 0x5D92,
    DS_PTR_6C95  = 0x6C95,
    CS_TEXT_081E = 0x081E,
    CS_TEXT_082D = 0x082D,
    FRAME_SZ     = 0x11A,
    KEY_0024     = 0x24,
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

/* Walk linked far pointers starting at offset 0xC8 of DS:5D92 (next pointer at offset 0x2A). Stops at null, or after the first one whose byte at offset 0x36 is not 0; returns true for the latter. */
static bool has_nonzero_link_byte(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_PTR_5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 3)));
        if (c->ax == 0)
            break;

        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x36));
        cmp8(c, b, 0);
        if (b != 0)
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 5));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);
    }

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, found, 0);
    return found != 0;
}

/* If the walk finds nothing and 00BA:2199 returns 0 for key 0x24, show the text at CS:081E. True if the answer is 0x59, which it also is if nothing was asked. */
static bool confirm_first_step(machine *m, cpu *c, bool *ok)
{
    if (!has_nonzero_link_byte(m, c)) {
        push_ds_ptr(m, c);
        set_al(c, KEY_0024);
        push16(m, c, c->ax);
        c->di = (uint16_t)(c->bp - 9);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2199(m, c, 0x08AD)) {
            *ok = false;
            return false;
        }

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            if (!copy_cs_text(m, c, 0x119, CS_TEXT_081E, 0x08C1)) {
                *ok = false;
                return false;
            }
            if (!call_near_0013(m, c, 0x08C5)) {
                *ok = false;
                return false;
            }
            wr8(m, c->ss, (uint16_t)(c->bp - 0x10A), get_al(c));
        }
    }

    *ok = true;
    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x10A));
    cmp8(c, answer, ANSWER_YES);
    return answer == ANSWER_YES;
}

/* Ask the second prompt at CS:082D with word argument 0xDAC. */
static bool confirm_second_step(machine *m, cpu *c, bool *ok)
{
    if (!copy_cs_text(m, c, 0x117, CS_TEXT_082D, 0x08E0)) {
        *ok = false;
        return false;
    }
    c->ax = 0x0DAC;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x08E8)) {
        *ok = false;
        return false;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10A), get_al(c));

    *ok = true;
    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp - 0x10A));
    cmp8(c, answer, ANSWER_YES);
    return answer == ANSWER_YES;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x109), 0); /* written here, not read here */
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10A), ANSWER_YES);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);

    bool ok = true;
    if (!confirm_first_step(m, c, &ok))
        return ok;
    if (!confirm_second_step(m, c, &ok))
        return ok;

    c->ax = rd16(m, c->ds, DS_PTR_5D92);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2));
    wr16(m, c->ds, DS_PTR_6C95, c->ax);
    wr16(m, c->ds, (uint16_t)(DS_PTR_6C95 + 2), c->dx);
    return call_0096_004D(m, c, 0x0906);
}

static void ovl_001e_083a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_temple_remove_curse, 0x083Au, ovl_001e_083a)
