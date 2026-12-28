/* OVL_0038_1A4C, GAME.OVR unit 38h [1A4Ch,1A7Fh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(00B0, 007F)

/* Stack-frame slot holding the far pointer to the record descriptor. */
enum { DESCRIPTOR = 0x0C };

/* LES DI,[bp+0xc] then LES DI,ES:[DI+0x108]: DI ends up the field list,
 * ES the segment that list lives in. The second LES dereferences the
 * segment the first one installed. */
static void load_field_list(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + DESCRIPTOR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

/* MOV AL,value; PUSH AX. AH is left alone, and AX is pushed whole. */
/* Everything between the prologue and the epilogue. Returns false when a
 * callee never came back, in which case nothing more may change. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0x10);        /* mov byte ptr [0x6819], 10h */

    load_field_list(m, c);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    if (!call_00B0_004D(m, c, 0x1A6F))
        return false;

    push16(m, c, c->ax);                /* the callee's AX, pushed as is */
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    return call_00B0_007F(m, c, 0x1A7B);
}

static void ovl_0038_1a4c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_flag_10h_dice_damage_stage, 0x1A4Cu, ovl_0038_1a4c)
