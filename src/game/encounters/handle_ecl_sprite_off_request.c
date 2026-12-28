/* OVL_001C_2AA2, GAME.OVR unit 1Ch [2AA2h,2AC1h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(03CA, 0025)

/*
 * Routine at unit 1Ch, offset 2AA2h.
 *
 * Disassembly:
 *   2AA2  push bp
 *   2AA3  mov bp, sp
 *   2AA5  inc word ptr [0x49ed]
 *   2AA9  cmp byte ptr [0x84e3], 0
 *   2AAE  je 0x2abf
 *   2AB0  lcall 0x3ca, 0x25   ; call_03CA_0025(m, c, 0x2AB5)
 *   2AB5  mov byte ptr [0x84e3], 0
 *   2ABA  mov byte ptr [0x84e0], 0
 *   2ABF  pop bp
 *   2AC0  retf
 *
 * [0x49ED] is a word counter; [0x84E3] is a byte tested against 0 and [0x84E0] a related
 * byte that is cleared once the counter has been bumped. The routine takes no
 * arguments, so the epilogue is a plain retf (0 bytes removed).
 */

/* Global slots touched by this routine. */
enum { COUNTER = 0x49ED, DIRTY = 0x84E3 };

static void ovl_001c_2aa2(machine *m, cpu *c)
{
    push16(m, c, c->bp);        /* PUSH BP */
    c->bp = c->sp;              /* MOV BP, SP */

    /* INC WORD PTR [0x49ED]: read, increment, store. */
    wr16(m, c->ds, COUNTER, inc16(c, rd16(m, c->ds, COUNTER)));

    /* CMP BYTE PTR [0x84E3], 0 */
    uint8_t dirty = rd8(m, c->ds, DIRTY);
    cmp8(c, dirty, 0);

    if (dirty != 0) {
        /* JE 0x2ABF is skipped: the flag byte was non-zero. */
        if (!call_03CA_0025(m, c, 0x2AB5))
            return;             /* the callee never came back: leave as-is */

        /* MOV BYTE PTR [0x84E3], 0 ; MOV BYTE PTR [0x84E0], 0 */
        wr8(m, c->ds, DIRTY, 0);
        wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0);
    }

    /* Shared epilogue: POP BP ; RETF (no argument bytes removed). */
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_handle_ecl_sprite_off_request, 0x2AA2u, ovl_001c_2aa2)
