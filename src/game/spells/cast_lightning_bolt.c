/* OVL_0086_2BB7, GAME.OVR unit 86h [2BB7h,2BFFh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(28BC)
DOS16_CALL_NEAR(295B)

/* Frame layout: SUB SP,2 reserves two local bytes, the one at BP-1 used to hold
 * the byte returned by the 0B0:0048 call and the one at BP-2 whose address is
 * passed to the 28BC routine. */

/* MOV AL,value; PUSH AX -- AX is pushed whole, so AH is kept as it was. */
/* The local byte at BP-1, read and written the way the original does. */
static uint8_t local_byte(machine *m, cpu *c)
{
    return rd8(m, c->ss, (uint16_t)(c->bp - 1));
}

static void ovl_0086_2bb7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);   /* SUB SP,2 sets FLAGS that reach the first call */

    /* One byte argument for the 0BA:26C2 call. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x2BC6))
        return;

    /* AX as the callee left it, plus 6, for the 0B0:0048 call. */
    push16(m, c, c->ax);
    push_byte_arg(m, c, 6);
    if (!call_00B0_0048(m, c, 0x2BCF))
        return;

    /* MOV BYTE PTR [BP-1], AL -- keep the answer in the frame. */
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    /* Six words for the near call to 28BC: three bytes from memory, 4,
     * then the SS/DI pair naming the frame slot. */
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DB9));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6DBA));
    push_byte_arg(m, c, local_byte(m, c));
    push_byte_arg(m, c, 4);
    c->di = (uint16_t)(c->bp - 2);   /* LEA DI,[BP-2]: the address only, no read */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_28BC(m, c, 0x2BEA))
        return;

    /* Four words for the near call to 295B. */
    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, local_byte(m, c));
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 1);
    if (!call_near_295B(m, c, 0x2BFB))
        return;

    c->sp = c->bp;                 /* MOV SP,BP drops the locals */
    c->bp = pop16(m, c);           /* POP BP */
    retf(m, c, 0);                 /* RETF with no argument words */
}

DOS16_HANDLER(pr_cast_lightning_bolt, 0x2BB7u, ovl_0086_2bb7)
