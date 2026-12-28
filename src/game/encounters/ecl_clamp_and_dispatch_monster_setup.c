/* OVL_001C_03B4, GAME.OVR unit 1Ch [03B4h,044Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 003E)
DOS16_CALL_FAR(002B, 0048)

/* OVL_001C_03B4 - Turbo Pascal routine, 0 arguments, 2 bytes of locals.
 * Builds words 580h/582h of the record at DS:49D6h (lowering 582h to
 * 580h when it is larger), then calls 002B:0048h with three bytes and the record slot. */

/* MOV AL,value; PUSH AX (AX is pushed whole). */
/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* 002B:002A(3); 002B:0025(1); result byte -> global 6F81h */
    push_byte_arg(m, c, 3);
    if (!call_002B_002A(m, c, 0x03C2))
        return false;
    push_byte_arg(m, c, 1);
    if (!call_002B_0025(m, c, 0x03CA))
        return false;
    wr8(m, c->ds, 0x6F81, get_al(c));

    /* 002B:0025(2); AX -> word 580h of the record at 49D6h */
    push_byte_arg(m, c, 2);
    if (!call_002B_0025(m, c, 0x03D5))
        return false;
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x580), c->ax);

    /* 002B:0025(3); result byte -> global 6F82h */
    push_byte_arg(m, c, 3);
    if (!call_002B_0025(m, c, 0x03E6))
        return false;
    wr8(m, c->ds, 0x6F82, get_al(c));

    /* 002B:003E with the three bytes at 6AADh/6AAEh/6AAFh (AH kept from AX) */
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_002B_003E(m, c, 0x03FA))
        return false;

    /* XOR AH,AH; AX -> word 582h of the record */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x582), c->ax);

    /* MOV AX,word es:[di+580h]; CMP with 582h; JAE ends it; else 582h := 580h */
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x580));   /* restores AH too */
    uint16_t w580 = c->ax;
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t w582 = rd16(m, c->es, (uint16_t)(c->di + 0x582));
    cmp16(c, w580, w582);
    if (w580 < w582) {
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x580));
        c->di = les(m, c, c->ds, 0x49D6);
        wr16(m, c->es, (uint16_t)(c->di + 0x582), c->ax);
    }

    /* 002B:0048 with 6F81h, 6F82h, byte 582h and the literal 84C8h offset */
    push_byte_arg(m, c, rd8(m, c->ds, 0x6F81));
    push_byte_arg(m, c, rd8(m, c->ds, 0x6F82));
    c->di = les(m, c, c->ds, 0x49D6);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x582)));
    c->di = 0x84C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_002B_0048(m, c, 0x0447))
        return false;
    return true;
}

static void ovl_001c_03b4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);       /* SUB SP,2 sets FLAGS that survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_clamp_and_dispatch_monster_setup, 0x03B4u, ovl_001c_03b4)
