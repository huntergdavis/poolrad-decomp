/* OVL_0086_13D8, GAME.OVR unit 86h [13D8h,1438h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* OVL_0086_13D8 - Turbo Pascal routine.
 * Frame: one local byte at bp-1; 0Eh bytes of locals below bp.
 * The far pointer stored at 0x6C95 (offset word, segment word after it)
 * addresses a character record; byte field 0x15 is raised by the result of 00B0:0048.
 */

/* LES the pointer kept at DS:0x6C95 into DI (the helper sets ES itself). */
static void load_rec_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x6C95);
}

/* PUSH value in AL; PUSH AX pushes AX whole, so set AL. */
/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* Keep the old value of field 15h in the local. */
    load_rec_pointer(m, c);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), rd8(m, c->es, (uint16_t)(c->di + 0x15)));

    /* call 00B0:0048 with arguments 2, 4 (removes 4 bytes); its return value
     * is left in AL and is added to the field where the original adds AL. */
    push_byte_arg(m, c, 2);
    push_byte_arg(m, c, 4);
    if (!call_00B0_0048(m, c, 0x13F4))
        return false;

    /* es:[di+15] += AL, with AL still holding the callee's return value. */
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 0x15),
        add8(c, rd8(m, c->es, (uint16_t)(c->di + 0x15)), get_al(c)));

    /* if the field is above 25, clamp it back to 25 */
    load_rec_pointer(m, c);
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x15));
    cmp8(c, field, 0x19);
    if (field > 0x19) { /* JBE (CF || ZF) skips the clamp; clamp only when above 25 */
        load_rec_pointer(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 0x15), 0x19);
    }

    /* Push the six arguments for the nested calls:
     * byte [681Bh], the local byte, 1, 0, 0, then the far pointer
     * ss:(bp-0xD), and finally the far pointer CS:13CC. */
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    c->di = (uint16_t)(c->bp - 0xD);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x13CC;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1430))
        return false;

    /* push cs + near call: one helper, it includes the push cs (removes 14 bytes) */
    if (!call_near_08C3(m, c, 0x1434))
        return false;
    return true;
}

static void ovl_0086_13d8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;                                   /* callee never returned */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_add_2d4_to_target_byte_then_cap_at_19h, 0x13D8u, ovl_0086_13d8)
