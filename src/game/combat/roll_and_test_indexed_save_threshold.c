/* OVL_009E_0D63, GAME.OVR unit 9Eh [0D63h,0DE3h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

/* DS:682A - byte stamped from the frame slot at BP+8 */

DOS16_CALL_NEAR(0DE3)
DOS16_CALL_NEAR(02FA)

/* OVL_009E:0D63 -- status dispatch on a byte at DS:6816.
 * Calls the 0DE3 helper with (1, 0x14), records the returned status, then
 * either stamps a local flag byte or recomputes the status from a record
 * field and hands off to the 02FA helper. All paths converge on the epilogue
 * at 0DDA, which re-reads the local byte, restores SP/BP and returns 8. */

enum {
    LOCAL       = 0x01,     /* the local byte lives at BP - 1 */
    REC_ITEM    = 0x06,     /* frame slots holding the record and its item */
    REC_PTR     = 0x0A,
    PICK_SLOT   = 0x08,
    ARG_SLOT    = 0x0C
};

/* 0D8D..0DBD: recompute the status from the record, then call the 02FA helper.
 * Returns false if the helper never came back. */
static bool recompute(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + REC_ITEM)));
    cbw(c);                                   /* 0D90 CBW */
    c->cx = c->ax;                              /* 0D91 MOV CX, AX */

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_PTR)); /* 0D93 LES DI, PTR [BP+0A] */
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x101)));   /* 0D96 count field */
    cbw(c);                                       /* 0D9B CBW */
    c->dx = c->ax;                                /* 0D9C MOV DX, AX */

    /* 0D9E..0DA5: status = byte[6816] + DX + CX (AH cleared first). */
    set_al(c, rd8(m, c->ds, PR_SAVING_THROW_ROLL));
    xor8(c, get_ah(c), get_ah(c));              /* 0DA1 XOR AH,AH: flags only */
    set_ah(c, 0);
    c->ax = add16(c, c->ax, c->dx);              /* 0DA3 ADD AX, DX */
    c->ax = add16(c, c->ax, c->cx);              /* 0DA5 ADD AX, CX */
    wr8(m, c->ds, PR_SAVING_THROW_ROLL, get_al(c));        /* 0DA7 write the new status */

    /* 0DAA..0DB6: stamp the pick byte, then push the three arguments. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + PICK_SLOT)));
    wr8(m, c->ds, PR_SAVING_THROW_CATEGORY, get_al(c));
    set_al(c, 0x0C);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_PTR)));

    if (!call_near_02FA(m, c, 0x0DBD))           /* 0DB9 push cs + 0DBA call 0x2FA */
        return false;

    /* 0DBD..0DCE: look the pick byte up inside the record and compare it. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + PICK_SLOT)));
    cbw(c);                                           /* 0DC0 CBW */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_PTR)); /* 0DC1 LES DI, PTR [BP+0A] */
    c->di = add16(c, c->di, c->ax);              /* 0DC4 ADD DI, AX (wrap at 16 bits) */
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x6D))); /* 0DC6 MOV AL, byte ptr es:[DI+6D] */
    uint8_t status = rd8(m, c->ds, PR_SAVING_THROW_ROLL);
    sub8(c, get_al(c), status); /* 0DCA CMP AL, byte ptr [6816] */

    /* 0DCE JA 0xDD6: JA means "above": the CMP left no borrow and was not equal,
     * so the local flag is stamped only when the record byte is below the status. */
    if (get_al(c) > status) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 0);  /* 0DD6 */
        return true;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 1);      /* 0DD0 */
    return true;
}

static void ovl_009e_0d63(machine *m, cpu *c)
{
    push16(m, c, c->bp);            /* 0D63 PUSH BP */
    c->bp = c->sp;                  /* 0D64 MOV BP, SP */
    c->sp = sub16(c, c->sp, 2);      /* 0D66 SUB SP, 2: room for the local byte */

    /* 0D69..0D70: call the 0DE3 helper with arguments 1 and 0x14. */
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x14);
    push16(m, c, c->ax);
    if (!call_near_0DE3(m, c, 0x0D73))
        return;                       /* callee did not come back: change nothing more */

    /* 0D73..0D7B: record the status the helper left, then read it back. */
    wr8(m, c->ds, PR_SAVING_THROW_ROLL, get_al(c));
    uint8_t status = rd8(m, c->ds, PR_SAVING_THROW_ROLL);
    set_al(c, status);
    sub8(c, status, 1);                 /* 0D79 CMP AL, 1 */

    if (status == 1) {                  /* 0D7B JNE 0xD83 */
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 0);
    } else {
        sub8(c, status, 0x14);          /* 0D83 CMP AL, 14h */
        if (status == 0x14) {           /* 0D85 JNE 0xD8D */
            wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 1);
        } else if (!recompute(m, c)) {
            return;                     /* the 02FA callee did not come back */
        }
    }

    /* 0DDA: shared epilogue. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL)));
    c->sp = c->bp;                  /* 0DDD MOV SP, BP */
    c->bp = pop16(m, c);            /* 0DDF POP BP */
    retf(m, c, 8);                  /* 0DE0 RETF 8 */
}

DOS16_HANDLER(pr_roll_and_test_indexed_save_threshold, 0x0D63u, ovl_009e_0d63)
