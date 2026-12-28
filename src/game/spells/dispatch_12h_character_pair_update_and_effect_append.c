/* OVL_0086_12A5, GAME.OVR unit 86h [12A5h,135Dh).
 * Written by Gemini Helium from the disassembly, made more readable by the coordinator;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 007A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00B0, 0052)

/* DS: a pair of bytes that goes to 00B0:007A, the spell ID and the first target's pointer.
 * RESULT is the frame byte whose address 00B0:007A gets. */
enum { PAIR_FIRST = 0x4844, PAIR_SECOND = 0x4845, TARGET = 0x6C95, RESULT = 1 };

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_target(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, TARGET + 2));
    push16(m, c, rd16(m, c->ds, TARGET));
}

/* AL from 1 to 6 selects the second byte of the pair. Any other AL leaves it as it was. */
static void select_second(machine *m, cpu *c)
{
    static const uint8_t second[6] = { 0, 1, 0x33, 0x4C, 0x5B, 0x64 };
    for (uint8_t n = 1; n <= 6; n++) {
        cmp8(c, get_al(c), n);
        if (get_al(c) == n) {
            wr8(m, c->ds, PAIR_SECOND, second[n - 1]);
            return;
        }
    }
}

/* Loads the text at 1299h into the frame and passes it with the target, 0Ah and 1 to 00BA:16EC. */
static bool show_text(machine *m, cpu *c)
{
    push_target(m, c);
    c->di = (uint16_t)(c->bp - 0x0D);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1299;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x132E))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x1339);
}

/* 00B0:0052 gets the target, 0Ch, the word that +07D6 returns for the spell ID, RESULT and 1. */
static bool append_effect(machine *m, cpu *c)
{
    push_target(m, c);
    push_al(m, c, 0x0C);
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_near_07D6(m, c, 0x134C))
        return false;
    push16(m, c, c->ax);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - RESULT)));
    push_al(m, c, 1);
    return call_00B0_0052(m, c, 0x1359);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, PAIR_FIRST, 0x12);
    push_al(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x12B9))
        return false;
    select_second(m, c);

    push_target(m, c);
    push_al(m, c, rd8(m, c->ds, PAIR_FIRST));
    push_al(m, c, rd8(m, c->ds, PAIR_SECOND));
    c->di = (uint16_t)(c->bp - RESULT);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00B0_007A(m, c, 0x1313))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0 && !show_text(m, c))
        return false;
    return append_effect(m, c);
}

static void ovl_0086_12a5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_dispatch_12h_character_pair_update_and_effect_append, 0x12A5u, ovl_0086_12a5)
