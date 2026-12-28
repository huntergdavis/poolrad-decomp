/* OVL_009E_0C4F, GAME.OVR unit 9Eh [0C4Fh,0CB7h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_NEAR(0DE3)
DOS16_CALL_NEAR(02FA)

/* OVL_009E:0C4F -- asks the 0DE3 helper for a status byte, stores it at DS:6822,
 * then hands the record to the 02FA helper and decides whether the record is
 * "worth flagging", stamping the local byte at BP-1 with 0 or 1. The status
 * tests use the byte at 6822 again where the original re-reads it. */

enum {
    LOCAL   = 0x01,       /* the local byte lives at BP - 1 */
    ITEM    = 0x06,       /* frame slot: item index */
    REC_PTR = 0x08,       /* frame slot: far pointer to the record */
    ARG_PTR = 0x0A        /* frame slot: the other pointer argument */
};

/* Everything between the prologue and the shared tail. Returns false if a
 * callee did not come back, in which case nothing more may change. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 0);  /* 0C55: local flag starts at 0 */

    /* 0C59..0C60: call the 0DE3 helper with arguments 1 and 0x14. */
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 0x14);
    push16(m, c, c->ax);
    if (!call_near_0DE3(m, c, 0x0C63))
        return false;

    wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, get_al(c));             /* 0C63: store the returned status */

    uint8_t status = rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL);
    sub8(c, status, 1);                             /* 0C66 CMP byte ptr [6822], 1 */
    if ((int8_t)status <= 1)                      /* 0C6B JLE 0xCAE (signed test) */
        return true;

    status = rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL);                 /* 0C6D reads the byte again */
    sub8(c, status, 0x14);
    if (status == 0x14)                         /* 0C72 JNE 0xC79: otherwise skip */
        wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, 0x64);              /* 0C74 */

    /* 0C79..0C83: call the 02FA helper with 0x10, [BP+0A] and [BP+8]. */
    set_al(c, 0x10);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_PTR)));
    if (!call_near_02FA(m, c, 0x0C86))
        return false;

    status = rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL);                 /* 0C86 CMP byte ptr [6822], 0 */
    sub8(c, status, 0);
    if ((int8_t)status < 0)                     /* 0C8B JL 0xCAE (signed test) */
        return true;

    /* 0C8D..0CA4: CX = record field [DI+111h], DX = [BP+6], AX = byte[6822] + DX. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x111)));
    xor8(c, get_ah(c), get_ah(c));                  /* 0C95 XOR AH,AH: flags only */
    set_ah(c, 0);
    c->cx = c->ax;                                  /* 0C97 MOV CX, AX */

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ITEM)));
    xor8(c, get_ah(c), get_ah(c));                  /* 0C9C XOR AH,AH */
    set_ah(c, 0);
    c->dx = c->ax;                                /* 0C9E MOV DX, AX */

    set_al(c, rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL));               /* 0CA0 */
    cbw(c);                                       /* 0CA3 CBW */
    c->ax = add16(c, c->ax, c->dx);                /* 0CA4 ADD AX, DX */
    sub16(c, c->ax, c->cx);                         /* 0CA6 CMP AX, CX */
    if ((int16_t)c->ax > (int16_t)c->cx) {      /* 0CA8 JLE 0xCAE (signed test) */
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), 1);  /* 0CAA */
    }
    return true;
}

static void ovl_009e_0c4f(machine *m, cpu *c)
{
    push16(m, c, c->bp);            /* 0C4F PUSH BP */
    c->bp = c->sp;                  /* 0C50 MOV BP, SP */
    c->sp = sub16(c, c->sp, 2);      /* 0C52 SUB SP, 2 (its FLAGS survive to the call) */

    if (!body(m, c))
        return;                       /* a callee did not come back */

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL))); /* 0CAE MOV AL, byte ptr [BP-1] */
    c->sp = c->bp;                  /* 0CB1 MOV SP, BP */
    c->bp = pop16(m, c);            /* 0CB3 POP BP */
    retf(m, c, 6);                  /* 0CB4 RETF 6 */
}

DOS16_HANDLER(pr_test_modified_roll_plus_argument_against_record_byte, 0x0C4Fu, ovl_009e_0c4f)
